// xscriptb65f50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb65f50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb65f50e {
namespace {
// B65F50
LuaObject* LuaObject_Construct(LuaObject* self) {
    self->words = 0;
    self->kind = 0;
    self->index = -1;
    self->tracked = 0;
    return self;
}

// B65F70
bool LuaObject_IsBound(LuaObject* self) {
    return self->kind != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::luaObject::construct), "auto_script", "LuaObject_Construct", GAME_MEMBER(LuaObject_Construct)},
    {EXE_ROW(fn::script::LuaObject_IsBound), "auto_script", "LuaObject_IsBound", GAME_MEMBER(LuaObject_IsBound)},
};
extern "C" const x32::Fn k3a_00B65F50 = GAME_MEMBER(LuaObject_Construct); extern "C" void k3_00B65F50(x32::Cpu& c) { k3a_00B65F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
