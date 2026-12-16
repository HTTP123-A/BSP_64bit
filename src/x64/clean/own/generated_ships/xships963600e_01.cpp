// xships963600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships963600e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships963600e {
namespace {
// 963600
// to polish: long
void ShipClass_DestructBase(ShipClass* self) {
    self->table = kTable_ShipClass;
    self->rotorParticle = kTable_ShipClass_;
    auto* referencePointerRange_4 = self->field_7F4.referencePointerRange_4.get();
    auto* object = &self->field_7F4;
    if (referencePointerRange_4) {
        exe::ReferencePointerRange_Release(referencePointerRange_4, object->field_8, object, self);
        exe::free(object->referencePointerRange_4);
    }
    object->referencePointerRange_4.address = 0;
    object->field_8 = 0;
    object->field_C = 0;
    auto* referencePointerRange_42 = self->field_7E4.referencePointerRange_4.get();
    auto* object2 = &self->field_7E4;
    if (referencePointerRange_42) {
        exe::ReferencePointerRange_Release(referencePointerRange_42, object2->field_8, object2, self);
        exe::free(object2->referencePointerRange_4);
    }
    object2->referencePointerRange_4.address = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    const s32 value_7D8 = self->field_7D8;
    if (value_7D8 != 0) exe::free(value_7D8);
    self->field_7D8 = 0;
    self->field_7DC = 0;
    self->field_7E0 = 0;
    exe::function_956150(&self->field_7A4);
    const s32 value_4 = self->field_70C.field_4;
    auto* object3 = &self->field_70C;
    if (value_4 != 0) {
        exe::STL_DestroyRangeRefPtr(value_4, object3->field_8, object3, self);
        exe::free(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    exe::function_9632C0(&self->field_6FC);
    const s32 value_6F0 = self->field_6F0;
    if (value_6F0 != 0) exe::free(value_6F0);
    self->field_6F0 = 0;
    self->field_6F4 = 0;
    self->field_6F8 = 0;
    exe::function_963320(&self->field_6DC);
    const s32 value_42 = self->field_6CC.field_4;
    auto* object4 = &self->field_6CC;
    if (value_42 != 0) {
        exe::function_82C830(value_42, object4->field_8, object4, self);
        exe::free(object4->field_4);
    }
    object4->field_4 = 0;
    object4->field_8 = 0;
    object4->field_C = 0;
    const s32 value_6C0 = self->field_6C0;
    if (value_6C0 != 0) exe::free(value_6C0);
    const s32 global_CE2220 = g_CE2220;
    self->field_6C0 = 0;
    self->field_6C4 = 0;
    self->field_6C8 = 0;
    auto* child_6B0 = self->field_6B0.get();
    if (child_6B0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_6B0, 4)}) == 0) callVirtual(child_6B0, 0);
        self->field_6B0.address = 0;
    }
    auto* child_6AC = self->field_6AC.get();
    if (child_6AC) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_6AC, 4)}) == 0) callVirtual(child_6AC, 0);
        self->field_6AC.address = 0;
    }
    auto* child_6A8 = self->field_6A8.get();
    if (child_6A8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_6A8, 4)}) == 0) callVirtual(child_6A8, 0);
        self->field_6A8.address = 0;
    }
    auto* child_6A4 = self->field_6A4.get();
    if (child_6A4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_6A4, 4)}) == 0) callVirtual(child_6A4, 0);
        self->field_6A4.address = 0;
    }
    auto* podPointerArray = &self->field_690;
    exe::PodPointerArray_Resize(podPointerArray, 0);
    exe::free_BF6989(podPointerArray->data);
    auto* pointsArray = &self->field_684;
    if (pointsArray->field_8 < 0) exe::PointsArray_ReserveCapacity(pointsArray, 0);
    while (pointsArray->field_4 > 0) --pointsArray->field_4;
    pointsArray->field_4 = 0;
    exe::free_BF6989(pointsArray->field_0);
    auto* shipIndexedPointArray = &self->field_678;
    if (shipIndexedPointArray->field_8 < 0) exe::ShipIndexedPointArray_ReserveCapacity(shipIndexedPointArray, 0);
    while (shipIndexedPointArray->field_4 > 0) --shipIndexedPointArray->field_4;
    shipIndexedPointArray->field_4 = 0;
    exe::free_BF6989(shipIndexedPointArray->field_0);
    auto* child_674 = self->field_674.get();
    if (child_674) {
        letGo(child_674);
        self->field_674.address = 0;
    }
    auto* referencePointerRange_43 = self->field_664.referencePointerRange_4.get();
    auto* object5 = &self->field_664;
    if (referencePointerRange_43) {
        exe::ReferencePointerRange_Release(referencePointerRange_43, object5->field_8, object5, self);
        exe::free(object5->referencePointerRange_4);
    }
    object5->referencePointerRange_4.address = 0;
    object5->field_8 = 0;
    object5->field_C = 0;
    auto* child_65C = self->field_65C.get();
    if (child_65C) {
        letGo(child_65C);
        self->field_65C.address = 0;
    }
    auto* pointsArray2 = &self->field_650;
    if (self->field_650.field_8 < 0) exe::PointsArray_ReserveCapacity(pointsArray2, 0);
    while (pointsArray2->field_4 > 0) --pointsArray2->field_4;
    pointsArray2->field_4 = 0;
    exe::free_BF6989(pointsArray2->field_0);
    auto* child_634 = self->field_634.get();
    if (child_634) {
        letGo(child_634);
        self->field_634.address = 0;
    }
    auto* child_630 = self->field_630.get();
    if (child_630) {
        letGo(child_630);
        self->field_630.address = 0;
    }
    auto* child_5AC = self->field_5AC.get();
    if (child_5AC) {
        letGo(child_5AC);
        self->field_5AC.address = 0;
    }
    const s32 value_588 = self->field_588;
    if (value_588 != 0) exe::free(value_588);
    self->field_588 = 0;
    self->field_58C = 0;
    self->field_590 = 0;
    auto* child_55C = self->field_55C.get();
    if (child_55C) {
        letGo(child_55C);
        self->field_55C.address = 0;
    }
    const s32 value_52C = self->field_52C;
    if (value_52C != 0) exe::free(value_52C);
    self->field_52C = 0;
    self->field_530 = 0;
    self->field_534 = 0;
    auto* child_51C = self->field_51C.get();
    if (child_51C) {
        letGo(child_51C);
        self->field_51C.address = 0;
    }
    exe::destroyArray(&self->field_138, 48, 20, kFunction_9560F0);
    exe::VehicleClass_DestructBase(self);
}

