// xscript928920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript928920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript928920e {
namespace {
// 928920
void ScriptEntity_Destruct(ScriptEntity* self, s32 extra) {
    self->field_0 = kTable_LuaBinding;
    self->field_10 = kTable_LuaBinding_;
    self->field_24 = kTable_LuaBinding__;
    self->field_170 = kTable_LuaBinding___;
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetNil(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject2), &luaObject, kText_thisTable), &self->field_178)));
    exe::GameEntity_Destruct(self, extra);
}

// ---- functions whose arguments come in registers
void enter_928920(Cpu& c) { enterPrivate(c, 0, [&] { return ScriptEntity_Destruct(incoming<ScriptEntity*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_ScriptEntity_Destruct), "auto_script", "ScriptEntity_Destruct", enter_928920},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00928920 = &::game::xscript928920e::enter_928920; extern "C" void k3_00928920(x32::Cpu& c) { k3a_00928920(c); }   // K3 direct target (batch 6: adapter of this module)
