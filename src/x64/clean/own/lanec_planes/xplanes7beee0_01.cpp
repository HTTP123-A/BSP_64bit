// xplanes7beee0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7beee0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7beee0 {
namespace {
// 7BEEE0
// to polish: 5 places without a name
s32 PlaneTickElement_CommitStepPose(ReconPlaneUnitInstance* self, Object_6* object) {
    EntityPose* entityPose = pointer<EntityPose>(at<s32>(self, -724));
    Vec3 place{};
    float local[16]{};
    Matrix* multiply4x4{};
    Matrix* matrix{};
    if (!entityPose) {
        multiply4x4 = &self->field_364;
        self->field_608 = self->field_364.place;
        self->field_60C = self->field_364.field_34;
        self->field_610 = self->field_364.field_38;
        matrix = multiply4x4;
    }
    else {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, object);
        auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(&self->field_364.place, &place, &entityPose->world);
        self->field_608 = place.x;
        self->field_60C = place.y;
        self->field_610 = place.z;
        EntityPose* entityPose2 = pointer<EntityPose>(at<s32>(self, -724));
        if (entityPose2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose2, transformAffinePoint);
        matrix = &self->field_364;
        multiply4x4 = exe::Matrix_Multiply4x4(matrix, local, &entityPose2->world);
    }
    exe::Matrix_Copy4x4X87(&self->field_614, multiply4x4);
    if (self->field_1C8 != 0) return exe::Matrix_Copy4x4X87(matrix, &self->field_1D0);
    return exe::Matrix_Copy4x4X87(matrix, advance(self, -668));
}

// 7C3290
// to polish: 10 places without a name
void STL_UninitCopy(Object_8* object, Object_8* object2, Object_9* object3) {
    if (object != object2) {
        auto* object4 = as<Object_10>(advance(object3, 12));
        auto* object5 = as<Object_11>(advance(object2, 12));
        do {
            Object_12* object6 = pointer<Object_12>(at<s32>(object2, -16));
            Object_12* object7 = pointer<Object_12>(at<s32>(object3, -16));
            object3 += -4;
            object2 += -4;
            object5 += -4;
            object4 += -4;
            if (object7 != object6) {
                object3->field_0.address = addressOf(object6);
                hold(object6);
                if (object7 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object7->field_4}) == 0) callVirtual(object7, 0);
            }
            at<float>(object4, -8) = at<float>(object5, -8);
            at<float>(object4, -4) = at<float>(object5, -4);
            object4->field_0 = object5->field_0;
        } while (object2 != object);
    }
}

// 7C3670
s32* function_7C3670(s32* self) {
    *self = 0;
    return self;
}

// 7C3F60
s32 WeaponController_FirstSlotOrdnance(WeaponController* self) {
    if (self->field_994 <= 0) return 0;
    auto* object = &self->field_974;
    s32 value = 0;
    Object_15* result{};
    for (;;) {
        result = callVirtual<Object_15*>(object->field_0.get(), 136, {0});
        if (result) break;
        ++value;
        object = advance(object, 4);
        if (value >= self->field_994) return 0;
    }
    const s32 value_14 = result->field_14;
    if (value_14 != 0) return value_14;
    return s32(game::exe::var::data::data_F872D5);
}