// 963B60
s32 function_963B60() {
    return kText_MDestroyer;
}

// 963BE0
s32 CruiserClass_GetName() {
    return kText_MCruiser;
}

// 963C20
VehicleClass* VehicleClass_ConstructLandingShip(VehicleClass* self) {
    exe::ShipClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 963C60
s32 function_963C60() {
    return kText_MLandingShip;
}

// 963C70
bool LandingShipClass_IsSlotC12Clear(VehicleClass* self) {
    return self->field_809 == 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipClass_DestructBase_00963600), "auto_ships", "ShipClass_DestructBase", GAME_MEMBER(ShipClass_DestructBase)},
    {EXE_ROW(fn::ships::function_963B60), "auto_ships", "function_963B60", GAME_STDCALL(function_963B60)},
    {EXE_ROW(fn::ships::CruiserClass_GetName), "auto_ships", "CruiserClass_GetName", GAME_STDCALL(CruiserClass_GetName)},
    {EXE_ROW(fn::ships::VehicleClass_ConstructLandingShip), "auto_ships", "VehicleClass_ConstructLandingShip", GAME_MEMBER(VehicleClass_ConstructLandingShip)},
    {EXE_ROW(fn::ships::function_963C60), "auto_ships", "function_963C60", GAME_STDCALL(function_963C60)},
    {EXE_ROW(fn::ships::LandingShipClass_IsSlotC12Clear), "auto_ships", "LandingShipClass_IsSlotC12Clear", GAME_MEMBER(LandingShipClass_IsSlotC12Clear)},
};
extern "C" const x32::Fn k3a_00963600 = GAME_MEMBER(ShipClass_DestructBase); extern "C" void k3_00963600(x32::Cpu& c) { k3a_00963600(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
