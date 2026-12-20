// xshared6dd9d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared6dd9d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared6dd9d0e {
namespace {
// 6DD9D0
void function_6DD9D0(s32 value, Object_1* object) {
    u32 local[2]{};
    if (object->field_25 == 0) {
        for (;;) {
            exe::function_6DD9D0(value, object->field_8);
            auto* child_4 = object->field_18.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_18;
            exe::function_6DB970(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_25 != 0) break;
            object = child_0;
        }
    }
}

// 6DEAC0
void MarkerManager_Destruct(MarkerManager* self) {
    self->vtable = kTable_MarkerManager;
    while (self->guiHighlights.field_8 != 0) {
        auto* child_4 = self->guiHighlights.field_4.get();
        auto* child_42 = (*child_4).get();
        checked::checkIterator(addressOf(child_42) != addressOf(child_4));
        exe::MarkerManager_RemoveGuiHighlight(self, child_42->field_C);
    }
    while (self->recursiveGuiHighlights.field_8 != 0) {
        auto* child_43 = self->recursiveGuiHighlights.field_4.get();
        auto* child_432 = (*child_43).get();
        checked::checkIterator(addressOf(child_432) != addressOf(child_43));
        exe::MarkerManager_RemoveGuiHighlight(self, child_432->field_C);
    }
    while (self->tintedHighlights.field_8 != 0) {
        auto* child_44 = self->tintedHighlights.field_4.get();
        auto* child_442 = (*child_44).get();
        checked::checkIterator(addressOf(child_442) != addressOf(child_44));
        exe::MarkerManager_RemoveGuiHighlight(self, child_442->field_C);
    }
    auto* child_45 = self->tintedHighlights.field_4.get();
    auto* object = &self->tintedHighlights;
    u32 local[2]{};
    exe::function_6DA090(object, local, object, *child_45, object, child_45);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_46 = self->recursiveGuiHighlights.field_4.get();
    auto* object2 = &self->recursiveGuiHighlights;
    exe::function_6DA090(object2, local, object2, *child_46, object2, child_46);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_47 = self->guiHighlights.field_4.get();
    auto* object3 = &self->guiHighlights;
    exe::function_6DA090(object3, local, object3, *child_47, object3, child_47);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    auto* child_48 = self->positionMarkerGroups.field_4.get();
    auto* object4 = &self->positionMarkerGroups;
    exe::function_6DE300(object4, local, object4, *child_48, object4, child_48);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    auto* child_49 = self->lists.field_4.get();
    auto* object5 = &self->lists;
    exe::function_6DDF00(object5, local, object5, *child_49, object5, child_49);
    exe::free(object5->field_4);
    object5->field_4.address = 0;
    object5->field_8 = 0;
    exe::CallbackOwner_Destroy(self);
}

// 6DFDE0
UnitVehicleBase* function_6DFDE0(Battleship* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -36));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 6DFDF0
UnitVehicleBase* function_6DFDF0(Battleship* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -1836));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 6DFE00
UnitVehicleBase* function_6DFE00(Battleship* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -784));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 6DFE10
UnitVehicleBase* function_6DFE10(Battleship* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -16));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 6DFEF0
Unit* Battleship_Create(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(4492);
    std::memset(new_, 0, 4492u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::Battleship_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 6E0830
SessionMessage* function_6E0830(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6E3CE0
Gun* function_6E3CE0(MBombPlatform* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 6E3CF0
Gun* function_6E3CF0(MBombPlatform* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 6E3D00
Gun* function_6E3D00(MBombPlatform* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 6E3DB0
s32 rack_owner(TurningGunBase* self) {
    return self->field_3BC;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_6DD9D0), "auto_mixed", "function_6DD9D0", GAME_MEMBER(function_6DD9D0)},
    {EXE_ROW(fn::mixed::MarkerManager_Destruct), "auto_mixed", "MarkerManager_Destruct", GAME_MEMBER(MarkerManager_Destruct)},
    {EXE_ROW(fn::mixed::function_6DFDE0), "auto_mixed", "function_6DFDE0", GAME_MEMBER(function_6DFDE0)},
    {EXE_ROW(fn::mixed::function_6DFDF0), "auto_mixed", "function_6DFDF0", GAME_MEMBER(function_6DFDF0)},
    {EXE_ROW(fn::mixed::function_6DFE00), "auto_mixed", "function_6DFE00", GAME_MEMBER(function_6DFE00)},
    {EXE_ROW(fn::mixed::function_6DFE10), "auto_mixed", "function_6DFE10", GAME_MEMBER(function_6DFE10)},
    {EXE_ROW(fn::mixed::Battleship_Create), "auto_mixed", "Battleship_Create", GAME_MEMBER(Battleship_Create)},
    {EXE_ROW(fn::mixed::function_6E0830), "auto_mixed", "function_6E0830", GAME_MEMBER(function_6E0830)},
    {EXE_ROW(fn::mixed::function_6E3CE0), "auto_mixed", "function_6E3CE0", GAME_MEMBER(function_6E3CE0)},
    {EXE_ROW(fn::mixed::function_6E3CF0), "auto_mixed", "function_6E3CF0", GAME_MEMBER(function_6E3CF0)},
    {EXE_ROW(fn::mixed::function_6E3D00), "auto_mixed", "function_6E3D00", GAME_MEMBER(function_6E3D00)},
    {EXE_ROW(fn::mixed::rack_owner), "auto_mixed", "rack_owner", GAME_MEMBER(rack_owner)},
};
extern "C" const x32::Fn k3a_006DD9D0 = GAME_MEMBER(function_6DD9D0); extern "C" void k3_006DD9D0(x32::Cpu& c) { k3a_006DD9D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
