// imp_kernel32.cpp - process, heap, locks, modules, environment, code pages, console. Files, pipes, events, time: imp_kernel32_file.cpp.
// Not here: Tls*/Fls*, CreateThread/ExitThread/ResumeThread/priority/affinity, RaiseException, RtlUnwind (eh/).
#include "imp.h"
#ifndef __linux__
#include "../runtime/quit.h"
#endif
#include "../runtime/frame_scope.h"
#include <map>
#include <mutex>
#pragma comment(lib, "synchronization.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "user32.lib")
#pragma warning(disable : 4996)
namespace x32 {
std::string g_exe_path, g_args; void (*g_exit)(u32) = nullptr;
std::string exe_path() { if (g_exe_path.empty()) { std::wstring d = game_dir(); if (d.empty()) { wchar_t b[MAX_PATH]; GetCurrentDirectoryW(MAX_PATH, b); d = b; } char a[MAX_PATH * 2] = ""; WideCharToMultiByte(CP_ACP, 0, d.c_str(), -1, a, sizeof a, nullptr, nullptr); g_exe_path = std::string(a) + "\\battlestationspacific.exe"; } return g_exe_path; }

// ---- modules: the exe itself = 0x400000, every DLL = a token; GetProcAddress finds our shims
static std::mutex g_mod_mx; static std::map<std::string, u32> g_mod;
static const char* const KNOWN[] = {"kernel32", "ntdll", "kernelbase", "user32", "gdi32", "advapi32", "shell32", "ole32", "winmm", "ws2_32", "version", "powrprof", "dbghelp",
    "dinput8", "xinput1_3", "dsound", "d3d9", "d3dx9_40", "fmodex", "fmod_event", "binkw32", "xlive"};
u32 module_token(const char* name, bool load) {
    std::string s = name; if (const size_t q = s.find_last_of("\\/"); q != s.npos) s.erase(0, q + 1);
    for (char& ch : s) ch = (char)tolower((u8)ch);
    if (s.size() > 4 && s.ends_with(".dll")) s.resize(s.size() - 4);
    std::lock_guard l(g_mod_mx); if (const auto i = g_mod.find(s); i != g_mod.end()) return i->second;
    for (const char* k : KNOWN) if (s == k) return g_mod[s] = obj_new("module", (void*)k);
    glog("%s %s: no such module here", load ? "LoadLibrary" : "GetModuleHandle", name); return 0;
}
const char* module_name(u32 t) { return (const char*)obj_get(t, "module"); }

// ---- critical section inside the 24 guest bytes. The lock is OwningThread (0 = free); LockSemaphore counts sleepers. Zeroed memory is a valid free lock.
struct G_CS { u32 debug; volatile LONG lock; LONG rec; volatile LONG owner; volatile LONG waiters; u32 spin; };
static_assert(sizeof(G_CS) == 24);
static void cs_init(G_CS* s, u32 spin) { s->debug = 0xFFFFFFFFu; s->lock = -1; s->rec = 0; s->owner = 0; s->waiters = 0; s->spin = spin; }
static bool cs_try(G_CS* s, LONG me) {
    if (s->owner == me) { ++s->rec; return true; }
    if (_InterlockedCompareExchange(&s->owner, me, 0)) return false;
    s->rec = 1; s->lock = -2; return true;
}
static void cs_enter(G_CS* s) {
    const LONG me = (LONG)GetCurrentThreadId(); if (cs_try(s, me)) return;
    for (u32 k = 0; k < 200; ++k) { if (!s->owner && cs_try(s, me)) return; YieldProcessor(); }
    const whose::Scope in(whose::Locks); _InterlockedIncrement(&s->waiters);   // timed only here, where another thread holds it
    for (;;) { if (cs_try(s, me)) break; LONG v = s->owner; if (v) WaitOnAddress(&s->owner, &v, 4, t_low ? 200 : INFINITE); if (g_quit && t_low) { _InterlockedDecrement(&s->waiters); quit_park(); } }
    _InterlockedDecrement(&s->waiters);
}
static void cs_leave(G_CS* s) {
    if (s->rec > 1) { --s->rec; return; }
    s->rec = 0; s->lock = -1; _InterlockedExchange(&s->owner, 0); if (s->waiters) WakeByAddressSingle((void*)&s->owner);
}
static u32 g_std[3];   // like a window program started from the desktop: no standard handles
static u32 g_filter;   // SetUnhandledExceptionFilter
[[noreturn]] static void leave(Cpu& c, const char* how, u32 code) {
    glog("%s(%u) called from %08X", how, code, m32(c.esp)); if (g_exit) g_exit(code);
    quit_all(code, how);
}
template <class T> static u32 env_copy(const T* e) { const T* p = e; while (*p || p[1]) ++p; const u32 n = u32(p + 2 - e) * sizeof(T), g = gmalloc(n); memcpy(gp(g), e, n); return g; }
static thread_local u32 t_enum;
static BOOL CALLBACK locale_cb(char* s) { const u32 g = gstr(s); const u32 r = gcall(*cur(), t_enum, {g}); gfree(g); return (BOOL)r; }
struct G_MBI { u32 base, alloc, alloc_protect, size, state, protect, type; };
}
using namespace x32;
#ifndef __linux__
using GuestWide = wchar_t;
#endif

