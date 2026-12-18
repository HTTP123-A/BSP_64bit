// load_prof.cpp - claude2 loadtime_1412 (14/12/2026). CHUA THU trong game. See load_prof.h.
//
// ini (bsp_ultra.ini):
//   [loadprof]
//   enabled=0        ; 1 = sample the game thread while a mission loads and write the LOADPROF tables
//   every_us=1000    ; sampling period (high resolution waitable timer; Sleep(1) when there is none)
//   stack_kb=48      ; how much of the game thread's stack is scanned for return addresses (inclusive time)
//   top=30           ; rows of the whole-load self / inclusive tables (per phase: top / 2)
//   max_s=180        ; stop by itself after this long
//   names=           ; bsp_names.tsv (default <exe dir>\bsp_names.tsv, then <exe dir>\_ultra_tools\bsp_names.tsv)
//   d3dx=1           ; DRAFT_2: time the exe's 14 d3dx9_40 imports during a load (LOADPROF d3dx lines; enabled=0 -> nothing)
//   [texload] npot=1 ; DRAFT_5: no-power-of-two DDS/TGA loads keep their size (D3DX_DEFAULT_NONPOW2, see TexNpotDecide), independent of [loadprof]
//   [texload] npot_compare=0 ; 1 = also time the exe's way once per served call (slow, for one flight)
//
// How: SuspendThread(game) -> GetThreadContext -> copy [esp, esp + stack_kb) -> ResumeThread. Nothing that may take a lock
// (heap, log, dbghelp) runs while the game thread is suspended. Everything else (return address check, names, maps) runs after
// ResumeThread on the sampler thread. Inclusive = every function with a return address on the stack (stack scan: a dword
// inside a loaded image right after a CALL instruction; stale values can add a little, never remove). Each sample weighs the real
// time since the previous one (QPC), so the ms columns add up to the wall time of the load.
#include "load_prof.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>
#include <dbghelp.h>
#include <d3d9.h>
#include <intrin.h>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include "ultra.h"
namespace ultra { namespace loadcache { extern void (*g_loadMark)(const char*); } }