// 7C6500
// to polish: 20 places without a name
void PlaneTickElement_AdvancePose(ReconPlaneUnitInstance* self, float x1) {
    const float x_30 = self->field_30;
    if (x_30 > 0.0f) x1 = x_30 * x1;
    if (at<u8>(self, -692) == 0) {
        SceneNode* sceneNode_44 = pointer<SceneNode>(at<s32>(self, -712));
        auto* object = as<Object_17>(advance(self, -784));
        object->field_C8 = 0;
        object->field_10C = 0;
        while (sceneNode_44) {
            exe::SceneNode_InvalidateSubtreePose(sceneNode_44);
            sceneNode_44 = sceneNode_44->sceneNode_44.get();
        }
        if (self->field_194 != 0) callVirtual(object, 54);
        return;
    }
    if (at<u8>(self, -687) != 0) {
        self->field_6D8 = self->field_59C;
        self->field_6E4 = 0.0f;
        self->field_6E0 = self->field_5CC;
        self->field_6EA = s8(self->field_614.field_8C) > 0;
        self->field_6DC = self->field_5B4;
        self->field_614.field_C0 = self->field_584;
    }
    if (self->field_7A0.field_198 != 0) {
        s32 value = at<s32>(&self->field_7A0, 824);
        if (value > 0) {
            auto* object2 = as<Object_18>(advance(&self->field_7A0, 796));
            for (;;) {
                exe::PlaneControlSurface_StepDeflection(object2->planeControlSurface_0, self->field_614.field_C0);
                object2 = advance(object2, 4);
                const s32 value2 = value - 1;
                if (value == 1) break;
                value = value2;
            }
        }
        s32 value3 = at<s32>(&self->field_7A0, 820);
        if (value3 > 0) {
            auto* object3 = as<Object_19>(advance(&self->field_7A0, 780));
            for (;;) {
                exe::PlaneControlSurface_StepDeflection(object3->planeControlSurface_0, -0.0f - self->field_6D8);
                object3 = advance(object3, 4);
                const s32 value4 = value3 - 1;
                if (value3 == 1) break;
                value3 = value4;
            }
        }
        s32 value5 = at<s32>(&self->field_7A0, 812);
        if (value5 > 0) {
            auto* object4 = as<Object_20>(advance(&self->field_7A0, 748));
            for (;;) {
                exe::PlaneControlSurface_StepDeflection(object4->planeControlSurface_0, -0.0f - self->field_6DC);
                object4 = advance(object4, 4);
                const s32 value6 = value5 - 1;
                if (value5 == 1) break;
                value5 = value6;
            }
        }
        s32 value7 = at<s32>(&self->field_7A0, 816);
        if (value7 > 0) {
            auto* object5 = as<Object_21>(advance(&self->field_7A0, 764));
            for (;;) {
                exe::PlaneControlSurface_StepDeflection(object5->planeControlSurface_0, self->field_6DC);
                object5 = advance(object5, 4);
                const s32 value8 = value7 - 1;
                if (value7 == 1) break;
                value7 = value8;
            }
        }
    }
    const s32 value_5F0 = self->field_5F0;
    if (value_5F0 != 1 && value_5F0 != 0) {
        auto* planeEngineList = as<PlaneEngineList>(advance(&self->field_7A0, 488));
        exe::PlaneEngineList_SpinAll(planeEngineList, x1);
        exe::PlaneEngineList_BlurBlendAll(planeEngineList);
    }
    auto* child_B0 = self->field_614.field_B0.get();
    if (!child_B0 || (at<u8>(self, -687) == 0 && child_B0->field_61 == 0)) {
        auto* plane = &self->field_7A0;
        if (self->field_1D0.field_40 == 0) {
            exe::Plane_PublishStepPose_Unlocked(plane, x1);
        }
        else {
            exe::Plane_PublishInterpolatedPose(plane, x1);
        }
    }
    auto* object6 = as<Object_17>(advance(self, -784));
    auto* sceneNode_48 = object6->sceneNode_48.get();
    object6->field_C8 = 0;
    object6->field_10C = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    callVirtual(object6, 120);
    callVirtual(object6, 54);
}

