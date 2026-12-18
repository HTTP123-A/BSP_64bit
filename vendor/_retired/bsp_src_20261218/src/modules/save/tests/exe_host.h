// exe_host.h - makes the mapped (never started) game exe usable for the save-file tests: its import table is filled with our own functions, its C runtime
// is initialised with the exe's own start-up pieces (no C++ constructors, no WinMain), and its functions are called with a check of the stack pointer,
// the ret N and the x87 control word. The exe sees no real disk: all files live in `g_files` (path -> bytes).
#pragma once
#include "../../../entry_x64/tests/world/exe_child.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
namespace exehost {
using u8 = uint8_t; using u16 = uint16_t; using u32 = uint32_t;
template <class T> T& M(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
template <class T> u32 A(T* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
[[noreturn]] inline void Die(const char* what, u32 x = 0) { printf("exe host: %s (%08X)\n", what, x); fflush(stdout); TerminateProcess(GetCurrentProcess(), 3); abort(); }

// ---- files in memory ---------------------------------------------------------------------------------------------------------------
constexpr char kDocuments[] = "C:\\exe_test_documents";                    // the answer of SHGetSpecialFolderPathA; never exists on the disk
struct OpenFile { std::string path; u32 pos = 0; bool write = false, used = false; };
inline std::map<std::string, std::string> g_files;
inline OpenFile g_open[32];
inline u32 g_opens = 0;
constexpr u32 kHandle = 0x7F000000;
inline HANDLE Handle(u32 i) { return reinterpret_cast<HANDLE>(static_cast<uintptr_t>(kHandle + 4 * i)); }
inline OpenFile& Of(HANDLE h) { const u32 i = (A(h) - kHandle) / 4; if (i >= 32 || !g_open[i].used) Die("unknown file handle", A(h)); return g_open[i]; }
inline HANDLE WINAPI xCreateFileA(const char* path, DWORD access, DWORD, SECURITY_ATTRIBUTES*, DWORD create, DWORD, HANDLE) {
    ++g_opens;
    if (strncmp(path, kDocuments, sizeof kDocuments - 1) != 0) { printf("path %s\n", path); Die("the exe opens a file outside the test folder"); }
    if (create == CREATE_ALWAYS) g_files[path].clear();
    else if (!g_files.count(path)) { SetLastError(ERROR_FILE_NOT_FOUND); return INVALID_HANDLE_VALUE; }
    for (u32 i = 0; i < 32; ++i) if (!g_open[i].used) { g_open[i].path = path; g_open[i].pos = 0; g_open[i].write = (access & GENERIC_WRITE) != 0; g_open[i].used = true; return Handle(i); }
    Die("too many open files");
}
inline BOOL WINAPI xReadFile(HANDLE h, void* to, DWORD n, DWORD* got, OVERLAPPED*) {
    OpenFile& f = Of(h); const std::string& b = g_files[f.path]; const DWORD k = std::min<DWORD>(n, static_cast<DWORD>(b.size()) - f.pos);
    memcpy(to, b.data() + f.pos, k); f.pos += k; *got = k; return TRUE;
}
inline BOOL WINAPI xWriteFile(HANDLE h, const void* from, DWORD n, DWORD* done, OVERLAPPED*) {
    OpenFile& f = Of(h); if (!f.write) Die("write to a file opened for reading");
    g_files[f.path].append(static_cast<const char*>(from), n); f.pos += n; *done = n; return TRUE;
}
inline BOOL WINAPI xCloseHandle(HANDLE h) { Of(h).used = false; return TRUE; }
inline DWORD WINAPI xGetFileType(HANDLE) { return FILE_TYPE_DISK; }
inline BOOL WINAPI xGetFileSizeEx(HANDLE h, LARGE_INTEGER* n) { n->QuadPart = static_cast<LONGLONG>(g_files[Of(h).path].size()); return TRUE; }
inline DWORD WINAPI xSetFilePointer(HANDLE h, LONG move, LONG* hi, DWORD how) {
    OpenFile& f = Of(h); const LONG size = static_cast<LONG>(g_files[f.path].size()); if (hi) *hi = 0;
    const LONG from = how == FILE_BEGIN ? 0 : how == FILE_CURRENT ? static_cast<LONG>(f.pos) : size;
    f.pos = static_cast<u32>(std::clamp<LONG>(from + move, 0, size)); return f.pos;
}
inline HANDLE WINAPI xGetStdHandle(DWORD) { return nullptr; }              // the exe's stdin / stdout / stderr do not exist
inline BOOL WINAPI xFolder(HWND, char* out, int, BOOL) { strcpy(out, kDocuments); return TRUE; }
inline BOOL WINAPI xCreateDirectory(const char*, SECURITY_ATTRIBUTES*) { SetLastError(ERROR_ALREADY_EXISTS); return FALSE; }
// Cleared memory: 0x8D8190 allocates options.txt with its size on the disk, gets fewer bytes (each CR LF becomes LF) and then reads the rest of the
// buffer too, whatever an earlier use left there. Cleared bytes are blanks for it.
inline void* WINAPI xHeapAlloc(HANDLE h, DWORD flags, SIZE_T n) { return HeapAlloc(h, flags | HEAP_ZERO_MEMORY, n); }
inline void WINAPI xStartupInfo(STARTUPINFOA* s) { memset(s, 0, sizeof *s); s->cb = sizeof *s; }
inline void* WINAPI xCrashFilter(void*) { return nullptr; }                // the exe must not take over this process
inline FARPROC WINAPI xGetProcAddress(HMODULE m, const char* name) {       // only what the C runtime's start-up asks for
    static const std::set<std::string> ok = {"FlsAlloc", "FlsGetValue", "FlsSetValue", "FlsFree", "EncodePointer", "DecodePointer", "InitializeCriticalSectionAndSpinCount"};
    return ok.count(name) ? GetProcAddress(m, name) : nullptr;
}
inline void __cdecl Trap(const char* name) { printf("the exe calls the import %s\n", name); Die("import without a stand-in"); }

// Fills the whole import table: a few harmless kernel32 functions are the real ones, files are ours, everything else stops the test.
inline void Imports(const std::vector<u8>& file) {
    static const std::set<std::string> real = {
        "HeapCreate", "HeapDestroy", "HeapFree", "HeapReAlloc", "HeapSize", "GetProcessHeap", "VirtualAlloc", "VirtualFree", "VirtualQuery", "TlsAlloc", "TlsFree",
        "TlsGetValue", "TlsSetValue", "GetModuleHandleA", "InitializeCriticalSection", "InitializeCriticalSectionAndSpinCount", "EnterCriticalSection", "LeaveCriticalSection",
        "TryEnterCriticalSection", "DeleteCriticalSection", "InterlockedIncrement", "InterlockedDecrement", "InterlockedExchange", "InterlockedExchangeAdd", "GetCurrentThreadId",
        "GetCurrentProcessId", "GetLastError", "SetLastError", "GetTickCount", "QueryPerformanceCounter", "GetSystemTimeAsFileTime", "GetACP", "GetOEMCP", "GetCPInfo", "IsValidCodePage",
        "LCMapStringA", "LCMapStringW", "GetStringTypeA", "GetStringTypeW", "MultiByteToWideChar", "WideCharToMultiByte", "GetLocaleInfoA", "SetHandleCount", "Sleep"};
    const std::map<std::string, u32> ours = {
        {"CreateFileA", A(&xCreateFileA)}, {"ReadFile", A(&xReadFile)}, {"WriteFile", A(&xWriteFile)}, {"CloseHandle", A(&xCloseHandle)}, {"GetFileType", A(&xGetFileType)},
        {"GetFileSizeEx", A(&xGetFileSizeEx)}, {"SetFilePointer", A(&xSetFilePointer)}, {"GetStdHandle", A(&xGetStdHandle)}, {"SHGetSpecialFolderPathA", A(&xFolder)}, {"CreateDirectoryA", A(&xCreateDirectory)},
        {"HeapAlloc", A(&xHeapAlloc)}, {"GetStartupInfoA", A(&xStartupInfo)}, {"GetProcAddress", A(&xGetProcAddress)}, {"SetUnhandledExceptionFilter", A(&xCrashFilter)}};
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data() + reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data())->e_lfanew);
    const u32 base = 0x400000;
    auto* thunk = static_cast<u8*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!thunk) Die("no memory for the thunks");
    const u8* const thunkEnd = thunk + 0x4000;
    const HMODULE kernel = GetModuleHandleA("kernel32.dll");
    for (u32 d = base + nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress; M<u32>(d + 12); d += 20) {
        const u32 names = base + (M<u32>(d) ? M<u32>(d) : M<u32>(d + 16)), slots = base + M<u32>(d + 16);
        for (u32 i = 0; const u32 t = M<u32>(names + 4 * i); ++i) {
            const char* name = t >> 31 ? "(by number)" : &M<char>(base + t + 2);
            u32 to = 0;
            if (const auto it = ours.find(name); it != ours.end()) to = it->second;
            else if (real.count(name)) to = A(GetProcAddress(kernel, name));
            if (!to) {                                                     // push name; mov eax, Trap; call eax
                if (thunk + 12 > thunkEnd) Die("no room for the thunks");
                to = A(thunk); thunk[0] = 0x68; M<u32>(to + 1) = A(name); thunk[5] = 0xB8; M<u32>(to + 6) = A(&Trap); thunk[10] = 0xFF; thunk[11] = 0xD0; thunk += 12;
            }
            M<u32>(slots + 4 * i) = to;
        }
    }
}