namespace ultra { namespace loadprof {
namespace {

int g_everyUs = 1000, g_stackKb = 48, g_top = 30, g_maxS = 180;
char g_namesPath[MAX_PATH];
HANDLE g_wake;                 // Begin -> sampler thread
volatile LONG g_active;        // 1 while a load is sampled
volatile LONG g_stop;          // End asked
volatile LONG g_busy;          // sampler thread is sampling or writing a report
DWORD g_gameTid;
char g_what[96], g_endWhy[64];

// ---- phases (Mark from any thread; the sampler reads g_phase)
const int kMaxPhase = 8;
char g_phaseName[kMaxPhase][32];
LONGLONG g_phaseQ[kMaxPhase + 1];
volatile LONG g_phase, g_nPhase;
LARGE_INTEGER g_qf;

// ---- modules (snapshot at Begin) + their executable sections (IsCallSite reads code bytes only inside these: never faults)
// sys  = image from System32 / SysWOW64 (OS + d3dx9 / d3d9 / msvcrt): [simprof] "caller" rows look past these frames.
// core = ntdll / kernel32 / KERNELBASE / win32u / user32 / wow64*: left out of the [simprof] incl tables (see SpCommit).
struct Mod { uint32_t lo, hi; char name[40]; bool sys, core; };
std::vector<Mod> g_mods;
struct Range { uint32_t lo, hi; };
std::vector<Range> g_exec;     // sorted by lo
uint32_t g_exeLo, g_exeHi;
const Mod* FindMod(uint32_t a) {
    for (const Mod& m : g_mods) if (a >= m.lo && a < m.hi) return &m;
    return nullptr;
}
void AddExecSections(uint32_t base, uint32_t size) {   // headers of a loaded image are mapped and readable
    const auto* b = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(base));
    if (size < 0x200) return;
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(b);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0 || static_cast<uint32_t>(dos->e_lfanew) > 0x800) return;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(b + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE || nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386) return;
    const auto* sec = IMAGE_FIRST_SECTION(nt);
    const uint32_t nSec = nt->FileHeader.NumberOfSections;
    if (reinterpret_cast<const uint8_t*>(sec + nSec) > b + 0x1000) return;
    for (uint32_t i = 0; i < nSec; ++i) {
        if (!(sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
        const uint32_t len = sec[i].Misc.VirtualSize ? sec[i].Misc.VirtualSize : sec[i].SizeOfRawData;
        if (!len || sec[i].VirtualAddress >= size) continue;
        Range r; r.lo = base + sec[i].VirtualAddress; r.hi = r.lo + std::min<uint32_t>(len, size - sec[i].VirtualAddress);
        g_exec.push_back(r);
    }
}
// simcost_1412: Name() / the module snapshot are shared by the load sampler and the [simprof] sampler thread
CRITICAL_SECTION g_nameCs; volatile LONG g_nameCsInit;
void NameLockInit() { if (!InterlockedExchange(&g_nameCsInit, 1)) InitializeCriticalSection(&g_nameCs); }
struct NameLock { NameLock() { NameLockInit(); EnterCriticalSection(&g_nameCs); } ~NameLock() { LeaveCriticalSection(&g_nameCs); } };
void SnapModules() {
    NameLock lk;
    g_mods.clear(); g_exec.clear();
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
    if (s == INVALID_HANDLE_VALUE) return;
    MODULEENTRY32 me; me.dwSize = sizeof me;
    for (BOOL ok = Module32First(s, &me); ok; ok = Module32Next(s, &me)) {
        Mod m; m.lo = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me.modBaseAddr)); m.hi = m.lo + me.modBaseSize;
        strncpy_s(m.name, me.szModule, _TRUNCATE);
        char path[MAX_PATH]; strncpy_s(path, me.szExePath, _TRUNCATE); _strlwr_s(path);
        m.sys = strstr(path, "\\system32\\") || strstr(path, "\\syswow64\\");
        m.core = !_strnicmp(m.name, "ntdll", 5) || !_strnicmp(m.name, "kernel32", 8) || !_strnicmp(m.name, "kernelbase", 10) ||
                 !_strnicmp(m.name, "win32u", 6) || !_strnicmp(m.name, "user32", 6) || !_strnicmp(m.name, "wow64", 5);
        if (m.core) m.sys = true;
        g_mods.push_back(m);
        AddExecSections(m.lo, me.modBaseSize);
    }
    CloseHandle(s);
    std::sort(g_exec.begin(), g_exec.end(), [](const Range& x, const Range& y) { return x.lo < y.lo; });
}

// ---- exe names (bsp_names.tsv: "hex<TAB>name<TAB>source")
std::vector<uint32_t> g_fnStart;
std::vector<std::string> g_fnName;
void LoadNames() {
    char p[MAX_PATH];
    std::vector<std::string> tries;
    if (g_namesPath[0]) tries.push_back(g_namesPath);
    GetModuleFileNameA(nullptr, p, MAX_PATH);
    if (char* s = strrchr(p, '\\')) s[1] = 0;
    tries.push_back(std::string(p) + "bsp_names.tsv");
    tries.push_back(std::string(p) + "_ultra_tools\\bsp_names.tsv");
    for (const std::string& t : tries) {
        FILE* f = nullptr;
        if (fopen_s(&f, t.c_str(), "rb") || !f) continue;
        std::vector<std::pair<uint32_t, std::string>> rows;
        char line[512];
        while (fgets(line, sizeof line, f)) {
            char* tab = strchr(line, '\t');
            if (!tab) continue;
            *tab = 0;
            const uint32_t a = strtoul(line, nullptr, 16);
            char* n = tab + 1; char* e = strpbrk(n, "\t\r\n"); if (e) *e = 0;
            if (a) rows.emplace_back(a, n);
        }
        fclose(f);
        std::sort(rows.begin(), rows.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
        for (auto& r : rows) { g_fnStart.push_back(r.first); g_fnName.push_back(std::move(r.second)); }
        Log("loadprof: %u exe function names from %s", static_cast<unsigned>(g_fnStart.size()), t.c_str());
        return;
    }
    Log("loadprof: no bsp_names.tsv (tried %s): exe functions are shown as 256-byte blocks", tries.back().c_str());
}
// key of an exe address: start of its function (or its 256-byte block without names)
uint32_t ExeKey(uint32_t a) {
    if (g_fnStart.empty()) return a & ~0xFFu;
    auto it = std::upper_bound(g_fnStart.begin(), g_fnStart.end(), a);
    if (it == g_fnStart.begin()) return a & ~0xFFu;
    return *(it - 1);
}

// ---- dbghelp for addresses outside the exe (after ResumeThread only)
using SymInitializeFn = BOOL(WINAPI*)(HANDLE, PCSTR, BOOL);
using SymSetOptionsFn = DWORD(WINAPI*)(DWORD);
using SymFromAddrFn = BOOL(WINAPI*)(HANDLE, DWORD64, PDWORD64, PSYMBOL_INFO);
SymFromAddrFn g_symFromAddr;
using SymRefreshFn = BOOL(WINAPI*)(HANDLE);
SymRefreshFn g_symRefresh;
bool g_symTried;
void SymStart() {
    if (g_symTried) return;
    g_symTried = true;
    HMODULE h = LoadLibraryA("dbghelp.dll");
    if (!h) return;
    auto init = reinterpret_cast<SymInitializeFn>(GetProcAddress(h, "SymInitialize"));
    auto opt = reinterpret_cast<SymSetOptionsFn>(GetProcAddress(h, "SymSetOptions"));
    g_symFromAddr = reinterpret_cast<SymFromAddrFn>(GetProcAddress(h, "SymFromAddr"));
    g_symRefresh = reinterpret_cast<SymRefreshFn>(GetProcAddress(h, "SymRefreshModuleList"));
    if (!init || !opt || !g_symFromAddr) { g_symFromAddr = nullptr; return; }
    char p[MAX_PATH]; GetModuleFileNameA(nullptr, p, MAX_PATH);
    if (char* s = strrchr(p, '\\')) *s = 0;
    opt(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_NO_PROMPTS | SYMOPT_FAIL_CRITICAL_ERRORS);
    if (!init(GetCurrentProcess(), p, TRUE)) g_symFromAddr = nullptr;   // search path: game folder only (bsp_ultra.pdb), no symbol server
}
// name + whether it is a blocking wait. Cached by address.
struct Sym { std::string name; bool wait; uint32_t key; };
std::unordered_map<uint32_t, Sym> g_symCache;
const Sym& Name(uint32_t a) {
    NameLock lk;
    auto it = g_symCache.find(a);
    if (it != g_symCache.end()) return it->second;
    Sym s; s.wait = false; s.key = a;
    char buf[300];
    if (a >= g_exeLo && a < g_exeHi) {
        const uint32_t k = ExeKey(a); s.key = k;
        if (!g_fnStart.empty()) {
            auto f = std::upper_bound(g_fnStart.begin(), g_fnStart.end(), a);
            if (f != g_fnStart.begin()) { const size_t i = (f - g_fnStart.begin()) - 1; snprintf(buf, sizeof buf, "exe %08X %s", k, g_fnName[i].c_str()); }
            else snprintf(buf, sizeof buf, "exe %08X", k);
        } else snprintf(buf, sizeof buf, "exe block %08X", k);
        s.name = buf;
    } else {
        const Mod* m = FindMod(a);
        SymStart();
        alignas(8) char sb[sizeof(SYMBOL_INFO) + 200];
        auto* si = reinterpret_cast<SYMBOL_INFO*>(sb);
        memset(sb, 0, sizeof sb); si->SizeOfStruct = sizeof(SYMBOL_INFO); si->MaxNameLen = 199;
        DWORD64 disp = 0;
        const bool ours = m && !_strnicmp(m->name, "bsp_ultra", 9);
        if (g_symFromAddr && g_symFromAddr(GetCurrentProcess(), a, &disp, si) && disp < 0x100000) {
            if (!ours && ((si->Flags & SYMFLAG_EXPORT) || disp >= 0x1000)) {   // only an export: internal code -> 4 KB page from it
                const uint32_t off = static_cast<uint32_t>(disp) & ~0xFFFu;
                snprintf(buf, sizeof buf, "%s!%s+0x%X", m ? m->name : "?", si->Name, off);
                s.key = static_cast<uint32_t>(si->Address) + off;
            } else {
                snprintf(buf, sizeof buf, "%s!%s", m ? m->name : "?", si->Name);
                s.key = static_cast<uint32_t>(si->Address);
            }
        } else if (m) {
            snprintf(buf, sizeof buf, "%s+0x%X", m->name, (a - m->lo) & ~0xFFFu);
            s.key = a & ~0xFFFu;
        } else {
            snprintf(buf, sizeof buf, "?%08X", a & ~0xFFFu);
            s.key = a & ~0xFFFu;
        }
        s.name = buf;
        if (m && (!_strnicmp(m->name, "ntdll", 5) || !_strnicmp(m->name, "kernel", 6) || !_strnicmp(m->name, "win32u", 6)))
            s.wait = strstr(buf, "Wait") || strstr(buf, "Delay") || strstr(buf, "Sleep") || strstr(buf, "RemoveIoCompletion") || strstr(buf, "AlertByThreadId");
    }
    return g_symCache.emplace(a, std::move(s)).first->second;
}

// ---- tables (sampler thread only)
struct Acc { double ms = 0; uint32_t n = 0; };
struct Tables {
    std::unordered_map<uint32_t, Acc> self, incl, waitBy;   // key = Sym.key
    std::unordered_map<std::string, Acc> byMod;
    double waitMs = 0, ms = 0; uint32_t n = 0;
};
Tables g_all, g_ph[kMaxPhase];
std::unordered_map<uint32_t, std::string> g_keyName;   // Sym.key -> name

// bytes before v form a CALL (E8 rel32 / FF /2 forms). Only bytes inside one executable section of a module of the
// Begin snapshot are read (a form longer than what the section has before v is not tested), so this never faults.
bool IsCallSite(uint32_t v) {
    auto it = std::upper_bound(g_exec.begin(), g_exec.end(), v, [](uint32_t a, const Range& r) { return a < r.lo; });
    if (it == g_exec.begin()) return false;
    const Range& r = *(it - 1);
    if (v <= r.lo || v > r.hi) return false;
    const uint32_t n = v - r.lo;   // readable bytes before v
    const uint8_t* p = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(v));
    auto ff2 = [](uint8_t op, uint8_t modrm) { return op == 0xFF && ((modrm >> 3) & 7) == 2; };
    if (n >= 5 && p[-5] == 0xE8) return true;
    if (n >= 2 && ff2(p[-2], p[-1]) && (p[-1] >> 6) == 3) return true;                                             // call reg
    if (n >= 2 && ff2(p[-2], p[-1]) && (p[-1] >> 6) == 0 && (p[-1] & 7) != 4 && (p[-1] & 7) != 5) return true;      // call [reg]
    if (n >= 3 && ff2(p[-3], p[-2]) && (p[-2] >> 6) == 1) return true;                                              // call [reg+d8]
    if (n >= 6 && ff2(p[-6], p[-5]) && ((p[-5] >> 6) == 2 || p[-5] == 0x15)) return true;                          // call [reg+d32] / [abs]
    if (n >= 7 && ff2(p[-7], p[-6]) && (p[-6] & 7) == 4) return true;                                               // call [sib+d32]
    if (n >= 4 && ff2(p[-4], p[-3]) && (p[-3] & 7) == 4 && (p[-3] >> 6) == 1) return true;                         // call [sib+d8]
    if (n >= 3 && ff2(p[-3], p[-2]) && (p[-2] & 7) == 4 && (p[-2] >> 6) == 0) return true;                         // call [sib]
    return false;
}

// game thread suspended: only plain copies here
uint32_t* g_stackBuf; uint32_t g_stackWords;
uint32_t CopyStack(uint32_t esp, uint32_t top) {
    uint32_t n = (top - esp) / 4; if (n > g_stackWords) n = g_stackWords;
    __try { memcpy(g_stackBuf, reinterpret_cast<const void*>(static_cast<uintptr_t>(esp)), n * 4); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    return n;
}

void AddSample(uint32_t eip, uint32_t nWords, double w, int ph) {
    NameLock lk;   // g_exec / g_mods may be re-snapshot by the [simprof] thread
    const Sym& s = Name(eip);
    g_keyName.emplace(s.key, s.name);
    const Mod* m = FindMod(eip);
    std::string mod = s.wait ? std::string("(wait) ") + (m ? m->name : "?") : (m ? m->name : "?");
    uint32_t keys[96]; int nk = 0;
    keys[nk++] = s.key;
    uint32_t firstApp = 0;   // first exe / bsp_ultra frame above a wait
    for (uint32_t i = 0; i < nWords && nk < 96; ++i) {
        const uint32_t v = g_stackBuf[i];
        const Mod* vm = FindMod(v);
        if (!vm || !IsCallSite(v)) continue;
        const Sym& r = Name(v);
        g_keyName.emplace(r.key, r.name);
        if (!firstApp && ((v >= g_exeLo && v < g_exeHi) || !_strnicmp(vm->name, "bsp_ultra", 9))) firstApp = r.key;
        bool dup = false;
        for (int j = 0; j < nk; ++j) if (keys[j] == r.key) { dup = true; break; }
        if (!dup) keys[nk++] = r.key;
    }
    Tables* ts[2] = {&g_all, &g_ph[ph]};
    for (Tables* t : ts) {
        t->ms += w; ++t->n;
        Acc& a = t->self[s.key]; a.ms += w; ++a.n;
        for (int j = 0; j < nk; ++j) { Acc& b = t->incl[keys[j]]; b.ms += w; ++b.n; }
        Acc& c = t->byMod[mod]; c.ms += w; ++c.n;
        if (s.wait) { t->waitMs += w; Acc& d = t->waitBy[firstApp]; d.ms += w; ++d.n; }
    }
}

// ---- CPU of threads / processes
struct TCpu { DWORD tid; ULONGLONG cpu100ns; uint32_t start; };
ULONGLONG FtSum(const FILETIME& a, const FILETIME& b) {
    return (static_cast<ULONGLONG>(a.dwHighDateTime) << 32 | a.dwLowDateTime) + (static_cast<ULONGLONG>(b.dwHighDateTime) << 32 | b.dwLowDateTime);
}
using NtQIT = LONG(WINAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
std::vector<TCpu> SnapThreads() {
    std::vector<TCpu> v;
    static NtQIT q = reinterpret_cast<NtQIT>(GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationThread"));
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (s == INVALID_HANDLE_VALUE) return v;
    THREADENTRY32 te; te.dwSize = sizeof te;
    const DWORD pid = GetCurrentProcessId();
    for (BOOL ok = Thread32First(s, &te); ok; ok = Thread32Next(s, &te)) {
        if (te.th32OwnerProcessID != pid) continue;
        HANDLE h = OpenThread(THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
        if (!h) continue;
        FILETIME c, e, k, u; TCpu t{te.th32ThreadID, 0, 0};
        if (GetThreadTimes(h, &c, &e, &k, &u)) t.cpu100ns = FtSum(k, u);
        PVOID sa = nullptr;
        if (q && q(h, 9 /*ThreadQuerySetWin32StartAddress*/, &sa, sizeof sa, nullptr) == 0) t.start = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sa));
        CloseHandle(h);
        v.push_back(t);
    }
    CloseHandle(s);
    return v;
}
struct PCpu { DWORD pid; ULONGLONG cpu100ns; char name[64]; };
std::vector<PCpu> SnapProcs() {   // our parent (BSP.exe host) and every process whose parent is it or us (64-bit workers)
    std::vector<PCpu> v;
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (s == INVALID_HANDLE_VALUE) return v;
    PROCESSENTRY32 pe; pe.dwSize = sizeof pe;
    std::vector<PROCESSENTRY32> all;
    for (BOOL ok = Process32First(s, &pe); ok; ok = Process32Next(s, &pe)) all.push_back(pe);
    CloseHandle(s);
    const DWORD me = GetCurrentProcessId(); DWORD parent = 0;
    for (auto& p : all) if (p.th32ProcessID == me) parent = p.th32ParentProcessID;
    for (auto& p : all) {
        if (p.th32ProcessID == me) continue;
        if (!(p.th32ProcessID == parent || p.th32ParentProcessID == me || (parent && p.th32ParentProcessID == parent))) continue;
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, p.th32ProcessID);
        if (!h) continue;
        FILETIME c, e, k, u; PCpu x{p.th32ProcessID, 0, {}};
        if (GetProcessTimes(h, &c, &e, &k, &u)) x.cpu100ns = FtSum(k, u);
        strncpy_s(x.name, p.szExeFile, _TRUNCATE);
        CloseHandle(h);
        v.push_back(x);
    }
    return v;
}

// ---- d3dx9_40 imports of the exe: timed wrappers ([loadprof] d3dx=1). Any thread; they count only while a load is sampled.
// Each slot is wrapped with what it holds at install time (the real export, or d3d_census's stub / d3dx_handles' wrapper, which
// are installed earlier in UltraInit): the call goes on through that. All D3DX functions are __stdcall (WINAPI).
enum DxId { kF16To32, kAssemble, kCompile, kDisasm, kSaveSurf, kGetCT, kImgInfo, kTexEx, kCube, kVol, kLoadSurf, kF32To16, kYpr, kSaveTex, kDxN };
const char* const kDxName[kDxN] = {"D3DXFloat16To32Array", "D3DXAssembleShader", "D3DXCompileShader", "D3DXDisassembleShader",
    "D3DXSaveSurfaceToFileA", "D3DXGetShaderConstantTable", "D3DXGetImageInfoFromFileInMemory", "D3DXCreateTextureFromFileInMemoryEx",
    "D3DXCreateCubeTextureFromFileInMemory", "D3DXCreateVolumeTextureFromFileInMemory", "D3DXLoadSurfaceFromSurface",
    "D3DXFloat32To16Array", "D3DXMatrixRotationYawPitchRoll", "D3DXSaveTextureToFileA"};
constexpr uintptr_t kDxIat0 = 0xCE23E4;   // 14 consecutive slots of bsp_hybrid.exe, in kDxName order
void* volatile g_dxOrig[kDxN];
struct DxStat { uint32_t calls; double ms, gameMs, worst; };
DxStat g_dxStat[kDxN];
const int kSlow = 40;
struct DxSlow { double ms; int id; uint32_t caller; bool game; char args[232]; };
DxSlow g_slow[kSlow];
int g_slowN; double g_slowLow;          // g_slowLow: smallest ms in a full list
enum Need { kNeedSame, kNeedMips, kNeedConv, kNeedMipsConv, kNeedNotDds, kNeedUnknown, kNeedN };
struct NeedAcc { uint32_t n; double ms; };
NeedAcc g_need[kNeedN];
SRWLOCK g_dxLock = SRWLOCK_INIT;
bool g_dxOn;                            // slots wrapped: reset at Begin, report at the end

bool Profiling() { return g_active && !g_stop; }
LONGLONG Qpc() { LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart; }
double MsSince(LONGLONG q0) { return 1000.0 * (Qpc() - q0) / g_qf.QuadPart; }
void DxReset() {
    AcquireSRWLockExclusive(&g_dxLock);
    memset(g_dxStat, 0, sizeof g_dxStat); memset(g_need, 0, sizeof g_need);
    g_slowN = 0; g_slowLow = 0;
    ReleaseSRWLockExclusive(&g_dxLock);
}
// stats always; the call's arguments are decoded (fmt) only when it enters the slow list
template <class F> void DxRecord(int id, double ms, void* ret, int need, F fmt) {
    const bool game = GetCurrentThreadId() == g_gameTid;
    AcquireSRWLockExclusive(&g_dxLock);
    DxStat& st = g_dxStat[id];
    ++st.calls; st.ms += ms; if (game) st.gameMs += ms; if (ms > st.worst) st.worst = ms;
    if (need >= 0) { ++g_need[need].n; g_need[need].ms += ms; }
    const bool want = ms >= 0.05 && (g_slowN < kSlow || ms > g_slowLow);   // calls under 50 us never enter the slow list
    ReleaseSRWLockExclusive(&g_dxLock);
    if (!want) return;
    DxSlow e; e.ms = ms; e.id = id; e.caller = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ret)); e.game = game; e.args[0] = 0;
    fmt(e.args, sizeof e.args);   // outside the lock (may call texture methods)
    AcquireSRWLockExclusive(&g_dxLock);
    int at = -1;
    if (g_slowN < kSlow) at = g_slowN++;
    else { at = 0; for (int i = 1; i < kSlow; ++i) if (g_slow[i].ms < g_slow[at].ms) at = i; if (g_slow[at].ms >= ms) at = -1; }
    if (at >= 0) {
        g_slow[at] = e;
        if (g_slowN == kSlow) { g_slowLow = g_slow[0].ms; for (int i = 1; i < kSlow; ++i) if (g_slow[i].ms < g_slowLow) g_slowLow = g_slow[i].ms; }
    }
    ReleaseSRWLockExclusive(&g_dxLock);
}
void FmtName(DWORD f, char* o, size_t n) {   // D3DFORMAT: FOURCC as text, else the number
    if (f > 0xFF) {
        char c[5]; for (int i = 0; i < 4; ++i) { const char x = static_cast<char>((f >> (8 * i)) & 0xFF); c[i] = (x >= 32 && x < 127) ? x : '?'; } c[4] = 0;
        snprintf(o, n, "'%s'", c);
    } else snprintf(o, n, "%lu", f);
}
// DDS header of in-memory file data (the size is the caller's, so the 128 bytes read are inside it)
struct DdsInfo { bool dds; uint32_t w, h, d, mips, fmt; char text[96]; };
DdsInfo ReadDds(const void* data, UINT size) {
    DdsInfo r{}; const auto* b = static_cast<const uint8_t*>(data);
    if (!b || size < 4) { snprintf(r.text, sizeof r.text, "no data"); return r; }
    if (size < 128 || memcmp(b, "DDS ", 4)) {
        snprintf(r.text, sizeof r.text, "not DDS, first bytes %02X %02X %02X %02X '%c%c%c%c'", b[0], b[1], b[2], b[3],
                 isprint(b[0]) ? b[0] : '.', isprint(b[1]) ? b[1] : '.', isprint(b[2]) ? b[2] : '.', isprint(b[3]) ? b[3] : '.');
        return r;
    }
    auto u = [b](int o) { uint32_t v; memcpy(&v, b + o, 4); return v; };
    r.dds = true; r.h = u(12); r.w = u(16); r.d = u(24); r.mips = u(28);
    const uint32_t pf = u(80), cc = u(84), bits = u(88), rm = u(92), gm = u(96), bm = u(100), am = u(104);
    (void)bm;
    char f[16];
    if (pf & 0x4) {   // DDPF_FOURCC: D3DFORMAT is the fourcc (or a D3DFORMAT number, e.g. 113 = A16B16G16R16F)
        r.fmt = (cc == 0x30315844u /*DX10*/) ? 0 : cc;
        FmtName(cc, f, sizeof f);
    } else {
        const bool alpha = (pf & 0x1) && am;
        if (pf & 0x40) {       // DDPF_RGB
            if (bits == 32) r.fmt = (rm == 0xFF0000) ? (alpha ? 21u : 22u) : (alpha ? 32u : 33u);   // A8R8G8B8 / X8R8G8B8 / A8B8G8R8 / X8B8G8R8
            else if (bits == 24) r.fmt = 20;                                                         // R8G8B8
            else if (bits == 16) r.fmt = (gm == 0x7E0) ? 23u : (gm == 0x3E0) ? (alpha ? 25u : 24u) : (gm == 0xF0) ? (alpha ? 26u : 30u) : 0u;
        } else if (pf & 0x20000) r.fmt = (bits == 16) ? ((pf & 0x1) ? 51u : 81u) : (bits == 8 ? 50u : 0u);   // A8L8 / L16 / L8
        else if (pf & 0x2) r.fmt = (bits == 8) ? 28u : 0u;                                                     // A8
        snprintf(f, sizeof f, "rgb%u%s", bits, alpha ? "a" : "");
    }
    snprintf(r.text, sizeof r.text, "DDS %ux%u%s mips %u %s", r.w, r.h, r.d > 1 ? " (depth)" : "", r.mips, f);
    return r;
}
int NeedOf(const DdsInfo& d, DWORD levels, DWORD fmt) {
    if (!d.dds) return kNeedNotDds;
    if (!d.fmt || !fmt) return kNeedUnknown;
    const bool mips = d.mips <= 1 && levels > 1, conv = d.fmt != fmt;
    return mips ? (conv ? kNeedMipsConv : kNeedMips) : (conv ? kNeedConv : kNeedSame);
}
// level count + level-0 format of a created texture (kind: 0 2D, 1 cube, 2 volume)
void TexLevels(void* tex, int kind, DWORD* levels, DWORD* fmt) {
    *levels = 0; *fmt = 0;
    if (!tex) return;
    auto* bt = static_cast<IDirect3DBaseTexture9*>(tex);
    *levels = bt->GetLevelCount();
    if (kind == 2) { D3DVOLUME_DESC d; if (SUCCEEDED(static_cast<IDirect3DVolumeTexture9*>(tex)->GetLevelDesc(0, &d))) *fmt = d.Format; }
    else { D3DSURFACE_DESC d; if (SUCCEEDED(kind ? static_cast<IDirect3DCubeTexture9*>(tex)->GetLevelDesc(0, &d) : static_cast<IDirect3DTexture9*>(tex)->GetLevelDesc(0, &d))) *fmt = d.Format; }
}
uint32_t Fnv(const void* p, UINT n) {
    uint32_t h = 2166136261u; const auto* b = static_cast<const uint8_t*>(p);
    for (UINT i = 0; p && i < n; ++i) { h ^= b[i]; h *= 16777619u; }
    return h;
}