// ---- heap. Every HeapCreate heap lies in the one guest heap
IMP(kernel32, GetProcessHeap, 0) { static const u32 h = gmalloc(64, true); RET32(h); }
IMP(kernel32, HeapCreate, 3) { RET32(gmalloc(64, true)); }
IMP(kernel32, HeapDestroy, 1) { ONCE_LOG("HeapDestroy: the blocks stay allocated"); RET32(1); }
IMP(kernel32, HeapAlloc, 3) { const u32 p = gmalloc(A(2), (A(1) & 8) != 0); if (!p) { glog("HeapAlloc of %u bytes failed", A(2)); FAIL(ERROR_NOT_ENOUGH_MEMORY, 0); } RET32(p); }
IMP(kernel32, HeapFree, 3) { gfree(A(2)); RET32(1); }
IMP(kernel32, HeapSize, 3) { RET32(gsize(A(2))); }
IMP(kernel32, HeapReAlloc, 4) {
    if (!A(2)) RET32(0);
    if (A(1) & 0x10) { if (A(3) <= gsize(A(2))) RET32(A(2)); FAIL(ERROR_NOT_ENOUGH_MEMORY, 0); }   // in place only (_expand)
    const u32 p = grealloc(A(2), A(3), (A(1) & 8) != 0); if (!p) FAIL(ERROR_NOT_ENOUGH_MEMORY, 0);
    RET32(p);
}
IMP(kernel32, LocalAlloc, 2) { const u32 p = gmalloc(A(1), (A(0) & 0x40) != 0); if (!p) FAIL(ERROR_NOT_ENOUGH_MEMORY, 0); RET32(p); }
IMP(kernel32, LocalFree, 1) { gfree(A(0)); RET32(0); }
IMP(kernel32, VirtualAlloc, 4) {
    const u32 at = A(0), n = A(1), t = A(2) & ~(u32)MEM_TOP_DOWN, pr = A(3);
    if (!at) { ::SetLastError(0); const u32 p = gpages(n, 0, (t & MEM_COMMIT) != 0, pr); if (!p) FAIL(::GetLastError() ? ::GetLastError() : ERROR_NOT_ENOUGH_MEMORY, 0); RET32(p); }
    RETW(h32(VirtualAlloc(gp(at), n, t, pr)));
}
IMP(kernel32, VirtualFree, 3) {
    u32 b, n; if (gpages_at(A(0), b, n) && (A(2) & MEM_RELEASE)) { if (A(1) || !gpages_free(A(0))) FAIL(ERROR_INVALID_PARAMETER, 0); RET32(1); }
    RETW(VirtualFree(gp(A(0)), A(1), A(2)));
}
IMP(kernel32, VirtualQuery, 3) {
    if (A(2) < sizeof(G_MBI)) FAIL(ERROR_BAD_LENGTH, 0);
    MEMORY_BASIC_INFORMATION m; const u32 a = A(0); if (!VirtualQuery(gp(a), &m, sizeof m)) FAIL(::GetLastError(), 0);
    G_MBI& g = *AP(G_MBI, 1); const u64 end = (u64)m.BaseAddress + m.RegionSize;
    g = {h32(m.BaseAddress), h32(m.AllocationBase), m.AllocationProtect, (u32)((end > 0xFFFF0000ull ? 0xFFFF0000ull : end) - (u64)m.BaseAddress), m.State, m.Protect, m.Type};
    { u32 b, n; const int k = gpages_at(a, b, n); if (k) { g.alloc = k == 2 ? b : 0; if (g.base < b) { g.size -= b - g.base; g.base = b; } if (g.base + (u64)g.size > (u64)b + n) g.size = b + n - g.base; if (k == 1) { g.state = MEM_FREE; g.protect = PAGE_NOACCESS; g.alloc_protect = g.type = 0; } } }   // one block of our reservation, as Windows would show it
    if (a - 0x400000u < 0xE40000u) {   // the image: sections as Windows maps them (the CRT's handler check asks for MEM_IMAGE and read-only)
        const u32 h = 0x400000 + m32(0x40003C), tab = h + 24 + m16(h + 20), n = m16(h + 6), pg = a & ~0xFFFu; u32 hi = 0x401000, p = PAGE_READONLY;
        for (u32 i = 0; i < n; ++i) {
            const u32 va = 0x400000 + m32(tab + 40 * i + 12), sz = (m32(tab + 40 * i + 8) + 0xFFF) & ~0xFFFu, f = m32(tab + 40 * i + 36);
            if (a - va < sz) { hi = va + sz; p = f & 0x20000000 ? (f & 0x80000000 ? PAGE_EXECUTE_READWRITE : PAGE_EXECUTE_READ) : f & 0x80000000 ? PAGE_READWRITE : PAGE_READONLY; }
        }
        g = {pg, 0x400000, PAGE_EXECUTE_WRITECOPY, hi - pg, MEM_COMMIT, p, MEM_IMAGE};
    }
    RET32(sizeof(G_MBI));
}
IMP(kernel32, GlobalMemoryStatus, 1) {   // clipped like for a 32-bit program (tests/imports compares with the real call)
    MEMORYSTATUSEX m{sizeof m}; GlobalMemoryStatusEx(&m); auto cut = [](u64 v, u64 top) { return (u32)(v > top ? top : v); };
    u32* g = AP(u32, 0); const u64 T = 0x7FFFFFFF; g[0] = 32; g[1] = m.dwMemoryLoad; g[2] = cut(m.ullTotalPhys, T); g[3] = cut(m.ullAvailPhys, T);
    g[4] = cut(m.ullTotalPageFile, 0xFFFFFFFF); g[5] = cut(m.ullAvailPageFile, 0xFFFFFFFF); g[6] = 0x7FFE0000; g[7] = cut(m.ullAvailVirtual, 0x7FFE0000);
}

