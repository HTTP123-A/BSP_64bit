// r4session.cpp - start and reset of the renderer's globals (see r4session.h). Compiled WITHOUT r4session.h.
//   SessionStart: once, before any renderer code runs: copy of .r4d as the loader left it, then the renderer's dynamic initialisers.
//   SessionReset: after r4_close (bsp_r4::Close): destructors in reverse order, .r4d copied back, .r4b zeroed, initialisers again
//                 = the state of a freshly loaded renderer, in the same module (no DLL copy, no second load).
// The renderer's destructors do not run at process exit (as before: the DLL was never unloaded, and the device is kept on purpose, r4core.cpp Close).
#define NOMINMAX
#include <windows.h>
#include <cstring>
#include <vector>
typedef void(__cdecl* PVFV)(void);
#pragma section(".r4i$a", read)
#pragma section(".r4i$z", read)
// as the CRT's __xc_a/__xc_z: extern "C" BEFORE __declspec(allocate), and not const. Written the other way round (B10.18 first build) both markers
// went to .rdata/.data, the walk between them ran no initialiser and the first renderer call crashed (null std::unordered_map). renderer/build.py
// checks the place of both markers in the map of tests/r4test.exe.
extern "C" __declspec(allocate(".r4i$a")) PVFV r4_init_first[] = {nullptr};
extern "C" __declspec(allocate(".r4i$z")) PVFV r4_init_last[] = {nullptr};
extern "C" IMAGE_DOS_HEADER __ImageBase;
namespace {
PVFV s_exit[16384]; int s_nexit; bool s_started, s_full; std::vector<unsigned char> s_snap;
bool section(const char* name, unsigned char*& p, size_t& n) {                     // a section of THIS module (boot.exe or bsp_r4.dll)
    auto* b = (unsigned char*)&__ImageBase; auto* nt = (IMAGE_NT_HEADERS*)(b + __ImageBase.e_lfanew); auto* s = IMAGE_FIRST_SECTION(nt);
    for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s) if (!strncmp((const char*)s->Name, name, 8)) { p = b + s->VirtualAddress; n = s->Misc.VirtualSize; return true; }
    p = nullptr; n = 0; return false;
}
int run_inits() { int n = 0; for (PVFV const volatile* f = r4_init_first + 1; f < r4_init_last; ++f) if (PVFV g = *f) { g(); ++n; } return n; }
void run_exits() { while (s_nexit > 0) s_exit[--s_nexit](); }
}
extern "C" int __cdecl r4_atexit(PVFV f) { if (s_nexit >= (int)(sizeof s_exit / sizeof *s_exit)) { s_full = true; return -1; } s_exit[s_nexit++] = f; return 0; }
namespace bsp_r4 {
// number of initialisers run (0 = the markers do not bracket .r4i$m: the renderer must not start); -1 = already started
int SessionStart() {
    if (s_started) return -1; s_started = true; unsigned char* p; size_t n;
    if (section(".r4d", p, n)) s_snap.assign(p, p + n);
    return run_inits();
}
// 0 = done; 1 = not started; 2 = the destructor list overflowed (a reset would leak or double-free: refused); 3 = no initialiser ran
int SessionReset() {
    if (!s_started) return 1; if (s_full) return 2;
    run_exits(); unsigned char* p; size_t n;
    if (section(".r4d", p, n) && n == s_snap.size()) memcpy(p, s_snap.data(), n);
    if (section(".r4b", p, n)) memset(p, 0, n);
    return run_inits() > 0 ? 0 : 3;
}
}
