// xeffects7caad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects7caad0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects7caad0e {
namespace {
// 7CAAD0
void Plane_SpawnDebrisParts(Plane* self, Transform* transform, u32) {
    auto* child_360 = self->field_360.get();
    auto* object = !child_360 ? nullptr : child_360->field_160.get();
    auto* child_4 = object->field_4C.field_4.get();
    checked::checkIteratorRange(addressOf(child_4), object->field_4C.field_8.address);
    const s32 value = addressOf(&object->field_4C);
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    local.field_0 = value;
    for (;;) {
        auto* visualClassField160 = exe::Entity_GetVisualClassField160(self);
        auto* child_8 = visualClassField160->field_4C.field_8.get();
        const s32 value2 = addressOf(&visualClassField160->field_4C);
        checked::checkIteratorRange(visualClassField160->field_4C.field_4.address, addressOf(child_8));
        s32 value_0 = local.field_0;
        checked::checkIteratorOwner(value_0, value2);
        if (child_4 == child_8) return;
        checked::checkIterator(value_0 != 0);
        checked::checkIterator(addressOf(child_4) < at<u32>(pointer<u8>(value_0), 8));
        if (child_4->transform_4.get() == transform) break;
        checked::checkIterator(addressOf(child_4) < at<u32>(pointer<u8>(value_0), 8));
        child_4 = advance(child_4, 8);
    }
    checked::checkIterator(addressOf(child_4) < at<u32>(pointer<u8>(local.field_0), 8));
    const s32 value_02 = child_4->field_0;
    if (value_02 == 0) return;
    local.field_10 = 0.0f;
    local.field_14 = 0.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = -5e+01f;
    local.field_5C = 15u;
    local.field_58 = 0;
    local.field_48 = 0;
    local.field_C.address = 0;
    local.field_2C.address = 0;
    local.field_60 = 3.4028235e+38f;
    const s32 value3 = transform->flags & 2;
    local.plane_40.address = addressOf(self);
    if (value3 == 0) exe::Transform_RefreshWorldMatrix(transform);
    std::memcpy(&local.field_AC, &transform->world, 64u);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0x457CED91, s32(floatBits(0.001f)));
    local.field_DC = uniformFloatRange + local.field_DC;
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0x457CED91, s32(floatBits(0.001f)));
    local.field_E0 = uniformFloatRange2 + local.field_E0;
    const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, -0x457CED91, s32(floatBits(0.001f)));
    auto* vtable = transform->vtable.get();
    local.field_E4 = uniformFloatRange3 + local.field_E4;
    const s32 result = callVirtual<s32>(self, 100);
    auto* result2 = call<SceneNode*>(u32(vtable->field_10), transform, {result, 0});
    exe::SceneNode_SetVisibilityFactor(result2, 1.0f, 0);
    callVirtual(result2, 13, {&local.field_AC});
    local.field_C.address = addressOf(result2);
    auto* result3 = callVirtual<Vec3*>(self, 13, {&local});
    local.field_14 = result3->x;
    local.field_18 = result3->y;
    local.field_1C = result3->z;
    local.field_0 = bitsOf(exe::Random_UniformFloatRange(1, -1.0f, 1.0f));
    local.field_4 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    local.field_8 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    local.field_20 = floatOf(local.field_0);
    local.field_10 = 15.0f;
    local.field_24 = local.field_4;
    local.field_28 = local.field_8;
    Object_12* object2 = pointer<Object_12>(value_02 + 12);
    local.field_0 = bitsOf(object2->field_8);
    local.field_4 = object2->field_C;
    local.field_8 = object2->field_10;
    local.field_30 = floatOf(local.field_0);
    local.field_34 = local.field_4;
    local.field_38 = local.field_8;
    local.field_64 = 0.0f;
    local.field_98 = 0.0f;
    local.field_94 = 0.0f;
    local.field_90 = 0.0f;
    local.field_88 = 0.0f;
    local.field_84 = 0.0f;
    local.field_80 = 0.0f;
    local.field_A8 = 0.0f;
    local.field_A4 = 0.0f;
    local.field_A0 = 0.0f;
    local.field_74 = 4;
    local.field_6C = 0;
    local.field_70 = 0;
    local.field_9C = 1.0f;
    local.field_8C = 1.0f;
    local.field_7C = 1.0f;
    local.field_68 = -1.0f;
    local.field_78.address = addressOf(object2);
    local.field_2C.address = addressOf(&local.field_64);
    exe::GameDynamicsList_Add(g_E188A8->gameDynamicsList_30, &local.field_C, 0);
    exe::SceneNode_SetVisibilityFactor(transform, 0, 0);
    if (local.field_5C >= 16u) exe::free(at<s32>(&local, 72));
}

