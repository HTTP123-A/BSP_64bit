// load_cache.cpp (claude3 loading_speed_1312, 13/12, CHUA THU in game) - exists answers from BSP.exe's file table, and the file lists for its read-ahead:
//   [loading]
//   exists_cache=0   ; 1 = "does this file exist?" answered from BSP.exe's table ([entry] file_table=1), 2 = check: Windows answers, the table is only compared
//   check_every=0    ; with exists_cache=1: every N-th answer is compared with Windows; one difference turns the cache off
//   record_s=120     ; a mission's file list is recorded for at most this long after its .scn is opened
// Started by BSP.exe with bsp_entry.ini read_ahead=1 (x64_s5s6_1312, CHUA THU): BSP.exe's threads read (src\entry_x64\host\read_ahead.cpp);
// this file only records the lists and tells BSP.exe the mission, the files already opened and when to stop.
//
// WHY exists_cache: the engine tries every asset name under about 13 candidate paths (0xBDDC80 -> 0xBDC680) and each try ends in
// GetFileAttributesA (0xBF3F70). The retail game had its files in .mpak archives (directory in memory); here they are ~39,000 loose
// files. Sampled on the main PC, seven loads of ijn_1_pearl: 3.9 to 28.5 s of 11.7 to 39.5 s were these calls, on the one loading thread.
// HOW: the exe's import slot of GetFileAttributesA points here. A name below the game folder is looked up in the table of all files
// that BSP.exe made before the start. Anything unusual (other folder, "..", wildcards, non-ASCII, 8.3 names, device names) and every
// folder the game or our tools write to goes to Windows as before. Files the exe itself creates, deletes or moves: Windows is asked for that folder from then on
// (the slots of CreateFileA, DeleteFileA, MoveFileA, CreateDirectoryA, RemoveDirectoryA point here too). What is NOT seen: files put
// into an asset folder by another program, or by our DLL, while the game runs.
// Only the exe's slots change: the C++ ports read the same slots (pcore_port.h kIatGetFileAttributesA); our DLL's own calls do not.
// Removed (finish4_files_1412 REMOVE_OLD): this DLL's own folder listings (FindFirstFileExW) and its own read-ahead threads ([loading]
// read_ahead, threads, max_mb, min_free_mb are ignored). Without BSP.exe or its table every question goes to Windows.
#include "../ultra.h"
#include "entry_link.h"
#include "../../entry_x64/common/entry_ipc.h"
#include "../../modules/vfs/hook/ftab_client.h"   // finish4_files_1412: BSP.exe's file table ([entry] file_table=1)
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_set>
#include <vector>

