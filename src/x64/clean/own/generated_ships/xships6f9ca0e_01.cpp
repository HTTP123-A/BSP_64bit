// xships6f9ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6f9ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6f9ca0e {
namespace {
// 6F9CA0
void ConvexHullArrays2_Destruct(ConvexHullArrays2* self) {
    const s32 value_14 = self->field_14;
    self->field_0 = kTable_ConvexHullArrays2;
    if (value_14 != 0) exe::free(value_14);
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
}

// 6FBC20
void OwnedPtrWithDefault_Assign(OwnedPtrWithDefault* self, Object_3* object) {
    auto* child_8 = self->field_8.get();
    if (child_8 != object) {
        auto* object2 = &self->field_4;
        if (child_8 != object2 && child_8) callVirtual(child_8, 0, {1});
        if (!object) object = object2;
        self->field_8.address = addressOf(object);
    }
}

// 6FBF00
void ElevatorPlatform_ReadState(ElevatorPlatform* self, s32 arg1, s32 arg2, Object_5* object) {
    SaveReader& saveReader = argumentObject<SaveReader>(1);
    u32 local[2]{};
    Ref<void> local2{};
    local2.address = addressOf(local);
    exe::SaveReader_ReadObserverRef(&saveReader, &self->field_20, 0, kText_cargoEntity);
    callVirtual(saveReader.field_8.get(), 4, {0, kText_cargoRelPos, 5, &self->field_38});
    callVirtual(saveReader.field_8.get(), 4, {0, kText_curFloor, 2, &self->field_18});
    callVirtual(&saveReader, 4, {0, kText_state, 1, &local2});
    self->field_50.address = local2.address;
    exe::ArchiveReaderRef_Destroy(&saveReader);
}

// 6FF6A0
s32 DummySubmarineClass_VSlot28_Finalise(DummySubmarineClass* self, s32 extra, s32 arg1) {
    exe::BulletClass_ResolveLinkedClass(self, extra);
    callVirtual(self->field_DC.get(), 4, {arg1});
    return callVirtual<s32>(self->field_DC.get(), 5);
}

// 6FF6D0
void DummySubmarine_PlaceStepPose(DummySubmarine* self, float x1) {
    exe::BombProjectile_PlaceStepPose(self, x1);
}

// 6FF6E0
void function_6FF6E0(DummySubmarine* self) {
    exe::BombProjectile_CommitStepPose(self);
}

// ---- functions whose arguments come in registers
void enter_6FF6A0(Cpu& c) { enterPrivate(c, 1, [&] { return DummySubmarineClass_VSlot28_Finalise(incoming<DummySubmarineClass*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ConvexHullArrays2_Destruct), "auto_ships", "ConvexHullArrays2_Destruct", GAME_MEMBER(ConvexHullArrays2_Destruct)},
    {EXE_ROW(fn::other::BSP_OwnedPtrWithDefault_Assign_006fbc20), "auto_ships", "OwnedPtrWithDefault_Assign", GAME_MEMBER(OwnedPtrWithDefault_Assign)},
    {EXE_ROW(fn::other::BSP_ElevatorPlatform_ReadState), "auto_ships", "ElevatorPlatform_ReadState", GAME_MEMBER(ElevatorPlatform_ReadState)},
    {s32(game::exe::fn::ships::BSP_DummySubmarineClass_VSlot28_Finalise), "auto_ships", "DummySubmarineClass_VSlot28_Finalise", enter_6FF6A0},
    {EXE_ROW(fn::ships::DummySubmarine_PlaceStepPose), "auto_ships", "DummySubmarine_PlaceStepPose", GAME_MEMBER(DummySubmarine_PlaceStepPose)},
    {EXE_ROW(fn::ships::function_6FF6E0), "auto_ships", "function_6FF6E0", GAME_MEMBER(function_6FF6E0)},
};
extern "C" const x32::Fn k3a_006FBC20 = GAME_MEMBER(OwnedPtrWithDefault_Assign); extern "C" void k3_006FBC20(x32::Cpu& c) { k3a_006FBC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FBF00 = GAME_MEMBER(ElevatorPlatform_ReadState); extern "C" void k3_006FBF00(x32::Cpu& c) { k3a_006FBF00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