// 7CCCA0
void PlaneEngineEffectVector_PushBack(PlaneEngineEffectVector* self, s32 arg1) {
    auto* child_8 = self->field_8.get();
    if (self->field_4.get() == child_8) {
        s32 value = s32(addressOf(child_8)) * 2;
        if (value <= 1) value = 1;
        exe::PlaneEngineEffectVector_Reserve(self, value);
    }
    PlaneEngineEffectRecord* planeEngineEffectRecord = pointer<PlaneEngineEffectRecord>(self->field_0 + s32(self->field_4.address) * 68);
    if (planeEngineEffectRecord) exe::PlaneEngineEffectRecord_CopyConstruct(planeEngineEffectRecord, arg1);
    self->field_4.address = addressOf(advance(self->field_4.get(), 1));
}

// 7CCD30
void PlaneEngineEffectVector_DestroyRecords_7CCD30(PlaneEngineEffectVector* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 11) callVirtual(child_4, 1, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 7CD2E0
void PlaneEngineEffectVector_DestroyRecords_7CD2E0(PlaneEngineEffectVector* self) {
    exe::PlaneEngineEffectVector_DestroyRecords(self);
}

// 7DDDE0
Vector3* Vector3_FillOne(Vector3* self) {
    self->field_0 = 1.0f;
    self->field_4 = 1.0f;
    self->field_8 = 1.0f;
    return self;
}

// 7E1B30
void EffectHolder_StopEffectC(EffectHolder* self) {
    auto* pointEffect_0 = self->field_C.pointEffect_0.get();
    if (!pointEffect_0) return;
    exe::PointEffect_StopChildren(pointEffect_0);
    const s32 global_CE2220 = g_CE2220;
    pointEffect_0->field_9 = 1;
    auto* pointEffect_02 = self->field_C.pointEffect_0.get();
    if (pointEffect_02) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_02->field_4}) == 0) callVirtual(pointEffect_02, 0);
        self->field_C.pointEffect_0.address = 0;
    }
    self->field_C.pointEffect_0.address = 0;
    auto* pointEffect_03 = self->field_10.pointEffect_0.get();
    if (pointEffect_03) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_03->field_4}) == 0) callVirtual(pointEffect_03, 0);
        self->field_10.pointEffect_0.address = 0;
    }
    self->field_10.pointEffect_0.address = 0;
}

// 7E1BA0
u32 PlaneEngineBase_Slot0StopEffect(PlaneFxComponent* self, u32, u32, u32, u32) {
    auto* pointEffect_4 = self->pointEffect_4.get();
    const u32 value = pointEffect_4 ? -1 : 0;
    self->field_9 = 0;
    if (!(value & 0xE186ECu)) return value;
    u32 stopChildren = exe::PointEffect_StopChildren(pointEffect_4);
    pointEffect_4->field_9 = 1;
    auto* pointEffect_42 = self->pointEffect_4.get();
    if (pointEffect_42) {
        stopChildren = call<u32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_42->field_4});
        if (stopChildren == 0u) stopChildren = callVirtual<u32>(pointEffect_42, 0);
        self->pointEffect_4.address = 0;
    }
    self->pointEffect_4.address = 0;
    return stopChildren;
}

// 7E2240
// to polish: 3 places without a name
void EffectVector_Destruct(EffectVector* self) {
    self->field_0 = kTable_EffectVector;
    exe::EffectHolder_StopEffectC(self);
    auto* child_10 = self->field_10.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
}

// 7E2550
void PlaneEffectSlot_Destruct(PlaneEffectSlot* self) {
    auto* pointEffect_4 = self->pointEffect_4.get();
    if (pointEffect_4) {
        exe::PointEffect_StopChildren(pointEffect_4);
        pointEffect_4->field_9 = 1;
    }
    auto* pointEffect_42 = self->pointEffect_4.get();
    const s32 global_CE2220 = g_CE2220;
    if (pointEffect_42) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_42->field_4}) == 0) callVirtual(pointEffect_42, 0);
        self->pointEffect_4.address = 0;
    }
    auto* child_0 = self->field_0.get();
    if (child_0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
        self->field_0.address = 0;
    }
}

