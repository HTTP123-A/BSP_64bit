#include "ultra.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace ultra {
static CRITICAL_SECTION g_cs;
static bool g_init;
static volatile bool g_exit;
// 09/12 L: absolute path next to bsp_ultra.dll. A relative "bsp_ultra.log" follows the process's current directory: a game
// started with another working directory wrote its load / install lines elsewhere (auto-test: LG 14:20 run had none).
static char g_path[MAX_PATH] = "bsp_ultra.log";

// A successful HookJmp owns its VA. Installer labels can live on the stack.
struct CallSite {
    uintptr_t va;
    char module[64], name[192];
    volatile long* counter;
    CallReader reader;
};
static CallSite callSites[8192];
static size_t callCount;
static SRWLOCK callLock = SRWLOCK_INIT;
static bool callOverflow;
static bool CallListEnabled() {
    static const bool enabled = IniInt("ultra", "call_list", 0) != 0;
    return enabled;
}
volatile long* CheckedLiftCounter(volatile long* counter) {
    return CallListEnabled() ? counter : nullptr;
}
void RegisterCalls(const char* module, uintptr_t va, const char* name, volatile long* counter, CallReader reader) {
    if (!CallListEnabled()) return;
    AcquireSRWLockExclusive(&callLock);
    for (size_t i = 0; i < callCount; ++i) {
        if (callSites[i].va == va) {
            callSites[i].counter = counter;
            callSites[i].reader = reader;
            ReleaseSRWLockExclusive(&callLock);
            return;
        }
    }
    if (callCount < _countof(callSites)) {
        CallSite& site = callSites[callCount++];
        site.va = va;
        site.counter = counter;
        site.reader = reader;
        strncpy_s(site.name, name, _TRUNCATE);
        strncpy_s(site.module, module ? module : name, _TRUNCATE);
        if (!module) site.module[strcspn(site.module, " :\t")] = 0;
    } else {
        callOverflow = true;
    }
    ReleaseSRWLockExclusive(&callLock);
}
void WriteCallList() {
    if (!CallListEnabled() || !TryAcquireSRWLockExclusive(&callLock)) return;
    static char folder[MAX_PATH];
    if (!folder[0]) {
        FILETIME created, ended, kernel, user;
        if (GetProcessTimes(GetCurrentProcess(), &created, &ended, &kernel, &user)) {
            const char* slash = strrchr(g_path, '\\');
            if (_snprintf_s(folder, sizeof folder, _TRUNCATE, "%.*shook_calls_%08lX%08lX_%lu",
                            slash ? int(slash + 1 - g_path) : 0, g_path,
                            created.dwHighDateTime, created.dwLowDateTime, GetCurrentProcessId()) < 0 ||
                (!CreateDirectoryA(folder, nullptr) && GetLastError() != ERROR_ALREADY_EXISTS))
                folder[0] = 0;
        }
    }
    char tmp[MAX_PATH], dest[MAX_PATH];
    bool ok = false;
    if (!callOverflow && folder[0] &&
        _snprintf_s(tmp, sizeof tmp, _TRUNCATE, "%s\\hook_calls.tmp", folder) >= 0 &&
        _snprintf_s(dest, sizeof dest, _TRUNCATE, "%s\\hook_calls.tsv", folder) >= 0) {
        HANDLE f = CreateFileA(tmp, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            char buf[8192] = "va\tmodule\tname\tcalls\n";
            size_t used = strlen(buf);
            auto flush = [&]() {
                DWORD written = 0;
                bool done = WriteFile(f, buf, DWORD(used), &written, nullptr) && written == used;
                used = 0;
                return done;
            };
            ok = true;
            for (size_t i = 0; ok && i < callCount; ++i) {
                const CallSite& s = callSites[i];
                unsigned long long measured = 0;
                char value[32] = "no counter";
                if (s.counter) _ultoa_s(static_cast<unsigned long>(*s.counter), value, 10);
                else if (s.reader && s.reader(measured)) _ui64toa_s(measured, value, sizeof value, 10);
                if (sizeof buf - used < 384 && !flush()) { ok = false; break; }
                int n = _snprintf_s(buf + used, sizeof buf - used, _TRUNCATE, "%08X\t%s\t%s\t%s\n",
                                    unsigned(s.va), s.module, s.name, value);
                if (n < 0) ok = false;
                else used += n;
            }
            if (ok) ok = flush();
            if (!CloseHandle(f)) ok = false;
            if (ok) ok = MoveFileExA(tmp, dest, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
        }
    }
    ReleaseSRWLockExclusive(&callLock);
    if (!ok) Log("call_list: snapshot failed");
}

static void InitPath() {
    HMODULE m = nullptr;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(&InitPath), &m)) return;
    char p[MAX_PATH];
    const DWORD n = GetModuleFileNameA(m, p, MAX_PATH);
    if (!n || n >= MAX_PATH) return;
    char* sl = strrchr(p, '\\');
    if (!sl || size_t(sl + 1 - p) + sizeof "bsp_ultra.log" > sizeof g_path) return;
    strcpy_s(sl + 1, MAX_PATH - size_t(sl + 1 - p), "bsp_ultra.log");
    strcpy_s(g_path, p);
}   // 09/12 L: process exit (FlushReports): no lock, no CRT stream (a dead thread may hold either)

