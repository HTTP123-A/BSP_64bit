// xscript7aae50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript7aae50e_calls.h"

namespace game::xscript7aae50e {
namespace {
// 7AAE50
void LuaObject_GetFloatField_7AAE50(LuaObject* self, float* to, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    *to = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject, self));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, 0));
}

// 7AAED0
void LuaObject_GetFloatField_7AAED0(LuaObject* self, float* to, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    LuaObject luaObject{};
    *to = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject2, &luaObject, self));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, 0));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaObject_GetFloatField_007aae50), "auto_script", "LuaObject_GetFloatField_7AAE50", GAME_REGISTERS(LuaObject_GetFloatField_7AAE50)},
    {EXE_ROW(fn::script::BSP_LuaObject_GetFloatField_007aaed0), "auto_script", "LuaObject_GetFloatField_7AAED0", GAME_REGISTERS(LuaObject_GetFloatField_7AAED0)},
};
const bool installed = install(rows);
}  // namespace
}