// 7E2600
void EffectSlot_SetDefinition(EffectSlot* self, Plane* step) {
    PointEffect pointEffect{};
    pointEffect.table = addressOf(step);
    auto* pointEffect_4 = self->pointEffect_4.get();
    if (pointEffect_4) {
        exe::PointEffect_StopChildren(pointEffect_4);
        pointEffect_4->field_9 = 1;
    }
    if (at<s32>(pointer<u8>(pointEffect.table), 0) == 0) {
        auto* pointEffect_42 = self->pointEffect_4.get();
        if (pointEffect_42) {
            letGo(pointEffect_42);
            self->pointEffect_4.address = 0;
        }
        self->pointEffect_4.address = 0;
        return;
    }
    auto* child_8 = self->field_8.get();
    Plane plane{};
    plane.field_10 = 0.0f;
    plane.distance = 0.0f;
    plane.unit.address = addressOf(pointer<UnitInstance>(0x1));
    PlaneSoundSet planeSoundSet{};
    plane.field_4.address = addressOf(&planeSoundSet);
    planeSoundSet.field_0 = 1.0f;
    planeSoundSet.field_4 = 0.0f;
    planeSoundSet.field_8 = 0.0f;
    planeSoundSet.field_C = 0.0f;
    planeSoundSet.field_10 = 0.0f;
    planeSoundSet.field_14 = 1.0f;
    planeSoundSet.field_18 = 0.0f;
    planeSoundSet.field_1C = 0.0f;
    planeSoundSet.field_20 = 0.0f;
    planeSoundSet.field_24 = 0.0f;
    planeSoundSet.field_28 = 1.0f;
    planeSoundSet.field_2C = 0.0f;
    planeSoundSet.field_30 = 0.0f;
    planeSoundSet.field_34 = 0.0f;
    planeSoundSet.field_38 = 0.0f;
    planeSoundSet.field_3C = 1.0f;
    const s32 value_4A4 = child_8->field_4A4;
    plane.table = addressOf(child_8);
    pointEffect.table = addressOf(&plane);
    plane.table = 0u;
    auto* child_0 = self->field_0.get();
    if (child_0) {
        plane.table = addressOf(child_0);
        hold(child_0);
    }
    auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, plane.table, plane.field_4, plane.unit, plane.distance, plane.field_10);
    auto* withParentMatrix2 = (*withParentMatrix).get();
    auto* pointEffect_43 = self->pointEffect_4.get();
    const s32 global_CE2220 = g_CE2220;
    if (pointEffect_43 != withParentMatrix2) {
        self->pointEffect_4.address = addressOf(withParentMatrix2);
        hold(withParentMatrix2);
        if (pointEffect_43 && call<s32>(u32(global_CE2220), 0, {&pointEffect_43->field_4}) == 0) callVirtual(pointEffect_43, 0);
    }
    Plane* table = pointer<Plane>(pointEffect.table);
    if (table && call<s32>(u32(global_CE2220), 0, {&table->field_4}) == 0) callVirtual(table, 0);
}