// ---- [log] async=1 (L 12/12, user report "light periodic stutter during runs"): every Log line used to be fopen +
// fputs + fclose on the CALLING thread (game / render threads included) under g_cs; open/close per line costs ms (more with
// real-time antivirus scanning on close) and per-frame diag lines paid it every frame. Async: the caller only formats +
// memcpy into a 512 KB buffer under a short lock; one background thread keeps the file open and writes the buffer every
// 100 ms (or at 1/4 full). Data given to WriteFile is in the OS cache and survives a process crash; what is still in our
// buffer is written synchronously by LogSync() (crash logger, exit). Buffer full -> the caller writes itself (old path).
// Default 0 = the old synchronous path. Read with GetPrivateProfileInt (IniInt logs).
static int g_async = -1;
static char g_abuf[512 * 1024];
static size_t g_alen;
static HANDLE g_aEvent, g_aFile = INVALID_HANDLE_VALUE;
static CRITICAL_SECTION g_aWriteCs;   // serialises file writes (writer thread / LogSync)
static void AsyncWrite(const char* d, size_t n) {
    if (!n) return;
    EnterCriticalSection(&g_aWriteCs);
    if (g_aFile == INVALID_HANDLE_VALUE)
        g_aFile = CreateFileA(g_path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD w = 0;
    if (g_aFile != INVALID_HANDLE_VALUE) WriteFile(g_aFile, d, static_cast<DWORD>(n), &w, nullptr);
    LeaveCriticalSection(&g_aWriteCs);
}
static char g_aout[sizeof g_abuf];
static void AsyncDrain() {   // swap out under g_cs (memcpy only), write outside it
    EnterCriticalSection(&g_aWriteCs);   // g_aout is owned by the writer of the moment
    EnterCriticalSection(&g_cs);
    const size_t n = g_alen; memcpy(g_aout, g_abuf, n); g_alen = 0;
    LeaveCriticalSection(&g_cs);
    AsyncWrite(g_aout, n);
    LeaveCriticalSection(&g_aWriteCs);
}
static DWORD WINAPI AsyncThread(void*) {
    for (;;) { WaitForSingleObject(g_aEvent, 100); if (g_exit) return 0; AsyncDrain(); }
}
static bool AsyncInit() {   // under g_cs, first Log call
    char ini[MAX_PATH]; strcpy_s(ini, g_path);
    if (char* sl = strrchr(ini, '\\')) strcpy_s(sl + 1, MAX_PATH - size_t(sl + 1 - ini), "bsp_ultra.ini");
    g_async = static_cast<int>(GetPrivateProfileIntA("log", "async", 0, ini));
    if (!g_async) return false;
    InitializeCriticalSection(&g_aWriteCs);
    g_aEvent = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    HANDLE th = g_aEvent ? CreateThread(nullptr, 0, &AsyncThread, nullptr, 0, nullptr) : nullptr;
    if (!th) { g_async = 0; return false; }
    SetThreadPriority(th, THREAD_PRIORITY_BELOW_NORMAL);
    CloseHandle(th);
    return true;
}
void LogSync() {   // crash logger / exit: write what is still buffered, now, on this thread
    if (g_async != 1) return;
    for (int i = 0; i < 200; ++i) {   // a dead thread may hold g_cs (crash): give up after ~200 ms rather than hang
        if (TryEnterCriticalSection(&g_cs)) {   // DX11: write while holding g_cs (crash path: slow is fine, no shared temp buffer)
            if (g_alen) {   // own handle: g_aWriteCs may be held by the writer thread mid-write
                const HANDLE h = CreateFileA(g_path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
                if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, g_abuf, static_cast<DWORD>(g_alen), &w, nullptr); CloseHandle(h); }
                g_alen = 0;
            }
            LeaveCriticalSection(&g_cs);
            return;
        }
        Sleep(1);
    }
}