namespace ultra::loadcache {
void (*g_loadMark)(const char*) = nullptr;   // [loadprof]: set by load_prof.cpp Install (phase mark), null otherwise
namespace {
struct Exclusive {
    SRWLOCK& lock;
    explicit Exclusive(SRWLOCK& l) : lock(l) { AcquireSRWLockExclusive(&lock); }
    ~Exclusive() { ReleaseSRWLockExclusive(&lock); }
    Exclusive(const Exclusive&) = delete;
    Exclusive& operator=(const Exclusive&) = delete;
};
struct Shared {
    SRWLOCK& lock;
    explicit Shared(SRWLOCK& l) : lock(l) { AcquireSRWLockShared(&lock); }
    ~Shared() { ReleaseSRWLockShared(&lock); }
    Shared(const Shared&) = delete;
    Shared& operator=(const Shared&) = delete;
};

// ---------------------------------------------------------------------------------------------- names
char g_root[MAX_PATH];      // game folder, lower case, with the trailing backslash
wchar_t g_rootW[MAX_PATH];  // the same as Windows gave it
size_t g_rootLen;
enum class Name { Inside, Outside, Odd };

char Lower(char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; }
bool StartsWith(const char* s, const char* with) { return !strncmp(s, with, strlen(with)); }

bool DeviceName(const char* leaf) {   // "nul", "aux.dds", "com1": Windows may answer for a device, not for a file
    size_t n = 0;
    while (leaf[n] && leaf[n] != '.' && leaf[n] != '\\') ++n;
    while (n && leaf[n - 1] == ' ') --n;
    if (n == 3) return StartsWith(leaf, "con") || StartsWith(leaf, "prn") || StartsWith(leaf, "aux") || StartsWith(leaf, "nul");
    if (n == 4) return (StartsWith(leaf, "com") || StartsWith(leaf, "lpt")) && leaf[3] >= '0' && leaf[3] <= '9';
    return StartsWith(leaf, "conin$") || StartsWith(leaf, "conout$");
}

// Inside: rel = path below the game folder (lower case, single backslashes, no "." / ".." parts)
Name Normalize(const char* in, char (&rel)[MAX_PATH]) {
    char path[MAX_PATH];
    size_t n = 0;
    for (; in[n]; ++n) {
        if (n >= MAX_PATH - 1) return Name::Odd;
        const unsigned char c = static_cast<unsigned char>(in[n]);
        if (c < 0x20 || c >= 0x7F || strchr("\"<>|*?~", c) || (c == ':' && n != 1)) return Name::Odd;
        path[n] = c == '/' ? '\\' : Lower(char(c));
    }
    path[n] = 0;
    const char* p = path;
    if (StartsWith(path, g_root)) p += g_rootLen;
    else if (n > 2 && path[1] == ':' && path[2] == '\\') return strstr(path, "\\.") || strstr(path, "\\\\") ? Name::Odd : Name::Outside;
    else if (!n || path[0] == '\\' || path[1] == ':') return Name::Odd;
    else {   // relative: only when the current folder is the game folder
        char cwd[MAX_PATH];
        const DWORD k = GetCurrentDirectoryA(sizeof cwd, cwd);
        if (!k || k >= sizeof cwd) return Name::Odd;
        for (char* c = cwd; *c; ++c) *c = Lower(*c);
        const size_t bare = g_rootLen - 1;   // without the backslash
        if (strncmp(cwd, g_root, bare) || (cwd[bare] && strcmp(cwd + bare, "\\"))) return Name::Odd;
        while (p[0] == '.' && p[1] == '\\') p += 2;
    }
    if (!*p) return Name::Odd;
    for (const char* part = p;;) {
        const char* end = strchr(part, '\\');
        const size_t len = end ? size_t(end - part) : strlen(part);
        if (!len || part[len - 1] == '.' || part[len - 1] == ' ' || DeviceName(part)) return Name::Odd;
        if (!end) break;
        part = end + 1;
    }
    strcpy_s(rel, p);
    return Name::Inside;
}

// folders and root files that the game, our DLL or the host write while the game runs
bool Written(const char* rel) {
    if (rel[0] == '_') return true;
    if (!strchr(rel, '\\')) {
        const char* dot = strrchr(rel, '.');
        if (!dot) return false;
        for (const char* e : {".log", ".txt", ".tsv", ".csv", ".json", ".jsonl", ".bin", ".dmp", ".png", ".ini", ".cfg", ".dat", ".tmp"})
            if (!strcmp(dot, e)) return true;
        return false;
    }
    for (const char* top : {"profiles\\", "analysis\\", "save", "r4_capture\\", "hook_calls", "loading_lists\\", "user_folders\\", "filestore\\", "persistent_data\\"})
        if (StartsWith(rel, top)) return true;
    return false;
}

// ---------------------------------------------------------------------------------------------- the import slots
std::wstring Wide(const std::string& ascii) { return std::wstring(ascii.begin(), ascii.end()); }
std::atomic<unsigned> g_generation;   // counts changes the exe made (a compare across one is not a difference)
void DropAll() { ++g_generation; ftabc::MarkDirty(nullptr, true); }   // an answer differed from Windows: the table is not used any more
decltype(&GetFileAttributesA) g_realAttributes;
decltype(&CreateFileA) g_realCreate;
decltype(&CloseHandle) g_realClose;
bool g_noteOpens;   // finish4_files_1412: CloseHandle slot redirected, so CreateFileA may note opens for the file table
decltype(&DeleteFileA) g_realDelete;
decltype(&MoveFileA) g_realMove;
decltype(&CreateDirectoryA) g_realMakeDir;
decltype(&RemoveDirectoryA) g_realRemoveDir;
std::atomic<int> g_mode;               // exists_cache
int g_checkEvery;
bool g_readAhead;                      // the files a load opens are recorded (for BSP.exe's read-ahead)
std::atomic<long> g_answered, g_passed, g_compared, g_different, g_realCalls;
std::atomic<long long> g_realTicks;    // QueryPerformanceCounter ticks inside Windows' GetFileAttributesA

struct Answer { DWORD attributes = INVALID_FILE_ATTRIBUTES, error = ERROR_FILE_NOT_FOUND; };

bool FromMemory(const char* name, Answer& answer) {   // false = ask Windows
    char rel[MAX_PATH];
    if (Normalize(name, rel) != Name::Inside || Written(rel)) return false;
    DWORD a = INVALID_FILE_ATTRIBUTES, e = ERROR_FILE_NOT_FOUND;
    if (!ftabc::Attributes(rel, &a, &e)) return false;   // BSP.exe's table (no table / dirty folder: Windows)
    answer = {a, e};
    return true;
}

DWORD AskWindows(const char* name) {
    LARGE_INTEGER a, b;
    QueryPerformanceCounter(&a);
    const DWORD attributes = g_realAttributes(name);
    const DWORD error = GetLastError();
    QueryPerformanceCounter(&b);
    g_realTicks += b.QuadPart - a.QuadPart;
    ++g_realCalls;
    SetLastError(error);
    return attributes;
}

DWORD WINAPI OnGetFileAttributes(LPCSTR name) {
    const int mode = g_mode;
    const DWORD before = GetLastError();   // a success leaves the caller's last error alone, as Windows does
    const unsigned generation = g_generation;
    Answer answer;
    bool known = false;
    if (mode && name) {
        try { known = FromMemory(name, answer); } catch (...) { known = false; }   // out of memory: Windows answers
    }
    SetLastError(before);
    if (!known) { ++g_passed; return AskWindows(name); }
    const long n = ++g_answered;
    if (mode == 2 || (g_checkEvery > 0 && n % g_checkEvery == 0)) {
        const DWORD attributes = AskWindows(name);
        const DWORD error = GetLastError();
        ++g_compared;
        const bool here = answer.attributes != INVALID_FILE_ATTRIBUTES, there = attributes != INVALID_FILE_ATTRIBUTES;
        const bool differs = here != there || (here && ((answer.attributes ^ attributes) & FILE_ATTRIBUTE_DIRECTORY));
        if (differs) Sleep(5);   // another thread may just have created or deleted it and not told us yet: that is no difference
        if (differs && generation == g_generation) {
            if (++g_different <= 20)
                Log("loading: exists_cache DIFFERENT: \"%s\" memory %08X, Windows %08X (error %u)%s", name, answer.attributes, attributes, error, mode == 1 ? " - cache OFF for this session" : "");
            if (mode == 1) g_mode = 0;
            DropAll();
        }
        SetLastError(error);
        return attributes;
    }
    if (answer.attributes == INVALID_FILE_ATTRIBUTES) SetLastError(answer.error);
    return answer.attributes;
}

void Changed(const char* name, bool folder) {   // the exe created, deleted or moved `name`
    char rel[MAX_PATH];
    const Name kind = name ? Normalize(name, rel) : Name::Odd;
    if (kind == Name::Outside) return;
    ++g_generation;
    ftabc::MarkDirty(kind == Name::Inside ? rel : nullptr, kind == Name::Odd || folder);
}

void Opened(const char* name);   // read-ahead, below
bool ReadersLetGo();

HANDLE WINAPI OnCreateFile(LPCSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES security, DWORD how, DWORD flags, HANDLE like) {
    HANDLE file = g_realCreate(name, access, share, security, how, flags, like);
    if (file == INVALID_HANDLE_VALUE) {   // an exclusive open fails while a reader has the file: end the read-ahead and try again
        const DWORD failed = GetLastError();
        if (failed != ERROR_SHARING_VIOLATION || !g_readAhead || !ReadersLetGo()) { SetLastError(failed); return file; }
        file = g_realCreate(name, access, share, security, how, flags, like);
        if (file == INVALID_HANDLE_VALUE) return file;
    }
    const DWORD error = GetLastError();
    if (how == CREATE_NEW || ((how == CREATE_ALWAYS || how == OPEN_ALWAYS) && error != ERROR_ALREADY_EXISTS)) Changed(name, false);
    if (flags & FILE_FLAG_DELETE_ON_CLOSE) { g_mode = 0; DropAll(); }   // vanishes without a call we see (the exe has no such open today)
    if (g_readAhead && how == OPEN_EXISTING && !(access & ~(GENERIC_READ | FILE_READ_DATA | FILE_READ_ATTRIBUTES))) Opened(name);
    if (g_noteOpens) {   // finish4_files_1412: the stream's name / size / time for vfs_hook come from the table (no GetFinalPathName)
        char rel[MAX_PATH];
        const bool readOnly = how == OPEN_EXISTING && !(access & ~(GENERIC_READ | FILE_READ_DATA | FILE_READ_ATTRIBUTES));
        if (readOnly && name && Normalize(name, rel) == Name::Inside) ftabc::NoteOpen(file, rel);
        else ftabc::Forget(file);
    }
    SetLastError(error);
    return file;
}
BOOL Told(BOOL ok, const char* name, bool folder, const char* second = nullptr) {
    const DWORD error = GetLastError();
    if (ok) { Changed(name, folder); if (second) Changed(second, folder); }
    SetLastError(error);
    return ok;
}
BOOL WINAPI OnCloseHandle(HANDLE h) { if (ftabc::g_base) ftabc::Forget(h); return g_realClose(h); }   // an open note never outlives its handle
BOOL WINAPI OnDeleteFile(LPCSTR name) { return Told(g_realDelete(name), name, false); }
BOOL WINAPI OnMoveFile(LPCSTR from, LPCSTR to) { return Told(g_realMove(from, to), from, true, to); }   // may be a folder
BOOL WINAPI OnMakeDir(LPCSTR name, LPSECURITY_ATTRIBUTES security) { return Told(g_realMakeDir(name, security), name, true); }
BOOL WINAPI OnRemoveDir(LPCSTR name) { return Told(g_realRemoveDir(name), name, true); }

// by import name, not by the function's address: works when something else has already redirected the slot (its hook is called then)
template <class Fn> bool Redirect(const char* function, Fn hook, Fn& real) {
    auto* base = reinterpret_cast<uint8_t*>(GetModuleHandleA(nullptr));
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const auto& table = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!table.VirtualAddress) return false;
    for (auto* d = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + table.VirtualAddress); d->Name; ++d) {
        if (!d->OriginalFirstThunk) continue;
        auto* names = reinterpret_cast<const IMAGE_THUNK_DATA*>(base + d->OriginalFirstThunk);
        auto* slots = reinterpret_cast<IMAGE_THUNK_DATA*>(base + d->FirstThunk);
        for (; names->u1.AddressOfData; ++names, ++slots) {
            if (IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal)) continue;
            if (strcmp(reinterpret_cast<const char*>(reinterpret_cast<const IMAGE_IMPORT_BY_NAME*>(base + names->u1.AddressOfData)->Name), function)) continue;
            DWORD old;
            if (!VirtualProtect(&slots->u1.Function, sizeof(void*), PAGE_READWRITE, &old)) return false;
            real = reinterpret_cast<Fn>(slots->u1.Function);
            MemoryBarrier();
            slots->u1.Function = reinterpret_cast<uintptr_t>(hook);
            VirtualProtect(&slots->u1.Function, sizeof(void*), old, &old);
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------------------------- read-ahead
// Key = the mission's .scn file ("startup" until the first one). While a mission loads, the files the exe opens are recorded; the list
// is kept in <game>\loading_lists\<key>.txt. The next time the same .scn is opened, BSP.exe's threads open and read the listed files the
// exe has not reached yet. The data is thrown away: the point is that Windows (and its virus scanner) is done with a file before the
// loading thread asks for it. Nothing in the game changes; a wrong or old list only costs some reading.
constexpr size_t kMaxFiles = 6000;
constexpr DWORD kQuietMs = 15000;   // a recording ends after this long without a newly opened file
constexpr DWORD kSameLoadMs = 3000; // a load opens its .scn several times; opened again after a longer pause = the mission was restarted
int g_recordMs;

struct Recording {
    std::string key;
    std::vector<std::string> files;         // in the order of the first open
    std::unordered_set<std::string> seen;
    DWORD started = 0, last = 0;            // last = last open of any listed file
};
SRWLOCK g_recordLock = SRWLOCK_INIT;        // guards the four below
Recording g_recording;
bool g_recordingOn;
Recording g_finished;                       // handed to the control thread
bool g_finishedReady;
HANDLE g_wake;

// ---- BSP.exe reads instead of us (EntryHeader.ahead*)
bspe::EntryHeader* g_host;                  // null = it doesn't
HANDLE g_hostWake;
uint32_t g_hostLoad;                        // number of the load BSP.exe was told last
bool HostReads() { return g_host && g_host->aheadState == bspe::kAheadOffered; }
void TellHost(const std::string& key) {     // control thread only
    bspe::StoreRelease(&g_host->aheadSeq, 0);   // = the name is being written
    MemoryBarrier();
    strncpy_s(g_host->aheadKey, key.c_str(), _TRUNCATE);
    bspe::StoreRelease(&g_host->aheadSeq, ++g_hostLoad);
    SetEvent(g_hostWake);
}
void StopReading(const char* why) {         // the mission runs: what is not read by now is not needed any more
    if (g_host) bspe::StoreRelease(&g_host->aheadStop, g_hostLoad);
    Log("loading: no more reading ahead: %s", why);
    if (g_loadMark) g_loadMark("readahead_stop");   // [loadprof] (load_prof.cpp sets it; the test exe links load_cache.cpp alone)
}

// [[0xE188A8]+5D4h] = 0Ch: loaded, "press any key"; 0Dh: the mission runs (as in autostart.cpp, r4shadow.cpp)
uintptr_t g_gameSlot = 0xE188A8;
int GameState() {
    __try { const uint8_t* game = *reinterpret_cast<uint8_t* const*>(g_gameSlot); return game ? *reinterpret_cast<const int*>(game + 0x5D4) : -1; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }
}

bool MissionKey(const char* rel, std::string& key) {   // universe\scenes\missions\usn\usn_1_marshall.scn -> missions_usn_usn_1_marshall
    const size_t n = strlen(rel), k = strlen("universe\\scenes\\");
    if (!(StartsWith(rel, "universe\\scenes\\missions\\") || StartsWith(rel, "universe\\scenes\\traininggrounds\\")) || strcmp(rel + n - 4, ".scn")) return false;
    key.assign(rel + k, n - 4 - k);
    std::replace(key.begin(), key.end(), '\\', '_');
    return true;
}
bool Listable(const char* rel) {
    const char* dot = strrchr(rel, '.');
    return strchr(rel, '\\') && !Written(rel) && !(dot && (!strcmp(dot, ".bik") || !strcmp(dot, ".mp3")));   // films and music are streamed
}

void StartRecording(std::string key) {   // g_recordLock held
    if (g_recordingOn && !g_finishedReady) { g_finished = std::move(g_recording); g_finishedReady = true; }
    g_recording = {};
    g_recording.key = std::move(key);
    g_recording.started = g_recording.last = GetTickCount();
    g_recordingOn = true;
}

void Opened(const char* name) {
    char rel[MAX_PATH];
    if (Normalize(name, rel) != Name::Inside || !Listable(rel)) return;
    bool wake = false;
    {
        Exclusive hold(g_recordLock);
        try {
            const DWORD now = GetTickCount();
            std::string key;
            if (MissionKey(rel, key) && !(g_recordingOn && g_recording.key == key && now - g_recording.last < kSameLoadMs)) {
                StartRecording(std::move(key));
                wake = true;
            }
            if (g_recordingOn) {
                g_recording.last = now;
                if (g_recording.files.size() < kMaxFiles && g_recording.seen.insert(rel).second) {
                    if (g_host) {   // g_recordLock held: one writer at a time
                        const uint32_t n = g_host->aheadOpens;
                        g_host->aheadOpened[n % bspe::kAheadRing] = bspe::AheadHash(rel);
                        bspe::StoreRelease(&g_host->aheadOpens, n + 1);
                    }
                    g_recording.files.emplace_back(rel);
                }
            }
        } catch (...) { g_recordingOn = false; }
    }
    if (wake) SetEvent(g_wake);
}

bool ReadersLetGo() {   // true = readers were running and have closed their files
    if (HostReads()) {                    // BSP.exe's readers count a file before they look at aheadStop
        const bool first = g_host->aheadStop != g_hostLoad;   // a reader may have closed the file just now: one more try then
        bspe::StoreRelease(&g_host->aheadStop, g_hostLoad);
        MemoryBarrier();
        if (g_host->aheadBusy <= 0) return first;
        for (int i = 0; i < 200 && g_host->aheadBusy > 0; ++i) Sleep(1);
        return true;
    }
    return false;
}

std::wstring ListPath(const std::string& key) { return std::wstring(g_rootW) + L"loading_lists\\" + Wide(key) + L".txt"; }

std::vector<std::string> LoadList(const std::string& key) {
    std::vector<std::string> files;
    std::string text;
    const HANDLE file = CreateFileW(ListPath(key).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return files;
    LARGE_INTEGER size;
    if (GetFileSizeEx(file, &size) && size.QuadPart < (4 << 20)) {
        DWORD got = 0;
        text.resize(size_t(size.QuadPart));
        if (!ReadFile(file, text.data(), DWORD(text.size()), &got, nullptr)) got = 0;
        text.resize(got);
    }
    CloseHandle(file);
    std::unordered_set<std::string> seen;
    for (size_t at = 0; at < text.size() && files.size() < kMaxFiles;) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(at, end - at);
        at = end + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        // only plain names below the game folder, whatever the file says
        if (line.empty() || line[0] == '#' || line.size() + g_rootLen >= MAX_PATH) continue;
        char rel[MAX_PATH];
        if (Normalize((g_root + line).c_str(), rel) != Name::Inside || !Listable(rel) || !seen.insert(rel).second) continue;
        files.emplace_back(rel);
    }
    return files;
}

void SaveList(const Recording& done) {   // this load's files in their order, then older ones it didn't need (already loaded by an earlier mission)
    const std::vector<std::string> old = LoadList(done.key);
    const std::unordered_set<std::string> before(old.begin(), old.end());
    std::vector<std::string> files = done.files;
    size_t added = 0, gone = 0;
    for (const std::string& f : done.files) added += !before.count(f);
    for (const std::string& f : old) {
        if (done.seen.count(f) || files.size() >= kMaxFiles) continue;
        if (GetFileAttributesW((g_rootW + Wide(f)).c_str()) == INVALID_FILE_ATTRIBUTES) ++gone;
        else files.push_back(f);
    }
    if (files.empty() || (!added && !gone)) return;
    std::string text = "# files opened while this mission loaded (read-ahead, features\\load_cache.cpp); may be deleted at any time\r\n";
    for (const std::string& f : files) { text += f; text += "\r\n"; }
    CreateDirectoryW((std::wstring(g_rootW) + L"loading_lists").c_str(), nullptr);
    const std::wstring path = ListPath(done.key), temp = path + L".tmp";
    const HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) { Log("loading: list '%s' can't be written (error %u)", done.key.c_str(), GetLastError()); return; }
    DWORD wrote = 0;
    const bool ok = WriteFile(file, text.data(), DWORD(text.size()), &wrote, nullptr) && wrote == text.size();
    CloseHandle(file);
    if (ok && MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING))
        Log("loading: list '%s' saved: %u files (%u new, %u gone)", done.key.c_str(), unsigned(files.size()), unsigned(added), unsigned(gone));
    else DeleteFileW(temp.c_str());
}

