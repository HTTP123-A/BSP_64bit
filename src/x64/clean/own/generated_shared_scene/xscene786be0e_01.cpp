// xscene786be0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene786be0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout786be0e {
namespace {
// 7B3200
NetPath* NetPath_Construct(NetPath* self, s32 arg1) {
    exe::UnitOwnerEntity_Construct(self, arg1);
    self->field_318 = 0;
    self->field_31C = 0;
    self->field_320 = 0;
    self->field_330 = 0;
    self->field_310 = kText_x;
    self->netPath_324.address = addressOf(self);
    self->field_32C = 0.0f;
    self->field_328 = 1;
    self->field_0 = kText_P4;
    self->field_10 = kTable_NetPath;
    self->field_24 = kTable_NetPath_;
    self->field_170 = kTable_NetPath__;
    self->field_1E4 = kTable_NetPath___;
    self->field_310 = kTable_NetPath____;
    self->field_C4 = 73;
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NetPath_Construct), "auto_shared_scene", "NetPath_Construct", GAME_MEMBER(NetPath_Construct)},
};
extern "C" const x32::Fn k3a_007B3200 = GAME_MEMBER(NetPath_Construct); extern "C" void k3_007B3200(x32::Cpu& c) { k3a_007B3200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
