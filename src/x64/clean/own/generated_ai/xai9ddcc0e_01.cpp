// xai9ddcc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ddcc0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ddcc0e {
namespace {
// 9DDCC0
void ShipAiDebug_Draw(ShipAiDebug* self) {
    DebugDraw debugDraw2{};
    debugDraw2.field_0 = 1.0f;
    debugDraw2.field_4 = 1.0f;
    debugDraw2.field_8 = 1.0f;
    debugDraw2.field_C = 1.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    DebugDraw debugDraw{};
    debugDraw.field_0 = self->field_18C;
    const float x_190 = self->field_190;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_190;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 5.0f, &debugDraw2, 1);
    debugDraw2.field_0 = 1.0f;
    debugDraw2.field_4 = 1.0f;
    debugDraw2.field_8 = 1.0f;
    debugDraw2.field_C = 1.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    debugDraw.field_0 = self->field_194;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = self->field_198;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 5.0f, &debugDraw2, 1);
    auto* child_3FC = self->field_3FC.get();
    if (child_3FC) {
        const s32 global_E0E300 = g_E0E300;
        if (global_E0E300 < 0 || child_3FC->field_174 == global_E0E300) {
            auto* shipAiDebug = self->field_2FC == 0 ? self->shipAiDebug_2F4.get() : self->shipAiDebug_2F8.get();
            exe::ShipAiDebug_DrawPlan(shipAiDebug);
            if (!(g_F8A6EC & 1)) {
                global<u32>(game::exe::var::data::data_F8A6EC) |= 1;
                g_F8A6DC = 0.0f;
                g_F8A6E0 = 1.0f;
                g_F8A6E4 = 1.0f;
                g_F8A6E8 = 1.0f;
            }
            const float x_3C8 = self->field_3C8;
            debugDraw.field_4 = 1.0f;
            debugDraw2.field_0 = self->field_18C;
            debugDraw2.field_4 = 5.0f;
            const float x_1902 = self->field_190;
            debugDraw.field_0 = 0.0f;
            debugDraw.field_8 = 0.0f;
            debugDraw2.field_8 = x_1902;
            exe::DebugDraw_CircleAroundAxis(&debugDraw2, &debugDraw, x_3C8, game::exe::var::data::data_F8A6DC, 64);
            if (!(g_F8A6EC & 1)) {
                global<u32>(game::exe::var::data::data_F8A6EC) |= 1;
                g_F8A6DC = 0.0f;
                g_F8A6E0 = 1.0f;
                g_F8A6E4 = 1.0f;
                g_F8A6E8 = 1.0f;
            }
            const float x_3C82 = self->field_3C8;
            debugDraw2.field_4 = 1.0f;
            debugDraw.field_0 = self->field_194;
            debugDraw.field_4 = 5.0f;
            const float x_198 = self->field_198;
            debugDraw2.field_0 = 0.0f;
            debugDraw2.field_8 = 0.0f;
            debugDraw.field_8 = x_198;
            exe::DebugDraw_CircleAroundAxis(&debugDraw, &debugDraw2, x_3C82, game::exe::var::data::data_F8A6DC, 64);
            if (!(g_F8A6B0 & 1)) {
                global<u32>(game::exe::var::data::data_F8A6B0) |= 1;
                g_F8A6A0 = 1.0f;
                g_F8A6A4 = 0.0f;
                g_F8A6A8 = 0.0f;
                g_F8A6AC = 1.0f;
            }
            exe::AvoidZoneDebug_DrawSelectedSegments(&self->field_A3C, game::exe::var::data::data_F8A6A0);
            if (!(g_F8A700 & 1)) {
                global<u32>(game::exe::var::data::data_F8A700) |= 1;
                g_F8A6F0 = 1.0f;
                g_F8A6F4 = 1.0f;
                g_F8A6F8 = 0.0f;
                g_F8A6FC = 1.0f;
            }
            exe::AvoidZoneDebug_DrawSelectedSegments(&self->field_A5C, game::exe::var::data::data_F8A6F0);
            if (self->field_A90 != 0) {
                auto* colourRecordA = exe::ShipAiDebug_ColourRecordA();
                exe::DebugDraw_WireSphereMarker(&self->field_A94, exe::ShipAiDebug_ColourRecordB(), 5.0f, colourRecordA, 1);
            }
            auto* p = &self->field_608;
            for (s32 i = 0; i < self->field_604; ++i) exe::ShipAiDebug_DrawBoxLines(p[i]);
        }
    }
}

// 9DE2F0
void ShipAi_RebuildHullGeometry(ShipAi* self, s32 extra) {
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const s32 worldValid = entityPose_3FC->worldValid;
    Vector3f vector3f{};
    vector3f.field_0 = 0.0f;
    vector3f.field_4 = 0.0f;
    vector3f.field_8 = bitsOf(self->field_3E4);
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC, extra);
    Vec3 place{};
    const s32 transformAffinePoint = exe::Vector3f_TransformAffinePoint(&vector3f, &place, &entityPose_3FC->world);
    self->field_174 = place.x;
    self->field_178 = place.z;
    auto* entityPose_3FC2 = self->entityPose_3FC.get();
    const s32 worldValid2 = entityPose_3FC2->worldValid;
    vector3f.field_8 = bitsOf(-0.0f - self->field_3E4);
    if (worldValid2 == 0) exe::EntityPose_RefreshWorld(entityPose_3FC2, transformAffinePoint);
    const s32 transformAffinePoint2 = exe::Vector3f_TransformAffinePoint(&vector3f, &place, &entityPose_3FC2->world);
    self->field_17C = place.x;
    self->field_180 = place.z;
    auto* entityPose_3FC3 = self->entityPose_3FC.get();
    if (entityPose_3FC3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC3, transformAffinePoint2);
    const float x_104 = entityPose_3FC3->field_104;
    self->field_184 = entityPose_3FC3->field_FC;
    self->field_188 = x_104;
    auto* vector2f = &self->field_1AC;
    vector3f.field_0 = self->field_174 - self->field_184;
    vector3f.field_4 = self->field_178 - self->field_188;
    vector2f->field_0 = vector3f.field_0;
    vector2f->field_4 = vector3f.field_4;
    vector3f.field_0 = exe::Vector2f_ReciprocalLength(vector2f);
    const float x_0 = vector3f.field_0;
    vector3f.field_0 = vector2f->field_0 * x_0;
    vector3f.field_4 = x_0 * vector2f->field_4;
    vector2f->field_0 = vector3f.field_0;
    vector2f->field_4 = vector3f.field_4;
    const float x_02 = vector2f->field_0;
    self->field_19C = -0.0f - self->field_1AC.field_4;
    self->field_1A0 = x_02;
    self->field_1A4 = -0.0f - self->field_19C;
    self->field_1A8 = -0.0f - self->field_1A0;
    vector3f.field_0 = floatOf(self->field_1AC.field_C);
    const float x_03 = vector3f.field_0;
    vector3f.field_0 = self->field_19C * x_03;
    vector3f.field_4 = x_03 * self->field_1A0;
    self->field_18C = vector3f.field_0;
    self->field_190 = vector3f.field_4;
    vector3f.field_0 = self->field_184 - self->field_18C;
    vector3f.field_4 = self->field_188 - self->field_190;
    self->field_194 = vector3f.field_0;
    self->field_198 = vector3f.field_4;
    self->field_18C += self->field_184;
    self->field_190 = self->field_188 + self->field_190;
    if (callVirtual<s32>(self->entityPose_3FC.get(), 8) == 0) {
        self->field_1AC.field_10 = 5e+01f;
        self->field_1AC.field_14 = -1e+01f;
        return;
    }
    exe::CollisionNode_CopyCachedWorldBounds(callVirtual<CollisionNode*>(self->entityPose_3FC.get(), 8), &vector3f, &place);
    self->field_1AC.field_10 = place.y;
    self->field_1AC.field_14 = vector3f.field_4;
}

// 9DFCB0
ShipAi* ShipAi_NavigationBlockSeedDefaults(ShipAi* self) {
    self->deadline158.field_0 = 0.0f;
    self->value14c = 0.0f;
    self->value170 = 0.0f;
    self->navigation = 0;
    self->turnBudget08 = 0;
    self->field_4 = 0.0f;
    at<u8>(self, 32) = 1;
    at<float>(self, 68) = 0.0f;
    self->field_3C = bitsOf(0.0f);
    self->field_40 = 0.0f;
    self->field_38 = 0;
    self->field_30 = 0.0f;
    self->field_34 = 0;
    self->items_46[10] = 1;
    exe::function_9DBDF0(advance(self, 96));
    self->field_164 = 0.0f;
    self->field_178 = 0.0f;
    self->field_16C = 0.0f;
    self->field_168 = bitsOf(0.0f);
    self->field_160 = 0.0f;
    self->field_170 = 0.0f;
    part<u8>(self->field_174, 0) = 0;
    self->field_184 = 1.0f;
    self->field_180 = 1.0f;
    self->field_17C = 1e+03f;
    self->field_188 = 0.0f;
    self->field_18C = 0.0f;
    self->field_190 = -1.0f;
    self->field_1AC.field_14 = -1.0f;
    self->field_1AC.field_10 = -1.0f;
    self->field_1AC.field_4 = 0.0f;
    self->field_1A4 = 0.0f;
    self->field_19C = 0.0f;
    self->field_1AC.field_C = bitsOf(0.0f);
    self->field_198 = 0.0f;
    part<u8>(self->field_1A0, 0) = 1;
    self->field_1AC.field_0 = 0.0f;
    self->field_1AC.field_8 = 0.0f;
    part<u8>(self->field_1A8, 0) = 0;
    self->field_1AC.field_18 = 0;
    self->field_1AC.field_19 = 0;
    self->field_1AC.field_1A = 0;
    self->field_1D0 = 0.0f;
    self->field_1D4 = 0.0f;
    self->field_1D8 = 0.0f;
    self->field_1DC = 0.0f;
    self->field_1E0 = 1;
    self->field_1E1 = 0;
    self->field_1E2 = 0;
    self->field_1EC = 0.0f;
    self->field_1F0 = 0.0f;
    self->field_1F4 = 0.0f;
    self->field_1F8 = 0.0f;
    self->field_1FC = 1;
    self->field_1FD = 0;
    self->field_1FE = 0;
    self->field_20C = 0.15f;
    self->field_200 = 1e+01f;
    self->field_214 = 1e+02f;
    self->field_210 = 1e+02f;
    self->field_204 = 4e+02f;
    self->field_208 = 4e+02f;
    self->field_220 = 5e+01f;
    self->field_218 = 4e+02f;
    self->field_21C = 1e+03f;
    return self;
}

