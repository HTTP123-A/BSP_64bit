// xships74b6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74b6c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships74b6c0e {
namespace {
// 74B6C0
void function_74B6C0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 74BA20
u32 function_74BA20(Object_3* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20) {
    Object_4& local = argumentObject<Object_4>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 76;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 76;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        return exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value3, &local);
    }
    if (value_4 == 0) return value;
    const s32 value_82 = self->field_8;
    const u32 value5 = (value_82 - value_4) / 76;
    const u32 value6 = value5;
    if (arg1 >= value6) return value6;
    const s32 value_42 = self->field_4;
    const s32 value7 = s32(arg1 * 76) + value_42;
    local.field_4 = value_42;
    const u32 result = exe::function_74AED0(self, &local, self, value7, self, value_82);
    return result;
}

// 74BC10
float LandingShip_GetLandingTime(LandingShip* self) {
    return self->field_1210;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_74B6C0), "auto_ships", "function_74B6C0", GAME_STDCALL(function_74B6C0)},
    {EXE_ROW(fn::ships::fn_74BA20), "auto_ships", "function_74BA20", GAME_MEMBER(function_74BA20)},
    {EXE_ROW(fn::ships::LandingShip_GetLandingTime), "auto_ships", "LandingShip_GetLandingTime", GAME_MEMBER(LandingShip_GetLandingTime)},
};
extern "C" const x32::Fn k3a_0074B6C0 = GAME_STDCALL(function_74B6C0); extern "C" void k3_0074B6C0(x32::Cpu& c) { k3a_0074B6C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
