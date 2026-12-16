// xships6ff730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6ff730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6ff730e {
namespace {
// 6FF730
void DummySubmarine_InitAll(DummySubmarine* self) {
    exe::NetEntity_ReadReplicationState(self);
    exe::BombProjectile_SetVisible(self, 1);
    if (!exe::EntityAncestor(self, 1)) return;
    auto* entityAncestor = exe::EntityAncestor(self, 1);
    if (exe::EntityAncestor(entityAncestor, 1)) {
        while (!callVirtual<bool>(entityAncestor, 23, {5})) {
            entityAncestor = exe::EntityAncestor(entityAncestor, 1);
            if (!exe::EntityAncestor(entityAncestor, 1)) break;
        }
    }
    self->field_54 = entityAncestor->field_54;
    self->field_4B8 = callVirtual<s32>(entityAncestor, 75);
    self->field_180 = entityAncestor->field_180;
}

// 6FF800
DummySubmarine* DummySubmarine_Construct(DummySubmarine* self, s32 arg1) {
    exe::Dummy2D_Construct(self, arg1);
    self->field_0 = game::exe::var::rdata::rdata_CFCB48;
    self->field_10 = kTable_DummySubmarine;
    self->field_24 = kTable_DummySubmarine_;
    self->field_170 = kTable_DummySubmarine__;
    self->field_1E4 = kTable_DummySubmarine___;
    self->field_310 = kTable_DummySubmarine____;
    self->field_3E4 = kTable_DummySubmarine_____;
    self->field_4A4 = 0;
    self->field_4A8 = 0;
    self->field_4AC = 0;
    self->field_4B4 = 0;
    self->field_4B0 = 1;
    self->field_4A0.vtable = kTable_FrontEndManager;
    self->field_C4 = 48;
    return self;
}

// 6FF920
void DummySubmarine_DestructBody(DummySubmarine* self) {
    exe::TargetObserver_Destruct(&self->field_4A0);
    exe::Dummy2D_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::DummySubmarine_InitAll), "auto_ships", "DummySubmarine_InitAll", GAME_MEMBER(DummySubmarine_InitAll)},
    {EXE_ROW(fn::launch::makeDummySubmarine), "auto_ships", "DummySubmarine_Construct", GAME_MEMBER(DummySubmarine_Construct)},
    {EXE_ROW(fn::ships::BSP_DummySubmarine_DestructBody), "auto_ships", "DummySubmarine_DestructBody", GAME_MEMBER(DummySubmarine_DestructBody)},
};
extern "C" const x32::Fn k3a_006FF800 = GAME_MEMBER(DummySubmarine_Construct); extern "C" void k3_006FF800(x32::Cpu& c) { k3a_006FF800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