// 9E0130
void Unknown_Dtor(Unknown* self) {
    self->vtable = kTable_ShipAi;
    auto* p = &self->field_404;
    for (s32 i = 0; i < self->field_400; ++i) {
        const s32 p2 = p[i];
        if (p2 != 0) {
            exe::ObservedOwnerBase_Destroy(p2 + 76);
            exe::ShipAiPathNode_ObserverDestructBody(p2 + 52);
            exe::free(p2);
            p[i] = 0;
        }
    }
    auto* p3 = &self->field_608;
    for (s32 j = 0; j < self->field_604; ++j) {
        const s32 p32 = p3[j];
        if (p32 != 0) {
            pointer<CallbackOwner>(p32)->field_0 = kTable_ObservedOwnerBase;
            const s32 value_14 = pointer<CallbackOwner>(p32)->field_14;
            if (value_14 != 0) exe::Observer_UnregisterPair(value_14, p32);
            exe::CallbackOwner_Destroy(p32);
            exe::free(p32);
            p3[j] = 0;
        }
    }
    exe::AvoidZoneSegmentList_Clear(&self->field_A7C);
    exe::AvoidZoneSegmentList_Clear(&self->field_A5C);
    exe::AvoidZoneSegmentList_Clear(&self->field_A3C);
    exe::destroyArray(&self->field_224, 104, 2, kFunction_ShipAiPathPlan_DestructBody);
}

// 9E0270
void ShipAi_HullPreStep(ShipAi* self, u32) {
    auto* entityPose_3FC = self->entityPose_3FC.get();
    self->field_168 = entityPose_3FC->shipClass_538->field_570;
    float referenceSpeed = exe::UnitInstance_GetReferenceSpeed(entityPose_3FC);
    if (1.4f > referenceSpeed) referenceSpeed = 1.4f;
    self->field_3C4 = referenceSpeed;
    exe::ShipAi_RebuildHullGeometry(self);
    const float result = exe::Unit_TurnCircleRadiusAtThrottle(self->entityPose_3FC, 0.5f);
    auto* object = as<Object_17>(advance(&self->field_808, 16));
    const float x = result * 2.5f;
    s32 value = 0;
    do {
        const bool yes = value == 0;
        const float x2 = self->entityPose_3FC->field_9CC / 2.2f;
        const float x3 = self->field_3E4 / 1e+01f;
        at<u8>(object, -16) = yes;
        at<float>(object, -12) = result;
        object->field_0 = x2;
        at<float>(object, -4) = x3;
        const float x4 = self->entityPose_3FC->field_9CC * 0.25f;
        const float x_3E4 = self->field_3E4;
        object->field_1C = yes;
        object->field_20 = x;
        object->field_2C = x4;
        object->field_28 = x_3E4 / 5.0f;
        const float x5 = self->entityPose_3FC->field_9CC / 2.2f;
        const float x6 = self->field_3E4 * 0.5f;
        object->field_48 = yes;
        object->field_4C = -1.0f;
        object->field_58 = x5;
        object->field_54 = x6;
        const float x7 = -self->entityPose_3FC->field_9CC / 2.2f;
        const float x8 = self->field_3E4 * 0.5f;
        object->field_74 = yes;
        object->field_78 = -1.0f;
        object->field_84 = x7;
        object->field_80 = x8;
        const float x9 = -self->entityPose_3FC->field_9CC * 0.25f;
        const float x_3E42 = self->field_3E4;
        object->field_A0 = yes;
        object->field_A4 = x;
        object->field_B0 = x9;
        object->field_AC = x_3E42 / 5.0f;
        const float x10 = -self->entityPose_3FC->field_9CC / 2.2f;
        const float x11 = self->field_3E4 / 1e+01f;
        object->field_CC = yes;
        object->field_D0 = result;
        object->field_DC = x10;
        ++value;
        object->field_D8 = x11;
        object = advance(object, 264);
    } while (value < 2);
    auto* shipAi = as<ShipAi>(&self->field_4);
    self->field_3EA = 0;
    self->field_3E9 = 0;
    self->field_3E8 = 0;
    if (part<u8>(shipAi->field_40, 1) == 0) {
        part<u8>(shipAi->field_40, 1) = 1;
        std::memset(shipAi, 0, 65u);
    }
}