using F16To32Fn = float*(WINAPI*)(float*, const void*, UINT);
using AssembleFn = HRESULT(WINAPI*)(const char*, UINT, const void*, void*, DWORD, void**, void**);
using CompileFn = HRESULT(WINAPI*)(const char*, UINT, const void*, void*, const char*, const char*, DWORD, void**, void**, void**);
using DisasmFn = HRESULT(WINAPI*)(const DWORD*, BOOL, const char*, void**);
using SaveSurfFn = HRESULT(WINAPI*)(const char*, DWORD, IDirect3DSurface9*, const PALETTEENTRY*, const RECT*);
using GetCTFn = HRESULT(WINAPI*)(const DWORD*, void**);
using ImgInfoFn = HRESULT(WINAPI*)(const void*, UINT, void*);
using TexExFn = HRESULT(WINAPI*)(IDirect3DDevice9*, const void*, UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, DWORD, DWORD, D3DCOLOR, void*, PALETTEENTRY*, IDirect3DTexture9**);
using CubeFn = HRESULT(WINAPI*)(IDirect3DDevice9*, const void*, UINT, IDirect3DCubeTexture9**);
using VolFn = HRESULT(WINAPI*)(IDirect3DDevice9*, const void*, UINT, IDirect3DVolumeTexture9**);
using LoadSurfFn = HRESULT(WINAPI*)(IDirect3DSurface9*, const PALETTEENTRY*, const RECT*, IDirect3DSurface9*, const PALETTEENTRY*, const RECT*, DWORD, D3DCOLOR);
using F32To16Fn = void*(WINAPI*)(void*, const float*, UINT);
using YprFn = void*(WINAPI*)(void*, float, float, float);
using SaveTexFn = HRESULT(WINAPI*)(const char*, DWORD, IDirect3DBaseTexture9*, const PALETTEENTRY*);
template <class Fn> Fn Orig(int id) { return reinterpret_cast<Fn>(g_dxOrig[id]); }
auto NoArgs = [](char*, size_t) {};

float* WINAPI W_F16To32(float* o, const void* i, UINT n) {
    if (!Profiling()) return Orig<F16To32Fn>(kF16To32)(o, i, n);
    const LONGLONG q = Qpc(); float* r = Orig<F16To32Fn>(kF16To32)(o, i, n);
    DxRecord(kF16To32, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) { snprintf(b, bn, "n %u", n); });
    return r;
}
HRESULT WINAPI W_Assemble(const char* src, UINT len, const void* defs, void* inc, DWORD flags, void** sh, void** err) {
    if (!Profiling()) return Orig<AssembleFn>(kAssemble)(src, len, defs, inc, flags, sh, err);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<AssembleFn>(kAssemble)(src, len, defs, inc, flags, sh, err);
    DxRecord(kAssemble, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) {
        snprintf(b, bn, "SrcDataLen %u Flags %lX fnv %08X hr %08lX", len, flags, Fnv(src, len), static_cast<unsigned long>(hr)); });
    return hr;
}
HRESULT WINAPI W_Compile(const char* src, UINT len, const void* defs, void* inc, const char* fn, const char* prof, DWORD flags, void** sh, void** err, void** ct) {
    if (!Profiling()) return Orig<CompileFn>(kCompile)(src, len, defs, inc, fn, prof, flags, sh, err, ct);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<CompileFn>(kCompile)(src, len, defs, inc, fn, prof, flags, sh, err, ct);
    DxRecord(kCompile, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) {
        snprintf(b, bn, "SrcDataLen %u fn '%.40s' profile '%.16s' Flags %lX fnv %08X hr %08lX", len, fn ? fn : "", prof ? prof : "", flags,
                 Fnv(src, len), static_cast<unsigned long>(hr)); });
    return hr;
}
HRESULT WINAPI W_Disasm(const DWORD* sh, BOOL color, const char* comments, void** out) {
    if (!Profiling()) return Orig<DisasmFn>(kDisasm)(sh, color, comments, out);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<DisasmFn>(kDisasm)(sh, color, comments, out);
    DxRecord(kDisasm, MsSince(q), _ReturnAddress(), -1, NoArgs);
    return hr;
}
HRESULT WINAPI W_SaveSurf(const char* file, DWORD f, IDirect3DSurface9* s, const PALETTEENTRY* pal, const RECT* rc) {
    if (!Profiling()) return Orig<SaveSurfFn>(kSaveSurf)(file, f, s, pal, rc);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<SaveSurfFn>(kSaveSurf)(file, f, s, pal, rc);
    DxRecord(kSaveSurf, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) { snprintf(b, bn, "file '%.80s'", file ? file : ""); });
    return hr;
}
HRESULT WINAPI W_GetCT(const DWORD* fn, void** ct) {
    if (!Profiling()) return Orig<GetCTFn>(kGetCT)(fn, ct);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<GetCTFn>(kGetCT)(fn, ct);
    DxRecord(kGetCT, MsSince(q), _ReturnAddress(), -1, NoArgs);
    return hr;
}
HRESULT WINAPI W_ImgInfo(const void* data, UINT size, void* info) {
    if (!Profiling()) return Orig<ImgInfoFn>(kImgInfo)(data, size, info);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<ImgInfoFn>(kImgInfo)(data, size, info);
    DxRecord(kImgInfo, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) { snprintf(b, bn, "SrcDataSize %u %s", size, ReadDds(data, size).text); });
    return hr;
}
// ---- [texload] npot=1 (default 1, independent of [loadprof]): the exe asks D3DXCreateTextureFromFileInMemoryEx for Width / Height
// D3DX_DEFAULT (-1) = "file size rounded UP to a power of two". For a file that is no power of two (IJN31: a 5000x5000 DXT1 DDS
// -> 8192x8192, 6.1 s; a 228 KB RLE TGA, 0.38 s) D3DX then decodes, triangle-filters and (DXT) re-encodes on the CPU. With
// D3DX_DEFAULT_NONPOW2 (-2) for those -1 sizes D3DX keeps the file size and copies the data. Only when the file size is no power
// of two, block-compressed data / requested formats only when both sizes are multiples of 4. A failed call is repeated with the
// exe's arguments. [texload] npot_compare=1 (default 0, slow): each served call also runs the exe's call once (texture released)
// to measure the time saved. Nothing else in the game changes (only the IAT slot).
bool g_npot, g_npotCmp;
enum TexWhy { kTwUse, kTwReqSize, kTwNoData, kTwKind, kTwHeader, kTwDx10, kTwCubeVol, kTwPow2, kTwBc4, kTwFmtBc4, kTwN };
const char* const kTwName[kTwN] = {"served", "size not requested as default", "no data", "not DDS/TGA", "bad header", "DX10 header",
    "cube/volume DDS", "file size is a power of two", "block-compressed, size not multiple of 4", "requested BC format, size not multiple of 4"};
uint32_t TexU32(const uint8_t* b, int o) { uint32_t v; memcpy(&v, b + o, 4); return v; }
uint32_t TexU16(const uint8_t* b, int o) { return b[o] | (b[o + 1] << 8u); }
bool Pow2(uint32_t v) { return v && !(v & (v - 1)); }
bool BcFourcc(uint32_t f) {   // FourCC block formats D3DX can load (DXT1-5, ATI1/2, BC4/5); numeric FourCC (D3DFMT < 256) are not BC
    return f == 0x31545844u || f == 0x32545844u || f == 0x33545844u || f == 0x34545844u || f == 0x35545844u || f == 0x31495441u ||
           f == 0x32495441u || f == 0x55344342u || f == 0x53344342u || f == 0x55354342u || f == 0x53354342u;
}
}  // namespace

// pure decision (tests call it). kTwUse: *nw / *nh = the Width / Height to pass (D3DX_DEFAULT_NONPOW2 where the exe asked default).
// *fw, *fh = file size (0 when unknown).
int TexNpotDecide(const void* data, unsigned size, unsigned w, unsigned h, unsigned long fmt, unsigned* nw, unsigned* nh, unsigned* fw, unsigned* fh) {
    *nw = w; *nh = h; *fw = 0; *fh = 0;
    const bool dw0 = w == 0 || w == 0xFFFFFFFFu, dh0 = h == 0 || h == 0xFFFFFFFFu;   // 0 and D3DX_DEFAULT both round up
    if (!dw0 && !dh0) return kTwReqSize;
    const auto* b = static_cast<const uint8_t*>(data);
    if (!b || size < 18) return kTwNoData;
    bool bc = false;
    if (!memcmp(b, "DDS ", 4)) {
        if (size < 128 || TexU32(b, 4) != 124 || TexU32(b, 76) != 32) return kTwHeader;
        const uint32_t flags = TexU32(b, 8), depth = TexU32(b, 24), pf = TexU32(b, 80), caps2 = TexU32(b, 112);
        *fh = TexU32(b, 12); *fw = TexU32(b, 16);
        if ((pf & 0x4) && TexU32(b, 84) == 0x30315844u) return kTwDx10;
        if ((caps2 & 0x200) || (caps2 & 0x200000) || ((flags & 0x800000) && depth > 1)) return kTwCubeVol;
        bc = (pf & 0x4) && BcFourcc(TexU32(b, 84));
    } else {   // TGA: no magic; id length, colour map type 0/1, image type 1-3 / 9-11, sane depth
        const uint32_t cmap = b[1], type = b[2], bpp = b[16];
        const bool tga = cmap <= 1 && (type == 1 || type == 2 || type == 3 || type == 9 || type == 10 || type == 11) &&
                         (bpp == 8 || bpp == 15 || bpp == 16 || bpp == 24 || bpp == 32);
        if (!tga) return kTwKind;
        *fw = TexU16(b, 12); *fh = TexU16(b, 14);
    }
    if (!*fw || !*fh || *fw > 16384 || *fh > 16384) return kTwHeader;
    if ((dw0 ? Pow2(*fw) : true) && (dh0 ? Pow2(*fh) : true)) return kTwPow2;   // nothing is rounded
    const bool fmtBc = fmt == 0x31545844u || fmt == 0x32545844u || fmt == 0x33545844u || fmt == 0x34545844u || fmt == 0x35545844u;
    const uint32_t ow = dw0 ? *fw : w, oh = dh0 ? *fh : h;   // the size D3DX will create
    if (bc && fmt == 0 && (ow % 4 || oh % 4)) return kTwBc4;
    if (fmtBc && (ow % 4 || oh % 4)) return kTwFmtBc4;
    if (dw0) *nw = 0xFFFFFFFEu;   // D3DX_DEFAULT_NONPOW2
    if (dh0) *nh = 0xFFFFFFFEu;
    return kTwUse;
}
const char* TexNpotReason(int r) { return r >= 0 && r < kTwN ? kTwName[r] : "?"; }

