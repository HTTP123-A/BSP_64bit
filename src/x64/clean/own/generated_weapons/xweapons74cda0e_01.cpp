// xweapons74cda0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons74cda0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons74cda0e {
namespace {
// 74CDA0
s32 LandVehicle_GunHolder(LandVehicle* self) {
    return self->field_738;
}

// 7BDCB0
FiringGunRegistry* FiringGunRegistry_Construct(FiringGunRegistry* self) {
    self->field_0 = kTable_FiringGunRegistry;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 7FB990
void Profile_FlushPendingUnlocks(Profile* self) {
    auto* child_0 = self->field_7C.field_4->field_0.get();
    auto* object = &self->field_7C;
    RawStringTree rawStringTree{};
    rawStringTree.field_4.address = addressOf(child_0);
    rawStringTree.field_0.address = addressOf(object);
    u32 local[3]{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(rawStringTree.field_0.address, addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(rawStringTree.field_0.address, addressOf(child_0));
        exe::STL_NativeStringSetCI_Insert(&self->field_70, local, advance(child_0, 12));
        exe::RawStringTree_Increment(&rawStringTree);
        child_0 = rawStringTree.field_4.get();
    }
    exe::NativeStringSet_EraseSubtree(object, object->field_4->field_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    object->field_8 = 0;
    child_43->field_0.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    child_44->field_8.address = addressOf(child_44);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::LandVehicle_GunHolder), "auto_weapons", "LandVehicle_GunHolder", GAME_MEMBER(LandVehicle_GunHolder)},
    {EXE_ROW(fn::weapons::FiringGunRegistry_Construct), "auto_weapons", "FiringGunRegistry_Construct", GAME_MEMBER(FiringGunRegistry_Construct)},
    {EXE_ROW(fn::weapons::BSP_Profile_FlushPendingUnlocks), "auto_weapons", "Profile_FlushPendingUnlocks", GAME_MEMBER(Profile_FlushPendingUnlocks)},
};
extern "C" const x32::Fn k3a_007FB990 = GAME_MEMBER(Profile_FlushPendingUnlocks); extern "C" void k3_007FB990(x32::Cpu& c) { k3a_007FB990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