// 7CA5F0
// to polish: 6 places without a name
Object_26* Plane_SetGunFireEffects(Plane* self, Object_23* object) {
    PointEffect pointEffect{};
    pointEffect.table = addressOf(object);
    Object_23* table = pointer<Object_23>(pointEffect.table);
    auto* setGunFireEffect = exe::Plane_SetGunFireEffect(self, table);
    if (u8(addressOf(table)) == 0) {
        if (self->field_A34) {
            const s32 global_CE2220 = g_CE2220;
            for (;;) {
                PointEffect* pointEffect2 = pointer<PointEffect>(at<s32>(self->field_A30.field_0, s32(self->field_A34.address) * 4 + -4));
                exe::PointEffect_StopChildren(pointEffect2);
                pointEffect2->field_9 = 1;
                auto* child_A34 = self->field_A34.get();
                if (child_A34) {
                    auto* child_0 = self->field_A30.field_0.get();
                    PointEffect* pointEffect3 = pointer<PointEffect>(at<s32>(child_0, s32(addressOf(child_A34)) * 4 + -4));
                    auto* p = as<s32>(advance(child_0, s32(addressOf(child_A34)) * 4 + -4));
                    if (pointEffect3) {
                        child_A34 = call<Object_26*>(u32(global_CE2220), 0, {&pointEffect3->field_4});
                        if (!child_A34) child_A34 = callVirtual<Object_26*>(pointEffect3, 0);
                        *p = 0;
                    }
                    self->field_A34.address = addressOf(advance(self->field_A34.get(), -1));
                }
                if (!self->field_A34) return child_A34;
            }
        }
    }
    else if (!self->field_A34) {
        auto* child_538 = self->field_538.get();
        const s32 value = 0;
        Ref<Object_25> local{};
        for (s32 i = 0; i < child_538->field_23C; ++i) {
            const s32 value_4A4 = self->field_4A4;
            Object_25* object2 = pointer<Object_25>(child_538->field_238 + i * 64);
            local.address = addressOf(object2);
            local.address = 0;
            auto* child_234 = child_538->field_234.get();
            if (child_234) {
                local.address = addressOf(child_234);
                hold(child_234);
            }
            exe::LiveEffectReferences_Append(&self->field_A30, exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local, object2, 1, 0, 0));
            Object_23* table2 = pointer<Object_23>(pointEffect.table);
            if (table2) {
                letGo(table2);
                pointEffect.table = 0u;
            }
            child_538 = self->field_538.get();
        }
        return child_538;
    }
    return setGunFireEffect;
}