// 9E04E0
// to polish: block left with break, long
void ShipAi_BuildThrottleCostProfile(ShipAi* self, float x1) {
    callVirtualFloat(self->entityPose_3FC.get(), 20);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const float x = entityPose_3FC->field_9CC / 1.5f;
    auto* unitController_1018 = entityPose_3FC->unitController_1018.get();
    Object_19 local2{};
    local2.field_0 = self->field_3C4;
    local2.field_64 = x;
    local2.field_20 = exe::UnitController_GetBodyAxisSpeed(unitController_1018);
    local2.field_2C = self->entityPose_3FC->shipClass_538->field_504;
    self->field_34C = 0.0f;
    self->field_350 = 0.0f;
    const float x_354 = self->field_354;
    local2.field_8 = 0;
    local2.field_14 = 0;
    local2.field_4 = 0;
    Object_18 local{};
    local.field_0 = x_354;
    if (x_354 >= 0.0f) self->field_354 = local.field_0 - x1;
    const s32 value_400 = self->items_400[0];
    local.field_C = 0.0f;
    if (value_400 > 0) {
        s32 value = 0;
        float x_14{};
        float x_2C{};
        EntityPose* entityPose_3FC2{};
        float x2{};
        float x_8{};
        float x_C{};
        float x_0{};
        float x_4{};
        float x_142{};
        float x3{};
        float x_34{};
        float x_82{};
        float x_143{};
        float x4{};
        float x5{};
        float x6{};
        float x_C2{};
        float x_20{};
        float x_83{};
        float x_202{};
        s32 value2{};
        EntityPose* entityPose_3FC3{};
        float x_2C2{};
        float x_02{};
        float x7{};
        float x_84{};
        float x_144{};
        ShipClass* shipClass_538{};
        float result{};
        float x_203{};
        s32 value_C{};
        float x_10{};
        bool leave{};
        s32 value_4002{};
        float x8{};
        float x_03{};
        float x9{};
        float x_145{};
        EntityPose* entityPose_3FC4{};
        float x_04{};
        float x_85{};
        float x_C3{};
        float x_42{};
        float x_C4{};
        float x_43{};
        float x10{};
        float x_44{};
        float x_204{};
        float x_18{};
        float x11{};
        bool leave2{};
        float x_45{};
        do {
            const u32 value_404 = self->items_404[value];
            pointer<ShipAi>(value_404)->deadline158.field_0 -= x1;
            const u32 value_4042 = self->items_404[value];
            if (!(0.0f > pointer<ShipAi>(value_4042)->deadline158.field_0) && s32(pointer<ShipAi>(value_4042)->items_46[30]) == 0 && (part<s32>(pointer<ShipAi>(value_4042)->items_46, 26) != 0 || part<s32>(pointer<ShipAi>(value_4042)->items_46, 2) != 0)) {
                Object_21* object = pointer<Object_21>(part<s32>(pointer<ShipAi>(value_4042)->items_46, 2));
                if ((!object || object->field_488 >= pointer<ShipAi>(value_4042)->value170) && exe::ShipAi_TorpedoAvoidanceAllowed(self)) {
                    const u32 value_4043 = self->items_404[value];
                    exe::ShipAi_RefreshContactTrack_Provisional(value_4043);
                    const s32 value3 = at<s32>(pointer<ShipAi>(value_4043), 32);
                    local.field_24 = exe::Math_SubtractWrappedAngle(callVirtualFloat(self->entityPose_3FC.get(), 20), value3);
                    const float x_24 = local.field_24;
                    const float x12 = -0.0f - pointer<ShipAi>(value_4043)->flag3e8;
                    local.field_0 = x_24;
                    const float classReference168 = pointer<ShipAi>(value_4043)->classReference168;
                    local.field_18 = x12;
                    local.field_1C = classReference168;
                    const float x_242 = local.field_24;
                    const float x13 = pointer<ShipAi>(value_4043)->sectors - self->field_184;
                    local2.field_C = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                    local2.field_24 = x13;
                    local2.field_28 = pointer<ShipAi>(value_4043)->field_30 - self->field_188;
                    local.field_4 = local2.field_28 * local.field_1C + local2.field_24 * local.field_18;
                    float x_05{};
                    if (x_242 > 1.0f) {
                        x_05 = 0.0f;
                    }
                    else if (-1.0f > x_242) {
                        x_05 = 3.1415927f;
                    }
                    else {
                        local.field_0 = std::acos(x_24);
                        local.field_0 = local.field_0;
                        x_05 = local.field_0;
                    }
                    do {
                        local2.field_38 = x_05;
                        entityPose_3FC3 = self->entityPose_3FC.get();
                        local.field_0 = floatOf(bitsOf(local2.field_38) & 0x7FFFFFFFu);
                        result = exe::Unit_TurnCircleRadiusAtThrottle(entityPose_3FC3, 0.75f);
                        entityPose_3FC4 = self->entityPose_3FC.get();
                        x_C3 = local2.field_C;
                        x_43 = local.field_4;
                        local.field_20 = result * (1.0f - local.field_0);
                        local2.field_10 = entityPose_3FC4->field_9CC + 2e+01f;
                        x_10 = local2.field_10;
                        leave = false;
                        if (x_C3 > 0.13962634f && 3.0019665f > x_C3) {
                            x9 = self->field_1A0 * local2.field_28 + local2.field_24 * self->field_19C;
                            local.field_C = x9;
                            if (!(local.field_C > 0.0f) || !(local.field_24 > 0.0f)) {
                                x_C = local.field_C;
                                if (!(0.0f > x_C) || !(0.0f > local.field_24)) {
                                    local2.field_18 = float(std::sin(double(local.field_24)));
                                    local2.field_58 = x_C;
                                    local.field_0 = floatOf(bitsOf(local2.field_58) & 0x7FFFFFFFu);
                                    local2.field_4C = local2.field_18;
                                    local.field_0 -= local2.field_64;
                                    local.field_10 = floatOf(bitsOf(local2.field_4C) & 0x7FFFFFFFu);
                                    local.field_0 /= local.field_10;
                                    local.field_8 = local.field_0 - pointer<ShipAi>(value_4043)->field_4;
                                    x_84 = local.field_8;
                                    if (0.0f > x_84) {
                                        local.field_8 = 0.0f;
                                        x_84 = local.field_8;
                                    }
                                    if (!(pointer<ShipAi>(value_4043)->value14c > x_84)) {
                                        leave = true;
                                        break;
                                    }
                                    x8 = x_84 / pointer<ShipAi>(value_4043)->deadline158.field_4;
                                    local2.field_70.field_0 = 1.0f;
                                    local.field_0 = x8;
                                    local2.field_34 = exe::Math_MaxFloatByRef(&local2.field_70, &local);
                                    local2.field_30 = float(std::cos(double(local.field_24)));
                                    x_18 = local2.field_18;
                                    entityPose_3FC2 = self->entityPose_3FC.get();
                                    local.field_0 = local.field_C / x_18;
                                    x5 = self->field_1AC.field_4 * local2.field_28;
                                    x7 = local2.field_24 * self->field_1AC.field_0;
                                    local.field_10 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                                    shipClass_538 = entityPose_3FC2->shipClass_538.get();
                                    local.field_0 = x5 + x7;
                                    local.field_10 = local.field_0 + local.field_10 * local2.field_30;
                                    local.field_0 = floatOf(pointer<ShipAi>(value_4043)->turnBudget08) / x_18;
                                    x3 = shipClass_538->length * 0.6f;
                                    local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                                    local.field_0 = x3 + local.field_0 + 1e+01f;
                                    local.field_14 = local.field_0 + local.field_10;
                                    x_145 = local.field_14;
                                    x_34 = local2.field_34;
                                    local.field_C = x_145 / x_34;
                                    x_C4 = local.field_C;
                                    if (x_C4 > 0.0f) {
                                        x_204 = local2.field_20;
                                        if (x_C4 > x_204) {
                                            x_2C = local2.field_2C;
                                            local.field_14 = (x_34 * x_2C + x_204) * -2.0f;
                                            x_143 = local.field_14;
                                            local.field_8 = x_204 * x_204 + x_2C * (x_145 + x_145);
                                            local.field_8 = x_143 * x_143 - local.field_8 * 4.0f;
                                            x_85 = local.field_8;
                                            if (!(0.0f > x_85)) {
                                                local.field_8 = std::sqrt(x_85);
                                                local.field_8 = local.field_8;
                                                local.field_14 = -local.field_14;
                                                x_14 = local.field_14;
                                                x_8 = local.field_8;
                                                local.field_14 = (x_14 - x_8) * 0.5f;
                                                local.field_8 = (x_14 + x_8) * 0.5f;
                                                if (local.field_14 > local.field_C) {
                                                    local.field_C = local.field_14;
                                                    x_C4 = local.field_C;
                                                    x_34 = local2.field_34;
                                                }
                                                else {
                                                    local.field_C = local.field_8;
                                                    x_C4 = local.field_C;
                                                    x_34 = local2.field_34;
                                                }
                                            }
                                        }
                                    }
                                    local.field_C = x_C4 / local2.field_0;
                                    local.field_0 = local.field_10 - local.field_0;
                                    x_0 = local.field_0;
                                    local.field_8 = x_0 / x_34;
                                    x_82 = local.field_8;
                                    if (0.0f > x_82) {
                                        x_20 = local2.field_20;
                                        if (x_20 > x_82) {
                                            x_2C2 = local2.field_2C;
                                            local.field_0 = (x_34 * x_2C2 - x_20) * -2.0f;
                                            x_04 = local.field_0;
                                            local.field_10 = x_20 * x_20 - x_2C2 * (x_0 + x_0);
                                            local.field_14 = x_04 * x_04 - local.field_10 * 4.0f;
                                            x_142 = local.field_14;
                                            if (!(0.0f > x_142)) {
                                                local.field_10 = std::sqrt(x_142);
                                                local.field_14 = local.field_10;
                                                local.field_0 = -local.field_0;
                                                x_02 = local.field_0;
                                                x_144 = local.field_14;
                                                local.field_0 = (x_02 - x_144) * -0.5f;
                                                local.field_10 = (x_02 + x_144) * -0.5f;
                                                if (local.field_8 > local.field_0) {
                                                    local.field_8 = local.field_0;
                                                    x_82 = local.field_8;
                                                }
                                                else {
                                                    local.field_8 = local.field_10;
                                                    x_82 = local.field_8;
                                                }
                                            }
                                        }
                                    }
                                    x_C2 = local.field_C;
                                    local.field_8 = x_82 / local2.field_0;
                                    if (!(x_C2 > -2.0f)) {
                                        leave = true;
                                        break;
                                    }
                                    x_83 = local.field_8;
                                    if (!(2.0f > x_83)) {
                                        leave = true;
                                        break;
                                    }
                                    if (!(x_C2 > 1.0f)) {
                                        ++local2.field_4;
                                        value_C = bitsOf(local.field_C);
                                        if (!(-0.5f > x_83)) {
                                            exe::ShipAi_MarkThrottleBandBlocked(self, local.field_8, value_C);
                                            leave = true;
                                            break;
                                        }
                                        exe::ShipAi_MarkThrottleBandBlocked(self, -2.0f, value_C);
                                        if (!(local.field_C > 0.85f)) {
                                            leave = true;
                                            break;
                                        }
                                        x_43 = local.field_4;
                                        x_10 = local2.field_10;
                                        value2 = 1;
                                        break;
                                    }
                                    if (!(-0.5f > x_83)) {
                                        ++local2.field_4;
                                        exe::ShipAi_MarkThrottleBandBlocked(self, local.field_8, 2.0f);
                                        leave = true;
                                        break;
                                    }
                                    x_43 = local.field_4;
                                    local.field_0 = local.field_C - 1.0f;
                                    x_03 = local.field_0;
                                    local.field_0 = (local.field_8 + 0.5f) * -2.0f;
                                    x_10 = local2.field_10;
                                    if (!(local.field_0 > x_03)) {
                                        ++local2.field_14;
                                        value2 = 1;
                                        break;
                                    }
                                    ++local2.field_8;
                                    value2 = 0;
                                    break;
                                }
                            }
                            pointer<ShipAi>(value_4043)->items_46[30] = 1;
                            leave = true;
                        }
                        else {
                            local2.field_1C = bitsOf(x_43);
                            local.field_0 = floatOf(local2.field_1C & 0x7FFFFFFFu);
                            if (2e+01f + x_10 > local.field_0) {
                                value2 = 0;
                            }
                            else {
                                leave = true;
                            }
                        }
                    } while (false);
                    if (!leave) {
                        do {
                            leave2 = false;
                            if (local2.field_C > 1.5707964f) {
                                if (local2.field_C > 3.0019665f) {
                                    if (!(x_43 >= 0.0f)) {
                                        self->field_34C = local.field_18 + self->field_34C;
                                        self->field_350 += local.field_1C;
                                        leave2 = true;
                                        break;
                                    }
                                    local2.field_3C = -local.field_18;
                                    local2.field_40 = -local.field_1C;
                                    self->field_34C = local2.field_3C + self->field_34C;
                                    self->field_350 += local2.field_40;
                                    leave2 = true;
                                    break;
                                }
                                x_203 = local.field_20;
                                if (!(0.0f > local.field_24)) {
                                    local.field_4 = x_203 + local.field_4;
                                    x11 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                    x_44 = local.field_4;
                                    if (!(x11 > x_44) && x_10 + 3e+01f > x_44) {
                                        x6 = self->field_34C + local.field_18;
                                        break;
                                    }
                                    local2.field_50 = pointer<ShipAi>(value_4043)->classReference168 * -2.0f;
                                    local2.field_54 = -2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                    self->field_34C += local2.field_50;
                                    self->field_350 = local2.field_54 + self->field_350;
                                    leave2 = true;
                                    break;
                                }
                                local.field_4 = x_203 - local.field_4;
                                x4 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                x_4 = local.field_4;
                                if (x4 > x_4 || !(x_10 + 3e+01f > x_4)) {
                                    local2.field_44 = pointer<ShipAi>(value_4043)->classReference168 * -2.0f;
                                    local2.field_48 = -2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                    self->field_34C = local2.field_44 + self->field_34C;
                                    self->field_350 = local2.field_48 + self->field_350;
                                    leave2 = true;
                                    break;
                                }
                            }
                            else if (0.13962634f > local2.field_C) {
                                if (x_43 >= 0.0f) {
                                    local2.field_5C = -local.field_18;
                                    local2.field_60 = -local.field_1C;
                                    self->field_34C = local2.field_5C + self->field_34C;
                                    self->field_350 = local2.field_60 + self->field_350;
                                    leave2 = true;
                                    break;
                                }
                            }
                            else {
                                x_202 = local.field_20;
                                if (0.0f > local.field_24) {
                                    local.field_4 = x_202 - local.field_4;
                                    x2 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                    x_45 = local.field_4;
                                    if (x2 > x_45 || !(x_10 + 3e+01f > x_45)) {
                                        local2.field_68 = pointer<ShipAi>(value_4043)->classReference168 * 2.0f;
                                        local2.field_6C = 2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                        self->field_34C = local2.field_68 + self->field_34C;
                                        self->field_350 = local2.field_6C + self->field_350;
                                        leave2 = true;
                                        break;
                                    }
                                }
                                else {
                                    local.field_4 = x_202 + local.field_4;
                                    x10 = u8(value2) == 0 ? 0.0f : -(3e+01f + x_10);
                                    x_42 = local.field_4;
                                    if (x10 > x_42 || !(x_10 + 3e+01f > x_42)) {
                                        local2.field_70.field_4 = pointer<ShipAi>(value_4043)->classReference168 * 2.0f;
                                        local2.field_78 = 2.0f * pointer<ShipAi>(value_4043)->flag3e8;
                                        self->field_34C += local2.field_70.field_4;
                                        self->field_350 = local2.field_78 + self->field_350;
                                        leave2 = true;
                                        break;
                                    }
                                }
                            }
                            x6 = local.field_18 + self->field_34C;
                        } while (false);
                        if (!leave2) {
                            self->field_34C = x6;
                            self->field_350 = local.field_1C + self->field_350;
                        }
                    }
                }
            }
            else {
                local.field_0 = floatOf(value_4042);
                if (value_4042 != 0u) {
                    const s32 value4 = value_4042 + 76;
                    local.field_10 = floatOf(value4);
                    pointer<CallbackOwner>(value4)->field_0 = kTable_ObservedOwnerBase;
                    const s32 value_14 = pointer<CallbackOwner>(value4)->field_14;
                    if (value_14 != 0) exe::Observer_UnregisterPair(value_14, value4);
                    exe::CallbackOwner_Destroy(value4);
                    const u32 value5 = value_4042 + 52;
                    local.field_0 = floatOf(value5);
                    pointer<ShipAi>(value5)->turnBudget08 = kTable_ShipAiPathNode;
                    const s32 value_0 = bitsOf(pointer<ShipAi>(value5)->deadline158.field_0);
                    if (value_0 != 0) exe::Observer_UnregisterPair(value_0, value5);
                    exe::CallbackOwner_Destroy(value5);
                    exe::free(value_4042);
                }
                const s32 value_4003 = self->items_400[0];
                const s32 value_C2 = bitsOf(local.field_C);
                if (value_C2 >= value_4003 - 1) {
                    self->items_404[value_C2] = 0u;
                }
                else {
                    self->items_404[value_C2] = at<s32>(self, value_4003 * 4 + 1024);
                }
                --self->items_400[0];
                value = value_C2 - 1;
                local.field_C = floatOf(value);
            }
            ++value;
            value_4002 = self->items_400[0];
            local.field_C = floatOf(value);
        } while (value < value_4002);
        const s32 value_142 = local2.field_14;
        const s32 value_8 = local2.field_8;
        if (value_142 != 0 || value_8 != 0) {
            s32 value6{};
            ShipAi* shipAi{};
            float x14{};
            do {
                local2.field_0 = local2.field_20 / local2.field_0;
                if (local2.field_4 == 0) {
                    local2.field_1C = value_8 - value_142;
                    shipAi = as<ShipAi>(&self->field_4);
                    if (!(local2.field_0 >= float(local2.field_1C) * 0.25f)) break;
                }
                else {
                    shipAi = as<ShipAi>(&self->field_4);
                    exe::ShipAi_SnapThrottleToProfile(shipAi, value_8, &local2, -1.0f, 1.0f);
                    if (!(local2.field_0 >= 0.0f)) break;
                }
                x14 = -2.0f;
                value6 = floatBits(0.98f);
                exe::ShipAi_AddThrottleProfileBand(shipAi, x14, value6, 10);
                return;
            } while (false);
            x14 = -0.48f;
            value6 = 0x40000000;
            exe::ShipAi_AddThrottleProfileBand(shipAi, x14, value6, 10);
        }
    }
}

