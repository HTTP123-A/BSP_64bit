// by hand: fix_network, 15.12.2026; the judge: proven
#include "h6b89f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h6b89f0 {
namespace {
// 6B89F0
s32 LuaMachine_RunChunk(LuaMachine* self, s32 arg1, s32 arg2, s32 arg3, LuaVariantVectorHolder* luaVariantVectorHolder, String* string, s32 arg6) {
    const s32 result = exe::function_A673D0(self->state);
    const s32 result2 = exe::function_A6A160(self->state, arg1, arg2, arg3);
    s32 value{};
    if (result2 == 0 && exe::function_A680E0(self->state, 0, -1, result2) == 0) {
        value = 0;
    }
    else {
        value = 1;
    }
    const s32 result3 = exe::function_A673D0(self->state);
    if (result3 <= result) return value;
    if (value == 0) {
        if (luaVariantVectorHolder) {
            exe::LuaVariantVectorHolder_Reset(luaVariantVectorHolder, self);
            exe::MissionLua_CollectStackResults(luaVariantVectorHolder, result3 - result, arg6);
        }
        exe::function_A673E0(self->state, result);
        return value;
    }
    const s32 state = self->state;
    if (!string) {
        exe::function_A67810(state, -1, 0);
        exe::function_A673E0(self->state, result);
        return value;
    }
    exe::NativeString_AssignCString(string, exe::function_A67810(state, -1, 0));
    exe::function_A673E0(self->state, result);
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_LuaMachine_RunChunk), "auto_script", "LuaMachine_RunChunk", GAME_MEMBER(LuaMachine_RunChunk)},
};
extern "C" const x32::Fn k3a_006B89F0 = GAME_MEMBER(LuaMachine_RunChunk); extern "C" void k3_006B89F0(x32::Cpu& c) { k3a_006B89F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
