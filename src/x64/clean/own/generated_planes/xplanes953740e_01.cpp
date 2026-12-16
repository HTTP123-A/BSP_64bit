// xplanes953740e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes953740e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes953740e {
namespace {
// 953740
s32 SmallReconPlaneClass_IsKindOf(s32 arg1) {
    if (arg1 != 21 && arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 953770
VehicleClass* VehicleClass_ConstructLargeReconPlane(VehicleClass* self) {
    exe::plane_class_construct_base(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 9537B0
s32 LargeReconPlaneClass_GetClassName() {
    return kText_MLargeReconPlane;
}

// 9537D0
s32 LargeReconPlaneClass_IsKindOf(s32 arg1) {
    if (arg1 != 22 && arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 954650
Vector3f* Plane_PredictPositionAfter(DummyTargetVehicle* self, Vector3f* vector3f, float x2) {
    Object_9 local{};
    const s32 result = callVirtual<s32>(self, 13 /* CopyVector734 */, {&local});
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, result);
    const float x_4 = local.field_4;
    const float x_0 = local.field_0;
    local.field_30 = self->field_FC;
    const float x_8 = local.field_8;
    local.field_34 = self->field_100;
    local.field_38 = self->field_104;
    const float x = x_4 * x_4 + x_0 * x_0 + x_8 * x_8;
    if (x > 1e-10) {
        const float x3 = std::sqrt(x);
        if (x3 > 1.0f) {
            local.field_C = self->field_654;
            local.field_10 = self->field_658;
            local.field_14 = self->field_65C;
            local.field_24 = local.field_0 / x3;
            local.field_28 = local.field_4 / x3;
            local.field_2C = local.field_8 / x3;
            const float x_28 = local.field_28;
            const float x_10 = local.field_10;
            const float x_24 = local.field_24;
            const float x_C = local.field_C;
            const float x_2C = local.field_2C;
            const float x4 = x_24 * x_C + x_28 * x_10 + x_2C * local.field_14;
            local.field_3C.field_0 = x_24 * x4;
            local.field_3C.field_4 = x_28 * x4;
            local.field_3C.field_8 = x_2C * x4;
            local.field_18.field_0 = x_C - local.field_3C.field_0;
            local.field_1C = x_10 - local.field_3C.field_4;
            local.field_20 = local.field_14 - local.field_3C.field_8;
            const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&local.field_18);
            local.field_C = local.field_18.field_0 / lengthFloatThreshold;
            local.field_10 = local.field_1C / lengthFloatThreshold;
            local.field_14 = local.field_20 / lengthFloatThreshold;
            auto* cross2 = exe::Vector3f_Cross(&local.field_3C, &local.field_C, &local.field_24);
            local.field_24 = cross2->x;
            local.field_28 = cross2->y;
            local.field_2C = cross2->z;
            const float x5 = lengthFloatThreshold / x3;
            if (x5 > 0.008726646502812704) {
                const float x6 = x3 / x5;
                local.field_3C.field_0 = local.field_C * x6;
                local.field_3C.field_4 = local.field_10 * x6;
                local.field_3C.field_8 = x6 * local.field_14;
                local.field_18.field_0 = local.field_3C.field_0 + local.field_30;
                local.field_1C = local.field_3C.field_4 + local.field_34;
                local.field_20 = local.field_3C.field_8 + local.field_38;
                exe::Vector3f_RotateAboutPoint(vector3f, &local.field_18, &local.field_24, &local.field_30, -x5 * x2);
                return vector3f;
            }
        }
    }
    const s32 value_C8 = self->field_C8;
    local.field_3C.field_0 = local.field_0 * x2;
    local.field_3C.field_4 = local.field_4 * x2;
    local.field_3C.field_8 = x2 * local.field_8;
    if (value_C8 == 0) exe::EntityPose_RefreshWorld(self, 0);
    const float x7 = self->field_100 + local.field_3C.field_4;
    const float x8 = self->field_104 + local.field_3C.field_8;
    vector3f->field_0 = self->field_FC + local.field_3C.field_0;
    vector3f->field_4 = x7;
    vector3f->field_8 = x8;
    return vector3f;
}

// 955D60
void list_clear_free_values(Object_11* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        const s32 value_8 = child_4->field_8;
        if (value_8 != 0) {
            exe::free(value_8);
            child_4->field_8 = 0;
        }
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 95F1C0
void VehicleClass_DestructBase(VehicleClass* self) {
    self->vtable = kTable_VehicleClass__;
    self->field_6C = kTable_VehicleClass___;
    auto* object = &self->field_110;
    s32 value = 0;
    u32 value2 = 0u;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4) break;
        const u32 value3 = (object->field_8 - s32(addressOf(child_4))) / 20;
        if (value2 >= value3) break;
        auto* child_42 = object->field_4.get();
        auto* child_43 = object->field_4.get();
        if (at<s32>(child_43, value + 16) != 0) {
            Object_15* object2 = pointer<Object_15>(at<s32>(object->field_4, value + 16));
            letGo(object2);
        }
        ++value2;
        value += 20;
    }
    exe::RefCountedPointerArray_Resize(&self->field_94, 0);
    auto* intrusiveList = &self->field_128;
    if (self->field_128.field_0 != 0) {
        do {
            auto* child_44 = intrusiveList->field_4.get();
            auto* object3 = !child_44 ? nullptr : child_44->field_8.get();
            exe::list_clear_free_values(object3);
            auto* child_45 = intrusiveList->field_4.get();
            auto* child_8 = child_45->field_8.get();
            if (child_8) {
                exe::function_955180(child_8);
                exe::free(child_8);
                child_45->field_8.address = 0;
            }
            auto* child_0 = child_45->field_0.get();
            if (!child_0) {
                intrusiveList->field_4.address = child_45->field_4.address;
            }
            else {
                child_0->field_4.address = child_45->field_4.address;
            }
            if (!child_45->field_4) {
                intrusiveList->field_8.address = child_45->field_0.address;
            }
            else {
                child_45->field_4->field_0.address = child_45->field_0.address;
            }
            --intrusiveList->field_0;
            exe::free(child_45);
        } while (intrusiveList->field_0 != 0);
    }
    auto* vehicleClassModelData_BC = self->vehicleClassModelData_BC.get();
    if (vehicleClassModelData_BC) {
        exe::VehicleClassModelData_Destruct(vehicleClassModelData_BC, self);
        exe::free(vehicleClassModelData_BC);
        self->vehicleClassModelData_BC.address = 0;
    }
    auto* child_80 = self->field_80.get();
    if (child_80) {
        letGo(child_80);
        self->field_80.address = 0;
    }
    auto* picture = self->picture.get();
    if (picture) {
        letGo(picture);
        self->picture.address = 0;
    }
    exe::IntrusiveList_ClearNodes(intrusiveList);
    auto* child_46 = object->field_4.get();
    if (child_46) {
        exe::function_7480A0(child_46, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4.address = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::RefMemberSet_Release(&self->field_E8);
    const s32 value_DC = self->field_DC;
    if (value_DC != 0) {
        const s32 value_E0 = self->field_E0;
        for (Object_21* object4 = pointer<Object_21>(value_DC + 4); addressOf(advance(object4, -4)) != u32(value_E0); object4 = advance(object4, 16)) {
            const s32 value_0 = object4->field_0;
            if (value_0 != 0) exe::free(value_0);
            object4->field_0 = 0;
            object4->field_4 = 0;
            object4->field_8 = 0;
        }
        exe::free(self->field_DC);
    }
    self->field_DC = 0;
    self->field_E0 = 0;
    self->field_E4 = 0;
    auto* child_B4 = self->field_B4.get();
    if (child_B4) {
        letGo(child_B4);
        self->field_B4.address = 0;
    }
    auto* refCountedPointerArray = &self->field_94;
    exe::RefCountedPointerArray_Resize(refCountedPointerArray, 0);
    exe::free_BF6989(refCountedPointerArray->field_0);
    self->field_74.destroy();
    exe::DamageableClass_Destruct(self);
}

// 95FEE0
VehicleClass* VehicleClass_ConstructAirField(VehicleClass* self) {
    exe::VehicleClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass____;
    self->field_6C = kTable_VehicleClass_____;
    return self;
}

// 95FF20
s32 function_95FF20() {
    return kText_MAirfield;
}

// 95FF30
s32 AirfieldClass_IsKindOf(s32 arg1) {
    if (arg1 != 69 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 999A60
bool PilotParkPredicate_PlaneByte184IsZero(PilotBot* self) {
    return self->field_4->field_184 == 0;
}

// 99A940
Object_24* PilotParkPredicate_ReadPlaneID(PilotBot* self, Object_25* object) {
    Object_24 local{};
    Ref<Object_24> local2{};
    local2.address = addressOf(&local);
    callVirtual(object, 4, {0, kText_planeID, 4, &local2});
    auto* local22 = local2.get();
    self->field_4.address = addressOf(local22);
    return local22;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::SmallReconPlaneClass_IsKindOf), "auto_planes", "SmallReconPlaneClass_IsKindOf", GAME_STDCALL(SmallReconPlaneClass_IsKindOf)},
    {EXE_ROW(fn::planes::VehicleClass_ConstructLargeReconPlane), "auto_planes", "VehicleClass_ConstructLargeReconPlane", GAME_MEMBER(VehicleClass_ConstructLargeReconPlane)},
    {EXE_ROW(fn::planes::LargeReconPlaneClass_GetClassName), "auto_planes", "LargeReconPlaneClass_GetClassName", GAME_STDCALL(LargeReconPlaneClass_GetClassName)},
    {EXE_ROW(fn::planes::LargeReconPlaneClass_IsKindOf), "auto_planes", "LargeReconPlaneClass_IsKindOf", GAME_STDCALL(LargeReconPlaneClass_IsKindOf)},
    {EXE_ROW(fn::planes::Plane_PredictPositionAfter), "auto_planes", "Plane_PredictPositionAfter", GAME_MEMBER(Plane_PredictPositionAfter)},
    {EXE_ROW(fn::other::list_clear_free_values_00955d60), "auto_planes", "list_clear_free_values", GAME_MEMBER(list_clear_free_values)},
    {EXE_ROW(fn::other::BSP_VehicleClass_DestructBase), "auto_planes", "VehicleClass_DestructBase", GAME_MEMBER(VehicleClass_DestructBase)},
    {EXE_ROW(fn::planes::BSP_VehicleClass_ConstructAirField), "auto_planes", "VehicleClass_ConstructAirField", GAME_MEMBER(VehicleClass_ConstructAirField)},
    {EXE_ROW(fn::planes::function_95FF20), "auto_planes", "function_95FF20", GAME_STDCALL(function_95FF20)},
    {EXE_ROW(fn::planes::AirfieldClass_IsKindOf), "auto_planes", "AirfieldClass_IsKindOf", GAME_STDCALL(AirfieldClass_IsKindOf)},
    {EXE_ROW(fn::planes::PilotParkPredicate_PlaneByte184IsZero), "auto_planes", "PilotParkPredicate_PlaneByte184IsZero", GAME_MEMBER(PilotParkPredicate_PlaneByte184IsZero)},
    {EXE_ROW(fn::planes::PilotParkPredicate_ReadPlaneID), "auto_planes", "PilotParkPredicate_ReadPlaneID", GAME_MEMBER(PilotParkPredicate_ReadPlaneID)},
};
extern "C" const x32::Fn k3a_00955D60 = GAME_MEMBER(list_clear_free_values); extern "C" void k3_00955D60(x32::Cpu& c) { k3a_00955D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095F1C0 = GAME_MEMBER(VehicleClass_DestructBase); extern "C" void k3_0095F1C0(x32::Cpu& c) { k3a_0095F1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095FEE0 = GAME_MEMBER(VehicleClass_ConstructAirField); extern "C" void k3_0095FEE0(x32::Cpu& c) { k3a_0095FEE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
