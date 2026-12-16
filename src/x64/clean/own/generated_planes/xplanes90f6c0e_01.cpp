// xplanes90f6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes90f6c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xplanes90f6c0e {
namespace {
// 90F6C0
void MissionScoring_PlaneAchievement(MissionScoring* self, Object_3* plane, s32 kind) {
    Object_5& local = argumentObject<Object_5>(1);
    auto* child_0 = local.field_0.get();
    const u32 value_1AC = child_0->field_1AC;
    if (value_1AC > 7u) return;
    const s32 value_4 = local.field_4;
    if (value_4 == 0) {
        local.field_0.address = child_0->field_174;
        *exe::STL_Map_U16Int_Subscript(&self->items_1B4[s32(value_1AC)], &local) = value_1AC;
    }
    local.field_0.address = child_0->field_174;
    auto* out_of_range_std = &self->items_1B4[s32(value_1AC)];
    String string{};
    exe::STL_Tree_Find(out_of_range_std, &string, &local);
    if (value_4 == 4) {
        const s32 length2 = string.length;
        auto* child_4 = out_of_range_std->field_4.get();
        auto* characters = string.characters.get();
        if (characters != child_4) exe::function_58A3A0(out_of_range_std, &string, length2, characters);
        return;
    }
    String string2{};
    s32 length3{};
    char* characters2{};
    if (value_4 == 1) {
        auto* child_42 = out_of_range_std->field_4.get();
        if (string.characters.get() == child_42) return;
        exe::NativeString_Assign(&string, kText_SA_IM);
        exe::MissionScoring_GrantAward(self, value_1AC, &string, 1, 0);
        characters2 = string.characters.get();
        if (!characters2) return;
        length3 = string.length;
    }
    else {
        if (value_4 != 3) return;
        exe::NativeString_Assign(&string2, kText_SA_OC);
        exe::MissionScoring_GrantAward(self, value_1AC, &string2, 1, 0);
        characters2 = string2.characters.get();
        if (!characters2) return;
        length3 = string2.length;
    }
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(length3 + 1);
    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, sizedStoragePool, 1);
}

// 927C90
bool UnitRoleWordIsPlayerOrOpen(BSP* self, s32 arg1) {
    const s32 value_188 = self->items_188[arg1];
    s32 value = 0;
    for (;;) {
        if (value_188 == 9 || value_188 == value) return true;
        ++value;
        if (value >= 8) return false;
    }
}

