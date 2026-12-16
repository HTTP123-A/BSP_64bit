// xscriptb65e20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb65e20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb65e20e {
namespace {
// B65E20
void LuaStateOwner_ConstructBorrowedWithDoFile(LuaStateOwner* self, s32 arg1) {
    self->ownsState = 0;
    self->state = arg1;
    exe::function_A67B20(arg1, kFunction_LuaStateOwner_DoFileCallback, 0);
    exe::function_A67E40(self->state, -10002, kText_DoFile);
}

// B65E80
void LuaStateOwner_Close(LuaStateOwner* self) {
    const s32 state = self->state;
    if (state != 0 && self->ownsState != 0) exe::lua_close(state);
    self->state = 0;
}

// B65EC0
void LuaStateOwner_DoBuffer(LuaStateOwner* self, s32 arg1, s32 arg2) {
    exe::function_A6A160(self->state, arg1, arg2, kText_DoBuffer);
    exe::function_A68090(self->state, 0, -1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaStateOwner_ConstructBorrowedWithDoFile), "auto_script", "LuaStateOwner_ConstructBorrowedWithDoFile", GAME_MEMBER(LuaStateOwner_ConstructBorrowedWithDoFile)},
    {EXE_ROW(fn::mission::closeScripts), "auto_script", "LuaStateOwner_Close", GAME_MEMBER(LuaStateOwner_Close)},
    {EXE_ROW(fn::script::BSP_LuaStateOwner_DoBuffer), "auto_script", "LuaStateOwner_DoBuffer", GAME_MEMBER(LuaStateOwner_DoBuffer)},
};
extern "C" const x32::Fn k3a_00B65E20 = GAME_MEMBER(LuaStateOwner_ConstructBorrowedWithDoFile); extern "C" void k3_00B65E20(x32::Cpu& c) { k3a_00B65E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B65E80 = GAME_MEMBER(LuaStateOwner_Close); extern "C" void k3_00B65E80(x32::Cpu& c) { k3a_00B65E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B65EC0 = GAME_MEMBER(LuaStateOwner_DoBuffer); extern "C" void k3_00B65EC0(x32::Cpu& c) { k3a_00B65EC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