namespace {
struct TexEx { int why; bool served, fallback; uint32_t fw, fh, kind, rw, rh, ow, oh, n; double ms, oldMs; };
struct TexAcc { uint32_t served, fallback, rounded, cmpN, by[kTwN]; double servedMs, fallbackMs, otherMs, cmpOldMs, cmpNewMs, byMs[kTwN]; uint32_t calls; };
TexAcc g_tex;
TexEx g_texEx[40]; int g_texExN;
SRWLOCK g_texLock = SRWLOCK_INIT;
volatile LONG g_texWindow;            // a load is bracketed (Begin .. State end): report at its end
bool g_texGame;                       // the slots are the exe's (game memory may be read for the start line)
char g_texWhat[96];
bool ReadGameDword(uintptr_t a, uint32_t* v) {   // read-only, never faults: committed readable memory only
    MEMORY_BASIC_INFORMATION m;
    if (!VirtualQuery(reinterpret_cast<void*>(a), &m, sizeof m) || m.State != MEM_COMMIT || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    if (reinterpret_cast<uintptr_t>(m.BaseAddress) + m.RegionSize < a + 4) return false;
    *v = *reinterpret_cast<const volatile uint32_t*>(a);
    return true;
}
void TexReportNow(const char* what, bool reset);
// kind: first 4 bytes (DDS) or 'TGA' + image type
void TexNote(const void* data, UINT size, UINT w, UINT h, int why, uint32_t fw, uint32_t fh, bool served, bool fallback, bool rounded, uint32_t ow,
             uint32_t oh, double ms, double oldMs) {
    const auto* b = static_cast<const uint8_t*>(data);
    uint32_t kind = 0;
    if (b && size >= 128 && !memcmp(b, "DDS ", 4)) kind = (TexU32(b, 80) & 0x4) ? TexU32(b, 84) : TexU32(b, 88);
    else if (b && size >= 18) kind = 0x00414754u | (static_cast<uint32_t>(b[2]) << 24);   // "TGA" + type
    AcquireSRWLockExclusive(&g_texLock);
    ++g_tex.calls;
    if (served) { ++g_tex.served; g_tex.servedMs += ms; if (rounded) ++g_tex.rounded; if (oldMs >= 0) { ++g_tex.cmpN; g_tex.cmpOldMs += oldMs; g_tex.cmpNewMs += ms; } }
    else if (fallback) { ++g_tex.fallback; g_tex.fallbackMs += ms; }
    else { ++g_tex.by[why]; g_tex.byMs[why] += ms; g_tex.otherMs += ms; }
    // examples: every served / fallback call, refusals only when they are no power of two or slow (the interesting ones)
    const bool interesting = served || fallback || (why != kTwPow2 && why != kTwReqSize) || ms >= 20.0;
    bool found = false;
    for (int i = 0; i < g_texExN && !found && interesting; ++i) {
        TexEx& e = g_texEx[i];
        if (e.why == why && e.served == served && e.fallback == fallback && e.fw == fw && e.fh == fh && e.kind == kind && e.rw == w && e.rh == h) {
            ++e.n; e.ms += ms; if (oldMs >= 0) e.oldMs += oldMs; found = true;
        }
    }
    if (interesting && !found && g_texExN < 40) g_texEx[g_texExN++] = TexEx{why, served, fallback, fw, fh, kind, w, h, ow, oh, 1, ms, oldMs >= 0 ? oldMs : -1};
    const uint32_t calls = g_tex.calls;
    ReleaseSRWLockExclusive(&g_texLock);
    if (!g_texWindow && (calls == 60 || calls % 2000 == 0)) TexReportNow("(no load window, running total)", false);
}
void TexBegin(const char* what) {
    AcquireSRWLockExclusive(&g_texLock);
    memset(&g_tex, 0, sizeof g_tex); g_texExN = 0;
    ReleaseSRWLockExclusive(&g_texLock);
    strncpy_s(g_texWhat, what, _TRUNCATE);
    InterlockedExchange(&g_texWindow, 1);
    uint32_t detail = 0;
    char t1[24] = "?";
    if (g_texGame && ReadGameDword(0xF889E8, &detail)) snprintf(t1, sizeof t1, "%d", static_cast<int>(detail));
    Log("TEXLOAD load '%s': TextureDetail [0xF889E8] = %s, [texload] npot %s%s", what, t1, g_npot ? "ON (CHUA THU)" : "off", g_npotCmp ? ", npot_compare ON" : "");
}
void TexReportNow(const char* what, bool reset) {
    AcquireSRWLockExclusive(&g_texLock);
    const TexAcc t = g_tex; TexEx ex[40]; const int n = g_texExN; memcpy(ex, g_texEx, sizeof ex);
    if (reset) { memset(&g_tex, 0, sizeof g_tex); g_texExN = 0; }
    ReleaseSRWLockExclusive(&g_texLock);
    std::string by; char b[200];
    for (int i = 1; i < kTwN; ++i) { snprintf(b, sizeof b, "%s%s %u (%.0f ms)", i > 1 ? ", " : "", kTwName[i], t.by[i], t.byMs[i]); by += b; }
    char cmp[160] = "";
    if (t.cmpN) snprintf(cmp, sizeof cmp, "; npot_compare: %u calls exe way %.0f ms vs npot %.0f ms = saved %.0f ms", t.cmpN, t.cmpOldMs, t.cmpNewMs, t.cmpOldMs - t.cmpNewMs);
    Log("TEXLOAD npot '%s': %u Ex calls; npot served %u (%.0f ms, still power of two after D3DX %u), fallback-after-fail %u (%.0f ms)%s; not used %.0f ms by reason: %s",
        what, t.calls, t.served, t.servedMs, t.rounded, t.fallback, t.fallbackMs, cmp, t.otherMs, by.c_str());
    for (int i = 0; i < n; ++i) {
        const TexEx& e = ex[i]; char f[16];
        if ((e.kind & 0xFFFFFFu) == 0x00414754u) snprintf(f, sizeof f, "TGA type %u", e.kind >> 24); else FmtName(e.kind, f, sizeof f);
        char old[48] = "";
        if (e.oldMs >= 0) snprintf(old, sizeof old, ", exe way %.1f ms", e.oldMs);
        Log("TEXLOAD example #%d x%u %s: file %ux%u %s, req %dx%d -> created %ux%u, %.1f ms%s", i + 1, e.n,
            e.served ? "npot served" : e.fallback ? "fallback-after-fail" : kTwName[e.why], e.fw, e.fh, f, static_cast<int>(e.rw), static_cast<int>(e.rh),
            e.ow, e.oh, e.ms, old);
    }
}
void TexReport() {
    if (!InterlockedExchange(&g_texWindow, 0)) return;
    TexReportNow(g_texWhat, false);
}
void TexTop(IDirect3DTexture9* t, uint32_t* w, uint32_t* h) {
    D3DSURFACE_DESC d;
    *w = *h = 0;
    if (t && SUCCEEDED(t->GetLevelDesc(0, &d))) { *w = d.Width; *h = d.Height; }
}

HRESULT WINAPI W_TexEx(IDirect3DDevice9* dev, const void* data, UINT size, UINT w, UINT h, UINT mips, DWORD usage, D3DFORMAT fmt, D3DPOOL pool,
                       DWORD filter, DWORD mipFilter, D3DCOLOR key, void* info, PALETTEENTRY* pal, IDirect3DTexture9** out) {
    const bool prof = Profiling();
    if (!prof && !g_npot) return Orig<TexExFn>(kTexEx)(dev, data, size, w, h, mips, usage, fmt, pool, filter, mipFilter, key, info, pal, out);
    const LONGLONG q = Qpc();
    HRESULT hr;
    if (g_npot) {
        unsigned nw = w, nh = h, fw = 0, fh = 0;
        const int why = TexNpotDecide(data, size, w, h, static_cast<unsigned long>(fmt), &nw, &nh, &fw, &fh);
        bool served = false, fallback = false, rounded = false;
        uint32_t ow = 0, oh = 0;
        double oldMs = -1;
        if (why == kTwUse) {
            hr = Orig<TexExFn>(kTexEx)(dev, data, size, nw, nh, mips, usage, fmt, pool, filter, mipFilter, key, info, pal, out);
            if (SUCCEEDED(hr) && out && *out) {
                served = true;
                TexTop(*out, &ow, &oh);
                rounded = Pow2(ow) && Pow2(oh);   // D3DX rounded anyway (device caps POW2): no saving
                if (g_npotCmp) {   // measure the exe's way once, throw the result away
                    const LONGLONG q2 = Qpc();
                    IDirect3DTexture9* t2 = nullptr;
                    if (SUCCEEDED(Orig<TexExFn>(kTexEx)(dev, data, size, w, h, mips, usage, fmt, pool, filter, mipFilter, key, nullptr, nullptr, &t2)) && t2) t2->Release();
                    oldMs = MsSince(q2);
                }
            } else {
                fallback = true;
                hr = Orig<TexExFn>(kTexEx)(dev, data, size, w, h, mips, usage, fmt, pool, filter, mipFilter, key, info, pal, out);
                if (SUCCEEDED(hr) && out) TexTop(*out, &ow, &oh);
            }
        } else {
            hr = Orig<TexExFn>(kTexEx)(dev, data, size, w, h, mips, usage, fmt, pool, filter, mipFilter, key, info, pal, out);
            if (SUCCEEDED(hr) && out && (why != kTwPow2 && why != kTwReqSize)) TexTop(*out, &ow, &oh);
        }
        const double total = MsSince(q) - (oldMs >= 0 ? oldMs : 0);
        TexNote(data, size, w, h, why, fw, fh, served, fallback, rounded, ow, oh, total, oldMs);
    } else hr = Orig<TexExFn>(kTexEx)(dev, data, size, w, h, mips, usage, fmt, pool, filter, mipFilter, key, info, pal, out);
    if (!prof) return hr;
    const double ms = MsSince(q);
    const DdsInfo dd = ReadDds(data, size);
    DWORD lv = 0, lf = 0;
    if (SUCCEEDED(hr) && out) TexLevels(*out, 0, &lv, &lf);
    DxRecord(kTexEx, ms, _ReturnAddress(), NeedOf(dd, lv, lf), [&](char* b, size_t bn) {
        char f0[16], f1[16]; FmtName(static_cast<DWORD>(fmt), f0, sizeof f0); FmtName(lf, f1, sizeof f1);
        uint32_t ow = 0, oh = 0;
        if (SUCCEEDED(hr) && out) TexTop(*out, &ow, &oh);
        snprintf(b, bn, "SrcDataSize %u req %dx%d mips %d usage %lX fmt %s pool %d filter %lX mipfilter %lX | %s | -> %ux%u levels %lu fmt %s hr %08lX",
                 size, static_cast<int>(w), static_cast<int>(h), static_cast<int>(mips), usage, f0, static_cast<int>(pool), filter, mipFilter, dd.text, ow, oh, lv, f1,
                 static_cast<unsigned long>(hr)); });
    return hr;
}
template <int Id, int Kind, class Fn, class T> HRESULT WINAPI W_CubeVol(IDirect3DDevice9* dev, const void* data, UINT size, T** out) {
    if (!Profiling()) return Orig<Fn>(Id)(dev, data, size, out);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<Fn>(Id)(dev, data, size, out);
    const double ms = MsSince(q);
    const DdsInfo dd = ReadDds(data, size);
    DWORD lv = 0, lf = 0;
    if (SUCCEEDED(hr) && out) TexLevels(*out, Kind, &lv, &lf);
    DxRecord(Id, ms, _ReturnAddress(), NeedOf(dd, lv, lf), [&](char* b, size_t bn) {
        char f1[16]; FmtName(lf, f1, sizeof f1);
        snprintf(b, bn, "SrcDataSize %u | %s | -> levels %lu fmt %s hr %08lX", size, dd.text, lv, f1, static_cast<unsigned long>(hr)); });
    return hr;
}
void SurfText(IDirect3DSurface9* s, char* o, size_t n) {
    D3DSURFACE_DESC d; char f[16];
    if (s && SUCCEEDED(s->GetDesc(&d))) { FmtName(static_cast<DWORD>(d.Format), f, sizeof f); snprintf(o, n, "%ux%u %s", d.Width, d.Height, f); }
    else snprintf(o, n, "?");
}
HRESULT WINAPI W_LoadSurf(IDirect3DSurface9* dst, const PALETTEENTRY* dpal, const RECT* drc, IDirect3DSurface9* src, const PALETTEENTRY* spal, const RECT* src_rc,
                          DWORD filter, D3DCOLOR key) {
    if (!Profiling()) return Orig<LoadSurfFn>(kLoadSurf)(dst, dpal, drc, src, spal, src_rc, filter, key);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<LoadSurfFn>(kLoadSurf)(dst, dpal, drc, src, spal, src_rc, filter, key);
    DxRecord(kLoadSurf, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) {
        char s0[40], s1[40]; SurfText(src, s0, sizeof s0); SurfText(dst, s1, sizeof s1);
        snprintf(b, bn, "src %s -> dst %s Filter %lX", s0, s1, filter); });
    return hr;
}
void* WINAPI W_F32To16(void* o, const float* i, UINT n) {
    if (!Profiling()) return Orig<F32To16Fn>(kF32To16)(o, i, n);
    const LONGLONG q = Qpc(); void* r = Orig<F32To16Fn>(kF32To16)(o, i, n);
    DxRecord(kF32To16, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) { snprintf(b, bn, "n %u", n); });
    return r;
}
void* WINAPI W_Ypr(void* o, float yaw, float pitch, float roll) {
    if (!Profiling()) return Orig<YprFn>(kYpr)(o, yaw, pitch, roll);
    const LONGLONG q = Qpc(); void* r = Orig<YprFn>(kYpr)(o, yaw, pitch, roll);
    DxRecord(kYpr, MsSince(q), _ReturnAddress(), -1, NoArgs);
    return r;
}
HRESULT WINAPI W_SaveTex(const char* file, DWORD f, IDirect3DBaseTexture9* t, const PALETTEENTRY* pal) {
    if (!Profiling()) return Orig<SaveTexFn>(kSaveTex)(file, f, t, pal);
    const LONGLONG q = Qpc(); const HRESULT hr = Orig<SaveTexFn>(kSaveTex)(file, f, t, pal);
    DxRecord(kSaveTex, MsSince(q), _ReturnAddress(), -1, [&](char* b, size_t bn) { snprintf(b, bn, "file '%.80s'", file ? file : ""); });
    return hr;
}
void* DxWrapper(int id) {
    switch (id) {
    case kF16To32: return reinterpret_cast<void*>(&W_F16To32);
    case kAssemble: return reinterpret_cast<void*>(&W_Assemble);
    case kCompile: return reinterpret_cast<void*>(&W_Compile);
    case kDisasm: return reinterpret_cast<void*>(&W_Disasm);
    case kSaveSurf: return reinterpret_cast<void*>(&W_SaveSurf);
    case kGetCT: return reinterpret_cast<void*>(&W_GetCT);
    case kImgInfo: return reinterpret_cast<void*>(&W_ImgInfo);
    case kTexEx: return reinterpret_cast<void*>(&W_TexEx);
    case kCube: return reinterpret_cast<void*>(&W_CubeVol<kCube, 1, CubeFn, IDirect3DCubeTexture9>);
    case kVol: return reinterpret_cast<void*>(&W_CubeVol<kVol, 2, VolFn, IDirect3DVolumeTexture9>);
    case kLoadSurf: return reinterpret_cast<void*>(&W_LoadSurf);
    case kF32To16: return reinterpret_cast<void*>(&W_F32To16);
    case kYpr: return reinterpret_cast<void*>(&W_Ypr);
    case kSaveTex: return reinterpret_cast<void*>(&W_SaveTex);
    default: return nullptr;
    }
}