// 9E2F10
void ShipAiGoalMember_OnObservedReleased(ShipAi* self, s32 extra, Object_22* object) {
    const s32 value_0 = bitsOf(self->deadline158.field_0);
    if (pointer<Observer>(value_0)->field_C8 == 0) exe::EntityPose_RefreshWorld(value_0, extra);
    auto* vector3f = as<Vector3f>(&self->deadline158.field_4);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(vector3f, &place, value_0 + 204);
    vector3f->field_0 = place.x;
    vector3f->field_4 = place.y;
    vector3f->field_8 = bitsOf(place.z);
    part<u8>(self->classReference168, 0) = 1;
    const s32 result = callVirtual<s32>(object, 1);
    if (result == s32(bitsOf(self->deadline158.field_0))) {
        self->deadline158.field_0 = 0.0f;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 9E3330
// to polish: block left with break, long
void ShipAiPathSearch_ExpandEdge(s32 value, float x1, s32 arg2) {
    s32 local2{};
    local2 = arg2;
    s32 local22 = local2;
    Object_24 local{};
    float x_8{};
    s32 value_8{};
    float x_4{};
    s32 value_C{};
    float x_82{};
    float x_42{};
    float x_83{};
    float x_43{};
    s32 value_C2{};
    s32 value_82{};
    s32 value_0{};
    float x_84{};
    s32 local23{};
    float x_44{};
    for (;;) {
        if (bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8) == 0u && pointer<ShipAiPathSearch>(value)->field_18.field_C == 0) {
            return;
        }
        ++local22;
        exe::ShipAiPathNode_DecideDirection(value);
        if (pointer<ShipAiPathSearch>(value)->field_4 == -1) {
            if (pointer<ShipAiPathSearch>(value)->field_18.field_19 != 0) {
                value = bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8);
                continue;
            }
            local2 = 0;
            local.field_0 = 0;
            if (!exe::ShipAiPathSearch_ProbeEdge(value, -1, &local, &local2, x1) || local22 >= 150) {
                pointer<ShipAiPathSearch>(value)->field_18.field_19 = 1;
                return;
            }
            do {
                local23 = local2;
                if (local23 != 0) {
                    value_8 = bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8);
                    if (pointer<ShipAiPathNode>(local23)->zone != pointer<ShipAiPathSearch>(value_8)->field_8 || pointer<ShipAiPathNode>(local23)->corner != pointer<ShipAiPathSearch>(value_8)->field_C) {
                        local.field_4 = pointer<ShipAiPathSearch>(value)->field_18.field_0 - pointer<ShipAiPathNode>(local23)->place.field_0;
                        local.field_8 = pointer<ShipAiPathSearch>(value)->field_18.field_4 - pointer<ShipAiPathNode>(local23)->place.field_4;
                        x_84 = local.field_8;
                        x_44 = local.field_4;
                        if (!(25.0f > x_84 * x_84 + x_44 * x_44)) break;
                    }
                    callVirtual(pointer<void>(local23), 0, {1});
                    local23 = 0;
                }
            } while (false);
            do {
                value_0 = local.field_0;
                if (value_0 != 0) {
                    value_82 = bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8);
                    if (pointer<ShipAiPathNode>(value_0)->zone != pointer<ShipAiPathSearch>(value_82)->field_8 || pointer<ShipAiPathNode>(value_0)->corner != pointer<ShipAiPathSearch>(value_82)->field_C) {
                        local.field_4 = pointer<ShipAiPathSearch>(value)->field_18.field_0 - pointer<ShipAiPathNode>(value_0)->place.field_0;
                        local.field_8 = pointer<ShipAiPathSearch>(value)->field_18.field_4 - pointer<ShipAiPathNode>(value_0)->place.field_4;
                        x_83 = local.field_8;
                        x_43 = local.field_4;
                        if (!(25.0f > x_83 * x_83 + x_43 * x_43)) break;
                    }
                    callVirtual(pointer<void>(value_0), 0, {1});
                    value_0 = 0;
                }
                if (local23 == 0) {
                    pointer<ShipAiPathSearch>(value)->field_18.field_19 = 1;
                    return;
                }
            } while (false);
            at<s32>(pointer<u8>(bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8)), 40) = 0;
            if (local23 == 0) {
                exe::ShipAiPathNode_LinkNext(value_0, pointer<ShipAiPathSearch>(value)->field_18.field_8);
                exe::ShipAiPathNode_LinkNext(value, value_0);
                return;
            }
            if (value_0 == 0) {
                exe::ShipAiPathNode_LinkNext(local23, pointer<ShipAiPathSearch>(value)->field_18.field_8);
                exe::ShipAiPathNode_LinkNext(value, local23);
                return;
            }
            if (at<s32>(pointer<u8>(bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8)), 44) != 0) {
                auto* allocate2 = as<ShipAiPathNode>(allocate(84u));
                s32 init{};
                if (!allocate2) {
                    init = 0;
                }
                else {
                    const s32 value_83 = bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8);
                    init = exe::ShipAiPathNode_Init(allocate2, value_83 + 24, pointer<ShipAiPathSearch>(value_83)->field_40);
                }
                exe::ShipAiPathNode_LinkNext(init, pointer<ShipAiPathSearch>(value)->field_18.field_8);
                pointer<ShipAiPathSearch>(value)->field_18.field_8 = floatOf(init);
            }
            exe::ShipAiPathNode_LinkAlt(value_0, pointer<ShipAiPathSearch>(value)->field_18.field_8);
            exe::ShipAiPathNode_LinkNext(local23, pointer<ShipAiPathSearch>(value)->field_18.field_8);
            if (pointer<ShipAiPathSearch>(value)->field_18.field_C != 0) {
                auto* allocate3 = as<ShipAiPathNode>(allocate(84u));
                s32 init2{};
                if (!allocate3) {
                    init2 = 0;
                }
                else {
                    init2 = exe::ShipAiPathNode_Init(allocate3, value + 24, pointer<ShipAiPathSearch>(value)->field_40);
                }
                exe::ShipAiPathNode_LinkNext(init2, value_0);
                exe::ShipAiPathNode_LinkAlt(init2, local23);
                exe::ShipAiPathNode_LinkNext(value, init2);
                return;
            }
        }
        else {
            if (pointer<ShipAiPathSearch>(value)->field_18.field_1A != 0) {
                value = pointer<ShipAiPathSearch>(value)->field_18.field_C;
                continue;
            }
            local2 = 0;
            local.field_0 = 0;
            if (!exe::ShipAiPathSearch_ProbeEdge(value, 1, &local, &local2, x1) || local22 >= 150) {
                pointer<ShipAiPathSearch>(value)->field_18.field_1A = 1;
                return;
            }
            do {
                local23 = local2;
                if (local23 != 0) {
                    value_C2 = pointer<ShipAiPathSearch>(value)->field_18.field_C;
                    if (pointer<ShipAiPathNode>(local23)->zone != pointer<ShipAiPathSearch>(value_C2)->field_8 || pointer<ShipAiPathNode>(local23)->corner != pointer<ShipAiPathSearch>(value_C2)->field_C) {
                        local.field_4 = pointer<ShipAiPathSearch>(value)->field_18.field_0 - pointer<ShipAiPathNode>(local23)->place.field_0;
                        local.field_8 = pointer<ShipAiPathSearch>(value)->field_18.field_4 - pointer<ShipAiPathNode>(local23)->place.field_4;
                        x_82 = local.field_8;
                        x_42 = local.field_4;
                        if (!(25.0f > x_82 * x_82 + x_42 * x_42)) break;
                    }
                    callVirtual(pointer<void>(local23), 0, {1});
                    local23 = 0;
                }
            } while (false);
            do {
                value_0 = local.field_0;
                if (value_0 != 0) {
                    value_C = pointer<ShipAiPathSearch>(value)->field_18.field_C;
                    if (pointer<ShipAiPathNode>(value_0)->zone != pointer<ShipAiPathSearch>(value_C)->field_8 || pointer<ShipAiPathNode>(value_0)->corner != pointer<ShipAiPathSearch>(value_C)->field_C) {
                        local.field_4 = pointer<ShipAiPathSearch>(value)->field_18.field_0 - pointer<ShipAiPathNode>(value_0)->place.field_0;
                        local.field_8 = pointer<ShipAiPathSearch>(value)->field_18.field_4 - pointer<ShipAiPathNode>(value_0)->place.field_4;
                        x_8 = local.field_8;
                        x_4 = local.field_4;
                        if (!(25.0f > x_8 * x_8 + x_4 * x_4)) break;
                    }
                    callVirtual(pointer<void>(value_0), 0, {1});
                    value_0 = 0;
                }
                if (local23 == 0) {
                    pointer<ShipAiPathSearch>(value)->field_18.field_1A = 1;
                    return;
                }
            } while (false);
            at<s32>(pointer<u8>(pointer<ShipAiPathSearch>(value)->field_18.field_C), 44) = 0;
            if (local23 == 0) {
                exe::ShipAiPathNode_LinkAlt(value_0, pointer<ShipAiPathSearch>(value)->field_18.field_C);
                exe::ShipAiPathNode_LinkAlt(value, value_0);
                return;
            }
            if (value_0 == 0) {
                exe::ShipAiPathNode_LinkAlt(local23, pointer<ShipAiPathSearch>(value)->field_18.field_C);
                exe::ShipAiPathNode_LinkAlt(value, local23);
                return;
            }
            if (at<s32>(pointer<u8>(pointer<ShipAiPathSearch>(value)->field_18.field_C), 40) != 0) {
                auto* allocate4 = as<ShipAiPathNode>(allocate(84u));
                s32 init3{};
                if (!allocate4) {
                    init3 = 0;
                }
                else {
                    const s32 value_C3 = pointer<ShipAiPathSearch>(value)->field_18.field_C;
                    init3 = exe::ShipAiPathNode_Init(allocate4, value_C3 + 24, pointer<ShipAiPathSearch>(value_C3)->field_40);
                }
                exe::ShipAiPathNode_LinkAlt(init3, pointer<ShipAiPathSearch>(value)->field_18.field_C);
                pointer<ShipAiPathSearch>(value)->field_18.field_C = init3;
            }
            exe::ShipAiPathNode_LinkAlt(value_0, pointer<ShipAiPathSearch>(value)->field_18.field_C);
            exe::ShipAiPathNode_LinkNext(local23, pointer<ShipAiPathSearch>(value)->field_18.field_C);
            if (bitsOf(pointer<ShipAiPathSearch>(value)->field_18.field_8) != 0u) {
                auto* allocate5 = as<ShipAiPathNode>(allocate(84u));
                s32 init4{};
                if (!allocate5) {
                    init4 = 0;
                }
                else {
                    init4 = exe::ShipAiPathNode_Init(allocate5, value + 24, pointer<ShipAiPathSearch>(value)->field_40);
                }
                exe::ShipAiPathNode_LinkNext(init4, value_0);
                exe::ShipAiPathNode_LinkAlt(init4, local23);
                exe::ShipAiPathNode_LinkAlt(value, init4);
                return;
            }
        }
        exe::ShipAiPathNode_LinkNext(value, value_0);
        exe::ShipAiPathNode_LinkAlt(value, local23);
        return;
    }
}