// 7E27B0
void Plane_UpdateDamageEffects(Plane* self, float x1) {
    auto* unit2 = self->unit.get();
    auto* child_538 = unit2->field_538.get();
    const s32 value_4 = child_538->field_224.field_4;
    auto* object = &child_538->field_224;
    if (value_4 != 0) {
        const s32 value = object->field_8 - value_4 >> 2;
        if (value > 0) {
            const float x = 1.0f - exe::UnitInstance_GetHealth(unit2);
            self->distance = x;
            s32 value2 = s32(exe::Math_InterpolateClamped(0, 0, s32(floatBits(0.6f)), 1.0f, x) * float(value + 1));
            if (value2 >= value) value2 = value;
            const s32 paletteModelsRemaining = self->paletteModelsRemaining;
            if (paletteModelsRemaining == 0) {
                if (value2 > 0 && self->field_10 != x) {
                    self->field_14 = 1e+01f;
                    self->paletteModelsRemaining = 1;
                    self->paletteRetains.field_0 = 1.0f;
                }
            }
            else if (paletteModelsRemaining == 1) {
                self->field_14 -= x1;
                const float uniformFloatRange = exe::Random_UniformFloatRange(0, 0, 1.0f);
                auto* math = &self->paletteRetains;
                exe::Math_StepTowards(math, uniformFloatRange * uniformFloatRange, 0.5f);
                auto* child_4 = self->field_4.get();
                if (child_4) exe::PlaneSoundSet_ForEachSlot18(child_4, 0, math->field_0);
                if (0.0f > self->field_14) {
                    self->paletteModelsRemaining = 0;
                    exe::TMPL_RefPtr_Reset(self, 0);
                    exe::EffectSlot_SetDefinition(self, self);
                }
                else {
                    auto* child_5382 = self->unit->field_538.get();
                    const s32 value_42 = child_5382->field_224.field_4;
                    if (value_42 != 0) {
                        const s32 value3 = child_5382->field_224.field_8 - value_42 >> 2;
                        if (value3 > 0) {
                            s32 value4 = value2 - 1;
                            if (value4 >= 0) {
                                if (value4 > value3) value4 = value3;
                            }
                            else {
                                value4 = 0;
                            }
                            exe::function_440580(self, exe::function_7DDF80(&child_5382->field_224, value4));
                        }
                    }
                }
                auto* child_42 = self->field_4.get();
                Object_30* table = pointer<Object_30>(self->table);
                auto* object2 = !child_42 ? nullptr : child_42->field_84.get();
                if (table != object2) {
                    exe::EffectSlot_SetDefinition(self, self);
                    self->field_10 = self->distance;
                    return;
                }
            }
            self->field_10 = self->distance;
        }
    }
}