// ---- locks
IMP(kernel32, InitializeCriticalSection, 1) { cs_init(AP(G_CS, 0), 0x020007D0); }
IMP(kernel32, InitializeCriticalSectionAndSpinCount, 2) { cs_init(AP(G_CS, 0), A(1) & 0xFFFFFF); RET32(1); }
IMP(kernel32, DeleteCriticalSection, 1) { memset(AP(void, 0), 0, sizeof(G_CS)); }
IMP(kernel32, EnterCriticalSection, 1) { cs_enter(AP(G_CS, 0)); }
IMP(kernel32, TryEnterCriticalSection, 1) { RET32(cs_try(AP(G_CS, 0), (LONG)GetCurrentThreadId())); }
IMP(kernel32, LeaveCriticalSection, 1) { cs_leave(AP(G_CS, 0)); }
IMP(kernel32, InterlockedIncrement, 1) { RET32(_InterlockedIncrement(AP(LONG, 0))); }
IMP(kernel32, InterlockedDecrement, 1) { RET32(_InterlockedDecrement(AP(LONG, 0))); }
IMP(kernel32, InterlockedExchange, 2) { RET32(_InterlockedExchange(AP(LONG, 0), (LONG)A(1))); }
IMP(kernel32, InterlockedExchangeAdd, 2) { RET32(_InterlockedExchangeAdd(AP(LONG, 0), (LONG)A(1))); }

