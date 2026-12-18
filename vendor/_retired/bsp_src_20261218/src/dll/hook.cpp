#include "ultra.h"
#include <cstring>
#include "../modules/lift_lab/bsp_lift_lab.h"

namespace ultra {
namespace {
// L 11/12 (coordinator): sites whose exe callers read EAX after the call while the C++ hook returns void (crash class of
// CB8_CAM 0x4142E0). tools/ret_check.py (agents/codex/eax_ret_1211) writes the list; every port is refused here, in one place.
// + (DX11 11/12) sites whose C++ calls an exe function without a register it reads first (crash class of the user's 13:21
// world_geo AV, missing EDX): tools/livein_check.py --sites writes livein_bad.inc; the gate in build.ps1 keeps the list shrinking.
const uintptr_t kRetBad[] = {
#include "features/ret_bad.inc"
#include "features/livein_bad.inc"
};
struct InnerPatch { uintptr_t va, inner; const char* what; bool (*on)(); };
const InnerPatch kInner[] = {
#include "features/inner_patch.inc"
};
// L 12/12 (DX11 design): hand-written hooks on exe functions whose callers rely on edx (sometimes eax) coming back
// unchanged. A C++ hook (MSVC convention) may clobber both -> twin of lifter bug 2. [hook] preserve_regs=1 routes these
// sites through a generated thunk: push kept regs, copy the arguments (ret N -> N/4 dwords; cdecl -> kCdeclCopy dwords),
// call the hook, (cdecl: drop the copy), pop kept regs, ret N. Table: tools/lift_cdecl_args/keepregs_table.py.
struct KeepRegs { uintptr_t va; unsigned keep; unsigned pop; unsigned xmm = 0; };   // keep: 1 eax | 2 edx | 4 ecx (12/12, DX11)
const KeepRegs kKeepRegs[] = {
#include "features/keepregs.inc"
};
// L 12/12 (claude2 job k, tools\xmm_need.py: 20,851 direct call sites): exe callers that keep an xmm value live across these callees (link-time code
// generation, like FIX HARPOON). {va, 0, ret N, xmm mask}. Only the mask's registers are saved; the callee's own results are never in the mask.
const KeepRegs kKeepXmm[] = {
    {0x00428F50u, 0u, 8u, 0x01u}, {0x0078FCF0u, 0u, 4u, 0x04u}, {0x007B9770u, 0u, 0u, 0x0Cu}, {0x0099B940u, 0u, 4u, 0x0Cu}, {0x009B9680u, 0u, 0u, 0x06u},
    {0x009D80C0u, 0u, 4u, 0x08u}, {0x009D8160u, 0u, 4u, 0x08u}, {0x009D8860u, 0u, 8u, 0x06u}, {0x009DD540u, 0u, 12u, 0x08u}, {0x00A85B50u, 0u, 4u, 0x04u},
    {0x00AB6BD0u, 0u, 0u, 0x03u}, {0x00ACF260u, 0u, 16u, 0xF8u}, {0x00C309D0u, 0u, 12u, 0x02u}, {0x00C31060u, 0u, 12u, 0x02u}, {0x00C313A0u, 0u, 12u, 0x02u},
    {0x00C33710u, 0u, 16u, 0x02u}, {0x00C34240u, 0u, 16u, 0x02u}, {0x00C347D0u, 0u, 12u, 0x02u}, {0x00C37860u, 0u, 32u, 0x01u},
};
constexpr unsigned kCdeclCopy = 16;   // dwords copied for a ret-0 hook (no hand hook reads more; caller frame is mapped)
uint8_t* g_thunkArena;
size_t g_thunkUsed;
constexpr size_t kThunkArena = 256 * 1024;
volatile LONG g_keepThunks;
SRWLOCK g_thunkLock = SRWLOCK_INIT;   // installers may hook from more than one thread
const void* MakeKeepThunk(const KeepRegs& k, const void* target) {
    AcquireSRWLockExclusive(&g_thunkLock);
    struct Rel { ~Rel() { ReleaseSRWLockExclusive(&g_thunkLock); } } rel_;
    if (!g_thunkArena) {
        g_thunkArena = static_cast<uint8_t*>(VirtualAlloc(nullptr, kThunkArena, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_thunkArena) return nullptr;
    }
    const unsigned n = k.pop ? k.pop / 4 : kCdeclCopy;
    const size_t need = 3 + n * 7 + 5 + 6 + 3 + 3 + (k.xmm ? 2 * 6 + 2 * 8 * 8 : 0);
    if (g_thunkUsed + need > kThunkArena) return nullptr;
    uint8_t* const t = g_thunkArena + g_thunkUsed;
    uint8_t* p = t;
    unsigned saved = 0;
    if (k.keep & 2) { *p++ = 0x52; saved += 4; }   // push edx
    if (k.keep & 4) { *p++ = 0x51; saved += 4; }   // push ecx
    if (k.keep & 1) { *p++ = 0x50; saved += 4; }   // push eax
    unsigned xmmBytes = 0;
    const auto xmmAll = [&](uint8_t op) {          // movups [esp+off], xmmN (0x11) / movups xmmN, [esp+off] (0x10), off < 128
        unsigned off = 0;
        for (unsigned i = 0; i < 8; ++i)
            if (k.xmm >> i & 1) { *p++ = 0x0F; *p++ = op; *p++ = static_cast<uint8_t>(0x44 | i << 3); *p++ = 0x24; *p++ = static_cast<uint8_t>(off); off += 16; }
    };
    for (unsigned i = 0; i < 8; ++i) xmmBytes += (k.xmm >> i & 1) * 16;
    if (xmmBytes) { *p++ = 0x81; *p++ = 0xEC; memcpy(p, &xmmBytes, 4); p += 4; xmmAll(0x11); saved += xmmBytes; }   // sub esp, N
    const uint32_t disp = saved + 4 * n;           // arg i (1..n) is at [esp + saved + 4i]; each push moves esp by 4
    for (unsigned i = 0; i < n; ++i) { *p++ = 0xFF; *p++ = 0xB4; *p++ = 0x24; memcpy(p, &disp, 4); p += 4; }   // push [esp+disp]
    *p = 0xE8; const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(target) - (reinterpret_cast<uintptr_t>(p) + 5));
    memcpy(p + 1, &rel, 4); p += 5;                // call hook (ecx / eax / edx enter unchanged)
    if (!k.pop) { *p++ = 0x81; *p++ = 0xC4; const uint32_t c = 4 * n; memcpy(p, &c, 4); p += 4; }   // add esp, copy
    if (xmmBytes) { xmmAll(0x10); *p++ = 0x81; *p++ = 0xC4; memcpy(p, &xmmBytes, 4); p += 4; }   // flags are not preserved, as before
    if (k.keep & 1) *p++ = 0x58;                   // pop eax
    if (k.keep & 4) *p++ = 0x59;                   // pop ecx
    if (k.keep & 2) *p++ = 0x5A;                   // pop edx
    if (k.pop) { *p++ = 0xC2; const uint16_t r = static_cast<uint16_t>(k.pop); memcpy(p, &r, 2); p += 2; } else *p++ = 0xC3;
    g_thunkUsed += (static_cast<size_t>(p - t) + 15) & ~size_t(15);
    FlushInstructionCache(GetCurrentProcess(), t, static_cast<size_t>(p - t));
    InterlockedIncrement(&g_keepThunks);
    return t;
}
// [gui_cpp] (stage14_menu_1412): who put the jump at an address and where it led then, so that only the jump of the translated module is taken over.
struct Owner { uintptr_t va, target; char name[40]; };
Owner g_owner[8192];
volatile LONG g_owners;
SRWLOCK g_ownerLock = SRWLOCK_INIT;
void NoteOwner(uintptr_t at, const char* name, const void* target) {
    AcquireSRWLockExclusive(&g_ownerLock);
    LONG i = 0;
    while (i < g_owners && g_owner[i].va != at) ++i;
    if (i < static_cast<LONG>(_countof(g_owner))) {
        g_owner[i].va = at;
        g_owner[i].target = reinterpret_cast<uintptr_t>(target);
        strncpy_s(g_owner[i].name, name ? name : "", _TRUNCATE);
        if (i == g_owners) g_owners = i + 1;
    }
    ReleaseSRWLockExclusive(&g_ownerLock);
}
}  // namespace
const char* HookOwner(uintptr_t at, uintptr_t* target) {
    AcquireSRWLockShared(&g_ownerLock);
    const char* r = nullptr;
    for (LONG i = 0; i < g_owners; ++i)
        if (g_owner[i].va == at) { r = g_owner[i].name; *target = g_owner[i].target; break; }
    ReleaseSRWLockShared(&g_ownerLock);
    return r;
}
// target behind a thunk that keeps these registers (keep: 1 eax | 2 edx | 4 ecx; xmm mask) for a function with ret `pop`; nullptr = no room
const void* HookKeepThunk(uintptr_t at, unsigned keep, unsigned pop, unsigned xmm, const void* target) {
    return keep || xmm ? MakeKeepThunk(KeepRegs{at, keep, pop, xmm}, target) : target;
}
bool HookJmp(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target) {
    return HookJmpCounted(name, at, orig, len, target, nullptr);
}
static bool InstallJump(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long* counter, bool exactLeaf, bool b8Entry = false, bool eaxHandled = false, bool innerHandled = false) {
    auto* p = reinterpret_cast<uint8_t*>(at);
    const ::liftlab::B8Row* const b8 = ::liftlab::B8(at);   // big8 13/12: this address belongs to a [lift_lab] b8_* switch that is on
    if (b8 && !b8->module && !b8Entry) { Log("%s: %08X left to its b8 version", name, at); return false; }
    for (uintptr_t bad : kRetBad)
        if (bad == at && !b8 && !eaxHandled && !::liftlab::Force(at)) { Log("%s: %08X refused - ret_bad.inc / livein_bad.inc (void hook read as EAX, or a missing live-in register)", name, at); return false; }
    for (const InnerPatch& x : kInner)
        if (x.va == at && !b8 && !innerHandled && x.on()) { Log("%s: %08X refused - our own patch at %08X inside it (%s) would be lost (inner_patch.inc)", name, at, x.inner, x.what); return false; }
    if (len < 5) { Log("%s: hook needs >= 5 bytes", name); return false; }
    if (memcmp(p, orig, len) != 0) {
        Log("%s: bytes at %08X are not the original (asm patch installed?) - C++ version NOT installed", name, at);
        return false;
    }
    static const int preserve = IniInt("hook", "preserve_regs", 0);
    if (b8 ? b8->keep != 0 : preserve && !exactLeaf) {
        KeepRegs k{};
        bool found = false;
        if (b8) { k = KeepRegs{at, b8->keep, b8->pop, 0xFFu}; found = true; }
        else for (const KeepRegs& x : kKeepRegs) if (x.va == at) { k = x; found = true; break; }
        if (!b8) for (const KeepRegs& x : kKeepXmm) if (x.va == at) {
            if (found && k.pop != x.pop) { Log("%s: %08X keep tables disagree on ret N (%u / %u) - hook NOT installed", name, at, k.pop, x.pop); return false; }
            const unsigned gpr = k.keep;
            k = x; k.keep = gpr; found = true;
            break;
        }
        if (found) {
            const void* th = MakeKeepThunk(k, target);
            if (!th) { Log("%s: %08X keep-regs thunk FAILED (arena) - hook NOT installed", name, at); return false; }
            Log("%s: %08X keeps%s%s%s xmm mask %02X across the C++ hook -> thunk %08X (ret %u)", name, at, (k.keep & 1) ? " eax" : "",
                (k.keep & 4) ? " ecx" : "", (k.keep & 2) ? " edx" : "", k.xmm, reinterpret_cast<uintptr_t>(th), k.pop);
            target = th;
        }
    }
    DWORD old;
    if (!VirtualProtect(p, len, PAGE_EXECUTE_READWRITE, &old)) { Log("%s: VirtualProtect failed %lu", name, GetLastError()); return false; }
    p[0] = 0xE9;
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(target) - (at + 5));
    memcpy(p + 1, &rel, 4);
    for (size_t i = 5; i < len; ++i) p[i] = 0x90;
    VirtualProtect(p, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, len);
    NoteOwner(at, name, target);
    RegisterCalls(nullptr, at, name, counter);
    Log("%s: hooked %08X -> %08X", name, at, reinterpret_cast<uintptr_t>(target));
    return true;
}
bool HookJmpCounted(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long* counter) {
    if (leaves::Owns(at)) return false;
    return InstallJump(name, at, orig, len, target, counter, false);
}