// ---- calls -------------------------------------------------------------------------------------------------------------------------
inline u16 Cw() { u16 c; __asm { fnstcw c } return c; }
inline void SetCw(u16 c) { __asm { fldcw c } }
// Calls fn with ecx, edx and stack arguments; `pops` = how many bytes the function must remove itself (its ret N)
__declspec(noinline) inline u32 Call(u32 fn, u32 ecx_, u32 edx_, const u32* args, u32 n, u32 pops) {
    u32 before = 0, after = 0, result = 0; const u16 cw = Cw();
    __asm {
        push ebx
        push esi
        push edi
        mov before, esp
        mov esi, args
        mov eax, n
    next:
        test eax, eax
        jz go
        push dword ptr [esi + eax * 4 - 4]
        dec eax
        jmp next
    go:
        mov ecx, ecx_
        mov edx, edx_
        mov eax, fn
        call eax
        mov result, eax
        mov after, esp
        mov esp, before
        pop edi
        pop esi
        pop ebx
    }
    const int off = static_cast<int>(after - (before - 4 * n + pops));
    if (off) { printf("%08X: esp off by %d\n", fn, off); Die("stack pointer after the call"); }
    if (Cw() != cw) Die("x87 control word changed", fn);
    return result;
}
template <class... T> u32 This(u32 fn, const void* self, T... a) { const u32 v[sizeof...(a) + 1] = {static_cast<u32>(a)...}; return Call(fn, A(self), 0, v, sizeof...(a), 4 * sizeof...(a)); }
template <class... T> u32 Cdecl(u32 fn, T... a) { const u32 v[sizeof...(a) + 1] = {static_cast<u32>(a)...}; return Call(fn, 0, 0, v, sizeof...(a), 0); }
template <class F> void Jump(u32 at, F* to) { M<u8>(at) = 0xE9; M<u32>(at + 1) = A(to) - at - 5; }
inline void Free(u32 p) { if (p) Cdecl(0xBF6989, p); }

// The exe's own C runtime, in the order of its entry point 0xBFD0DD, without the C++ constructors
inline void StartRuntime() {
    M<u32>(0x109DD84) = 2; M<u32>(0x109DD88) = 2600; M<u32>(0x109DD8C) = 0x501; M<u32>(0x109DD90) = 5; M<u32>(0x109DD94) = 1;   // Windows XP: the plain heap
    if (!Cdecl(0xC119BF, 1)) Die("_heap_init");
    if (!Cdecl(0xC053DC)) Die("_mtinit");
    if (static_cast<int>(Cdecl(0xC0D36C)) < 0) Die("_ioinit");
    Cdecl(M<u32>(0xD693D8), 1);                                            // floating point formatting
    Cdecl(0xC0680F);                                                       // _initp_misc_cfltcvt_tab
    for (u32 p = 0xCE36E8; p < 0xCE3708; p += 4) if (const u32 f = M<u32>(p)) if (Cdecl(f)) Die("C initialiser", f);
}
struct Str { u32 len, ptr; };                                              // the game's string: length + pointer
}  // namespace exehost