void DxReport() {
    AcquireSRWLockExclusive(&g_dxLock);   // copies: names are made outside the lock (dbghelp)
    DxStat st[kDxN]; memcpy(st, g_dxStat, sizeof st);
    NeedAcc nd[kNeedN]; memcpy(nd, g_need, sizeof nd);
    std::vector<DxSlow> sl(g_slow, g_slow + g_slowN);
    ReleaseSRWLockExclusive(&g_dxLock);
    double tot = 0; uint32_t calls = 0;
    for (int i = 0; i < kDxN; ++i) { tot += st[i].ms; calls += st[i].calls; }
    Log("LOADPROF d3dx: %u calls, %.0f ms inside d3dx9_40 imports (all threads)", calls, tot);
    for (int i = 0; i < kDxN; ++i)
        if (st[i].calls) Log("LOADPROF d3dx %s: calls %u, total %.1f ms (game thread %.1f ms), max %.2f ms", kDxName[i], st[i].calls, st[i].ms, st[i].gameMs, st[i].worst);
    if (nd[kNeedSame].n + nd[kNeedMips].n + nd[kNeedConv].n + nd[kNeedMipsConv].n + nd[kNeedNotDds].n + nd[kNeedUnknown].n)
        Log("LOADPROF d3dx textures by need: same format+full mips %u (%.0f ms) | needs mip generation %u (%.0f ms) | format conversion %u (%.0f ms) | "
            "mips+conversion %u (%.0f ms) | not DDS %u (%.0f ms) | DDS format unknown %u (%.0f ms)",
            nd[kNeedSame].n, nd[kNeedSame].ms, nd[kNeedMips].n, nd[kNeedMips].ms, nd[kNeedConv].n, nd[kNeedConv].ms,
            nd[kNeedMipsConv].n, nd[kNeedMipsConv].ms, nd[kNeedNotDds].n, nd[kNeedNotDds].ms, nd[kNeedUnknown].n, nd[kNeedUnknown].ms);
    std::sort(sl.begin(), sl.end(), [](const DxSlow& a, const DxSlow& b) { return a.ms > b.ms; });
    int k = 0;
    for (const DxSlow& e : sl)
        Log("LOADPROF d3dx slow #%d %.2f ms %s%s caller %08X %s | %s", ++k, e.ms, kDxName[e.id], e.game ? "" : " (other thread)", e.caller,
            Name(e.caller).name.c_str(), e.args);
}

// wrap 14 slots laid out like kDxName (the exe's IAT, or a test's array). Refuses all when a slot that still points into d3dx9_40
// is not the export it should be (other exe / layout). Returns the number wrapped.
int WrapSlots(void** slots, bool all, char* why, size_t whyN) {   // all = false: only the Ex slot ([texload] without [loadprof] d3dx)
    const HMODULE dx = GetModuleHandleA("d3dx9_40.dll");
    if (!dx) { snprintf(why, whyN, "d3dx9_40.dll not loaded"); return 0; }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const uint8_t*>(dx) + reinterpret_cast<const IMAGE_DOS_HEADER*>(dx)->e_lfanew);
    const uintptr_t lo = reinterpret_cast<uintptr_t>(dx), hi = lo + nt->OptionalHeader.SizeOfImage;
    int chained = 0;
    for (int i = 0; i < kDxN; ++i) {
        const uintptr_t cur = reinterpret_cast<uintptr_t>(slots[i]);
        if (!cur) { snprintf(why, whyN, "slot %d (%s) is empty", i, kDxName[i]); return 0; }
        if (cur >= lo && cur < hi) {
            if (reinterpret_cast<void*>(cur) != reinterpret_cast<void*>(GetProcAddress(dx, kDxName[i]))) { snprintf(why, whyN, "slot %d is not %s", i, kDxName[i]); return 0; }
        } else {   // someone wrapped it before us (d3d_census stub, d3dx_handles): we call through it, if it is code outside the exe image
            MEMORY_BASIC_INFORMATION mbi;
            const bool code = VirtualQuery(reinterpret_cast<void*>(cur), &mbi, sizeof mbi) && mbi.State == MEM_COMMIT &&
                              (mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY));
            if (!code || (cur >= g_exeLo && cur < g_exeHi)) {   // an unbound slot (name RVA) would land in the exe
                snprintf(why, whyN, "slot %d (%s) holds %08X: not d3dx9_40, not a wrapper", i, kDxName[i], static_cast<unsigned>(cur));
                return 0;
            }
            ++chained;
        }
    }
    int n = 0;
    for (int i = 0; i < kDxN; ++i) {
        if (!all && i != kTexEx) continue;
        g_dxOrig[i] = slots[i];
        DWORD old;
        if (!VirtualProtect(&slots[i], sizeof(void*), PAGE_READWRITE, &old)) continue;
        InterlockedExchangePointer(&slots[i], DxWrapper(i));
        VirtualProtect(&slots[i], sizeof(void*), old, &old);
        ++n;
    }
    snprintf(why, whyN, "%d slots wrapped, %d of them already wrapped by another feature (called through)", n, chained);
    return n;
}
// the exe's 14 slots, only if they are in its import address table (bsp_hybrid.exe)
void InstallD3dx(bool all) {
    char why[160] = "";
    const auto* exe = reinterpret_cast<const uint8_t*>(GetModuleHandleA(nullptr));
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(exe + reinterpret_cast<const IMAGE_DOS_HEADER*>(exe)->e_lfanew);
    const auto& iat = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IAT];
    const uintptr_t a = reinterpret_cast<uintptr_t>(exe) + iat.VirtualAddress;
    int n = 0;
    if (!iat.VirtualAddress || kDxIat0 < a || kDxIat0 + 4 * kDxN > a + iat.Size) snprintf(why, sizeof why, "0x%X..0x%X is not in this exe's import table", static_cast<unsigned>(kDxIat0), static_cast<unsigned>(kDxIat0 + 4 * kDxN));
    else n = WrapSlots(reinterpret_cast<void**>(kDxIat0), all, why, sizeof why);
    if (n) { g_texGame = true; g_dxOn = all; }
    Log("loadprof: d3dx imports %s (timing %s, [texload] npot %s): %s%s", n ? "wrapped" : "NOT wrapped", n && all ? "on" : "off",
        g_npot ? (n ? "ON (CHUA THU)" : "OFF: no slot") : "off", why,
        n && IniInt("r4", "d3d_census", 0) ? " (d3d_census is on: its d3dx rows now show the bsp_ultra wrapper as return address)" : "");
}

// ---- report
template <class M> std::vector<std::pair<uint32_t, Acc>> Top(const M& m, size_t n) {
    std::vector<std::pair<uint32_t, Acc>> v(m.begin(), m.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second.ms > b.second.ms; });
    if (v.size() > n) v.resize(n);
    return v;
}
const char* KeyName(uint32_t k) {
    auto it = g_keyName.find(k);
    return it != g_keyName.end() ? it->second.c_str() : "(none)";
}
void TableLines(const char* tag, const Tables& t, size_t n) {
    if (!t.n) return;
    std::vector<std::pair<std::string, Acc>> mods(t.byMod.begin(), t.byMod.end());
    std::sort(mods.begin(), mods.end(), [](const auto& a, const auto& b) { return a.second.ms > b.second.ms; });
    std::string line;
    char b[160];
    for (size_t i = 0; i < mods.size() && i < 10; ++i) {
        snprintf(b, sizeof b, "%s%s %.0f ms (%.0f%%)", i ? ", " : "", mods[i].first.c_str(), mods[i].second.ms, 100.0 * mods[i].second.ms / t.ms);
        line += b;
    }
    Log("LOADPROF %s modules (self, game thread, %.0f ms, %u samples): %s", tag, t.ms, t.n, line.c_str());
    int r = 0;
    for (auto& e : Top(t.self, n)) Log("LOADPROF %s self #%d %5.1f%% %6.0f ms %s", tag, ++r, 100.0 * e.second.ms / t.ms, e.second.ms, KeyName(e.first));
    r = 0;
    for (auto& e : Top(t.incl, n + n / 2)) Log("LOADPROF %s incl #%d %5.1f%% %6.0f ms %s", tag, ++r, 100.0 * e.second.ms / t.ms, e.second.ms, KeyName(e.first));
    if (t.waitMs > 0) {
        r = 0;
        for (auto& e : Top(t.waitBy, 10)) Log("LOADPROF %s wait #%d %6.0f ms (of %.0f ms waiting) by %s", tag, ++r, e.second.ms, t.waitMs, KeyName(e.first));
    }
}

void Report(double wallMs, uint32_t samples, double suspUs, const std::vector<TCpu>& t0, const std::vector<TCpu>& t1,
            const std::vector<PCpu>& p0, const std::vector<PCpu>& p1, ULONGLONG sysIdle, ULONGLONG sysBusy) {
    Log("LOADPROF load '%s' end=%s: wall %.0f ms, %u samples (every %.2f ms), game thread stopped %.1f us per sample (%.1f%% of the load)",
        g_what, g_endWhy, wallMs, samples, samples ? wallMs / samples : 0.0, suspUs, wallMs > 0 ? 100.0 * suspUs * samples / 1000.0 / wallMs : 0.0);
    std::string ph; char b[200];
    for (int i = 0; i < g_nPhase; ++i) {
        const double ms = 1000.0 * (g_phaseQ[i + 1] - g_phaseQ[i]) / g_qf.QuadPart;
        snprintf(b, sizeof b, "%s%d '%s' %.0f ms", i ? " | " : "", i, g_phaseName[i], ms); ph += b;
    }
    Log("LOADPROF phases: %s", ph.c_str());
    // threads
    std::vector<std::pair<double, TCpu>> d;
    double other = 0, game = 0;
    for (const TCpu& x : t1) {
        ULONGLONG before = 0;
        for (const TCpu& y : t0) if (y.tid == x.tid) { before = y.cpu100ns; break; }
        const double ms = (x.cpu100ns - before) / 10000.0;
        if (x.tid == g_gameTid) game = ms; else other += ms;
        if (ms >= 1) d.emplace_back(ms, x);
    }
    std::sort(d.begin(), d.end(), [](const auto& a, const auto& b2) { return a.first > b2.first; });
    SYSTEM_INFO si; GetSystemInfo(&si);
    const double sysTot = static_cast<double>(sysIdle + sysBusy);
    Log("LOADPROF cpu: game thread %.0f ms of %.0f ms wall (%.0f%% busy), other threads of bsp_hybrid %.0f ms (%.2f cores), machine %.0f%% of %lu cpus",
        game, wallMs, wallMs > 0 ? 100.0 * game / wallMs : 0.0, other, wallMs > 0 ? other / wallMs : 0.0, sysTot > 0 ? 100.0 * sysBusy / sysTot : 0.0, si.dwNumberOfProcessors);
    for (size_t i = 0; i < d.size() && i < 12; ++i)
        Log("LOADPROF thread %lu%s %.0f ms cpu, start %s", d[i].second.tid, d[i].second.tid == g_gameTid ? " (game)" : "", d[i].first,
            d[i].second.start ? Name(d[i].second.start).name.c_str() : "?");
    for (const PCpu& x : p1) {
        ULONGLONG before = 0; bool seen = false;
        for (const PCpu& y : p0) if (y.pid == x.pid) { before = y.cpu100ns; seen = true; break; }
        Log("LOADPROF process %s pid %lu: %.0f ms cpu during the load%s (%.2f cores)", x.name, x.pid, (x.cpu100ns - before) / 10000.0,
            seen ? "" : " (started during the load)", wallMs > 0 ? (x.cpu100ns - before) / 10000.0 / wallMs : 0.0);
    }
    if (g_dxOn) DxReport();
    TableLines("all", g_all, static_cast<size_t>(g_top));
    for (int i = 0; i < g_nPhase; ++i) {
        char tag[48]; snprintf(tag, sizeof tag, "p%d:%s", i, g_phaseName[i]);
        TableLines(tag, g_ph[i], static_cast<size_t>(g_top / 2));
    }
    Log("LOADPROF end '%s'", g_what);
}