bool HookB8(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long* counter) {
    if (leaves::Owns(at)) return false;
    return InstallJump(name, at, orig, len, target, counter, false, true);
}

bool HookExactLeaf(uintptr_t va, const uint8_t* original, const void* target) {
    return InstallJump("leaves", va, original, 5, target, nullptr, true);
}

// [last46] (claude2 last46_1312, 13/12): plain C++ body behind a direct jump, no keep-registers thunk (the body keeps what the exe keeps, proven
// offline). eaxHandled: the body gives back the EAX callers read (ret_bad.inc rows 414DB0 / B6DA70), so that refusal does not apply.
// innerHandled: the body calls whatever our inner patch put there (B46A70 reads the CALL targets at B47611 / B47629 at run time), so inner_patch.inc does not apply either.
bool HookLast46(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, bool eaxHandled, bool innerHandled) {
    if (leaves::Owns(at)) return false;
    return InstallJump(name, at, orig, len, target, nullptr, true, false, eaxHandled, innerHandled);
}

// [fast_leaves] (claude3 modern_algos_1312 p5, 13/12): is there a 5-byte jump of ours at `at` (into this DLL or a keep-registers thunk)? *target = where to.
bool HookIsOurs(uintptr_t at, uintptr_t* target) {
    const auto* p = reinterpret_cast<const uint8_t*>(at);
    if (*p != 0xE9) return false;
    int32_t rel;
    memcpy(&rel, p + 1, 4);
    const uintptr_t to = at + 5 + static_cast<uintptr_t>(rel);
    HMODULE self = nullptr, owner = nullptr;
    constexpr DWORD how = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
    GetModuleHandleExW(how, reinterpret_cast<LPCWSTR>(&HookIsOurs), &self);
    const uintptr_t arena = reinterpret_cast<uintptr_t>(g_thunkArena);
    const bool thunk = arena && to - arena < kThunkArena;
    if (!thunk && (!GetModuleHandleExW(how, reinterpret_cast<LPCWSTR>(to), &owner) || owner != self)) return false;
    *target = to;
    return true;
}
// points an existing jump of ours (checked with HookIsOurs) somewhere else; the call list counts with `counter` from now on
bool HookRetarget(const char* name, uintptr_t at, const void* target, volatile long* counter) {
    auto* p = reinterpret_cast<uint8_t*>(at);
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(target) - (at + 5));
    DWORD old;
    if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("%s: VirtualProtect failed %lu", name, GetLastError()); return false; }
    memcpy(p + 1, &rel, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    NoteOwner(at, name, target);
    RegisterCalls(nullptr, at, name, counter);
    Log("%s: hook %08X retargeted -> %08X", name, at, reinterpret_cast<uintptr_t>(target));
    return true;
}

}  // namespace ultra