void StartReaders(const std::string& key) {   // REMOVE_OLD: only BSP.exe reads ahead
    if (HostReads()) TellHost(key);
}

void Report() {   // control thread only
    static long answered, passed, calls;
    static long long ticks;
    const long a = g_answered, p = g_passed, c = g_realCalls;
    const long long t = g_realTicks;
    if (a == answered && p == passed) return;
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    const double us = c > calls ? double(t - ticks) * 1e6 / double(f.QuadPart) / (c - calls) : 0;
    Log("loading: exists_cache=%d: %ld answered from memory, %ld not, since the last line; Windows asked %ld times, %.1f us each; compared %ld, different %ld; "
        "table: found %ld absent %ld dirty %ld, open notes %ld taken %ld", g_mode.load(),
        a - answered, p - passed, c - calls, us, g_compared.load(), g_different.load(), ftabc::g_found, ftabc::g_absent,
        ftabc::g_dirtyHits, ftabc::g_noted, ftabc::g_taken);
    answered = a; passed = p; calls = c; ticks = t;
}

DWORD WINAPI Control(void*) {
    std::string reading;   // key whose read-ahead was started
    bool running = true;   // reading ahead was stopped for this load (or there is none)
    bool wasElse = false;  // the game state was something else than "loaded" since this load began
    ULONGLONG lastReport = GetTickCount64();
    for (;;) {
        try {
            Recording done;
            bool save = false;
            std::string key;
            {
                Exclusive hold(g_recordLock);
                const DWORD now = GetTickCount();
                if (g_recordingOn && !g_finishedReady && (now - g_recording.last > kQuietMs || now - g_recording.started > DWORD(g_recordMs))) {
                    g_finished = std::move(g_recording);
                    g_recording = {};
                    g_finishedReady = true;
                    g_recordingOn = false;
                }
                if (g_finishedReady) { done = std::move(g_finished); g_finished = {}; g_finishedReady = false; save = true; }
                if (g_recordingOn) key = g_recording.key;
            }
            // the readers first: the loading thread is already running. `save`: the same mission was started again
            if (!key.empty() && (key != reading || save)) { StartReaders(key); running = key == "startup"; wasElse = false; }
            reading = key;
            if (save) SaveList(done);
            if (save || GetTickCount64() - lastReport > 20000) { Report(); lastReport = GetTickCount64(); }
        } catch (...) { Log("loading: out of memory in the control thread"); }
        if (!running && g_gameSlot) {
            const int state = GameState();
            const bool loaded = state == 0x0C || state == 0x0D;
            if (!loaded) wasElse = true;
            else if (wasElse) { running = true; StopReading("the mission is loaded"); }
        }
        WaitForSingleObject(g_wake, running ? 1000 : 100);
    }
}
}  // namespace