DWORD WINAPI SamplerThread(void*) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002 /*CREATE_WAITABLE_TIMER_HIGH_RESOLUTION*/, TIMER_ALL_ACCESS);
    SymStart();   // now, not during a load (modules loaded later are named after the first load: refresh after each report)
    for (;;) {
        WaitForSingleObject(g_wake, INFINITE);
        InterlockedExchange(&g_busy, 1);
        HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, g_gameTid);
        if (!th) { Log("loadprof: OpenThread(game %lu) failed %lu", g_gameTid, GetLastError()); InterlockedExchange(&g_active, 0); InterlockedExchange(&g_busy, 0); continue; }
        g_all = Tables(); for (auto& t : g_ph) t = Tables();
        g_keyName.clear();
        const auto t0 = SnapThreads(); const auto p0 = SnapProcs();
        FILETIME i0, k0, u0; GetSystemTimes(&i0, &k0, &u0);
        LARGE_INTEGER start, last, now; QueryPerformanceCounter(&start); last.QuadPart = g_phaseQ[0];   // the first sample covers Begin -> now
        uint32_t samples = 0; double suspUsSum = 0;
        while (!g_stop) {
            if (timer) { LARGE_INTEGER due; due.QuadPart = -static_cast<LONGLONG>(g_everyUs) * 10; SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE); WaitForSingleObject(timer, 100); }
            else Sleep(1);
            QueryPerformanceCounter(&now);
            if ((now.QuadPart - start.QuadPart) / g_qf.QuadPart >= g_maxS) { strcpy_s(g_endWhy, "max_s"); break; }
            CONTEXT c; memset(&c, 0, sizeof c); c.ContextFlags = CONTEXT_CONTROL;
            LARGE_INTEGER s0, s1; QueryPerformanceCounter(&s0);
            if (SuspendThread(th) == static_cast<DWORD>(-1)) break;
            uint32_t nWords = 0, eip = 0;
            if (GetThreadContext(th, &c)) {
                eip = c.Eip;
                MEMORY_BASIC_INFORMATION mbi;
                if (VirtualQuery(reinterpret_cast<void*>(static_cast<uintptr_t>(c.Esp)), &mbi, sizeof mbi))
                    nWords = CopyStack(c.Esp, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mbi.BaseAddress)) + static_cast<uint32_t>(mbi.RegionSize));
            }
            ResumeThread(th);
            QueryPerformanceCounter(&s1);
            suspUsSum += 1e6 * (s1.QuadPart - s0.QuadPart) / g_qf.QuadPart;
            const double w = 1000.0 * (now.QuadPart - last.QuadPart) / g_qf.QuadPart;
            last = now;
            if (!eip) continue;
            int ph = g_phase; if (ph < 0 || ph >= kMaxPhase) ph = kMaxPhase - 1;
            AddSample(eip, nWords, w, ph);
            ++samples;
        }
        CloseHandle(th);
        QueryPerformanceCounter(&now);
        g_phaseQ[g_nPhase] = now.QuadPart;
        FILETIME i1, k1, u1; GetSystemTimes(&i1, &k1, &u1);
        auto ft = [](const FILETIME& f) { return static_cast<ULONGLONG>(f.dwHighDateTime) << 32 | f.dwLowDateTime; };
        const ULONGLONG idle = ft(i1) - ft(i0), busy = (ft(k1) - ft(k0)) + (ft(u1) - ft(u0)) - idle;   // kernel time includes idle
        const auto t1 = SnapThreads(); const auto p1 = SnapProcs();
        Report(1000.0 * (now.QuadPart - g_phaseQ[0]) / g_qf.QuadPart, samples, samples ? suspUsSum / samples : 0, t0, t1, p0, p1, idle, busy);
        if (g_symFromAddr && g_symRefresh && g_symRefresh(GetCurrentProcess())) { NameLock lk; g_symCache.clear(); }   // modules loaded since: names for the next load
        InterlockedExchange(&g_active, 0);
        InterlockedExchange(&g_busy, 0);
    }
}

void End(const char* why) {
    if (!g_active || g_stop) return;
    strncpy_s(g_endWhy, why, _TRUNCATE);
    Mark("end");
    InterlockedExchange(&g_stop, 1);
}
bool g_installed;
}  // namespace

void Mark(const char* phase) {
    if (!g_active) return;
    const LONG n = g_nPhase;
    if (n >= kMaxPhase) return;
    LARGE_INTEGER q; QueryPerformanceCounter(&q);
    g_phaseQ[n] = q.QuadPart;
    if (!strcmp(phase, "end")) return;   // closes the last phase only
    strncpy_s(g_phaseName[n], phase, _TRUNCATE);
    InterlockedExchange(&g_nPhase, n + 1);
    InterlockedExchange(&g_phase, n);
}

void Begin(const char* what) {
    if (g_npot || g_texGame) TexBegin(what);   // start line (TextureDetail, npot) also for a profile-only flight
    if (!g_installed) return;
    if (g_busy || g_active) { Log("loadprof: '%s' not sampled: the previous report is still being written", what); return; }
    g_gameTid = GetCurrentThreadId();
    strncpy_s(g_what, what, _TRUNCATE);
    g_endWhy[0] = 0;
    if (g_dxOn) DxReset();
    SnapModules();
    InterlockedExchange(&g_nPhase, 0); InterlockedExchange(&g_phase, 0); InterlockedExchange(&g_stop, 0);
    InterlockedExchange(&g_active, 1);
    Mark("start");
    SetEvent(g_wake);
}

volatile LONG g_spPlay;   // simcost DRAFT_3: game state 13 (mission running); [simprof] play_only=1 keeps only these frames
void State(int st) {
    InterlockedExchange(&g_spPlay, st == 13 ? 1 : 0);
    if (g_texWindow && st != 5 && st != 12) TexReport();   // same end as the profile (13 / menu)
    if (!g_active) return;
    if (st == 5) return;
    if (st == 12) { Mark("state12"); return; }
    char b[32]; snprintf(b, sizeof b, "state%d", st);
    End(b);
}

