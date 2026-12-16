// xscript888d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript888d20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript888d20e {
namespace {
// 888D20
s32 LuaTable_GetPtrField(LuaTable* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    const s32 toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(self, &luaObject, kText_Ptr));
    exe::LuaObject_Destruct(&luaObject, toUserdata);
    return toUserdata;
}

// 889560
void function_889560(s32 arg1, u32) {
    exe::free(arg1);
}

// 889610
void owned_block_release(s32* self) {
    const s32 value = *self;
    if (value != 0) {
        exe::free(value);
        *self = 0;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaTable_GetPtrField), "auto_script", "LuaTable_GetPtrField", GAME_MEMBER(LuaTable_GetPtrField)},
    {EXE_ROW(fn::script::function_889560), "auto_script", "function_889560", GAME_STDCALL(function_889560)},
    {EXE_ROW(fn::script::owned_block_release), "auto_script", "owned_block_release", GAME_MEMBER(owned_block_release)},
};
extern "C" const x32::Fn k3a_00888D20 = GAME_MEMBER(LuaTable_GetPtrField); extern "C" void k3_00888D20(x32::Cpu& c) { k3a_00888D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