// 9E3780
// to polish: 15 places without a name, block left with break
u8 ShipAi_RequestPathPlan(ShipAi* self, Vector2f* vector2f, Object_29* object, s32 arg3, s32 arg4) {
    Math& math = argumentObject<Math>(3);
    if (at<s32>(self, 28) == 2) return 0;
    const s32 value_0 = bitsOf(math.field_0);
    Vector2f vector2f2{};
    for (;;) {
        const s32 value = at<s32>(self, 28);
        if (value == 0) break;
        if (self->field_38 != value_0) return 0;
        if (value > 3) {
            const s32 value2 = at<s32>(self, 32);
            if (value2 != 0) {
                auto* shipAiPathNode_8 = pointer<ShipAiPathNode>(value2)->place.shipAiPathNode_8.get();
                if (shipAiPathNode_8) {
                    vector2f2.field_10 = object->field_0 - self->field_40;
                    vector2f2.field_14 = object->field_4 - at<float>(self, 68);
                    const float x_14 = vector2f2.field_14;
                    const float x_10 = vector2f2.field_10;
                    if (!(self->value170 > x_14 * x_14 + x_10 * x_10)) return 0;
                    auto* math2 = &self->deadline158;
                    s32 value3{};
                    if (0.0f >= self->deadline158.field_0) {
                        vector2f2.field_10 = vector2f->field_0 - pointer<ShipAiPathNode>(value2)->place.field_0;
                        vector2f2.field_14 = vector2f->field_4 - pointer<ShipAiPathNode>(value2)->place.field_4;
                        vector2f2.field_8 = shipAiPathNode_8->place.field_0 - pointer<ShipAiPathNode>(value2)->place.field_0;
                        vector2f2.field_C = bitsOf(shipAiPathNode_8->place.field_4 - pointer<ShipAiPathNode>(value2)->place.field_4);
                        vector2f2.field_0 = vector2f2.field_8;
                        vector2f2.field_4 = floatOf(vector2f2.field_C);
                        const float x_142 = vector2f2.field_14;
                        const float x_102 = vector2f2.field_10;
                        const float value14c = self->value14c;
                        math.field_0 = x_142 * x_142 + x_102 * x_102;
                        if (math.field_0 > value14c) {
                            const s32 value_3C = self->field_3C;
                            math2->field_0 = 1.5f;
                            if (value_3C != 0) {
                                math.field_0 = 1e+02f;
                                const float minFloatByRef = exe::Math_MinFloatByRef(&math, value_3C + 2504);
                                math.field_0 = minFloatByRef / pointer<Object_30>(value_3C)->field_538->field_500;
                                math2->field_0 = exe::Math_MinFloatByRef(math2, &math);
                            }
                            math.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f2);
                            const float x_0 = math.field_0;
                            vector2f2.field_0 = vector2f2.field_8 / x_0;
                            vector2f2.field_4 = floatOf(vector2f2.field_C) / x_0;
                            const float x_4 = vector2f2.field_4;
                            const float x_02 = vector2f2.field_0;
                            math.field_0 = x_4 * vector2f2.field_14 + x_02 * vector2f2.field_10;
                            const float x_03 = math.field_0;
                            if (!(x_03 > 0.0f)) {
                                value3 = 0;
                                return u8(value3);
                            }
                            vector2f2.field_10 = x_02 * x_03;
                            vector2f2.field_14 = x_4 * x_03;
                            vector2f2.field_8 = vector2f2.field_10 + pointer<ShipAiPathNode>(value2)->place.field_0;
                            vector2f2.field_C = bitsOf(pointer<ShipAiPathNode>(value2)->place.field_4 + vector2f2.field_14);
                            vector2f2.field_10 = vector2f->field_0 - vector2f2.field_8;
                            vector2f2.field_14 = vector2f->field_4 - floatOf(vector2f2.field_C);
                            const float x_143 = vector2f2.field_14;
                            const float x_103 = vector2f2.field_10;
                            math.field_0 = x_143 * x_143 + x_103 * x_103;
                            if (math.field_0 > value14c) return 0;
                        }
                    }
                    value3 = 1;
                    return u8(value3);
                }
            }
            exe::ShipAiPathPlan_Reset(self);
            return 1;
        }
        if (bitsOf(self->classReference168) != 0u) {
            vector2f2.field_10 = object->field_0 - self->field_40;
            vector2f2.field_14 = object->field_4 - at<float>(self, 68);
            const float x_144 = vector2f2.field_14;
            const float x_104 = vector2f2.field_10;
            if (!(self->value170 > x_144 * x_144 + x_104 * x_104)) return 0;
            return 1;
        }
        exe::ShipAiPathPlan_Reset(self);
        if (at<s32>(self, 28) == 2) return 0;
    }
    do {
        const float x_42 = object->field_4;
        vector2f2.field_10 = vector2f->field_0;
        vector2f2.field_14 = vector2f->field_4;
        const float x_04 = object->field_0;
        self->field_40 = x_04;
        at<float>(self, 68) = object->field_4;
        self->field_38 = value_0;
        vector2f2.field_0 = x_04;
        vector2f2.field_4 = x_42;
        self->field_30 = 1e+07f;
        at<s32>(self, 28) = 1;
        auto* singleton = exe::AvoidZoneManager_GetSingleton(0);
        auto* zoneContainingPoint = exe::AvoidZoneManager_ZoneContainingPoint(singleton, &vector2f2, self->field_38);
        float lengthWithCutoff{};
        if (!zoneContainingPoint) {
            auto* singleton2 = exe::AvoidZoneManager_GetSingleton(0);
            auto* groupForLayerOrBelow = exe::AvoidZoneManager_GroupForLayerOrBelow(singleton2, self->field_38);
            if (!groupForLayerOrBelow) break;
            exe::AvoidZoneGroup_NearestBoundaryPoint(groupForLayerOrBelow, &vector2f2.field_8, &vector2f2, s32(floatBits(1e+05f)), 1.0f);
            at<float>(&vector2f2, 24) = vector2f2.field_8 - vector2f2.field_0;
            vector2f2.field_1C = floatOf(vector2f2.field_C) - vector2f2.field_4;
            lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f2.field_18);
            if (!(lengthWithCutoff >= 1.0f)) break;
        }
        else {
            auto* pushPointOutside = exe::AvoidZone_PushPointOutside(zoneContainingPoint, &vector2f2.field_18, &vector2f2, 1e+01f, 1);
            vector2f2.field_0 = pushPointOutside->field_0;
            vector2f2.field_4 = pushPointOutside->field_4;
            lengthWithCutoff = 0.0f;
        }
        self->field_30 = lengthWithCutoff;
    } while (false);
    auto* singleton3 = exe::AvoidZoneManager_GetSingleton(0);
    auto* zoneContainingPoint2 = exe::AvoidZoneManager_ZoneContainingPoint(singleton3, vector2f, self->field_38);
    if (zoneContainingPoint2) {
        auto* pushPointOutside2 = exe::AvoidZone_PushPointOutside(zoneContainingPoint2, &vector2f2.field_18, vector2f, 5.0f, 1);
        vector2f2.field_10 = pushPointOutside2->field_0;
        vector2f2.field_14 = pushPointOutside2->field_4;
    }
    auto* allocate2 = as<ShipAiPathNode>(allocate(84u));
    s32 init{};
    if (!allocate2) {
        init = 0;
    }
    else {
        init = exe::ShipAiPathNode_Init(allocate2, &vector2f2.field_10, self->field_38);
    }
    at<s32>(self, 32) = init;
    auto* allocate3 = as<ShipAiPathNode>(allocate(84u));
    s32 init2{};
    if (!allocate3) {
        init2 = 0;
    }
    else {
        init2 = exe::ShipAiPathNode_Init(allocate3, &vector2f2, self->field_38);
    }
    self->classReference168 = floatOf(init2);
    exe::ShipAiPathNode_LinkNext(at<s32>(self, 32), init2);
    const float result = callVirtualFloat(pointer<void>(self->field_3C), 20);
    const s32 value4 = at<s32>(self, 32);
    pointer<ShipAiPathNode>(value4)->seed = result;
    pointer<ShipAiPathNode>(value4)->isStart = 1;
    return 1;
}