// ---- last error, process, thread identity
IMP(kernel32, GetLastError, 0) { RET32(get_err()); }
IMP(kernel32, SetLastError, 1) { set_err(A(0)); }
IMP(kernel32, GetCurrentProcess, 0) { RET32(0xFFFFFFFFu); }
IMP(kernel32, GetCurrentThread, 0) { RET32(0xFFFFFFFEu); }
IMP(kernel32, GetCurrentProcessId, 0) { RET32(GetCurrentProcessId()); }
IMP(kernel32, GetCurrentThreadId, 0) { RET32(GetCurrentThreadId()); }
IMP(kernel32, ExitProcess, 1) { leave(c, "ExitProcess", A(0)); }
IMP(kernel32, TerminateProcess, 2) {
    if (A(0) == 0xFFFFFFFFu || GetProcessId(h64(A(0))) == GetCurrentProcessId()) leave(c, "TerminateProcess", A(1));
    glog("TerminateProcess of another process refused"); FAIL(ERROR_ACCESS_DENIED, 0);
}
IMP(kernel32, FatalAppExitA, 2) { gstop(&c, "FatalAppExit: %s", AP(char, 1)); }
IMP(kernel32, SetUnhandledExceptionFilter, 1) { const u32 o = g_filter; g_filter = A(0); RET32(o); }
IMP(kernel32, UnhandledExceptionFilter, 1) { const u32 r = A(0) ? m32(A(0)) : 0; const u32 at = r ? m32(r + 12) : 0; char from[24] = ""; if (at != 0xC0DE) snprintf(from, sizeof from, ", guest %08X", at);
    gstop(&c, "UnhandledExceptionFilter: code %08X address %08X%s%s", r ? m32(r) : 0, r && m32(r) == 0xC0000005u ? m32(r + 24) : 0, fault_place().c_str(), from); }
IMP(kernel32, IsDebuggerPresent, 0) { RET32(0); }
IMP(kernel32, DebugBreak, 0) { gstop(&c, "DebugBreak called from %08X", m32(c.esp)); }
IMP(kernel32, OutputDebugStringA, 1) { std::string s = A(0) ? AP(char, 0) : ""; while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back(); glog("[debug] %s", s.c_str()); }
IMP(kernel32, CreateProcessA, 10) { glog("CreateProcess refused: %s %s", A(0) ? AP(char, 0) : "", A(1) ? AP(char, 1) : ""); FAIL(ERROR_FILE_NOT_FOUND, 0); }
IMP(kernel32, GetExitCodeProcess, 2) { RETW(GetExitCodeProcess(h64(A(0)), AP(DWORD, 1))); }
IMP(kernel32, OpenProcess, 3) { RETW(h32(OpenProcess(A(0), (BOOL)A(1), A(2)))); }
IMP(kernel32, GetProcessTimes, 5) { RETW(GetProcessTimes(h64(A(0)), AP(FILETIME, 1), AP(FILETIME, 2), AP(FILETIME, 3), AP(FILETIME, 4))); }
IMP(kernel32, IsProcessorFeaturePresent, 1) { RET32(IsProcessorFeaturePresent(A(0))); }
IMP(kernel32, EncodePointer, 1) { RET32(A(0)); }      // identity: the guest only ever decodes with the line below
IMP(kernel32, DecodePointer, 1) { RET32(A(0)); }
IMP(kernel32, GetVersionExA, 1) {                     // same layout in 32 and 64 bits; 6.2 for a program without manifest, also in the 32-bit game
    const u32 n = *AP(u32, 0); if (n != 148 && n != 156) FAIL(ERROR_INSUFFICIENT_BUFFER, 0);
    RETW(GetVersionExA(AP(OSVERSIONINFOA, 0)));
}

// ---- modules
IMP(kernel32, GetModuleHandleA, 1) { if (!A(0)) RET32(0x400000); const u32 t = module_token(AP(char, 0), false); if (!t) FAIL(ERROR_MOD_NOT_FOUND, 0); RET32(t); }
IMP(kernel32, LoadLibraryA, 1) { const u32 t = module_token(AP(char, 0), true); if (!t) FAIL(ERROR_MOD_NOT_FOUND, 0); RET32(t); }
IMP(kernel32, FreeLibrary, 1) { if (!module_name(A(0))) FAIL(ERROR_INVALID_HANDLE, 0); RET32(1); }
IMP(kernel32, GetProcAddress, 2) {
    const char* m = module_name(A(0)); if (!m) FAIL(ERROR_MOD_NOT_FOUND, 0);
    const std::string n = A(1) < 0x10000 ? "#" + std::to_string(A(1)) : std::string(AP(char, 1));
    const u32 p = import_address(m, n.c_str()); if (!p) FAIL(ERROR_PROC_NOT_FOUND, 0);
    RET32(p);
}
IMP(kernel32, GetModuleFileNameA, 3) {
    std::string s; const char* m = nullptr;
    if (!A(0) || A(0) == 0x400000) s = exe_path(); else if ((m = module_name(A(0))) != nullptr) s = std::string("C:\\Windows\\system32\\") + m + ".dll"; else FAIL(ERROR_MOD_NOT_FOUND, 0);
    cpy(AP(char, 1), A(2), s); if (s.size() >= A(2)) FAIL(ERROR_INSUFFICIENT_BUFFER, A(2));
    FAIL(0, s.size());
}

