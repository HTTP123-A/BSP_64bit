// xscript6b8190e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b8190e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b8190e {
namespace {
// 6B8190
void LuaInstance_PushGlobalTableIfNil(LuaInstance* self, s32 arg1) {
    exe::function_A67A50(self->field_4, arg1);
    exe::function_A67C20(self->field_4, -10002);
    const s32 result = exe::function_A675A0(self->field_4, -1);
    if (result != 0) return;
    exe::function_A673E0(self->field_4, result - 2, result);
    exe::function_A67A50(self->field_4, arg1);
    exe::function_A67D10(self->field_4, 0, 0);
    exe::function_A67E10(self->field_4, -10002);
    exe::function_A67A50(self->field_4, arg1);
    exe::function_A67C20(self->field_4, -10002);
}

// 6B8210
void LuaInstance_PopTable(LuaInstance* self) {
    auto* child_4 = self->field_4.get();
    child_4->field_8 -= 16;
}

// 6B8260
void LuaTable_SetStringNumber(LuaTable* self, s32 arg1, float x2) {
    exe::function_A67A50(self->field_4, arg1);
    exe::function_A679D0(self->field_4, lowWord(x2), highWord(x2));
    exe::function_A67E10(self->field_4, -3);
}

// 6B82A0
void LuaTable_SetNumberNumber(LuaTable* self, float key, float value) {
    exe::function_A679D0(self->field_4, lowWord(key), highWord(key));
    exe::function_A679D0(self->field_4, lowWord(value), highWord(value));
    exe::function_A67E10(self->field_4, -3);
}

// 6B8320
void LuaTable_SetNumberString(LuaTable* self, float x1, s32 arg2) {
    exe::function_A679D0(self->field_4, lowWord(x1), highWord(x1));
    exe::function_A67A50(self->field_4, arg2);
    exe::function_A67E10(self->field_4, -3);
}

// 6B8360
void LuaTable_SetStringString(LuaTable* self, s32 arg1, s32 arg2) {
    exe::function_A67A50(self->field_4, arg1);
    exe::function_A67A50(self->field_4, arg2);
    exe::function_A67E10(self->field_4, -3);
}

// 6B8390
void LuaInstance_SetFieldNil(LuaInstance* self, s32 arg1) {
    exe::function_A67A50(self->field_4, arg1);
    exe::function_A679C0(self->field_4);
    exe::function_A67E10(self->field_4, -3);
}

// 6B8460
void LuaMachine_GetGlobal(LuaMachine* self, s32 arg1) {
    auto* state = self->state.get();
    const s32 index2adr = exe::index2adr(state, -10002);
    Object_5 local{};
    local.field_0 = exe::function_A6FD10(state, arg1, s32(std::strlen(as<char>(pointer<void>(arg1)))));
    const s32 value_8 = state->field_8;
    local.field_8 = 4;
    exe::luaV_gettable(state, index2adr, &local, value_8);
    state->field_8 += 16;
}

// 6B84B0
void LuaMachine_CreateTable(LuaMachine* self) {
    exe::function_A67D10(self->state, 0, 0);
}

// 6B84D0
void LuaInstance_SetTable(LuaInstance* self, s32 arg1) {
    exe::function_A67E10(self->field_4, arg1);
}

// 6B8530
void LuaMachine_ProtectedCall(LuaMachine* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_A680E0(self->state, arg1, arg2, arg3);
}

// 6B85B0
s32 LuaStack_Next(LuaStack* self, s32 index) {
    return exe::lua_next(self->field_4, index);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaInstance_PushGlobalTableIfNil), "auto_script", "LuaInstance_PushGlobalTableIfNil", GAME_MEMBER(LuaInstance_PushGlobalTableIfNil)},
    {EXE_ROW(fn::script::BSP_LuaInstance_PopTable), "auto_script", "LuaInstance_PopTable", GAME_MEMBER(LuaInstance_PopTable)},
    {EXE_ROW(fn::script::LuaTable_SetStringNumber), "auto_script", "LuaTable_SetStringNumber", GAME_MEMBER(LuaTable_SetStringNumber)},
    {EXE_ROW(fn::script::LuaTable_SetNumberNumber), "auto_script", "LuaTable_SetNumberNumber", GAME_MEMBER(LuaTable_SetNumberNumber)},
    {EXE_ROW(fn::script::LuaTable_SetNumberString), "auto_script", "LuaTable_SetNumberString", GAME_MEMBER(LuaTable_SetNumberString)},
    {EXE_ROW(fn::script::LuaTable_SetStringString), "auto_script", "LuaTable_SetStringString", GAME_MEMBER(LuaTable_SetStringString)},
    {EXE_ROW(fn::script::LuaInstance_SetFieldNil), "auto_script", "LuaInstance_SetFieldNil", GAME_MEMBER(LuaInstance_SetFieldNil)},
    {EXE_ROW(fn::script::BSP_LuaMachine_GetGlobal), "auto_script", "LuaMachine_GetGlobal", GAME_MEMBER(LuaMachine_GetGlobal)},
    {EXE_ROW(fn::script::BSP_LuaMachine_CreateTable), "auto_script", "LuaMachine_CreateTable", GAME_MEMBER(LuaMachine_CreateTable)},
    {EXE_ROW(fn::script::LuaInstance_SetTable), "auto_script", "LuaInstance_SetTable", GAME_MEMBER(LuaInstance_SetTable)},
    {EXE_ROW(fn::script::BSP_LuaMachine_ProtectedCall), "auto_script", "LuaMachine_ProtectedCall", GAME_MEMBER(LuaMachine_ProtectedCall)},
    {EXE_ROW(fn::script::BSP_LuaStack_Next), "auto_script", "LuaStack_Next", GAME_MEMBER(LuaStack_Next)},
};
extern "C" const x32::Fn k3a_006B8190 = GAME_MEMBER(LuaInstance_PushGlobalTableIfNil); extern "C" void k3_006B8190(x32::Cpu& c) { k3a_006B8190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8210 = GAME_MEMBER(LuaInstance_PopTable); extern "C" void k3_006B8210(x32::Cpu& c) { k3a_006B8210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8460 = GAME_MEMBER(LuaMachine_GetGlobal); extern "C" void k3_006B8460(x32::Cpu& c) { k3a_006B8460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B84B0 = GAME_MEMBER(LuaMachine_CreateTable); extern "C" void k3_006B84B0(x32::Cpu& c) { k3a_006B84B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8530 = GAME_MEMBER(LuaMachine_ProtectedCall); extern "C" void k3_006B8530(x32::Cpu& c) { k3a_006B8530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B85B0 = GAME_MEMBER(LuaStack_Next); extern "C" void k3_006B85B0(x32::Cpu& c) { k3a_006B85B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