// 927E50
void UnitReassignRoles(Landscape* self, u32 a, s32 b, s32 c) {
    auto* object = &self->field_188;
    u32 value = 1u;
    s32 value2 = 9;
    struct { SessionMessage part; u8 rest[45]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    for (;;) {
        if (a & value && object->field_0 == b) {
            object->field_0 = c;
            if (callVirtual<bool>(self, 23 /* IsKindOf */, {2})) {
                const s32 value_24 = object->field_24;
                if (value_24 != 8 && object->field_0 == 8) {
                    exe::Session_RouteMessage(self, exe::SessionMessage_ROLEOWNER_Construct(&sessionMessage, value, value_24, 0, 0), 0, 0);
                    sessionMessage.vtable = kTable_SessionMessageRoot;
                }
            }
        }
        object = advance(object, 4);
        value *= 2;
        const s32 value3 = value2 - 1;
        if (value2 == 1) {
            exe::Observer_NotifySlot0C(self, value3 + 5, value3);
            return;
        }
        value2 = value3;
    }
}

// 951AA0
VehicleClass* VehicleClass_ConstructReconPlane(VehicleClass* self) {
    exe::plane_class_construct_base(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 951AE0
s32 MReconPlane_GetTypeName() {
    return kText_MReconPlane;
}

// 951B30
s32 MPlaneFighter_GetTypeName() {
    return kText_MPlaneFighter;
}

// 951F20
bool VehicleClass_DeriveConstantsDefault() {
    return exe::ReturnByteOne();
}

// 951F40
void Plane_SetElevatorAttachment(Plane* self, s32 arg1) {
    if (self->sceneNode_4A4) {
        auto* unitPartInstance_360 = self->unitPartInstance_360.get();
        float x{};
        if (u8(arg1) == 0) {
            exe::UnitPartInstance_DetachSpatialNode(unitPartInstance_360);
            x = 0.0f;
        }
        else {
            exe::UnitPartInstance_AttachSpatialNode(unitPartInstance_360);
            x = 1.0f;
        }
        exe::SceneNode_SetVisibilityFactor(self->sceneNode_4A4, x, 0);
    }
}

// 9536B0
s32 ReconPlaneClass_IsKindOf(s32 arg1) {
    if (arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 9536E0
VehicleClass* VehicleClass_ConstructSmallReconPlane(VehicleClass* self) {
    exe::plane_class_construct_base(self);
    self->vtable = kTable_VehicleClass__;
    self->field_6C = kTable_VehicleClass___;
    return self;
}

// 953720
s32 SmallReconPlaneClass_GetClassName() {
    return kText_MSmallReconPlane;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::achievement), "auto_planes", "MissionScoring_PlaneAchievement", GAME_MEMBER(MissionScoring_PlaneAchievement)},
    {EXE_ROW(fn::planes::hasPlayer), "auto_planes", "UnitRoleWordIsPlayerOrOpen", GAME_MEMBER(UnitRoleWordIsPlayerOrOpen)},
    {EXE_ROW(fn::planes::shareRoles), "auto_planes", "UnitReassignRoles", GAME_MEMBER(UnitReassignRoles)},
    {EXE_ROW(fn::planes::BSP_VehicleClass_ConstructReconPlane), "auto_planes", "VehicleClass_ConstructReconPlane", GAME_MEMBER(VehicleClass_ConstructReconPlane)},
    {EXE_ROW(fn::planes::MReconPlane_GetTypeName), "auto_planes", "MReconPlane_GetTypeName", GAME_STDCALL(MReconPlane_GetTypeName)},
    {EXE_ROW(fn::planes::MPlaneFighter_GetTypeName), "auto_planes", "MPlaneFighter_GetTypeName", GAME_STDCALL(MPlaneFighter_GetTypeName)},
    {EXE_ROW(fn::planes::deriveOfVehicle), "auto_planes", "VehicleClass_DeriveConstantsDefault", GAME_STDCALL(VehicleClass_DeriveConstantsDefault)},
    {EXE_ROW(fn::plane::setElevatorAttachment), "auto_planes", "Plane_SetElevatorAttachment", GAME_MEMBER(Plane_SetElevatorAttachment)},
    {EXE_ROW(fn::planes::ReconPlaneClass_IsKindOf), "auto_planes", "ReconPlaneClass_IsKindOf", GAME_STDCALL(ReconPlaneClass_IsKindOf)},
    {EXE_ROW(fn::planes::VehicleClass_ConstructSmallReconPlane), "auto_planes", "VehicleClass_ConstructSmallReconPlane", GAME_MEMBER(VehicleClass_ConstructSmallReconPlane)},
    {EXE_ROW(fn::planes::SmallReconPlaneClass_GetClassName), "auto_planes", "SmallReconPlaneClass_GetClassName", GAME_STDCALL(SmallReconPlaneClass_GetClassName)},
};
extern "C" const x32::Fn k3a_0090F6C0 = GAME_MEMBER(MissionScoring_PlaneAchievement); extern "C" void k3_0090F6C0(x32::Cpu& c) { k3a_0090F6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951AA0 = GAME_MEMBER(VehicleClass_ConstructReconPlane); extern "C" void k3_00951AA0(x32::Cpu& c) { k3a_00951AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951F20 = GAME_STDCALL(VehicleClass_DeriveConstantsDefault); extern "C" void k3_00951F20(x32::Cpu& c) { k3a_00951F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00927C90 = GAME_MEMBER(UnitRoleWordIsPlayerOrOpen); extern "C" void k3_00927C90(x32::Cpu& c) { k3a_00927C90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