// ---- start-up information
IMP(kernel32, GetCommandLineA, 0) { static const u32 p = gstr(("\"" + exe_path() + "\"" + (g_args.empty() ? "" : " " + g_args)).c_str()); RET32(p); }
IMP(kernel32, GetStartupInfoA, 1) {   // 68 bytes: cb, reserved, desktop, title, x, y, w, h, columns, rows, fill, flags, word show, word cb2, reserved2, 3 handles
    static const u32 d = gstr("WinSta0\\Default"), t = gstr(exe_path().c_str()); u32* g = AP(u32, 0); memset(g, 0, 68); g[0] = 68; g[2] = d; g[3] = t;
}
IMP(kernel32, GetEnvironmentStrings, 0) { char* e = GetEnvironmentStringsA(); const u32 g = env_copy(e); FreeEnvironmentStringsA(e); RET32(g); }
IMP(kernel32, GetEnvironmentStringsW, 0) { auto* e = GetEnvironmentStringsW(); const u32 g = env_copy(e); FreeEnvironmentStringsW(e); RET32(g); }
IMP(kernel32, FreeEnvironmentStringsA, 1) { gfree(A(0)); RET32(1); }
IMP(kernel32, FreeEnvironmentStringsW, 1) { gfree(A(0)); RET32(1); }
IMP(kernel32, SetEnvironmentVariableA, 2) { RETW(SetEnvironmentVariableA(AP(char, 0), AP(char, 1))); }

// ---- standard handles, console
IMP(kernel32, GetStdHandle, 1) { const u32 k = 0xFFFFFFF6u - A(0); if (k > 2) FAIL(ERROR_INVALID_HANDLE, 0xFFFFFFFFu); RET32(g_std[k]); }
IMP(kernel32, SetStdHandle, 2) { const u32 k = 0xFFFFFFF6u - A(0); if (k > 2) FAIL(ERROR_INVALID_HANDLE, 0); g_std[k] = A(1); RET32(1); }
IMP(kernel32, GetFileType, 1) { RETW(GetFileType(h64(A(0)))); }
IMP(kernel32, SetHandleCount, 1) { RET32(A(0)); }
IMP(kernel32, SetConsoleCtrlHandler, 2) { ONCE_LOG("SetConsoleCtrlHandler: ignored"); RET32(1); }
IMP(kernel32, GetConsoleMode, 2) { RETW(GetConsoleMode(h64(A(0)), AP(DWORD, 1))); }
IMP(kernel32, GetConsoleCP, 0) { RETW(GetConsoleCP()); }
IMP(kernel32, GetConsoleOutputCP, 0) { RETW(GetConsoleOutputCP()); }
IMP(kernel32, WriteConsoleA, 5) { RETW(WriteConsoleA(h64(A(0)), AP(void, 1), A(2), AP(DWORD, 3), nullptr)); }
IMP(kernel32, WriteConsoleW, 5) { RETW(WriteConsoleW(h64(A(0)), AP(void, 1), A(2), AP(DWORD, 3), nullptr)); }

