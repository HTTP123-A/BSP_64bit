// xscript6b8040e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/script/lua_handles.h"
#include "xscript6b8040e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b8040e {
namespace {
// 6B8040
s32 LuaStack_ToIntegerLowWord(LuaStack* self, s32 arg1) {
    return s32(exe::lua_tonumber(self->field_4, arg1));
}

// 6B8060
s32 LuaStack_ToString(LuaStack* self, s32 arg1) {
    return exe::function_A67810(self->field_4, arg1, 0);
}

// 6B80A0
void* LuaStack_ToUserdata(LuaStack* self, s32 arg1) {
    return script::objectAt(pointer<lua_cpp::LuaState>(self->field_4), arg1);      // scripts hold handles
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaStack_ToIntegerLowWord), "auto_script", "LuaStack_ToIntegerLowWord", GAME_MEMBER(LuaStack_ToIntegerLowWord)},
    {EXE_ROW(fn::script::BSP_LuaStack_ToString), "auto_script", "LuaStack_ToString", GAME_MEMBER(LuaStack_ToString)},
    {EXE_ROW(fn::script::BSP_LuaStack_ToUserdata), "auto_script", "LuaStack_ToUserdata", GAME_MEMBER(LuaStack_ToUserdata)},
};
extern "C" const x32::Fn k3a_006B8040 = GAME_MEMBER(LuaStack_ToIntegerLowWord); extern "C" void k3_006B8040(x32::Cpu& c) { k3a_006B8040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8060 = GAME_MEMBER(LuaStack_ToString); extern "C" void k3_006B8060(x32::Cpu& c) { k3a_006B8060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B80A0 = GAME_MEMBER(LuaStack_ToUserdata); extern "C" void k3_006B80A0(x32::Cpu& c) { k3a_006B80A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