// 7EAE30
// to polish: 17 places without a name
void EffectHolder_EnsureStarted(EffectHolder* self, Object_34* object) {
    Object_36 local2{};
    local2.field_0.address = addressOf(object);
    auto* pointEffect_0 = self->field_C.pointEffect_0.get();
    auto* retainedReference = &self->field_C;
    struct { String part; u8 rest[64]; } string_{};
    String& string = string_.part;
    if (!pointEffect_0) {
        Object_30* object2 = pointer<Object_30>(self->field_8 ? -1 : 0);
        if (addressOf(object2) & 0xE17BF8u) {
            const s32 value_4 = self->field_4;
            if (value_4 != 0) {
                Object_34 local{};
                local.field_10 = 0;
                local.field_C = 0;
                local.unitInstance_8.address = addressOf(pointer<UnitInstance>(0x1));
                local.planeSoundSet_4.address = addressOf(advance(&string, 8));
                local.table = addressOf(object2);
                at<float>(&string, 8) = 1.0f;
                at<float>(&string, 12) = 0.0f;
                at<float>(&string, 16) = 0.0f;
                at<float>(&string, 20) = 0.0f;
                at<float>(&string, 24) = 0.0f;
                at<float>(&string, 28) = 1.0f;
                at<float>(&string, 32) = 0.0f;
                at<float>(&string, 36) = 0.0f;
                at<float>(&string, 40) = 0.0f;
                at<float>(&string, 44) = 0.0f;
                at<float>(&string, 48) = 1.0f;
                at<float>(&string, 52) = 0.0f;
                at<float>(&string, 56) = 0.0f;
                at<float>(&string, 60) = 0.0f;
                at<float>(&string, 64) = 0.0f;
                at<float>(&string, 68) = 1.0f;
                local.table = 0u;
                auto* child_8 = self->field_8.get();
                local2.field_0.address = addressOf(&local);
                if (child_8) {
                    local.table = addressOf(child_8);
                    hold(child_8);
                }
                PointEffect pointEffect{};
                exe::RetainedReference_Assign(retainedReference, exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4, local.table, local.planeSoundSet_4, local.unitInstance_8, local.field_C, local.field_10));
                Plane* table = pointer<Plane>(pointEffect.table);
                if (table && call<s32>(imported(kImport_InterlockedDecrement), 0, {&table->field_4}) == 0) callVirtual(table, 0);
            }
        }
    }
    else {
        if (part<u8>(local2.field_0, 0) == 0) return;
        exe::EffectHandle_RequestStop(pointEffect_0);
    }
    if (!retainedReference->pointEffect_0) return;
    exe::NativeString_Assign(&string, kText_Sound);
    exe::RetainedReference_AssignFromSlot(&self->field_10, exe::PointEffect_FindOrCreateNamedChild(retainedReference->pointEffect_0, &local2, &string));
    auto* child_0 = local2.field_0.get();
    if (child_0) {
        letGo(child_0);
        local2.field_0.address = 0;
    }
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_Plane_SpawnDebrisParts), "auto_effects", "Plane_SpawnDebrisParts", GAME_MEMBER(Plane_SpawnDebrisParts)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectVector_PushBack), "auto_effects", "PlaneEngineEffectVector_PushBack", GAME_MEMBER(PlaneEngineEffectVector_PushBack)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectVector_DestroyRecords), "auto_effects", "PlaneEngineEffectVector_DestroyRecords_7CCD30", GAME_MEMBER(PlaneEngineEffectVector_DestroyRecords_7CCD30)},
    {EXE_ROW(fn::effects::PlaneEngineEffectVector_DestroyRecords_7CD2E0), "auto_effects", "PlaneEngineEffectVector_DestroyRecords_7CD2E0", GAME_MEMBER(PlaneEngineEffectVector_DestroyRecords_7CD2E0)},
    {EXE_ROW(fn::other::BSP_Vector3_FillOne_007ddde0), "auto_effects", "Vector3_FillOne", GAME_MEMBER(Vector3_FillOne)},
    {EXE_ROW(fn::other::BSP_EffectHolder_StopEffectC_007e1b30), "auto_effects", "EffectHolder_StopEffectC", GAME_MEMBER(EffectHolder_StopEffectC)},
    {EXE_ROW(fn::effects::PlaneEngineBase_Slot0StopEffect), "auto_effects", "PlaneEngineBase_Slot0StopEffect", GAME_MEMBER(PlaneEngineBase_Slot0StopEffect)},
    {EXE_ROW(fn::other::BSP_EffectVector_Destruct_00D05AB8), "auto_effects", "EffectVector_Destruct", GAME_MEMBER(EffectVector_Destruct)},
    {EXE_ROW(fn::planes::BSP_PlaneEffectSlot_Destruct_007e2550), "auto_effects", "PlaneEffectSlot_Destruct", GAME_MEMBER(PlaneEffectSlot_Destruct)},
    {EXE_ROW(fn::app::BSP_EffectSlot_SetDefinition_007e2600), "auto_effects", "EffectSlot_SetDefinition", GAME_MEMBER(EffectSlot_SetDefinition)},
    {EXE_ROW(fn::planes::stepDamageEffects), "auto_effects", "Plane_UpdateDamageEffects", GAME_MEMBER(Plane_UpdateDamageEffects)},
    {EXE_ROW(fn::planes::startSound), "auto_effects", "EffectHolder_EnsureStarted", GAME_MEMBER(EffectHolder_EnsureStarted)},
};
extern "C" const x32::Fn k3a_007CAAD0 = GAME_MEMBER(Plane_SpawnDebrisParts); extern "C" void k3_007CAAD0(x32::Cpu& c) { k3a_007CAAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EAE30 = GAME_MEMBER(EffectHolder_EnsureStarted); extern "C" void k3_007EAE30(x32::Cpu& c) { k3a_007EAE30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CCD30 = GAME_MEMBER(PlaneEngineEffectVector_DestroyRecords_7CCD30); extern "C" void k3_007CCD30(x32::Cpu& c) { k3a_007CCD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E1B30 = GAME_MEMBER(EffectHolder_StopEffectC); extern "C" void k3_007E1B30(x32::Cpu& c) { k3a_007E1B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E2240 = GAME_MEMBER(EffectVector_Destruct); extern "C" void k3_007E2240(x32::Cpu& c) { k3a_007E2240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E2550 = GAME_MEMBER(PlaneEffectSlot_Destruct); extern "C" void k3_007E2550(x32::Cpu& c) { k3a_007E2550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E2600 = GAME_MEMBER(EffectSlot_SetDefinition); extern "C" void k3_007E2600(x32::Cpu& c) { k3a_007E2600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DDDE0 = GAME_MEMBER(Vector3_FillOne); extern "C" void k3_007DDDE0(x32::Cpu& c) { k3a_007DDDE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