// ---- code pages, locale, strings (no pointers inside the structures: the host call works on guest memory)
IMP(kernel32, GetACP, 0) { RET32(GetACP()); }
IMP(kernel32, GetOEMCP, 0) { RET32(GetOEMCP()); }
IMP(kernel32, IsValidCodePage, 1) { RETW(IsValidCodePage(A(0))); }
IMP(kernel32, GetCPInfo, 2) { RETW(GetCPInfo(A(0), AP(CPINFO, 1))); }
IMP(kernel32, MultiByteToWideChar, 6) { RETW(MultiByteToWideChar(A(0), A(1), AP(char, 2), (int)A(3), AP(GuestWide, 4), (int)A(5))); }
IMP(kernel32, WideCharToMultiByte, 8) { RETW(WideCharToMultiByte(A(0), A(1), AP(GuestWide, 2), (int)A(3), AP(char, 4), (int)A(5), AP(char, 6), AP(BOOL, 7))); }
IMP(kernel32, LCMapStringA, 6) { RETW(LCMapStringA(A(0), A(1), AP(char, 2), (int)A(3), AP(char, 4), (int)A(5))); }
IMP(kernel32, LCMapStringW, 6) { RETW(LCMapStringW(A(0), A(1), AP(GuestWide, 2), (int)A(3), AP(GuestWide, 4), (int)A(5))); }
IMP(kernel32, GetStringTypeA, 5) { RETW(GetStringTypeA(A(0), A(1), AP(char, 2), (int)A(3), AP(WORD, 4))); }
IMP(kernel32, GetStringTypeW, 4) { RETW(GetStringTypeW(A(0), AP(GuestWide, 1), (int)A(2), AP(WORD, 3))); }
IMP(kernel32, CompareStringA, 6) { RETW(CompareStringA(A(0), A(1), AP(char, 2), (int)A(3), AP(char, 4), (int)A(5))); }
IMP(kernel32, CompareStringW, 6) { RETW(CompareStringW(A(0), A(1), AP(GuestWide, 2), (int)A(3), AP(GuestWide, 4), (int)A(5))); }
IMP(kernel32, GetLocaleInfoA, 4) { RETW(GetLocaleInfoA(A(0), A(1), AP(char, 2), (int)A(3))); }
IMP(kernel32, GetLocaleInfoW, 4) { RETW(GetLocaleInfoW(A(0), A(1), AP(GuestWide, 2), (int)A(3))); }
IMP(kernel32, GetUserDefaultLCID, 0) { RET32(GetUserDefaultLCID()); }
IMP(kernel32, GetUserDefaultLangID, 0) { RET32(GetUserDefaultLangID()); }
IMP(kernel32, IsValidLocale, 2) { RETW(IsValidLocale(A(0), A(1))); }
IMP(kernel32, GetUserGeoID, 1) { RETW(GetUserGeoID((GEOCLASS)A(0))); }
IMP(kernel32, GetGeoInfoA, 5) { RETW(GetGeoInfoA((GEOID)A(0), A(1), AP(char, 2), (int)A(3), (LANGID)A(4))); }
IMP(kernel32, EnumSystemLocalesA, 2) { t_enum = A(0); RETW(EnumSystemLocalesA(locale_cb, A(1))); }
IMP(kernel32, GetDateFormatA, 6) { RETW(GetDateFormatA(A(0), A(1), AP(SYSTEMTIME, 2), AP(char, 3), AP(char, 4), (int)A(5))); }
IMP(kernel32, GetTimeFormatA, 6) { RETW(GetTimeFormatA(A(0), A(1), AP(SYSTEMTIME, 2), AP(char, 3), AP(char, 4), (int)A(5))); }
IMP(kernel32, lstrcmpiA, 2) { RET32(lstrcmpiA(AP(char, 0), AP(char, 1))); }
IMP(kernel32, lstrcpynW, 3) { if (!A(0) || !A(1)) RET32(0); lstrcpynW(AP(GuestWide, 0), AP(GuestWide, 1), (int)A(2)); RET32(A(0)); }
IMP(kernel32, FormatMessageA, 7) {
    const u32 f = A(0); u32 fl = f;
    if (f & FORMAT_MESSAGE_FROM_HMODULE) { ONCE_LOG("FormatMessage from a module: system text used"); fl = (fl & ~FORMAT_MESSAGE_FROM_HMODULE) | FORMAT_MESSAGE_FROM_SYSTEM; }
    const void* src = f & FORMAT_MESSAGE_FROM_STRING ? AP(void, 1) : nullptr;
    DWORD_PTR arg[32] = {}; const bool ins = A(6) && !(f & FORMAT_MESSAGE_IGNORE_INSERTS);
    if (ins) {   // 32-bit words -> 64-bit words (a guest va_list is a plain word array)
        const u32 a = f & FORMAT_MESSAGE_ARGUMENT_ARRAY ? A(6) : m32(A(6)); fl |= FORMAT_MESSAGE_ARGUMENT_ARRAY;
        for (u32 i = 0; i < 32; ++i) { if (i && !((a + 4 * i) & 0xFFF)) { MEMORY_BASIC_INFORMATION m; if (!VirtualQuery(gp(a + 4 * i), &m, sizeof m) || m.State != MEM_COMMIT) break; } arg[i] = m32(a + 4 * i); }
    }
    va_list* va = ins ? (va_list*)arg : nullptr;
    if (f & FORMAT_MESSAGE_ALLOCATE_BUFFER) {
        char* b = nullptr; const DWORD n = w32([&] { return FormatMessageA(fl, src, A(2), A(3), (char*)&b, A(5), va); });
        *AP(u32, 4) = n ? gstr(b) : 0; if (b) ::LocalFree(b);
        RET32(n);
    }
    RETW(FormatMessageA(fl, src, A(2), A(3), AP(char, 4), A(5), va));
}