// ================================================================== [simprof] (simcost_1412, 14/12/2026, CHUA THU trong game)
// Sampling profile of the game thread DURING PLAY. The sampler suspends the game thread every every_us (like the load sampler),
// keeps EIP + the return addresses on its stack (IsCallSite: executable sections only) in a pending ring, and r4shadow::FrameEnd tells it where
// each frame's work ended (before the pacing wait) and how long it was. Samples of a frame whose MAIN time (work, no pacing)
// >= slow_ms go into the "slow" tables; samples of every frame inside a window of window_s seconds every period_s seconds go
// into the "win" tables (a calm/normal baseline). Samples during the pacing wait are dropped.
//   [simprof] enabled=0 every_us=2000 stack_kb=32 slow_ms=20 window_s=5 period_s=30 top=20 report_s=60
// Lines (every report_s and at exit): "SIMPROF <set> summary", "... buckets" (in fixed step 875BB0 / OnMove 4E4A40 / job wait
// BE2FA0 / bsp_ultra / os wait), "... modules", "... self #", "... incl #", "... parent #" (self <- caller), "... wait #",
// and "SIMPROF steps" (fixed steps per frame from exe 0xF876B0: slow frames vs all frames) + game-thread run % (cycles / tsc).
// DRAFT_2 (c): "... caller #" (self in a System32/SysWOW64 module <- 1st <- 2nd non-system frame, e.g. NtSetEvent <- the exe /
// bsp_ultra function that rang it <- its caller) and "... incl note" (core OS frames no longer counted in incl).
namespace {
struct SpRaw { LONGLONG q; double w; uint32_t eip; uint16_t n; uint8_t inStep; uint32_t ra[40]; };
struct SpFrame { LONGLONG q1prev, q0, q1; float mainMs; uint32_t steps; float runPct; uint8_t play; };
// DRAFT_3 (FLIGHT_1 laptop): parts of the fixed step. The step body is exe 0x875BB0 (frame_replace keeps it) or migrate/frame
// FixedStepCpp (C++, calls the same exe entries). A sample's part = the exe return address of the step's call site on the stack
// (dis\00875BB0.asm, call + 5 / call reg + 2) or else a frame whose function is the part's entry (exe key, or a bsp_ultra symbol
// whose name holds the hex, e.g. fcc_875b90). "in step" = byte [F876A1] (frame_clock.h: 1 from the first BeginStep to Leave),
// read while the game thread is suspended: true for every implementation of the step loop.
constexpr int kSpParts = 21, kSpPartOther = 19, kSpPartNone = 20;
const char* const kSpPartName[kSpParts] = {
    "8079B0 recon", "wave1 8755A0/8750A0", "wave2 875750/875B90/8759B0", "wave3 8754D0/874FE0", "C5C540 Dyn", "4462D0 buoyancy",
    "42E630/98BDB0 spatial", "874DE0 callbacks", "926700 event drain", "888230 Lua queue", "929460 think", "778450/76FFC0 session",
    "77EC20 replication", "874C90 tick registry", "925F20 SEntity init", "9273A0 event flush", "903610 world release",
    "875670/875160 interp wave", "A317F0 tail", "step, no part found", "outside step"};
struct SpRa { uint32_t ra; int8_t part; };
const SpRa kSpRaPart[] = {
    {0x875CAA, 0}, {0x875CED, 1}, {0x875D10, 1}, {0x875D5D, 2}, {0x875D80, 2}, {0x875DCD, 3}, {0x875DF0, 3}, {0x875E11, 4},
    {0x875E29, 5}, {0x875E38, 6}, {0x875E3F, 6}, {0x875E44, 7}, {0x875E49, 8}, {0x875E5A, 9}, {0x875E69, 10}, {0x875E96, 11},
    {0x875E9B, 12}, {0x875EA0, 13}, {0x875EA7, 14}, {0x875EC4, 11}, {0x875EC9, 8}, {0x875ECE, 15}, {0x875EDF, 16},
    {0x875F94, 17}, {0x875FB7, 17}, {0x875FFC, 18}};
const SpRa kSpFnPart[] = {
    {0x8079B0, 0}, {0x8755A0, 1}, {0x8750A0, 1}, {0x875750, 2}, {0x875B90, 2}, {0x8759B0, 2}, {0x8754D0, 3}, {0x874FE0, 3},
    {0xC5C540, 4}, {0x4462D0, 5}, {0x42E630, 6}, {0x98BDB0, 6}, {0x874DE0, 7}, {0x926700, 8}, {0x888230, 9}, {0x929460, 10},
    {0x778450, 11}, {0x76FFC0, 11}, {0x77EC20, 12}, {0x874C90, 13}, {0x925F20, 14}, {0x9273A0, 15}, {0x903610, 16},
    {0x875670, 17}, {0x875160, 17}, {0xA317F0, 18}};
// DRAFT_3 (FLIGHT_2): software x87 extended precision of the lifted modules (dp_ext_* of dyn_physics_lift, x{add,sub,mul,div,sqrt}_slow of
// the *_env.h): which part of the step and which function above it pays for it. Needs bsp_ultra.pdb next to the dll (names).
std::unordered_map<uint32_t, bool> g_spKeyEmu;
bool SpIsEmu(uint32_t key, const std::string& name) {
    auto it = g_spKeyEmu.find(key);
    if (it != g_spKeyEmu.end()) return it->second;
    bool e = name.find("dp_ext_") != std::string::npos;
    static const char* const kEmuSlow[] = {"xadd_slow", "xsub_slow", "xmul_slow", "xdiv_slow", "xsqrt_slow"};
    for (const char* k : kEmuSlow) if (name.find(k) != std::string::npos) e = true;
    g_spKeyEmu.emplace(key, e);
    return e;
}
std::unordered_map<uint32_t, int8_t> g_spKeyPart;   // key -> part or -1 (cache; sampler thread only)
int SpPartOfKey(uint32_t key, const std::string& name) {
    auto it = g_spKeyPart.find(key);
    if (it != g_spKeyPart.end()) return it->second;
    int p = -1;
    for (const SpRa& e : kSpFnPart) if (e.ra == key) { p = e.part; break; }
    if (p < 0 && !(key >= 0x400000 && key < 0x1000000)) {   // not an exe function start: a bsp_ultra symbol named after the exe entry?
        std::string low(name); for (char& ch : low) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        for (const SpRa& e : kSpFnPart) { char hx[12]; snprintf(hx, sizeof hx, "%06x", e.ra); if (low.find(hx) != std::string::npos) { p = e.part; break; } }
    }
    g_spKeyPart.emplace(key, static_cast<int8_t>(p));
    return p;
}
constexpr uint32_t kSpRaw = 4096, kSpFr = 1024;
SpRaw* g_spRaw; uint32_t g_spRawR, g_spRawW;               // sampler thread only
SpFrame g_spFr[kSpFr]; volatile LONG g_spFrW; uint32_t g_spFrR;   // game thread writes, sampler reads
int g_spEvery = 2000, g_spStackKb = 32, g_spSlowMs = 20, g_spWinS = 5, g_spPeriodS = 30, g_spTop = 20, g_spReportS = 60;
volatile LONG g_spOn, g_spStop; DWORD g_spTid; HANDLE g_spStart, g_spDone;
uint32_t* g_spStack; uint32_t g_spStackWords;
LONGLONG g_spQ0;   // first frame end (window clock)
struct SpAcc { double ms = 0; uint32_t n = 0; };
// DRAFT_2 (c): "caller" key = (self in a System32/SysWOW64 module, 1st and 2nd distinct non-system frame above it)
struct SpK3 { uint32_t self, c1, c2; bool operator==(const SpK3& o) const { return self == o.self && c1 == o.c1 && c2 == o.c2; } };
struct SpK3Hash { size_t operator()(const SpK3& k) const { return (k.self * 0x9E3779B1u) ^ (k.c1 * 0x85EBCA77u) ^ (k.c2 * 0xC2B2AE3Du); } };
struct SpTab {
    std::unordered_map<uint32_t, SpAcc> self, incl, waitBy;
    std::unordered_map<uint64_t, SpAcc> parent;   // self key | caller key << 32
    std::unordered_map<SpK3, SpAcc, SpK3Hash> caller;
    std::unordered_map<std::string, SpAcc> byMod;
    double ms = 0, inFixed = 0, inOnMove = 0, inJobWait = 0, inUltra = 0, waitMs = 0, sysSelfMs = 0; uint32_t n = 0, frames = 0; double frameMs = 0;
    double inStep = 0, partMs[kSpParts] = {}; uint32_t partN[kSpParts] = {};   // DRAFT_3
    double emuMs = 0, emuPart[kSpParts] = {}; std::unordered_map<uint32_t, SpAcc> emuBy;   // DRAFT_3: x87 emulation self, by part / by caller
};
SpTab g_spSlow, g_spWin, g_spStepF, g_spNoStepF;   // DRAFT_3: every play frame WITH >= 1 fixed step / with none (difference table)
int g_spPlayOnly = 1; uint64_t g_spOutPlay, g_spHuge;
std::unordered_map<uint32_t, std::string> g_spName;
uint64_t g_spFrames, g_spSlowFrames, g_spDropped, g_spSamples; double g_spSuspUs;
uint64_t g_spStepAll[4], g_spStepSlow[4]; double g_spRunSlowSum, g_spRunAllSum; uint32_t g_spMaxStepsSlow;
uint32_t g_ultraLo, g_ultraHi;

void SpCommit(const SpRaw& r, SpTab& t) {
    // keys[] = incl keys (DRAFT_2: frames of core OS modules are left out, see the "incl note" line); fixed/onmove/jw also from them
    uint32_t keys[48]; int nk = 0; uint32_t selfKey, parentKey = 0, firstApp = 0, c1 = 0, c2 = 0; bool wait, selfSys = false;
    std::string mod;
    int part = -1; bool emu = false; uint32_t emuCaller = 0;   // DRAFT_3
    for (uint32_t i = 0; i < r.n && part < 0; ++i) for (const SpRa& e : kSpRaPart) if (e.ra == r.ra[i]) { part = e.part; break; }
    {
        NameLock lk;
        const Sym& s = Name(r.eip); selfKey = s.key; wait = s.wait;
        g_spName.emplace(s.key, s.name);
        if (part < 0) part = SpPartOfKey(s.key, s.name);
        emu = SpIsEmu(s.key, s.name);
        const Mod* m = FindMod(r.eip);
        mod = wait ? std::string("(wait) ") + (m ? m->name : "?") : (m ? m->name : "?");
        selfSys = m && m->sys;
        if (!(m && m->core)) keys[nk++] = selfKey;
        for (uint32_t i = 0; i < r.n && nk < 48; ++i) {
            const Sym& x = Name(r.ra[i]);
            g_spName.emplace(x.key, x.name);
            if (part < 0) part = SpPartOfKey(x.key, x.name);
            if (emu && !emuCaller && x.key != selfKey && !SpIsEmu(x.key, x.name)) emuCaller = x.key;
            if (!parentKey && x.key != selfKey) parentKey = x.key;
            const Mod* vm = FindMod(r.ra[i]);
            if (!firstApp && vm && ((r.ra[i] >= g_exeLo && r.ra[i] < g_exeHi) || !_strnicmp(vm->name, "bsp_ultra", 9))) firstApp = x.key;
            if (selfSys && !c2 && vm && !vm->sys) { if (!c1) c1 = x.key; else if (x.key != c1) c2 = x.key; }
            if (vm && vm->core) continue;
            bool dup = false;
            for (int j = 0; j < nk; ++j) if (keys[j] == x.key) { dup = true; break; }
            if (!dup) keys[nk++] = x.key;
        }
    }
    const double w = r.w;
    t.ms += w; ++t.n;
    SpAcc& a = t.self[selfKey]; a.ms += w; ++a.n;
    SpAcc& p = t.parent[static_cast<uint64_t>(selfKey) | static_cast<uint64_t>(parentKey) << 32]; p.ms += w; ++p.n;
    if (selfSys) { t.sysSelfMs += w; SpAcc& q = t.caller[SpK3{selfKey, c1, c2}]; q.ms += w; ++q.n; }
    SpAcc& c = t.byMod[mod]; c.ms += w; ++c.n;
    bool fixed = false, onmove = false, jw = false, ultra = r.eip >= g_ultraLo && r.eip < g_ultraHi;
    for (int j = 0; j < nk; ++j) {
        SpAcc& b = t.incl[keys[j]]; b.ms += w; ++b.n;
        if (keys[j] == 0x875BB0) fixed = true;
        if (keys[j] == 0x4E4A40) onmove = true;
        if (keys[j] == 0xBE2FA0) jw = true;
    }
    if (part < 0) part = r.inStep ? kSpPartOther : kSpPartNone;
    if (r.inStep) t.inStep += w;
    t.partMs[part] += w; ++t.partN[part];
    if (emu) { t.emuMs += w; t.emuPart[part] += w; SpAcc& q = t.emuBy[emuCaller]; q.ms += w; ++q.n; }
    if (fixed) t.inFixed += w; if (onmove) t.inOnMove += w; if (jw) t.inJobWait += w; if (ultra) t.inUltra += w;
    if (wait) { t.waitMs += w; SpAcc& d = t.waitBy[firstApp]; d.ms += w; ++d.n; }
}

void SpParts(const char* tag, const SpTab& t) {   // DRAFT_3
    const double pc = t.ms > 0 ? 100.0 / t.ms : 0.0, pf = t.frames ? 1.0 / t.frames : 0.0;
    std::string line; char b[160];
    for (int i = 0; i < kSpParts; ++i) {
        if (!t.partN[i]) continue;
        snprintf(b, sizeof b, "%s%s %.1f%% %.2f ms/fr", line.empty() ? "" : " | ", kSpPartName[i], t.partMs[i] * pc, t.partMs[i] * pf);
        line += b;
    }
    Log("SIMPROF %s step: in step (flag F876A1) %.1f%% = %.2f ms/frame; parts: %s", tag, t.inStep * pc, t.inStep * pf, line.c_str());
    line.clear();
    for (int i = 0; i < kSpParts; ++i) {
        if (t.emuPart[i] <= 0) continue;
        snprintf(b, sizeof b, "%s%s %.2f ms/fr", line.empty() ? "" : " | ", kSpPartName[i], t.emuPart[i] * pf);
        line += b;
    }
    Log("SIMPROF %s x87 emulation (dp_ext_*, x*_slow) self %.1f%% = %.2f ms/frame; by part: %s", tag, t.emuMs * pc, t.emuMs * pf,
        line.empty() ? "(none)" : line.c_str());
}
const char* SpKey(uint32_t k) { auto it = g_spName.find(k); return it != g_spName.end() ? it->second.c_str() : "(none)"; }
template <class M> std::vector<std::pair<typename M::key_type, SpAcc>> SpTop(const M& m, size_t n) {
    std::vector<std::pair<typename M::key_type, SpAcc>> v(m.begin(), m.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second.ms > b.second.ms; });
    if (v.size() > n) v.resize(n);
    return v;
}
void SpTable(const char* tag, const SpTab& t) {
    if (!t.n) { Log("SIMPROF %s: no samples yet", tag); return; }
    const double pc = 100.0 / t.ms;
    Log("SIMPROF %s summary: %u frames (avg main %.1f ms), %u samples = %.0f ms sampled", tag, t.frames, t.frames ? t.frameMs / t.frames : 0.0, t.n, t.ms);
    Log("SIMPROF %s buckets: in fixed step 875BB0 %.1f%% | in OnMove 4E4A40 %.1f%% | in job wait BE2FA0 %.1f%% | eip in bsp_ultra %.1f%% | os wait %.1f%%",
        tag, t.inFixed * pc, t.inOnMove * pc, t.inJobWait * pc, t.inUltra * pc, t.waitMs * pc);
    SpParts(tag, t);
    std::vector<std::pair<std::string, SpAcc>> mods(t.byMod.begin(), t.byMod.end());
    std::sort(mods.begin(), mods.end(), [](const auto& a, const auto& b) { return a.second.ms > b.second.ms; });
    std::string line; char b[200];
    for (size_t i = 0; i < mods.size() && i < 10; ++i) { snprintf(b, sizeof b, "%s%s %.1f%%", i ? ", " : "", mods[i].first.c_str(), mods[i].second.ms * pc); line += b; }
    Log("SIMPROF %s modules (self): %s", tag, line.c_str());
    const size_t n = static_cast<size_t>(g_spTop);
    int k = 0;
    for (auto& e : SpTop(t.self, n)) Log("SIMPROF %s self #%d %5.1f%% %4u %s", tag, ++k, e.second.ms * pc, e.second.n, SpKey(e.first));
    k = 0;
    Log("SIMPROF %s incl note: frames of ntdll/kernel32/KERNELBASE/win32u/user32/wow64 are not counted in incl (the stack scan finds stale "
        "return addresses and the thread-start thunks there, named after the nearest export: e.g. RtlLeaveCriticalSection 47%% was such a "
        "frame); their time is in self / parent / caller", tag);
    for (auto& e : SpTop(t.incl, n + n / 2)) Log("SIMPROF %s incl #%d %5.1f%% %4u %s", tag, ++k, e.second.ms * pc, e.second.n, SpKey(e.first));
    k = 0;
    if (t.emuMs > 0) {   // DRAFT_3: who calls the x87 emulation (first frame above that is not emulation itself)
        for (auto& e : SpTop(t.emuBy, 12)) Log("SIMPROF %s x87emu by #%d %5.1f%% %4u %s", tag, ++k, e.second.ms * pc, e.second.n, e.first ? SpKey(e.first) : "(none)");
        k = 0;
    }
    if (t.sysSelfMs > 0) {   // DRAFT_2 (c): who calls into the OS (SetEvent, WaitFor*, ReadFile, Sleep...): 1st / 2nd non-system frame
        Log("SIMPROF %s caller: self in a System32/SysWOW64 module %.1f%%; rows = self <- 1st non-system frame <- 2nd non-system frame", tag, t.sysSelfMs * pc);
        const size_t nc = std::min<size_t>(30, n + n / 2);
        for (auto& e : SpTop(t.caller, nc)) {
            std::string sname = SpKey(e.first.self), c1 = e.first.c1 ? SpKey(e.first.c1) : "(none)";
            Log("SIMPROF %s caller #%d %5.1f%% %4u %s <- %s <- %s", tag, ++k, e.second.ms * pc, e.second.n, sname.c_str(), c1.c_str(),
                e.first.c2 ? SpKey(e.first.c2) : "(none)");
        }
        k = 0;
    }
    for (auto& e : SpTop(t.parent, n)) {
        std::string sname = SpKey(static_cast<uint32_t>(e.first));
        Log("SIMPROF %s parent #%d %5.1f%% %s <- %s", tag, ++k, e.second.ms * pc, sname.c_str(), SpKey(static_cast<uint32_t>(e.first >> 32)));
    }
    if (t.waitMs > 0) { k = 0; for (auto& e : SpTop(t.waitBy, 8)) Log("SIMPROF %s wait #%d %5.1f%% by %s", tag, ++k, e.second.ms * pc, SpKey(e.first)); }
}
// DRAFT_3: frames with >= 1 fixed step minus frames without: ms per frame by part, self and incl (top rows by the difference)
template <class M> void SpDiffRows(const char* what, const M& a, const M& b, double fa, double fb, size_t n) {
    std::unordered_map<uint32_t, std::pair<double, double>> u;
    for (auto& e : a) u[e.first].first = e.second.ms / fa;
    for (auto& e : b) u[e.first].second = e.second.ms / fb;
    std::vector<std::pair<uint32_t, std::pair<double, double>>> v(u.begin(), u.end());
    std::sort(v.begin(), v.end(), [](const auto& x, const auto& y) { return x.second.first - x.second.second > y.second.first - y.second.second; });
    if (v.size() > n) v.resize(n);
    int k = 0;
    for (auto& e : v) Log("SIMPROF diff %s #%d %+.3f ms/frame (step %.3f, no step %.3f) %s", what, ++k, e.second.first - e.second.second,
                          e.second.first, e.second.second, SpKey(e.first));
}
void SpDiff() {
    const SpTab& a = g_spStepF; const SpTab& b = g_spNoStepF;
    if (!a.frames || !b.frames) { Log("SIMPROF diff: frames with a step %u, without %u: need both", a.frames, b.frames); return; }
    const double fa = a.frames, fb = b.frames;
    Log("SIMPROF diff: frames with >= 1 fixed step %u (avg main %.2f ms, sampled %.2f ms/frame) vs without %u (avg main %.2f ms, sampled %.2f "
        "ms/frame): difference %+.2f ms main, %+.2f ms sampled", a.frames, a.frameMs / fa, a.ms / fa, b.frames, b.frameMs / fb, b.ms / fb,
        a.frameMs / fa - b.frameMs / fb, a.ms / fa - b.ms / fb);
    std::string line; char t[160];
    for (int i = 0; i < kSpParts; ++i) {
        if (!a.partN[i] && !b.partN[i]) continue;
        snprintf(t, sizeof t, "%s%s %+.2f (%.2f/%.2f)", line.empty() ? "" : " | ", kSpPartName[i], a.partMs[i] / fa - b.partMs[i] / fb, a.partMs[i] / fa, b.partMs[i] / fb);
        line += t;
    }
    Log("SIMPROF diff parts ms/frame step-nostep (step/nostep): in-step flag %+.2f | %s", a.inStep / fa - b.inStep / fb, line.c_str());
    const size_t n = static_cast<size_t>(g_spTop);
    SpDiffRows("self", a.self, b.self, fa, fb, n);
    SpDiffRows("incl", a.incl, b.incl, fa, fb, n);
}
void SpReport(const char* why) {
    Log("SIMPROF report (%s): frames %llu, slow (main >= %d ms) %llu, samples %llu (dropped from a full ring %llu), game thread stopped %.1f us/sample (CHUA THU)",
        why, static_cast<unsigned long long>(g_spFrames), g_spSlowMs, static_cast<unsigned long long>(g_spSlowFrames),
        static_cast<unsigned long long>(g_spSamples), static_cast<unsigned long long>(g_spDropped), g_spSamples ? g_spSuspUs / g_spSamples : 0.0);
    Log("SIMPROF steps per frame (exe F876B0): slow 0:%llu 1:%llu 2:%llu 3+:%llu (max %u) | all 0:%llu 1:%llu 2:%llu 3+:%llu | game thread running "
        "(cycles/tsc of the frame) slow %.0f%% all %.0f%%",
        static_cast<unsigned long long>(g_spStepSlow[0]), static_cast<unsigned long long>(g_spStepSlow[1]), static_cast<unsigned long long>(g_spStepSlow[2]),
        static_cast<unsigned long long>(g_spStepSlow[3]), g_spMaxStepsSlow, static_cast<unsigned long long>(g_spStepAll[0]),
        static_cast<unsigned long long>(g_spStepAll[1]), static_cast<unsigned long long>(g_spStepAll[2]), static_cast<unsigned long long>(g_spStepAll[3]),
        g_spSlowFrames ? g_spRunSlowSum / g_spSlowFrames : 0.0, g_spFrames ? g_spRunAllSum / g_spFrames : 0.0);
    Log("SIMPROF play filter: play_only %d, frames left out outside game state 13 %llu, frames >= 1 s left out %llu", g_spPlayOnly,
        static_cast<unsigned long long>(g_spOutPlay), static_cast<unsigned long long>(g_spHuge));
    SpTable("slow", g_spSlow);
    if (g_spWinS > 0) SpTable("win", g_spWin);
    SpTable("step", g_spStepF);
    SpTable("nostep", g_spNoStepF);
    SpDiff();
}

