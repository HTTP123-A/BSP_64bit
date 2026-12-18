// SAFEPOS (08/12, session L): the Lua binding GetPosition (BSP_LuaBinding_GetPosition 0x8A7B00, decompile repo
// config/names/008A0000) faults on an entity the engine has already freed (C0000005 at 0x8A7C24: laptop 07:24, 07:53, 08:17,
// 11:23, 11:30, 12:01 - mid-mission after a Kill and at mission exit; pcall does not catch an access violation).
// The binding's luaL_Reg entry {"GetPosition", 0x8A7B00} sits in .data at 0xE0BB80 (exe scan 08/12: the only reference to
// 0x8A7B00). Its function pointer (0xE0BB84) is swapped before any Lua state registers it: the original runs inside __try;
// on a fault the Lua stack goes back to its height at entry and GetPosition returns nil (scripts then see a Lua error that their
// pcall catches, as for any other bad argument). Every fault is counted, the first 20 are logged.
//   [safepos]
//   enabled=1
#include "ultra.h"
#include "lua51.h"

namespace ultra::safepos {
namespace {
constexpr uintptr_t kRegGetPosName = 0xE0BB80, kRegGetPosFunc = 0xE0BB84;   // luaL_Reg {name, func} in .data
constexpr uintptr_t kGetPosOrig = 0x8A7B00;
const auto Orig = reinterpret_cast<lua::CFunction>(kGetPosOrig);
volatile long g_faults;

int Guarded(lua::State* L, unsigned& code) {
    __try {
        return Orig(L);
    } __except (code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
}

int __fastcall SafeGetPosition(lua::State* L) {
    const int top = lua::gettop(L);
    unsigned code = 0;
    const int n = Guarded(L, code);
    if (n >= 0) return n;
    const long k = InterlockedIncrement(&g_faults);
    if (k <= 20 || (k & 1023) == 0) Log("safepos: GetPosition fault #%ld (code %08X) - nil returned", k, code);
    lua::settop(L, top);
    lua::pushnil(L);
    return 1;
}
}  // namespace

long Faults() { return g_faults; }

void Install() {
    const auto* name = *reinterpret_cast<const char* const*>(kRegGetPosName);
    auto* fn = reinterpret_cast<uintptr_t*>(kRegGetPosFunc);
    if (!Ptr(name) || lstrcmpA(name, "GetPosition") != 0 || *fn != kGetPosOrig) {
        Log("safepos: luaL_Reg at %08X is not {GetPosition, %08X} - not installed", kRegGetPosName, kGetPosOrig);
        return;
    }
    DWORD old;
    if (!VirtualProtect(fn, 4, PAGE_READWRITE, &old)) { Log("safepos: VirtualProtect failed %lu - not installed", GetLastError()); return; }
    *fn = reinterpret_cast<uintptr_t>(&SafeGetPosition);
    VirtualProtect(fn, 4, old, &old);
    Log("safepos: GetPosition guarded (a fault on a freed entity returns nil)");
}
}  // namespace ultra::safepos