void Install() {
    const auto setting = [](const char* key, int def, int lo, int hi) { const int v = IniInt("loading", key, def); return v < lo ? lo : v > hi ? hi : v; };
    const int mode = setting("exists_cache", 0, 0, 2);
    bspe::EntryBlock* block = entry::Block();
    if (block && block->h.aheadState == bspe::kAheadOffered) {
        char name[64];
        bspe::AheadEventName(name, sizeof name, block->h.launcherPid);
        g_hostWake = OpenEventA(EVENT_MODIFY_STATE, FALSE, name);
        if (g_hostWake) g_host = &block->h;
        else Log("loading: BSP.exe offers to read ahead, but its event %s is missing (error %u)", name, GetLastError());
    }
    const bool readAhead = g_host != nullptr;   // only BSP.exe reads ahead
    const bool table = ftabc::Ready();   // finish4_files_1412: BSP.exe built the file table ([entry] file_table=1)
    if (!mode && !readAhead && !table) return;
    g_checkEvery = setting("check_every", 0, 0, 1 << 30);
    g_recordMs = setting("record_s", 120, 10, 3600) * 1000;
    const DWORD n = GetModuleFileNameW(nullptr, g_rootW, MAX_PATH);
    wchar_t* slash = n && n < MAX_PATH ? wcsrchr(g_rootW, L'\\') : nullptr;
    if (!slash) return;
    slash[1] = 0;
    g_rootLen = 0;
    for (const wchar_t* c = g_rootW; *c; ++c) {
        if (*c >= 0x80) { Log("loading: NOT installed: the game folder's name has non-ASCII characters"); return; }
        g_root[g_rootLen++] = Lower(char(*c));
    }
    g_root[g_rootLen] = 0;
    g_wake = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!g_wake) return;
    if (readAhead) { Exclusive hold(g_recordLock); StartRecording("startup"); }
    g_readAhead = readAhead;
    // the slots that report changes first: no listing may be made before the exe's own writes are seen
    // finish4_files_1412: CloseHandle first (a note is forgotten before its handle value can come back), then CreateFileA
    g_noteOpens = table && Redirect("CloseHandle", &OnCloseHandle, g_realClose);
    const bool opens = Redirect("CreateFileA", &OnCreateFile, g_realCreate);
    const bool watched = opens && Redirect("DeleteFileA", &OnDeleteFile, g_realDelete) && Redirect("MoveFileA", &OnMoveFile, g_realMove) &&
                         Redirect("CreateDirectoryA", &OnMakeDir, g_realMakeDir) && Redirect("RemoveDirectoryA", &OnRemoveDir, g_realRemoveDir);
    g_mode = watched ? mode : 0;
    const bool exists = watched && mode && Redirect("GetFileAttributesA", &OnGetFileAttributes, g_realAttributes);
    if (!exists) g_mode = 0;
    const HANDLE thread = CreateThread(nullptr, 0, &Control, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    Log("loading: exists_cache=%d%s, check_every=%d; read_ahead=%d%s; game folder %s (CHUA THU)", mode, mode && !exists ? " FAILED (import slot not found)" : "", g_checkEvery,
        readAhead ? 1 : 0, readAhead && !opens ? " FAILED (import slot not found)" : g_host ? " by BSP.exe" : "", g_root);
    if (table) {
        const ftab::Header* h = ftabc::Head();
        Log("loading: file table of BSP.exe: %u entries (%u files, %u folders), built in %u ms; exists answers %s, open notes %s (CHUA THU)", h->count, h->files,
            h->folders, h->buildMs, exists ? "from it (exists_cache)" : "OFF (exists_cache=0)", g_noteOpens && opens ? "on" : "OFF (CloseHandle / CreateFileA slot not found)");
    }
    if (exists) CompRegister("exists_cache", mode == 2 ? "shadow" : "replace", [](CompStats& s) {
        s.calls = g_answered; s.fallback = g_passed; s.bad = g_different;
        if (!g_mode) s.mode = "off";
    });
}
void TestGame(uintptr_t slot) { g_gameSlot = slot; }
}  // namespace ultra::loadcache