// 7CAF10
// to polish: block left with break
u8 Plane_LimitAndResetControls(Plane* self, float x1) {
    const s32 dead = self->dead;
    if (u8(dead) != 0 || self->removed != u8(dead)) self->lostDragTimer = x1 + self->lostDragTimer;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    char* characters{};
    if (g_E188A8->field_1FE4 != 2) {
        do {
            if (!exe::function_7D7A80(&self->field_AB0)) {
                const float x_C14 = self->field_C14;
                if (x_C14 >= 0.0f) {
                    const float lostDragTimer = self->lostDragTimer;
                    if (lostDragTimer + lostDragTimer > x_C14) exe::PlaneEngineList_StopAll(&self->field_C98);
                    if (self->field_538->field_140 > 0) {
                        string.length = bitsOf(self->lostDragTimer);
                        const float x_C142 = self->field_C14;
                        const float length2 = floatOf(string.length);
                        if (!(length2 > x_C142)) {
                            const float x_C10 = self->field_C10;
                            if (!(x_C10 > 0.0f) || !(length2 - x_C10 > -x_C142 * 0.6f)) break;
                        }
                        auto* planeEngineList = &self->field_C98;
                        self->field_C14 = -1.0f;
                        if (!exe::PlaneEngineList_AnyBurning(planeEngineList)) {
                            exe::NativeString_Assign(advance(&string, 8), kText_enginefire);
                            callVirtual(self, 101, {advance(&string, 8), 0});
                            exe::NativeString_DestroyStorage(advance(&string, 8));
                        }
                        exe::PlaneEngineList_StopAll(planeEngineList);
                    }
                }
            }
        } while (false);
        const float x_C102 = self->field_C10;
        if (x_C102 > 0.0f && self->lostDragTimer > x_C102 && g_E1873C >= float(g_E186E8)) {
            self->field_C10 = -1.0f;
            exe::NativeString_Assign(&string, kText_explosion);
            callVirtual(self, 101, {&string, 0});
            characters = string.characters.get();
            if (!characters) return u8(addressOf(characters));
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            return u8(exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1));
        }
    }
    float x_974 = floatOf(self->items_974[28].address);
    if (-1.0f > x_974) {
        x_974 = -1.0f;
    }
    else if (x_974 > 1.0f) x_974 = 1.0f;
    self->items_974[28].address = bitsOf(x_974);
    float x_9742 = floatOf(self->items_974[29].address);
    if (-1.0f > x_9742) {
        x_9742 = -1.0f;
    }
    else if (x_9742 > 1.0f) x_9742 = 1.0f;
    self->items_974[29].address = bitsOf(x_9742);
    float x_9743 = floatOf(self->items_974[30].address);
    if (-1.0f > x_9743) {
        x_9743 = -1.0f;
    }
    else if (x_9743 > 1.0f) x_9743 = 1.0f;
    self->items_974[30].address = bitsOf(x_9743);
    float x_9744 = floatOf(self->items_974[31].address);
    if (0.0f > x_9744) {
        x_9744 = 0.0f;
    }
    else if (x_9744 > 1.0f) x_9744 = 1.0f;
    self->items_974[31].address = bitsOf(x_9744);
    float x_9745 = floatOf(self->items_974[32].address);
    if (0.0f > x_9745) {
        x_9745 = 0.0f;
    }
    else if (x_9745 > 1.0f) x_9745 = 1.0f;
    self->items_974[32].address = bitsOf(x_9745);
    characters = exe::Plane_LatchControlInput(self);
    float x_BB8 = self->field_BB8;
    if (!(x_BB8 > 0.0f)) x_BB8 = -0.0f - x_BB8;
    float x = x_BB8 - self->field_BCC;
    if (0.0f > x) {
        x = 0.0f;
    }
    else if (x > 1.0f) x = 1.0f;
    self->field_BE8 = x;
    float x_BB4 = self->field_BB4;
    if (!(x_BB4 > 0.0f)) x_BB4 = -0.0f - x_BB4;
    float x2 = x_BB4 - self->field_BD0;
    if (0.0f > x2) {
        x2 = 0.0f;
    }
    else if (x2 > 1.0f) x2 = 1.0f;
    self->field_BEC = x2;
    float x3 = self->field_BBC - self->field_BD4;
    if (0.0f > x3) {
        x3 = 0.0f;
    }
    else if (x3 > 1.0f) x3 = 1.0f;
    self->field_BF0 = x3;
    if (self->field_C39 == 0 && self->field_C36 == 0) return u8(addressOf(characters));
    const s32 result = call<s32>(u32(self->wheels->field_38), &self->wheels);
    if (u8(result) != 0) {
        if (self->field_C39 != 0) {
            self->items_974[31].address = bitsOf(0.0f);
            self->field_BBC = 0.0f;
        }
        self->items_974[32].address = bitsOf(0.0f);
        self->field_BC0 = 0.0f;
        return u8(result);
    }
    if (g_E188A8->field_1FE4 != 2) {
        const s32 value_900 = self->field_900;
        if ((value_900 == 4 || value_900 == 5) && 1.388889f > callVirtualFloat(self, 14)) self->field_C01 = 2;
    }
    characters = pointer<char>(self->field_C39);
    const float x4 = u8(addressOf(characters)) == 0 ? (self->field_C37 == 0 ? -0.8f : 0.8f) : 0.2f;
    self->items_974[28].address = bitsOf(x4);
    self->field_BB0 = x4;
    self->items_974[29].address = bitsOf(0.0f);
    self->field_BB4 = 0.0f;
    self->items_974[30].address = bitsOf(0.0f);
    self->field_BB8 = 0.0f;
    const float x5 = u8(addressOf(characters)) == 0 ? 0.3f : 0.01f;
    self->items_974[31].address = bitsOf(x5);
    self->field_BBC = x5;
    self->items_974[32].address = bitsOf(0.2f);
    self->field_BC0 = 0.2f;
    return u8(addressOf(characters));
}