// 9E3C00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9E3C00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word58 = ebx;
    word5C = ebp;
    ebp = arg1;
    fpu.push(memory<float>(ebp));
    ebx = 0;
    memory<float>(ecx + 0x60) = float(fpu.pop());
    word38 = ecx;
    fpu.push(memory<float>(ebp + 4));
    memory<float>(ecx + 0x64) = float(fpu.pop());
    memory<u32>(ecx + 0x4C) = x0.u[0];
    fpu.push(memory<float>(ebp));
    memory<float>(ecx + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    memory<float>(ecx + 0x54) = float(fpu.pop());
    memory<u32>(ebp + 0x1C) = ebx;
    memory<u32>(ebp + 0x18) = ebx;
    if (memory<u32>(ecx + 0x20) != ebx) goto at9E3C68;
    memory<u32>(ecx + 0x34) = ebx;
    fpu.push(memory<float>(ebp));
    memory<float>(ebp + 8) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    memory<float>(ebp + 0xC) = float(fpu.pop());
    memory<u8>(ebp + 0x21) = u8(u8(ebx));
    fpu.push(memory<float>(ebp));
    memory<u8>(ebp + 0x20) = u8(u8(ebx));
    memory<float>(ebp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    memory<float>(ebp + 0x14) = float(fpu.pop());
    ebp = word5C;
    ebx = word58;
    c.esp = entry + 8; return;
at9E3C68:
    memory<u8>(ebp + 0x21) = u8(1);
    edx = memory<u32>(ecx + 0x34);
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word60 = esi;
    esi = memory<u32>(ecx + 0x20);
    if (less || zero) goto at9E3D10;
    goto at9E3C80;
at9E3C80:
    if (memory<u32>(esi + 4) != ebx) goto at9E3CE1;
    ecx = memory<u32>(esi + 0x20);
    if (ecx != ebx) goto at9E3C99;
    eax = 0;
    setLow(eax, (memory<u32>(esi + 0x24) != ebx) ? 1 : 0);
    memory<u32>(esi + 4) = eax;
    goto at9E3CE1;
at9E3C99:
    eax = memory<u32>(esi + 0x24);
    if (eax != ebx) goto at9E3CA9;
    memory<u32>(esi + 4) = 0xFFFFFFFFu;
    goto at9E3CE1;
at9E3CA9:
    fpu.push(memory<float>(esi + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x3C));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<float>(esi + 0x50));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x3C));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at9E3CDA;
    memory<u32>(esi + 4) = 0xFFFFFFFFu;
    goto at9E3CE1;
at9E3CDA:
    memory<u32>(esi + 4) = 1;
at9E3CE1:
    eax = memory<u32>(esi + 0x24);
    if (eax == ebx) goto at9E3CF2;
    if (memory<u32>(esi + 4) != 1) goto at9E3CF2;
    esi = eax;
    goto at9E3D05;
at9E3CF2:
    eax = memory<u32>(esi + 0x20);
    if (eax == ebx) goto at9E3D03;
    if (memory<u32>(esi + 4) != 0xFFFFFFFFu) goto at9E3D03;
    esi = eax;
    goto at9E3D05;
at9E3D03:
    esi = 0;
at9E3D05:
    edx -= 1;
    if (s32(edx) > s32(ebx)) goto at9E3C80;
at9E3D10:
    word64 = edi;
    ecx = esi;
    enter(c, entry - 0x64, game::exe::fn::ships::BSP_ShipAiPathNode_DecideDirection, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x118);  // ShipAiPathNode_DecideDirection
    edi = memory<u32>(esi + 0x24);
    if (edi == ebx) goto at9E3D25;
    if (memory<u32>(esi + 4) == 1) goto at9E3D36;
