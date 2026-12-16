// xscript6b7ea0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b7ea0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b7ea0e {
namespace {
// 6B7EA0
void LuaMachine_Remove(LuaMachine* self, s32 index) {
    exe::function_A67430(self->state, index);
}

// 6B7EC0
s32 LuaStack_Type(LuaStack* self, s32 arg1) {
    return exe::function_A675A0(self->field_4, arg1);
}

// 6B7EE0
s32 lua_stack_is_nil(BSP* self, s32 index) {
    return (exe::function_A675A0(self->order, index) != 0 ? -1 : 0) + 1;
}

// 6B7F00
bool lua_stack_is_table(BSP* self, s32 index) {
    return exe::function_A675A0(self->order, index) == 5;
}

// 6B7F60
bool LuaStack_IsString(LuaStack* self, s32 index) {
    return exe::function_A675A0(self->field_4, index) == 4;
}

// 6B8020
float LuaStack_ToFloat(LuaStack* self, s32 arg1) {
    return exe::lua_tonumber(self->field_4, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaMachine_Remove), "auto_script", "LuaMachine_Remove", GAME_MEMBER(LuaMachine_Remove)},
    {EXE_ROW(fn::script::BSP_LuaStack_Type), "auto_script", "LuaStack_Type", GAME_MEMBER(LuaStack_Type)},
    {EXE_ROW(fn::script::lua_stack_is_nil), "auto_script", "lua_stack_is_nil", GAME_MEMBER(lua_stack_is_nil)},
    {EXE_ROW(fn::script::lua_stack_is_table), "auto_script", "lua_stack_is_table", GAME_MEMBER(lua_stack_is_table)},
    {EXE_ROW(fn::script::BSP_LuaStack_IsString), "auto_script", "LuaStack_IsString", GAME_MEMBER(LuaStack_IsString)},
    {EXE_ROW(fn::script::BSP_LuaStack_ToFloat), "auto_script", "LuaStack_ToFloat", GAME_MEMBER(LuaStack_ToFloat)},
};
extern "C" const x32::Fn k3a_006B7EA0 = GAME_MEMBER(LuaMachine_Remove); extern "C" void k3_006B7EA0(x32::Cpu& c) { k3a_006B7EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B7EC0 = GAME_MEMBER(LuaStack_Type); extern "C" void k3_006B7EC0(x32::Cpu& c) { k3a_006B7EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B7F60 = GAME_MEMBER(LuaStack_IsString); extern "C" void k3_006B7F60(x32::Cpu& c) { k3a_006B7F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8020 = GAME_MEMBER(LuaStack_ToFloat); extern "C" void k3_006B8020(x32::Cpu& c) { k3a_006B8020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