// 7CDF20
// to polish: block left with break
s32 Plane_AttachLuaAndReadType(Plane* self, s32 plane) {
    do {
        exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
        auto* scene = self->scene.get();
        const s32 value_4 = scene->field_4;
        const s32 value = value_4 - 1;
        if (value_4 == 1) {
            s32 record{};
            if (exe::ScenePropertyBag_Contains(scene->scenePropertyBag_8, plane, kText_Equipment)) {
                auto* find = exe::ScenePropertyBag_Find(self->scene->scenePropertyBag_8, kText_Type);
                auto* vehicleClass_C = find->vehicleClass_C.get();
                auto* find2 = exe::ScenePropertyBag_Find(self->scene->scenePropertyBag_8, kText_Equipment);
                auto* vehicleClass_C2 = find2->vehicleClass_C.get();
                const s32 orCreate = exe::VehicleClass_GetOrCreate(vehicleClass_C, 1, plane);
                self->ordnance.address = addressOf(vehicleClass_C2);
                if (s32(addressOf(vehicleClass_C2)) > 0) {
                    record = exe::class_loadout_record(orCreate, vehicleClass_C2);
                    if (record != 0) {
                        exe::Unit_InstantiateClassDevices(self, record, 1, 0);
                        break;
                    }
                }
            }
            record = 0;
            exe::Unit_InstantiateClassDevices(self, record, 1, 0);
        }
        else if (value == 1) {
            auto* scenePropertyBag_8 = scene->scenePropertyBag_8.get();
            self->ordnance.address = scenePropertyBag_8->vehicleClass_124.address;
            EntityHandleTable* child_110 = pointer<EntityHandleTable>(scenePropertyBag_8->field_110);
            if (u16(addressOf(child_110)) != 0) {
                auto* resolve = exe::EntityHandleTable_Resolve(child_110);
                if (resolve) {
                    self->items_974[24].address = addressOf(resolve);
                    const s32 value_120 = scenePropertyBag_8->field_120;
                    self->items_974[25].address = value_120;
                    exe::PlaneSquadron_InsertPlaneSorted(resolve, self, value_120);
                }
            }
        }
    } while (false);
    const s32 publishStepRecord = exe::Plane_PublishStepRecord(self);
    auto* parts = self->parts.get();
    if (!parts) return publishStepRecord;
    for (;;) {
        s32 result = callVirtual<s32>(parts, 23, {37});
        if (u8(result) != 0) {
            result = self->items_974[8].address;
            self->items_974[result].address = addressOf(parts);
            self->items_974[8].address = addressOf(advance(self->items_974[8].get(), 1));
        }
        parts = parts->field_44.get();
        if (!parts) return result;
    }
}

// 7CFCF0
s32 PlaneClass_Slot1C_Return0F() {
    return 15;
}

