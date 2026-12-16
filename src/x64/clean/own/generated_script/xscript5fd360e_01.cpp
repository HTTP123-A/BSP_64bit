// xscript5fd360e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript5fd360e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript5fd360e {
namespace {
// 5FD360
void HudPauseScreen_RunLuaCommand(s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        const s32 value = arg2 != 0 ? arg2 : s32(game::exe::var::data::data_E19684);
        s32 value2{};
        s32 value3{};
        if (exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, value, 0, 0, 2) == 0) {
            value3 = arg2 != 0 ? arg2 : s32(game::exe::var::data::data_E19684);
            value2 = kText_s_lua_parancs_vegrehajtva_az_ingame_paus;
        }
        else {
            value3 = arg2 != 0 ? arg2 : s32(game::exe::var::data::data_E19684);
            value2 = kText_Nem_sikerult_vegrehajtani_a_s_lua_paranc;
        }
        exe::function_4254B0(value3, value2, value3);
    }
    if (arg2 != 0) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, arg2, arg1 + 1, 1);
    }
}

// 6057E0
float ResponseCurve_Evaluate(ResponseCurve* self, float x1) {
    const s32 value = !(0.0f > x1) ? x1 > 0.0f : -1;
    const float x = float(value);
    if (!(x1 > 0.0f)) x1 = -0.0f - x1;
    const float interpolateClamped = exe::Math_InterpolateClamped(self->field_0, 0, self->field_4, 1.0f, x1);
    const float x2 = interpolateClamped * x;
    const float x_8 = self->field_8;
    return x2 * (1.0f - x_8) + interpolateClamped * x2 * x_8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_HudPauseScreen_RunLuaCommand), "auto_script", "HudPauseScreen_RunLuaCommand", GAME_STDCALL(HudPauseScreen_RunLuaCommand)},
    {EXE_ROW(fn::script::BSP_ResponseCurve_Evaluate), "auto_script", "ResponseCurve_Evaluate", GAME_MEMBER(ResponseCurve_Evaluate)},
};
extern "C" const x32::Fn k3a_005FD360 = GAME_STDCALL(HudPauseScreen_RunLuaCommand); extern "C" void k3_005FD360(x32::Cpu& c) { k3a_005FD360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006057E0 = GAME_MEMBER(ResponseCurve_Evaluate); extern "C" void k3_006057E0(x32::Cpu& c) { k3a_006057E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
