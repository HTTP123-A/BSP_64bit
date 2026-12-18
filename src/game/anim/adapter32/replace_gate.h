// replace_gate.h (claude2 replace_phys, 09/12/2026): REPLACE mode gate shared by anim_replace.cpp [animdrive],
// ..\..\ballistic\adapter32\bal_replace.cpp [ballistic] and ..\..\flight\b3_rest\adapter\b3_replace.cpp [b3].
// Same scheme as subai / gunbot (MOD\agents\claude2\ai_replace) and lg_flight [flight] replace=1:
//   [module] replace=1      the C++ port does the work and writes what the exe writes; the exe body does not run
//   check_every=N            call 1, N+1, 2N+1 ... of each function runs the existing SHADOW instead (exe + C++ on copies,
//                            compared); 0 = never checked
//   fallback=1               a checked call with a difference sends that function back to the exe for the rest of the process
//   PC24 (CW 007F) / PC53 (CW 027F) of the calling thread pick the core; any other CW -> exe (counted "other cw").
// Live child calls of the replace ports use CallGuest / CallGuestF (shadow_rec.h): ECX, EDX and the stack args are what the
// exe passes (callee_livein.py: none of the callees reads another register), the callee runs exactly once, in exe order.
// Header only, unnamed namespace (one copy per TU). All counters Interlocked, no heap, per call state on the stack.
#pragma once
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstring>

namespace bsprep {
namespace {

enum Path { PATH_EXE = 0, PATH_CHECK = 1, PATH_REPLACE = 2 };

struct RepFn {
    const char* name;
    long every;                          // check_every (0 = no checks)
    volatile long seq;                   // calls that reached the gate with PC24 / PC53
    volatile long rep, rep53;            // done by C++ (rep53: the PC53 part)
    volatile long check, checkDiff, checkCmp;   // checked calls, of these with a difference / really compared
    volatile long exe, other, pre;       // exe ran: after a fallback / other x87 CW / a precondition of the port (x87 room, vtable...)
    volatile long off;                   // 1 = back to the exe for good
};

bool g_fallback = true;

// One call: which path. pc = (fnstcw >> 8) & 3.
inline Path Choose(RepFn& r, int pc) {
    if (r.off) { _InterlockedIncrement(&r.exe); return PATH_EXE; }
    if (pc != 0 && pc != 2) { _InterlockedIncrement(&r.other); return PATH_EXE; }
    const long n = _InterlockedIncrement(&r.seq);
    if (r.every > 0 && (n % r.every) == (1 % r.every)) { _InterlockedIncrement(&r.check); return PATH_CHECK; }
    return PATH_REPLACE;
}
inline void Done(RepFn& r, int pc) {
    _InterlockedIncrement(&r.rep);
    if (pc == 2) _InterlockedIncrement(&r.rep53);
}
inline void Pre(RepFn& r) { _InterlockedIncrement(&r.pre); }
// result of a checked call: compared = the shadow really compared it (not skipped), differ = it reported a difference
inline void Checked(const char* tag, RepFn& r, bool compared, bool differ) {
    if (compared) _InterlockedIncrement(&r.checkCmp);
    if (!differ) return;
    _InterlockedIncrement(&r.checkDiff);
    if (g_fallback && _InterlockedExchange(&r.off, 1) == 0)
        ultra::Log("%s replace %s: a checked call differs from the exe, %s runs the exe for the rest of the process", tag, r.name, r.name);
}
inline void LogRep(const char* tag, const RepFn& r) {
    ultra::Log("%s %s replace: %ld by C++ (pc53 %ld), check %ld compared %ld differ %ld, exe %ld (other cw %ld, precondition %ld)%s",
               tag, r.name, r.rep, r.rep53, r.check, r.checkCmp, r.checkDiff, r.exe + r.other + r.pre, r.other, r.pre,
               r.off ? ", BACK TO THE EXE" : "");
}

// "jmp rel32" at `at` currently to `from` -> to `to` (the shadow Install hooked the entry; replace re-points it).
inline bool Repoint(const char* what, uint32_t at, const void* from, const void* to) {
    uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(at));
    int32_t rel;
    memcpy(&rel, p + 1, 4);
    if (p[0] != 0xE9 || at + 5 + uint32_t(rel) != uint32_t(reinterpret_cast<uintptr_t>(from))) {
        ultra::Log("%s: %08X is not the shadow jmp - replace not installed", what, at);
        return false;
    }
    const int32_t nrel = int32_t(reinterpret_cast<uintptr_t>(to) - (at + 5));
    DWORD old;
    if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy(p + 1, &nrel, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    return true;
}
// dword slot (vtable) currently `from` -> `to`
inline bool RepointSlot(const char* what, uint32_t slot, uint32_t from, uint32_t to) {
    uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(slot));
    if (*p != from) { ultra::Log("%s: slot %08X is %08X, not the shadow entry - replace not installed", what, slot, *p); return false; }
    DWORD old;
    if (!VirtualProtect(p, 4, PAGE_READWRITE, &old)) return false;
    *p = to;
    VirtualProtect(p, 4, old, &old);
    return true;
}

}  // namespace
}  // namespace bsprep