// 7D0360
PlaneUnitInstance* function_7D0360(PlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = advance(self, -16);
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D0370
PlaneUnitInstance* function_7D0370(PlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = advance(self, -36);
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D0380
PlaneUnitInstance* function_7D0380(PlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = advance(self, -1836);
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D0390
PlaneUnitInstance* function_7D0390(PlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = advance(self, -784);
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D77B0
PlaneUnitInstance* function_7D77B0(MPlaneBomber* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D77C0
PlaneUnitInstance* function_7D77C0(MPlaneBomber* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D77D0
PlaneUnitInstance* function_7D77D0(MPlaneBomber* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D77E0
PlaneUnitInstance* function_7D77E0(MPlaneBomber* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7D7850
Unit* MPlaneBomberClass_Create(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(3732);
    std::memset(new_, 0, 3732u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::MPlaneBomber_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 7D9F60
// to polish: block left with break
void Plane_PublishStepPose_Unlocked(Plane* self, float x1) {
    auto* unit2 = self->unit.get();
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    std::memcpy(&matrix, advance(unit2, 1652), 64u);
    exe::Matrix_Copy4x4X87(&unit2->field_74, &matrix);
    if (x1 == 0.0f) return;
    float local{};
    float local2{};
    Vector3f vector3f{};
    float productForUnit{};
    do {
        const s32 value = addressOf(advance(self->unit.get(), 1652));
        const float x = self->field_24 * x1;
        vector3f.field_C = self->field_28 * x1;
        local = x1 * self->field_2C;
        exe::Matrix_RotateByAngularVelocity(&matrix, value, x, vector3f.field_C, local, 1.0f);
        local = float(std::cos(double(self->unit->field_C64)));
        auto* unit3 = self->unit.get();
        local2 = local;
        vector3f.field_C = float(std::sin(double(unit3->field_C68)));
        auto* unit4 = self->unit.get();
        vector3f.field_10 = vector3f.field_C;
        if (g_E0C978 != 0) {
            auto* gameplayModifiers = g_F88C30.get();
            if (gameplayModifiers->field_124 != 0) {
                productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 13, unit4);
                break;
            }
        }
        productForUnit = 1.0f;
    } while (false);
    const float interpolateClamped = exe::Math_InterpolateClamped(3.0f, 0, 5.0f, 1.0f, self->field_7C);
    const float x2 = interpolateClamped * vector3f.field_10 * local2 * self->distance->field_1C8 * productForUnit;
    local2 = x2;
    local2 *= x1;
    local2 = -local2;
    exe::Matrix_Copy4x4X87(&matrix.field_40, exe::Matrix_BuildRotationY(advance(&matrix, 128), &local2));
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_Multiply4x4(&matrix, &matrix.field_C0, &matrix.field_40));
    const float x_8C = self->field_8C;
    local2 = x_8C;
    Vec3 place{};
    if (x_8C > 0.0f) {
        exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &self->field_80, &matrix, 0);
        place.x = 0.0f - vector3f.field_0;
        place.y = 1.0f - vector3f.field_4;
        place.z = 0.0f - vector3f.field_8;
        float x3 = local2 * x1;
        if (x3 > 1.0f) x3 = 1.0f;
        vector3f.field_0 = place.x * x3;
        vector3f.field_4 = place.y * x3;
        vector3f.field_8 = x3 * place.z;
        place.x = matrix.up + vector3f.field_0;
        place.y = matrix.field_14 + vector3f.field_4;
        place.z = matrix.field_18 + vector3f.field_8;
        matrix.up = place.x;
        matrix.field_14 = place.y;
        matrix.field_18 = place.z;
        exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
    }
    const s32 worldPosition = self->worldPosition;
    auto* unit5 = self->unit.get();
    vector3f.field_0 = self->paletteRetains * x1;
    vector3f.field_4 = self->paletteModelsRemaining * x1;
    vector3f.field_8 = self->field_20 * x1;
    place.x = unit5->field_6A4 + vector3f.field_0;
    place.y = unit5->field_6A8 + vector3f.field_4;
    place.z = unit5->field_6AC + vector3f.field_8;
    vector3f.field_0 = unit5->field_810 * x1;
    vector3f.field_4 = unit5->field_814 * x1;
    vector3f.field_8 = x1 * unit5->field_818;
    place.x = vector3f.field_0 + place.x;
    place.y = vector3f.field_4 + place.y;
    place.z = vector3f.field_8 + place.z;
    if (worldPosition == 1 && unit5->airOpsHolder_BF4) {
        auto* entityPose_3C = unit5->entityPose_3C.get();
        if (entityPose_3C) {
            if (entityPose_3C->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3C, unit5);
            exe::Vector3f_TransformAffinePointViaScratch(&vector3f, &place, &entityPose_3C->world);
            exe::AirOpsHolder_OverRunway(self->unit->airOpsHolder_BF4, &vector3f, &local);
            local = local - (self->distance->field_1FC + 0.01f);
            const float local3 = local;
            if (0.0f > local3) {
                auto* planeDyn_10 = self->planeDyn_10.get();
                place.y -= local3;
                exe::PlaneDyn_SetGroundContactUp(planeDyn_10);
            }
        }
    }
    auto* unit6 = self->unit.get();
    matrix.place = place.x;
    matrix.field_34 = place.y;
    matrix.field_38 = place.z;
    exe::Matrix_Copy4x4X87(&unit6->field_74, &matrix);
}

// 7DDA20
s32 MPlaneFighter_Sub_Slot0_Return0A() {
    return 10;
}

// 7DDA40
PlaneUnitInstance* function_7DDA40(MPlaneFighter* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7DDA50
PlaneUnitInstance* function_7DDA50(MPlaneFighter* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7DDA60
PlaneUnitInstance* function_7DDA60(MPlaneFighter* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7DDA70
PlaneUnitInstance* function_7DDA70(MPlaneFighter* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 7DECC0
CallbackOwner* function_7DECC0(CallbackOwner* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_7BEEE0(Cpu& c) { enterPrivate(c, 0, [&] { return PlaneTickElement_CommitStepPose(incoming<ReconPlaneUnitInstance*>(c.ecx), incoming<Object_6*>(c.eax)); }); }
void enter_7CDF20(Cpu& c) { enterPrivate(c, 0, [&] { return Plane_AttachLuaAndReadType(incoming<Plane*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_PlaneTickElement_CommitStepPose), "lanec_planes", "PlaneTickElement_CommitStepPose", enter_7BEEE0},
    {EXE_ROW(fn::app::STL_UninitCopy_007c3290), "lanec_planes", "STL_UninitCopy", GAME_CDECL(STL_UninitCopy)},
    {EXE_ROW(fn::shared::fn_7C3670), "lanec_planes", "function_7C3670", GAME_MEMBER(function_7C3670)},
    {EXE_ROW(fn::weapons::BSP_WeaponController_FirstSlotOrdnance), "lanec_planes", "WeaponController_FirstSlotOrdnance", GAME_MEMBER(WeaponController_FirstSlotOrdnance)},
    {EXE_ROW(fn::planes::PlaneTickElement_AdvancePose), "lanec_planes", "PlaneTickElement_AdvancePose", GAME_MEMBER(PlaneTickElement_AdvancePose)},
    {EXE_ROW(fn::planes::Plane_SetGunFireEffects), "lanec_planes", "Plane_SetGunFireEffects", GAME_MEMBER(Plane_SetGunFireEffects)},
    {EXE_ROW(fn::planes::Plane_LimitAndResetControls), "lanec_planes", "Plane_LimitAndResetControls", GAME_MEMBER(Plane_LimitAndResetControls)},
    {s32(game::exe::fn::planes::BSP_Plane_AttachLuaAndReadType), "lanec_planes", "Plane_AttachLuaAndReadType", enter_7CDF20},
    {EXE_ROW(fn::planes::PlaneClass_Slot1C_Return0F), "lanec_planes", "PlaneClass_Slot1C_Return0F", GAME_STDCALL(PlaneClass_Slot1C_Return0F)},
    {EXE_ROW(fn::planes::function_7D0360), "lanec_planes", "function_7D0360", GAME_MEMBER(function_7D0360)},
    {EXE_ROW(fn::planes::function_7D0370), "lanec_planes", "function_7D0370", GAME_MEMBER(function_7D0370)},
    {EXE_ROW(fn::planes::function_7D0380), "lanec_planes", "function_7D0380", GAME_MEMBER(function_7D0380)},
    {EXE_ROW(fn::planes::function_7D0390), "lanec_planes", "function_7D0390", GAME_MEMBER(function_7D0390)},
    {EXE_ROW(fn::planes::function_7D77B0), "lanec_planes", "function_7D77B0", GAME_MEMBER(function_7D77B0)},
    {EXE_ROW(fn::planes::function_7D77C0), "lanec_planes", "function_7D77C0", GAME_MEMBER(function_7D77C0)},
    {EXE_ROW(fn::planes::function_7D77D0), "lanec_planes", "function_7D77D0", GAME_MEMBER(function_7D77D0)},
    {EXE_ROW(fn::planes::function_7D77E0), "lanec_planes", "function_7D77E0", GAME_MEMBER(function_7D77E0)},
    {EXE_ROW(fn::planes::MPlaneBomberClass_Create), "lanec_planes", "MPlaneBomberClass_Create", GAME_MEMBER(MPlaneBomberClass_Create)},
    {EXE_ROW(fn::planes::BSP_Plane_PublishStepPose_Unlocked), "lanec_planes", "Plane_PublishStepPose_Unlocked", GAME_MEMBER(Plane_PublishStepPose_Unlocked)},
    {EXE_ROW(fn::planes::MPlaneFighter_Sub_Slot0_Return0A), "lanec_planes", "MPlaneFighter_Sub_Slot0_Return0A", GAME_STDCALL(MPlaneFighter_Sub_Slot0_Return0A)},
    {EXE_ROW(fn::planes::function_7DDA40), "lanec_planes", "function_7DDA40", GAME_MEMBER(function_7DDA40)},
    {EXE_ROW(fn::planes::function_7DDA50), "lanec_planes", "function_7DDA50", GAME_MEMBER(function_7DDA50)},
    {EXE_ROW(fn::planes::function_7DDA60), "lanec_planes", "function_7DDA60", GAME_MEMBER(function_7DDA60)},
    {EXE_ROW(fn::planes::function_7DDA70), "lanec_planes", "function_7DDA70", GAME_MEMBER(function_7DDA70)},
    {EXE_ROW(fn::planes::function_7DECC0), "lanec_planes", "function_7DECC0", GAME_MEMBER(function_7DECC0)},
};
extern "C" const x32::Fn k3a_007C3290 = GAME_CDECL(STL_UninitCopy); extern "C" void k3_007C3290(x32::Cpu& c) { k3a_007C3290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C3F60 = GAME_MEMBER(WeaponController_FirstSlotOrdnance); extern "C" void k3_007C3F60(x32::Cpu& c) { k3a_007C3F60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