at9E3D25:
    edi = memory<u32>(esi + 0x20);
    if (edi == ebx) goto at9E3D32;
    if (memory<u32>(esi + 4) == 0xFFFFFFFFu) goto at9E3D36;
at9E3D32:
    edi = 0;
    goto at9E3D5B;
at9E3D36:
    if (edi == ebx) goto at9E3D5B;
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::ships::BSP_ShipAiPathNode_DecideDirection, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x141);  // ShipAiPathNode_DecideDirection
    eax = memory<u32>(edi + 0x24);
    if (eax == ebx) goto at9E3D4E;
    if (memory<u32>(edi + 4) == 1) goto at9E3D5D;
at9E3D4E:
    eax = memory<u32>(edi + 0x20);
    if (eax == ebx) goto at9E3D5B;
    if (memory<u32>(edi + 4) == 0xFFFFFFFFu) goto at9E3D5D;
at9E3D5B:
    eax = 0;
at9E3D5D:
    ebx = eax;
    if (ebx != 0) goto at9E3D88;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(ebp + 0x20) = u8(1);
    if (!zero) goto at9E3D84;
    fpu.push(memory<float>(ebp));
    memory<float>(ebp + 8) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    memory<float>(ebp + 0xC) = float(fpu.pop());
    memory<u32>(ebp + 0x1C) = edi;
    edi = word64;
    esi = word60;
    ebp = word5C;
    ebx = word58;
    c.esp = entry + 8; return;
at9E3D84:
    ebx = edi;
    goto at9E3D8C;
at9E3D88:
    memory<u8>(ebp + 0x20) = u8(0);
at9E3D8C:
    eax = memory<u32>(edi + 0x10);
    if (eax != 0) goto at9E3D96;
    eax = edi + 0x18;
at9E3D96:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word2C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word28 = x0.u[0];
    if (memory<u32>(edi + 0x10) == 0) goto at9E3E07;
    ecx = word38;
    eax = memory<u32>(ecx + 0x3C);
    edx = memory<u32>(eax + 0xB40);
    edx = edx * 0x54u;
    ecx = edx + eax + 0xA98;
    eax = entry - 0x2C;
    word68 = eax;
    enter(c, entry - 0x68, game::exe::fn::other::BSP_UnitAiOrder_TurnLimitAt, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x1D2);  // UnitAiOrder_TurnLimitAt
    eax = memory<u32>(edi + 0x10);
    part<float>(arg1, 0) = float(fpu.pop());
    eax += 0x10u;
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 4));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word28, 0));
    part<float>(word28, 0) = float(fpu.pop());
at9E3E07:
    { const u32 bits = memory<u32>(ebp); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 4); x0 = {}; x0.u[0] = bits; }
    word20 = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x18));
    ebx += 0x18u;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x1C));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], part<float>(word20, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9E3E96;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word54, 0) = float(fpu.pop());
    goto at9E3EA1;
at9E3E96:
    x0 = {};
     fpu.drop();
    word54 = x0.u[0];
at9E3EA1:
    esi = word38;
    ecx = memory<u32>(esi + 0x3C);
    ecx = memory<u32>(ecx + 0x538);
    enter(c, entry - 0x64, game::exe::fn::ship::turnRadius, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x2B3);  // ShipClass_GetTurnRadius
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    edx = memory<u32>(esi + 0x3C);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x9C8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9E3F07;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word50, 0) = float(fpu.pop());
    goto at9E3F12;
at9E3F07:
    x0 = {};
     fpu.drop();
    word50 = x0.u[0];
at9E3F12:
    fpu.push(part<float>(word1C, 0));
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9E3F49;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(word48, 0) = float(fpu.pop());
    goto at9E3F54;
at9E3F49:
    x0 = {};
     fpu.drop();
    word48 = x0.u[0];
at9E3F54:
    { const u32 left = memory<u32>(edi + 0x20), right = 0, result = u32(left - right); zero = result == 0; }
    part<u8>(arg1, 0) = u8(0);
    if (!zero) goto at9E3F69;
    if (memory<u32>(edi + 0x24) == 0) goto at9E4197;
at9E3F69:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > part<float>(word48, 0)) goto at9E4197;
    fpu.push(part<float>(word50, 0));
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    fpu[0] = -fpu[0];
    memory<u8>(ebp + 0x20) = u8(0);
    part<float>(word50, 0) = float(fpu.pop());
    memory<u32>(ebp + 0x10) = x0.u[0];
    fpu.push(part<float>(word34, 0));
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word50, 0));
    ecx = entry - 0x34;
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(ebp + 0x14) = x0.u[0];
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word50, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word30, 0), fpu[0]);
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word14, 0) = float(fpu[0]);
    fpu.push(part<float>(word4C, 0));
    part<float>(word10, 0) = float(fpu[0]);
    fpu.push(part<float>(word1C, 0));
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word50, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word18, 0), fpu[0]);
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word4C, 0));
    part<float>(word30, 0) = float(fpu.pop());
    enter(c, entry - 0x64, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x401);  // Vector2f_LengthWithCutoff
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A288));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9E4067;
    { const u8 left = memory<u8>(edi + 0x14), right = 0, result = u8(left - right); less = int64_t(s8(left)) - s8(right) < 0; }
     fpu.drop();
    if (!less) goto at9E4037;
    { const u32 bits = word18; x0 = {}; x0.u[0] = bits; }
    word34 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word1C, 0);
    goto at9E4051;
at9E4037:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word18, 0);
    word34 = x0.u[0];
    { const u32 bits = word1C; x0 = {}; x0.u[0] = bits; }
at9E4051:
    word30 = x0.u[0];
    { const u32 bits = word48; x0 = {}; x0.u[0] = bits; }
    word50 = x0.u[0];
    fpu.push(part<float>(word50, 0));
at9E4067:
    { const u8 left = memory<u8>(ebp + 0x20), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word30, 0), fpu[0]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu.push(part<float>(word34, 0));
    if (!zero) goto at9E40F2;
    fpu.push(part<float>(word18, 0));
    fpu[0] = -fpu[0];
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x18));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x1C));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word1C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word48, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A250));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9E40F2;
    part<u8>(arg1, 0) = u8(1);