// DX11 12/12 (coordinator: A19i "game gone, no CRASH line"): the crash logger writes through this handle, opened at install,
// so the handler does only WriteFile: no lock, no CRT stream (fopen allocates), no heap. FILE_APPEND_DATA appends each
// WriteFile atomically next to the other writers (sync fopen path, async writer, LogSync), which all share read + write.
static HANDLE g_crashFile = INVALID_HANDLE_VALUE;
void CrashFileOpen() {
    if (!g_init) { InitializeCriticalSection(&g_cs); InitPath(); g_init = true; }
    if (g_crashFile == INVALID_HANDLE_VALUE)
        g_crashFile = CreateFileA(g_path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
}
bool CrashWrite(const char* s, size_t n) {
    if (g_crashFile == INVALID_HANDLE_VALUE || !n) return false;
    DWORD w = 0; return WriteFile(g_crashFile, s, static_cast<DWORD>(n), &w, nullptr) && w == n;
}

void LogExitMode() { g_exit = true; LogSync(); WriteCallList(); }   // DX11: g_exit first, so a line added meanwhile takes the direct path instead of being stranded in the buffer

void Log(const char* fmt, ...) {
    if (!g_init) { InitializeCriticalSection(&g_cs); InitPath(); g_init = true; }
    char line[1024];
    SYSTEMTIME t; GetLocalTime(&t);
    int n = _snprintf_s(line, sizeof line, _TRUNCATE, "[%02d:%02d:%02d.%03d] ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    va_list a; va_start(a, fmt);
    if (n >= 0) n += _vsnprintf_s(line + n, sizeof line - n, _TRUNCATE, fmt, a);
    va_end(a);
    if (g_exit) {
        const HANDLE h = CreateFileA(g_path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h != INVALID_HANDLE_VALUE) {
            DWORD w; size_t len = strlen(line);
            if (len > sizeof line - 3) len = sizeof line - 3;
            line[len] = '\r'; line[len + 1] = '\n';
            WriteFile(h, line, static_cast<DWORD>(len + 2), &w, nullptr);
            CloseHandle(h);
        }
        return;
    }
    EnterCriticalSection(&g_cs);
    if (g_async < 0) AsyncInit();
    if (g_async == 1) {
        size_t len = strlen(line); if (len > sizeof line - 3) len = sizeof line - 3;
        line[len] = '\r'; line[len + 1] = '\n'; len += 2;
        if (g_alen + len <= sizeof g_abuf) {
            memcpy(g_abuf + g_alen, line, len); g_alen += len;
            const bool kick = g_alen > sizeof g_abuf / 4;
            LeaveCriticalSection(&g_cs);
            if (kick) SetEvent(g_aEvent);
            return;
        }
        line[len - 2] = 0;   // buffer full: fall through to the synchronous write. NOTE: this line then reaches the file BEFORE the
                             // still-buffered older lines, so the log can be out of order around such a burst (timestamps are right)
    }
    FILE* f = nullptr;
    if (fopen_s(&f, g_path, "ab") == 0 && f) { fputs(line, f); fputs("\r\n", f); fclose(f); }
    LeaveCriticalSection(&g_cs);
}
}  // namespace ultra
