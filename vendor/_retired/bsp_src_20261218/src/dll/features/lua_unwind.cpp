// lua_unwind.cpp (L 13/12) - [exefix] lua_unwind (default 1). usn_19_coralus ended itself after 12 minutes (exit 1, 15:42:57).
// The engine keeps a list of its LuaObjects per Lua stack slot (owner W: the global one is game+1A0Ch). A Lua error leaves the running functions by
// longjmp; the exe's functions then run their unwind handlers, which take their LuaObjects out of the list. Our C++ versions have no such handlers
// (e.g. 964790 VehicleClass_GetOrCreate with an unprepared class), so their dead LuaObjects stay in it: a slot that is never empty again is
// never popped, the Lua stack of the game's own level grows by two values per error, slot shifts write into dead stack memory, and at last
// 77B0C0 reads the wrong slot ("attempt to index a nil value" outside a protected call = the game ends).
// Fix at the one place every Lua error arrives: when luaD_rawrunprotected (A68B80) returns an error, every registered object that lies in the
// part of this thread's stack below us, or in the dead part of one of the private stacks of the translated functions (stk_registry.h), is dead and
// is taken out of the list. W+4C4h (highest slot used) is never lowered by the exe, so not here.
#include "../ultra.h"
#include "../../modules/x32common/include/stk_registry.h"
#include <windows.h>
#include <intrin.h>

namespace ultra::luaunwind {
using u32 = uint32_t;
namespace {
constexpr u32 kRun = 0xA68B80, kGame = 0xE188A8, kOwner = 0x1A0C, kMagic = 0x51A7B10C;   // kMagic: LUASLOT_C moved the list to its own block
using RunFn = int(__fastcall*)(u32 L, u32 func, u32 ud);   // ret 4
RunFn g_old;
volatile LONG g_errors, g_dropped, g_private, g_logs;
u32& M(u32 a) { return *reinterpret_cast<u32*>(static_cast<uintptr_t>(a)); }

struct Slot { u32 object[5], count; };
static_assert(sizeof(Slot) == 24);
// takes every object in [low, high) out of the slots; the order inside a slot means nothing (B66DE0 swaps with the last one too)
int Purge(Slot* slots, int n, u32 low, u32 high) {
    int dropped = 0;
    for (int i = 0; i < n; ++i) {
        Slot& s = slots[i];
        if (s.count > 5) continue;   // not a slot list we know
        for (u32 k = s.count; k-- > 0;)
            if (s.object[k] >= low && s.object[k] < high) { s.object[k] = s.object[--s.count]; ++dropped; }
    }
    return dropped;
}

__declspec(noinline) void AfterError(u32 L, int status, u32 here) {
    InterlockedIncrement(&g_errors);
    const u32 game = M(kGame);
    if (!game) return;
    const u32 w = game + kOwner, low = __readfsdword(8);   // NT_TIB StackLimit
    if (!M(w + 4) || here < low || here >= __readfsdword(4)) return;   // not on this thread's own stack: "below us" would mean nothing
    const bool moved = M(w + 0x28) == kMagic;
    Slot* const slots = reinterpret_cast<Slot*>(static_cast<uintptr_t>(moved ? M(w + 0x14) + 0x10 : w + 0x14));
    const int count = moved ? 340 : 50, real = Purge(slots, count, low, here);
    int priv = 0;
    for (int i = 0; i < stkreg::t_list.n; ++i) {
        const stkreg::Stack& s = stkreg::t_list.s[i];
        priv += Purge(slots, count, stkreg::DeadFrom(s, here), s.base + s.size);
    }
    const int n = real + priv;
    if (!n) return;
    InterlockedExchangeAdd(&g_dropped, n);
    InterlockedExchangeAdd(&g_private, priv);
    if (InterlockedIncrement(&g_logs) <= 10) Log("lua_unwind: Lua error %d (state %08X): %d dead script object(s) taken out of the slot list (%d from private stacks)", status, L, n, priv);
}

int __fastcall Run(u32 L, u32 func, u32 ud) {
    const int status = g_old(L, func, ud);
    if (status) AfterError(L, status, static_cast<u32>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress())));
    return status;
}

void Flush() { Log("BSPCHECK lua_errors=%ld lua_dead_objects=%ld lua_dead_private=%ld", g_errors, g_dropped, g_private); }
}  // namespace

void Install() {
    if (!IniInt("exefix", "lua_unwind", 1)) return;
    static const uint8_t kBytes[6] = {0x55, 0x8B, 0xEC, 0x83, 0xEC, 0x50};   // push ebp; mov ebp, esp; sub esp, 50h
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) return;
    memcpy(t, kBytes, 6);
    t[6] = 0xE9;
    const int32_t rel = static_cast<int32_t>(kRun + 6 - (static_cast<u32>(reinterpret_cast<uintptr_t>(t)) + 11));
    memcpy(t + 7, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    g_old = reinterpret_cast<RunFn>(t);
    if (!HookJmp("lua_unwind: luaD_rawrunprotected", kRun, kBytes, sizeof kBytes, reinterpret_cast<const void*>(&Run))) return;
    AddFlush(&Flush);
    Log("lua_unwind: on (CHUA THU)");
}
}  // namespace ultra::luaunwind