// frames published by the game thread: commit / drop the pending samples
void SpDrain() {
    const uint32_t w = static_cast<uint32_t>(g_spFrW);
    if (w - g_spFrR > kSpFr) { g_spFrR = w - kSpFr; }   // sampler fell behind (should not happen)
    for (; g_spFrR != w; ++g_spFrR) {
        const SpFrame f = g_spFr[g_spFrR % kSpFr];
        if (!g_spQ0) g_spQ0 = f.q1;
        const bool out = (g_spPlayOnly && !f.play) || f.mainMs >= 1000.f;   // DRAFT_3: loads / menus / stalls left out of every table
        if (out) {
            if (f.mainMs >= 1000.f) ++g_spHuge; else ++g_spOutPlay;
            while (g_spRawR != g_spRawW && g_spRaw[g_spRawR % kSpRaw].q < f.q1) ++g_spRawR;
            continue;
        }
        SpTab& stepSet = f.steps ? g_spStepF : g_spNoStepF;
        ++stepSet.frames; stepSet.frameMs += f.mainMs;
        const bool slow = f.mainMs >= g_spSlowMs;
        bool win = false;
        if (g_spWinS > 0 && g_spPeriodS > 0) {
            const LONGLONG s = (f.q1 - g_spQ0) / g_qf.QuadPart;
            win = s % g_spPeriodS < g_spWinS;
        }
        ++g_spFrames; const uint32_t st = f.steps > 3 ? 3 : f.steps;
        ++g_spStepAll[st]; g_spRunAllSum += f.runPct;
        if (slow) { ++g_spSlowFrames; ++g_spStepSlow[st]; g_spRunSlowSum += f.runPct; if (f.steps > g_spMaxStepsSlow) g_spMaxStepsSlow = f.steps;
                    ++g_spSlow.frames; g_spSlow.frameMs += f.mainMs; }
        if (win) { ++g_spWin.frames; g_spWin.frameMs += f.mainMs; }
        while (g_spRawR != g_spRawW) {
            const SpRaw& r = g_spRaw[g_spRawR % kSpRaw];
            if (r.q >= f.q1) break;                       // later frame
            if (r.q >= f.q1prev && r.q < f.q0) {          // work part of this frame
                if (slow) SpCommit(r, g_spSlow);
                if (win) SpCommit(r, g_spWin);
                SpCommit(r, stepSet);
            }                                             // before the frame (lost) or pacing wait: dropped
            ++g_spRawR;
        }
    }
}

uint32_t SpCopy(uint32_t esp, uint32_t n) {   // game thread suspended: plain copy only
    __try { memcpy(g_spStack, reinterpret_cast<const void*>(static_cast<uintptr_t>(esp)), n * 4); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    return n;
}
DWORD WINAPI SimThread(void*) {
    WaitForSingleObject(g_spStart, INFINITE);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002, TIMER_ALL_ACCESS);
    { NameLock lk; SymStart(); }
    SnapModules();
    HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, g_spTid);
    if (!th) { Log("simprof: OpenThread(game %lu) failed %lu: OFF", g_spTid, GetLastError()); SetEvent(g_spDone); return 0; }
    Log("simprof: sampling game thread %lu (%u code ranges)", g_spTid, static_cast<unsigned>(g_exec.size()));
    LARGE_INTEGER last, now; QueryPerformanceCounter(&last);
    DWORD lastRep = GetTickCount(), lastSnap = GetTickCount();
    while (!g_spStop) {
        if (timer) { LARGE_INTEGER due; due.QuadPart = -static_cast<LONGLONG>(g_spEvery) * 10; SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE); WaitForSingleObject(timer, 100); }
        else Sleep(1);
        CONTEXT c; memset(&c, 0, sizeof c); c.ContextFlags = CONTEXT_CONTROL;
        LARGE_INTEGER s1; QueryPerformanceCounter(&now);
        uint32_t nWords = 0, eip = 0; uint8_t inStep = 0;
        const bool stepOk = g_exeLo <= 0xF876A1 && 0xF876A2 <= g_exeHi;
        if (SuspendThread(th) == static_cast<DWORD>(-1)) break;
        if (GetThreadContext(th, &c)) {
            eip = c.Eip;
            if (stepOk) inStep = *reinterpret_cast<volatile const uint8_t*>(static_cast<uintptr_t>(0xF876A1));   // exe .data, in the image
            MEMORY_BASIC_INFORMATION mbi;
            if (VirtualQuery(reinterpret_cast<void*>(static_cast<uintptr_t>(c.Esp)), &mbi, sizeof mbi)) {
                uint32_t n = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mbi.BaseAddress)) + static_cast<uint32_t>(mbi.RegionSize) - c.Esp) / 4;
                if (n > g_spStackWords) n = g_spStackWords;
                nWords = SpCopy(c.Esp, n);
            }
        }
        ResumeThread(th);
        QueryPerformanceCounter(&s1);
        g_spSuspUs += 1e6 * (s1.QuadPart - now.QuadPart) / g_qf.QuadPart;
        double w = 1000.0 * (now.QuadPart - last.QuadPart) / g_qf.QuadPart; last = now;
        if (w > 5.0 * g_spEvery / 1000.0) w = 5.0 * g_spEvery / 1000.0;
        if (eip) {
            if (g_spRawW - g_spRawR >= kSpRaw) { ++g_spRawR; ++g_spDropped; }   // a very long frame (load): oldest sample lost
            SpRaw& r = g_spRaw[g_spRawW % kSpRaw];
            r.q = now.QuadPart; r.w = w; r.eip = eip; r.n = 0; r.inStep = inStep;
            {
                NameLock lk;   // g_exec / g_mods
                for (uint32_t i = 0; i < nWords && r.n < 40; ++i) if (IsCallSite(g_spStack[i])) r.ra[r.n++] = g_spStack[i];
            }
            ++g_spRawW; ++g_spSamples;
        }
        SpDrain();
        if (g_spReportS > 0 && GetTickCount() - lastRep >= static_cast<DWORD>(g_spReportS) * 1000u) { lastRep = GetTickCount(); SpReport("period"); }
        if (GetTickCount() - lastSnap >= 30000u && !g_active) { lastSnap = GetTickCount(); SnapModules(); }   // modules loaded later (not while a load is sampled)
    }
    CloseHandle(th);
    SpDrain();
    SpReport("exit");
    SetEvent(g_spDone);
    return 0;
}
void SpFlush() {   // process exit (status.cpp atexit): the sampler writes the last report itself
    if (!g_spOn) return;
    InterlockedExchange(&g_spStop, 1);
    if (g_spTid) WaitForSingleObject(g_spDone, 1500);
}
void SimInstall() {
    if (!IniInt("simprof", "enabled", 0)) return;
    g_spEvery = IniInt("simprof", "every_us", 2000); if (g_spEvery < 250) g_spEvery = 250;
    g_spStackKb = IniInt("simprof", "stack_kb", 32); if (g_spStackKb < 4) g_spStackKb = 4; if (g_spStackKb > 256) g_spStackKb = 256;
    g_spSlowMs = IniInt("simprof", "slow_ms", 20); if (g_spSlowMs < 1) g_spSlowMs = 1;
    g_spWinS = IniInt("simprof", "window_s", 5); g_spPeriodS = IniInt("simprof", "period_s", 30); if (g_spPeriodS < 1) g_spPeriodS = 1;
    g_spTop = IniInt("simprof", "top", 20); if (g_spTop < 4) g_spTop = 4;
    g_spReportS = IniInt("simprof", "report_s", 60);
    g_spPlayOnly = IniInt("simprof", "play_only", 1);
    QueryPerformanceFrequency(&g_qf);
    HMODULE exe = GetModuleHandleA(nullptr);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uint8_t*>(exe) + reinterpret_cast<IMAGE_DOS_HEADER*>(exe)->e_lfanew);
    g_exeLo = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(exe)); g_exeHi = g_exeLo + nt->OptionalHeader.SizeOfImage;
    HMODULE me = nullptr;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(&SimInstall), &me) && me) {
        auto* mn = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uint8_t*>(me) + reinterpret_cast<IMAGE_DOS_HEADER*>(me)->e_lfanew);
        g_ultraLo = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me)); g_ultraHi = g_ultraLo + mn->OptionalHeader.SizeOfImage;
    }
    g_spStackWords = static_cast<uint32_t>(g_spStackKb) * 256;
    g_spStack = static_cast<uint32_t*>(VirtualAlloc(nullptr, g_spStackWords * 4, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    g_spRaw = static_cast<SpRaw*>(VirtualAlloc(nullptr, sizeof(SpRaw) * kSpRaw, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    g_spStart = CreateEventA(nullptr, TRUE, FALSE, nullptr); g_spDone = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    if (!g_spStack || !g_spRaw || !g_spStart || !g_spDone) { Log("simprof: OFF (no memory / event)"); return; }
    NameLockInit();
    if (g_fnStart.empty()) LoadNames();
    HANDLE h = CreateThread(nullptr, 0, SimThread, nullptr, 0, nullptr);
    if (!h) { Log("simprof: OFF (CreateThread %lu)", GetLastError()); return; }
    CloseHandle(h);
    AddFlush(&SpFlush);
    InterlockedExchange(&g_spOn, 1);
    Log("simprof: ON (every %d us, stack %d KB, slow_ms %d, window %d s every %d s, top %d, report_s %d): game thread sampled during play, "
        "SIMPROF lines (CHUA THU)", g_spEvery, g_spStackKb, g_spSlowMs, g_spWinS, g_spPeriodS, g_spTop, g_spReportS);
}
}  // namespace

// r4shadow::FrameEnd on the game thread: q0 = before the pacing wait, q1 = after it.
void SimFrame(long long q0, long long q1) {
    if (!g_spOn) return;
    static LONGLONG prevQ1; static ULONG64 prevCyc; static uint64_t prevTsc; static uint32_t prevSteps;
    ULONG64 cyc = 0; QueryThreadCycleTime(GetCurrentThread(), &cyc);
    const uint64_t tsc = __rdtsc();
    const uint32_t stepsNow = (g_exeLo <= 0xF876B0 && 0xF876B4 <= g_exeHi) ? *reinterpret_cast<volatile const uint32_t*>(0xF876B0) : 0;
    if (!g_spTid) { g_spTid = GetCurrentThreadId(); prevQ1 = q1; prevCyc = cyc; prevTsc = tsc; prevSteps = stepsNow; SetEvent(g_spStart); return; }
    if (GetCurrentThreadId() != g_spTid) return;
    SpFrame& f = g_spFr[static_cast<uint32_t>(g_spFrW) % kSpFr];
    f.q1prev = prevQ1; f.q0 = q0; f.q1 = q1;
    f.mainMs = static_cast<float>(1000.0 * (q0 - prevQ1) / g_qf.QuadPart);
    f.steps = stepsNow - prevSteps;                        // the exe resets/raises the counter per step; a reset shows as a huge value
    if (f.steps > 1000) f.steps = 0;
    f.play = g_spPlay ? 1 : 0;
    f.runPct = tsc > prevTsc ? static_cast<float>(100.0 * static_cast<double>(cyc - prevCyc) / static_cast<double>(tsc - prevTsc)) : 0.f;
    InterlockedIncrement(&g_spFrW);
    prevQ1 = q1; prevCyc = cyc; prevTsc = tsc; prevSteps = stepsNow;
}

void Install() {
    SimInstall();   // simcost_1412: [simprof] (independent of [loadprof])
    g_npot = IniInt("texload", "npot", 1) != 0;
    g_npotCmp = g_npot && IniInt("texload", "npot_compare", 0) != 0;
    if (!IniInt("loadprof", "enabled", 0)) {
        if (g_npot) {   // [texload] alone: only the Ex slot
            QueryPerformanceFrequency(&g_qf);
            HMODULE exe = GetModuleHandleA(nullptr);
            auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uint8_t*>(exe) + reinterpret_cast<IMAGE_DOS_HEADER*>(exe)->e_lfanew);
            g_exeLo = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(exe)); g_exeHi = g_exeLo + nt->OptionalHeader.SizeOfImage;
            InstallD3dx(false);
        }
        return;
    }
    g_everyUs = IniInt("loadprof", "every_us", 1000); if (g_everyUs < 200) g_everyUs = 200;
    g_stackKb = IniInt("loadprof", "stack_kb", 48); if (g_stackKb < 4) g_stackKb = 4; if (g_stackKb > 256) g_stackKb = 256;
    g_top = IniInt("loadprof", "top", 30); if (g_top < 4) g_top = 4;
    g_maxS = IniInt("loadprof", "max_s", 180);
    IniString("loadprof", "names", "", g_namesPath, sizeof g_namesPath);
    QueryPerformanceFrequency(&g_qf);
    HMODULE exe = GetModuleHandleA(nullptr);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<uint8_t*>(exe) + reinterpret_cast<IMAGE_DOS_HEADER*>(exe)->e_lfanew);
    g_exeLo = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(exe)); g_exeHi = g_exeLo + nt->OptionalHeader.SizeOfImage;
    g_stackWords = static_cast<uint32_t>(g_stackKb) * 256;
    g_stackBuf = static_cast<uint32_t*>(VirtualAlloc(nullptr, g_stackWords * 4, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    g_wake = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!g_stackBuf || !g_wake) { Log("loadprof: OFF (no memory / event)"); return; }
    LoadNames();
    HANDLE h = CreateThread(nullptr, 0, SamplerThread, nullptr, 0, nullptr);
    if (!h) { Log("loadprof: OFF (CreateThread %lu)", GetLastError()); return; }
    CloseHandle(h);
    g_installed = true;
    loadcache::g_loadMark = &Mark;
    const bool dx = IniInt("loadprof", "d3dx", 1) != 0;
    if (dx || g_npot) InstallD3dx(dx);
    Log("loadprof: ON (every %d us, stack %d KB, top %d, max %d s): game thread sampled from 'start mission' to game state 13 (CHUA THU)",
        g_everyUs, g_stackKb, g_top, g_maxS);
}

int WrapD3dxSlots(void** slots) {
    char why[160];
    const int n = WrapSlots(slots, true, why, sizeof why);
    if (n) g_dxOn = true;
    Log("loadprof: d3dx test slots: %s", why);
    return n;
}

}}  // namespace ultra::loadprof