at9E40F2:
    fpu.push(part<float>(word38, 0));
    { const u32 bits = word38; x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = entry - 0x34;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    word68 = eax;
    std::swap(fpu[0], fpu[1]);
    ecx = entry - 0x14;
    word6C = ecx;
    part<float>(word34, 0) = float(fpu.pop());
    edx = entry - 0x24;
    word70 = edx;
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    ecx = entry - 0xC;
    word4 = x0.u[0];
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    part<float>(word14, 0) = float(fpu[0]);
    fpu.push(part<float>(word18, 0));
    part<float>(word10, 0) = float(fpu[0]);
    memory<float>(esi + 0x64) = float(fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x60) = float(fpu[0]);
    memory<u32>(esi + 0x4C) = x0.u[0];
    part<float>(wordC, 0) = float(fpu.pop());
    part<float>(word8, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::other::BSP_Circle2f_TangentPointPair, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x567);  // Circle2f_TangentPointPair
    if (s8(memory<u8>(edi + 0x14)) >= 0) goto at9E4185;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = word30; x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
at9E4185:
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word24, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    goto at9E41AB;
at9E4197:
    fpu.push(part<float>(word2C, 0));
    memory<u8>(ebp + 0x20) = u8(1);
    fpu[0] = fpu.sub(fpu[0], part<float>(word24, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
at9E41AB:
    { const u32 left = memory<u32>(edi + 0x20), right = 0, result = u32(left - right); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], part<float>(word20, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    part<float>(word30, 0) = float(fpu.pop());
    if (!zero) goto at9E41EB;
    if (memory<u32>(edi + 0x24) != 0) goto at9E41EB;
    fpu.push(part<float>(word54, 0));
    fpu.push(part<float>(word40, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9E4223;
    { const u32 bits = word54; x0 = {}; x0.u[0] = bits; }
    word40 = x0.u[0];
    goto at9E4223;
at9E41EB:
    fpu.push(part<float>(word54, 0));
    fpu.push(part<float>(word38, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9E4200;
    if (part<u8>(arg1, 0) == 0) goto at9E4223;
at9E4200:
    enter(c, entry - 0x64, game::exe::fn::zones::all, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x605);  // AvoidZoneManager_GetSingleton
    ecx = entry - 0x14;
    word68 = ecx;
    ecx = memory<u32>(esi + 0x38);
    word6C = ebx;
    edx = entry - 0x24;
    word70 = edx;
    word74 = ecx;
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::ai::BSP_AvoidZoneManager_SegmentHitPoint, game::exe::fn::shipAiPathPlan::nextPathPoint + 0x61B);  // AvoidZoneManager_SegmentHitPoint
    if (u8(eax) != 0) goto at9E4223;
    memory<u32>(esi + 0x34) += 1;
at9E4223:
    if (memory<u8>(ebp + 0x20) != 0) goto at9E4249;
    setLow(eax, memory<u8>(edi + 0x14));
    if (s8(u8(eax)) <= 0) goto at9E4237;
    eax = 2;
    goto at9E4240;
at9E4237:
    edx = 0;
    setLow(edx, (u8(eax) != 0) ? 1 : 0);
    eax = edx;
at9E4240:
    memory<u32>(ebp + 0x1C) = eax;
    eax = memory<u32>(edi + 0x10);
    memory<u32>(ebp + 0x18) = eax;
at9E4249:
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9E4280;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    goto at9E428B;
at9E4280:
    x0 = {};
     fpu.drop();
    arg1 = x0.u[0];
at9E428B:
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9E42A5;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    goto at9E42AB;
at9E42A5:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
at9E42AB:
    fpu.push(part<float>(word40, 0));
    word50 = x0.u[0];
    fpu.push(part<float>(word54, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9E42C7;
    { const u32 bits = word54; x0 = {}; x0.u[0] = bits; }
    goto at9E42CD;
at9E42C7:
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
at9E42CD:
    arg1 = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    edi = word64;
    fpu[0] = fpu.div(fpu[0], part<float>(word50, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word34, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    memory<float>(esi + 0x50) = float(fpu[0]);
    fpu.push(part<float>(word30, 0));
    memory<float>(esi + 0x54) = float(fpu[0]);
    esi = word60;
    memory<float>(ebp + 0xC) = float(fpu.pop());
    memory<float>(ebp + 8) = float(fpu.pop());
    ebp = word5C;
    ebx = word58;
    c.esp = entry + 8; return;
}

// 9E4330
ShipAi* ShipAi_NavigationBlockConstruct(ShipAi* self, EntityPose* ship) {
    auto* shipAi = as<ShipAi>(&self->field_4);
    self->turnBudget08 = kTable_ShipAi;
    part<u8>(shipAi->field_40, 1) = 1;
    std::memset(shipAi, 0, 65u);
    auto* object = as<Object_7>(self->items_46);
    object->field_100 = 1;
    std::memset(object, 0, 256u);
    self->field_148 = 0.0f;
    self->field_14C = 0.0f;
    self->field_170 = 0.0f;
    part<u8>(self->field_160, 0) = 0;
    self->field_164 = 0.0f;
    self->field_168 = 0;
    self->field_15C = 1e+11f;
    self->field_158 = 1e+11f;
    exe::ShipAi_NavigationBlockSeedDefaults(&self->field_1AC.field_18);
    self->field_3EA = 0;
    self->field_3E9 = 0;
    self->field_3E8 = 0;
    auto* object2 = &self->field_808;
    s32 value = 11;
    for (;;) {
        object2->field_14 = 0;
        object2->field_0 = 1;
        object2->field_24 = 0;
        object2 = advance(object2, 44);
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    self->field_A3C = 0;
    self->field_A40 = 0;
    self->field_A38 = -1;
    self->field_A24 = 1;
    self->field_A5C = 0;
    self->field_A60 = 0;
    self->field_A58 = -1;
    self->field_A44 = 1;
    self->field_A7C = 0;
    self->field_A80 = 0;
    self->field_A78 = -1;
    self->field_A64 = 1;
    self->field_A1C = 0;
    self->field_A20 = -1.0f;
    self->field_A18 = 0;
    self->field_A90 = 0;
    self->entityPose_3FC.address = addressOf(ship);
    EntityPose* entityPose{};
    if (ship && callVirtual<bool>(ship, 23, {8})) {
        entityPose = ship;
    }
    else {
        entityPose = nullptr;
    }
    self->entityPose_3F8.address = addressOf(entityPose);
    self->field_168 = ship->shipClass_538->field_570;
    const float result = exe::ShipClass_TurnCircleRadiusAtThrottle(self->entityPose_3FC->shipClass_538, 1.0f);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    self->field_3C8 = result;
    self->field_3E4 = entityPose_3FC->field_9C8 * 0.45f;
    float x = entityPose_3FC->shipClass_538->topSpeed * 1.5f;
    const float x2 = entityPose_3FC->field_9C8 * 0.4f;
    if (x2 > x) x = x2;
    self->field_3D4 = x;
    self->field_3D8 = 1.5f * x;
    const float result2 = exe::ShipClass_TurnCircleRadiusAtThrottle(entityPose_3FC->shipClass_538, s32(floatBits(0.9f)));
    auto* entityPose_3FC2 = self->entityPose_3FC.get();
    self->field_3CC = result2;
    float x_4F8 = entityPose_3FC2->shipClass_538->field_4F8;
    if (0.06981317f > x_4F8) x_4F8 = 0.06981317f;
    const float x_3C8 = self->field_3C8;
    self->field_3D0 = x_4F8;
    float x3 = x_3C8 + x_3C8;
    self->field_340 = x3;
    self->field_1AC.field_8 = self->field_3E4 / (result2 * 1.5f);
    const float x_9C8 = entityPose_3FC2->field_9C8;
    self->entityPose_260.address = addressOf(entityPose_3FC2);
    self->field_1AC.field_C = bitsOf(std::sqrt(result2 * result2 - x_9C8 * x_9C8 * 0.25f));
    self->entityPose_2C8.address = addressOf(entityPose_3FC2);
    if (2.5e+02f > x3) x3 = 2.5e+02f;
    self->field_318 = x3;
    self->items_400[0] = 0u;
    self->items_404[128] = 0u;
    self->field_148 = -exe::Random_UniformFloatRange(0, 0, 1.0f);
    self->field_A84 = 0.0f;
    self->field_A88 = 0.0f;
    self->field_A8C = 0.0f;
    self->field_3F0 = 3;
    self->field_3EC = 1;
    self->field_3F4 = 1;
    self->field_3F5 = 0;
    exe::ShipAi_HullPreStep(self, 1);
    return self;
}

// 9E4920
ShipAiSubAttack* function_9E4920(ShipAiSubAttack* self, u32 arg1) {
    exe::ShipAiObserverMember_DestructBody(&self->seeded);
    self->intervalC8 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9DE2F0(Cpu& c) { enterPrivate(c, 0, [&] { return ShipAi_RebuildHullGeometry(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_9E2F10(Cpu& c) { enterPrivate(c, 1, [&] { return ShipAiGoalMember_OnObservedReleased(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_22*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAiDebug_Draw), "auto_ai", "ShipAiDebug_Draw", GAME_MEMBER(ShipAiDebug_Draw)},
    {s32(game::exe::fn::ships::BSP_ShipAi_RebuildHullGeometry), "auto_ai", "ShipAi_RebuildHullGeometry", enter_9DE2F0},
    {EXE_ROW(fn::ships::BSP_ShipAi_NavigationBlockSeedDefaults), "auto_ai", "ShipAi_NavigationBlockSeedDefaults", GAME_MEMBER(ShipAi_NavigationBlockSeedDefaults)},
    {EXE_ROW(fn::other::Unknown_Dtor_009e0130), "auto_ai", "Unknown_Dtor", GAME_MEMBER(Unknown_Dtor)},
    {EXE_ROW(fn::ships::BSP_ShipAi_HullPreStep), "auto_ai", "ShipAi_HullPreStep", GAME_MEMBER(ShipAi_HullPreStep)},
    {EXE_ROW(fn::planes::BSP_ShipAi_BuildThrottleCostProfile), "auto_ai", "ShipAi_BuildThrottleCostProfile", GAME_MEMBER(ShipAi_BuildThrottleCostProfile)},
    {s32(game::exe::fn::ships::BSP_ShipAiGoalMember_OnObservedReleased), "auto_ai", "ShipAiGoalMember_OnObservedReleased", enter_9E2F10},
    {EXE_ROW(fn::ships::BSP_ShipAiPathSearch_ExpandEdge), "auto_ai", "ShipAiPathSearch_ExpandEdge", GAME_MEMBER(ShipAiPathSearch_ExpandEdge)},
    {EXE_ROW(fn::ships::BSP_ShipAi_RequestPathPlan), "auto_ai", "ShipAi_RequestPathPlan", GAME_MEMBER(ShipAi_RequestPathPlan)},
    {EXE_ROW(fn::shipAiPathPlan::nextPathPoint), "auto_ai", "ShipAiPathPlan_NextPathPoint", enter_9E3C00},
    {EXE_ROW(fn::ships::BSP_ShipAi_NavigationBlockConstruct), "auto_ai", "ShipAi_NavigationBlockConstruct", GAME_MEMBER(ShipAi_NavigationBlockConstruct)},
    {EXE_ROW(fn::ai::function_9E4920), "auto_ai", "function_9E4920", GAME_MEMBER(function_9E4920)},
};
extern "C" const x32::Fn k3a_009E04E0 = GAME_MEMBER(ShipAi_BuildThrottleCostProfile); extern "C" void k3_009E04E0(x32::Cpu& c) { k3a_009E04E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E3780 = GAME_MEMBER(ShipAi_RequestPathPlan); extern "C" void k3_009E3780(x32::Cpu& c) { k3a_009E3780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E3C00 = enter_9E3C00; extern "C" void k3_009E3C00(x32::Cpu& c) { k3a_009E3C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4330 = GAME_MEMBER(ShipAi_NavigationBlockConstruct); extern "C" void k3_009E4330(x32::Cpu& c) { k3a_009E4330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DFCB0 = GAME_MEMBER(ShipAi_NavigationBlockSeedDefaults); extern "C" void k3_009DFCB0(x32::Cpu& c) { k3a_009DFCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E0130 = GAME_MEMBER(Unknown_Dtor); extern "C" void k3_009E0130(x32::Cpu& c) { k3a_009E0130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E3330 = GAME_MEMBER(ShipAiPathSearch_ExpandEdge); extern "C" void k3_009E3330(x32::Cpu& c) { k3a_009E3330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009DE2F0 = &::game::xai9ddcc0e::enter_9DE2F0; extern "C" void k3_009DE2F0(x32::Cpu& c) { k3a_009DE2F0(c); }   // K3 direct target (batch 6: adapter of this module)
