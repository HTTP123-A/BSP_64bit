// xocean7cba50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean7cba50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xocean7cba50e {
namespace {
// 7CBA50
// to polish: 28 places without a name, block left with break
void Plane_WaterSurfaceStep(Plane* self, float x1) {
    struct { String part; u8 rest[56]; } string_{};
    String& string = string_.part;
    Object_4* object{};
    do {
        auto* child_538 = self->field_538.get();
        at<s32>(&string, 8) = addressOf(child_538);
        callVirtual(self, 123, {x1});
        object = as<Object_4>(advance(exe::GameTuning_GetSingleton(0), 528));
        if (self->dead != 0) {
            auto* object_8 = g_E188A8.get();
            if ((!object_8 || object_8->field_1FE4 != 2) && self->field_911 == 0) {
                if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, object_8);
                if (3.0f > self->field_100) {
                    const float result = callVirtualFloat(self, 129);
                    if (!(result > child_538->field_19C)) {
                        at<float>(&string, 20) = self->lateralMotion;
                        if (!(-object->field_A4 > at<float>(&string, 20))) {
                            const float pitch = self->pitch;
                            if (!(-object->field_A8 > pitch) && !(pitch > object->field_AC) && !(std::fabs(self->bank) > object->field_B0)) break;
                        }
                    }
                    exe::NativeString_Assign(&string, kText_splash);
                    callVirtual(self, 101, {&string, 0});
                    string.destroy();
                    self->field_911 = 1;
                }
            }
        }
    } while (false);
    if (self->dead != 0) {
        auto* planeFlightController = &self->field_AB0;
        if (!exe::function_7D7A80(planeFlightController)) {
            exe::PlaneFlightController_SetGravityTerm94(planeFlightController, 0);
            self->field_C10 = 99.0f;
        }
    }
    const float waterSurfaceLaw = exe::PlaneFlight_WaterSurfaceLaw(&self->field_AB0, x1, self->field_90C);
    auto* child_5382 = self->field_538.get();
    s32 value{};
    if (child_5382->field_508 + 1.5f > -waterSurfaceLaw) {
        value = 1;
    }
    else if (self->stock == 0) {
        value = 0;
    }
    else {
        auto* child_5BC = child_5382->field_5BC.get();
        s32 value2{};
        if (!child_5BC) {
            value2 = 0;
        }
        else {
            const s32 value3 = child_5382->field_5C0 - s32(addressOf(child_5BC));
            child_5BC = pointer<Object_8>(value3 * 0x2aaaaaab);
            const s32 value4 = value3 / 12;
            value2 = value4;
        }
        if (value2 <= 0) {
            call(u32(self->wheels->field_24), &self->wheels, {0});
            value = 0;
        }
        else {
            s32 value5 = 0;
            s32 value6 = 0;
            bool leave = false;
            do {
                if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, child_5BC);
                auto* child_5383 = self->field_538.get();
                auto* child_5BC2 = child_5383->field_5BC.get();
                exe::Vector3f_TransformAffinePoint(advance(child_5383->field_5BC.get(), value6), advance(&string, 16), &self->axisX);
                string.length = bitsOf(exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, at<s32>(&string, 16), at<s32>(&string, 24)));
                if (floatOf(string.length) > at<float>(&string, 20)) {
                    leave = true;
                    break;
                }
                value6 += 12;
                ++value5;
            } while (value5 < value2);
            if (!leave) {
                call(u32(self->wheels->field_24), &self->wheels, {0});
                value = 0;
            }
            else {
                value = 1;
            }
        }
    }
    auto* child_5384 = self->field_538.get();
    auto* singleton = exe::GameTuning_GetSingleton(0);
    string.length = bitsOf(singleton->field_24C * child_5384->field_184);
    const float result2 = callVirtualFloat(self, 129);
    const float interpolateClamped = exe::Math_InterpolateClamped(object->field_B8, 1.0f, string.length, 0.5f, result2);
    if (waterSurfaceLaw > object->field_C4 * interpolateClamped) {
        auto* object_82 = g_E188A8.get();
        if (object_82) {
            const s32 value_1FE4 = object_82->field_1FE4;
            if (value_1FE4 == 0 || value_1FE4 == 1) {
                exe::NativeString_Assign(advance(&string, 8), kText_powerlost);
                callVirtual(self, 101, {advance(&string, 8), 0});
                advance(&string, 8)->destroy();
                return;
            }
        }
    }
    string.length = bitsOf(waterSurfaceLaw + 0.5f);
    const float result3 = callVirtualFloat(self, 14);
    const float length2 = floatOf(string.length);
    if (length2 > 0.0f) {
        at<float>(&string, 8) = at<float>(pointer<u8>(at<s32>(&string, 8)), 408);
        const float x = at<float>(&string, 8);
        if (x > result3) {
            at<float>(&string, 8) = 1.0f - result3 / x;
            self->field_90C = length2 * at<float>(&string, 8) + self->field_90C;
        }
    }
    if (u8(value) != 0) return;
    const s32 value_900 = self->field_900;
    if (value_900 == 7) return;
    if (g_E188A8->field_1FE4 == 2) {
        if (value_900 == 6 || value_900 == 4 || value_900 == 5) exe::Plane_SetFlightState(self, 7);
        return;
    }
    exe::SessionMessage_ConstructBase(advance(&string, 28), 195);
    at<u16>(&string, 52) = 0;
    at<u8>(&string, 54) = 0;
    at<s32>(&string, 32) = 1;
    at<u8>(&string, 56) = 0;
    at<s32>(&string, 28) = kText_v;
    at<u8>(&string, 60) = u8(value_900);
    at<u8>(&string, 61) = 7;
    exe::Session_RouteMessage(self, advance(&string, 28), 7, 0);
}

// 7CC2D0
void PlaneControlMode_OnWaterContact(ReconPlaneUnitInstance* self, s32 arg1) {
    exe::ProjectileShot_SetWaterMode(self, arg1);
    exe::Plane_OnWaterContact(advance(self, -1836));
}

// 7CCD80
void function_7CCD80(s32 arg1, s32 arg2, PlaneBowWaveDefinition* planeBowWaveDefinition) {
    exe::STL_UninitCopy(arg1, arg2, planeBowWaveDefinition);
}

// 7CD2F0
// to polish: 2 places without a name
void PlaneBowWaveDefinition_FillRetainedCopies(PlaneBowWaveDefinition* self, u32 extra, Object_14* object, u32, u32, u32) {
    auto* object2 = &self->field_C;
    for (;;) {
        if (extra == 0u) return;
        if (self) {
            self->effectDefinition.address = 0;
            auto* child_0 = object->field_0.get();
            if (child_0) {
                self->effectDefinition.address = addressOf(child_0);
                hold(child_0);
            }
            at<float>(object2, -8) = object->field_4;
            at<float>(object2, -4) = object->field_8;
            object2->field_0 = object->field_C;
        }
        --extra;
        self = advance(self, 16);
        object2 = advance(object2, 16);
    }
}

// 7CDDB0
void* PlaneBowWave_FillCopiesAt(PlaneBowWave* self, PlaneBowWaveDefinition* planeBowWaveDefinition, u32 arg2, Object_14* object) {
    exe::PlaneBowWaveDefinition_FillRetainedCopies(planeBowWaveDefinition, arg2, object, self, object, addressOf(self) & 0xFFFFFF00u);
    return as<void>(advance(planeBowWaveDefinition, s32(arg2) * 16));
}

// 7CF4B0
void PlaneBowWaveVector_InsertN(PlaneBowWaveVector* self, u32, s32 arg2, u32 arg3, Object_18* object) {
    auto* child_0 = object->field_0.get();
    Object_14 local{};
    local.planeBowWaveVector_14.address = addressOf(self);
    local.field_0.address = 0;
    if (child_0) {
        local.field_0.address = addressOf(child_0);
        hold(child_0);
    }
    local.field_4 = object->field_4;
    local.field_8 = object->field_8;
    local.field_C = object->field_C;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 == 0 ? 0u : u32(self->field_C - value_4 >> 4);
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0 ? s32(self->planeBowWaveDefinition_8.address) - value_4 >> 4 : 0;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_7CDA90();
        const s32 value3 = value_4 != 0 ? s32(self->planeBowWaveDefinition_8.address) - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* planeBowWaveDefinition_8 = self->planeBowWaveDefinition_8.get();
            local.planeBowWaveDefinition_10.address = addressOf(planeBowWaveDefinition_8);
            if (u32(s32(addressOf(planeBowWaveDefinition_8)) - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = s32(addressOf(planeBowWaveDefinition_8)) - value4;
                self->planeBowWaveDefinition_8.address = addressOf(exe::function_7CF320(self, value5, planeBowWaveDefinition_8, planeBowWaveDefinition_8));
                exe::function_7CCD80(arg2, value5, local.planeBowWaveDefinition_10);
                exe::STL_UninitCopy_7C41B0(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_7CF320(self, arg2, planeBowWaveDefinition_8, value6 + arg2);
                auto* planeBowWaveDefinition_82 = self->planeBowWaveDefinition_8.get();
                exe::PlaneBowWave_FillCopiesAt(self, planeBowWaveDefinition_82, s32(arg3) - (s32(addressOf(planeBowWaveDefinition_82)) - arg2 >> 4), &local);
                self->planeBowWaveDefinition_8.address = addressOf(advance(self->planeBowWaveDefinition_8.get(), value6));
                exe::STL_UninitCopy_7C41B0(arg2, s32(self->planeBowWaveDefinition_8.address) - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? s32(self->planeBowWaveDefinition_8.address) - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? s32(self->planeBowWaveDefinition_8.address) - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_7B9EF0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.planeBowWaveDefinition_10, 0) = 0;
            void* fillCopiesAt = pointer<void>(exe::PlaneBowWave_FillCopiesAt(self, exe::STL_UninitCopy_7CCE80(value_42, arg2, result, self, result, local.planeBowWaveDefinition_10), arg3, &local));
            auto* planeBowWaveDefinition_83 = self->planeBowWaveDefinition_8.get();
            part<u8>(local.planeBowWaveDefinition_10, 0) = 0;
            exe::STL_UninitCopy_7CCE80(arg2, planeBowWaveDefinition_83, fillCopiesAt, self, fillCopiesAt, local.planeBowWaveDefinition_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? s32(self->planeBowWaveDefinition_8.address) - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::STL_DestroyRange(value_43, self->planeBowWaveDefinition_8, self, fillCopiesAt);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->planeBowWaveDefinition_8.address = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    auto* child_02 = local.field_0.get();
    if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) {
        callVirtual(local.field_0.get(), 0);
    }
}

// 7D5890
void Plane_CreateBowWaveEffects(Plane* self) {
    auto* object = &self->field_538->field_550;
    auto* child_4 = object->field_4.get();
    PointEffect pointEffect{};
    pointEffect.plane_4.address = addressOf(self);
    Ref<Object_8> local{};
    Object_21 local2{};
    Object_22 local3{};
    for (;;) {
        auto* child_538 = self->field_538.get();
        auto* child_558 = child_538->field_558.get();
        if (child_4 == child_558) return;
        local2.field_0.address = 0;
        auto* object_8 = g_E188A8.get();
        local3.field_0 = 1.0f;
        local3.field_4 = 0.0f;
        local3.field_8 = 0.0f;
        local3.field_C = 0.0f;
        local3.field_10 = 0.0f;
        local3.field_14 = 1.0f;
        local3.field_18 = 0.0f;
        local3.field_1C = 0.0f;
        local3.field_20 = 0.0f;
        local3.field_24 = 0.0f;
        local3.field_28 = 1.0f;
        local3.field_2C = 0.0f;
        local3.field_30 = 0.0f;
        local3.field_34 = 0.0f;
        local3.field_38 = 0.0f;
        local3.field_3C = 1.0f;
        const s32 value_19EC = object_8->field_19EC;
        local.address = addressOf(object_8);
        local.address = 0;
        auto* child_0 = child_4->field_0.get();
        if (child_0) {
            local.address = addressOf(child_0);
            hold(child_0);
        }
        auto* fromMatrix = exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local, &local3, 0, 0);
        auto* fromMatrix2 = (*fromMatrix).get();
        if (!fromMatrix2) {
            fromMatrix2 = nullptr;
        }
        else {
            local2.field_0.address = addressOf(fromMatrix2);
            hold(fromMatrix2);
        }
        auto* child_02 = pointEffect.field_0.get();
        if (child_02) {
            letGo(child_02);
            pointEffect.field_0.address = 0;
        }
        local2.field_4 = child_4->field_4;
        local2.field_8 = child_4->field_8;
        local2.field_C = child_4->field_C;
        if (fromMatrix2) fromMatrix2->field_9 = 0;
        exe::function_7D1DC0(&pointEffect.plane_4->field_A3C, &local2);
        auto* child_03 = local2.field_0.get();
        if (child_03) {
            letGo(child_03);
            local2.field_0.address = 0;
        }
        self = pointEffect.plane_4.get();
        child_4 = advance(child_4, 16);
    }
}

// 80FA50
UnitMessage* UnitMessage_SetFireOrWaterDamage_Construct(UnitMessage* self, s32 arg1, float x2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 158);
    self->unitId = 0;
    self->isFromGuest = 0;
    self->field_20 = u8(arg3);
    self->field_4 = 1;
    self->table = kTable_LuaBinding;
    self->field_1C = x2;
    self->field_24 = arg1;
    return self;
}

// 8144A0
void ShipUnit_RouteLeakCheatWater(SubmarineUnit* self) {
    if (g_E188A8->field_1FE4 == 2) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 145);
    sessionMessage.name = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.field_1A = 0;
    sessionMessage.vtable = kTable_SessionMessage;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
}

// 815680
// to polish: 42 places without a name
void UnitWake_CopySamples(UnitWake* self, Object_31* object) {
    self->field_3C8 = object->field_3C8;
    auto* object2 = &object->field_14;
    auto* object3 = &self->field_C;
    const s32 value = s32(addressOf(object) - addressOf(self));
    s32 value2 = 4;
    for (;;) {
        at<float>(object3, -4) = at<float>(object2, -12);
        object3->field_0 = at<float>(object3, value);
        object3->field_4 = at<float>(object2, -4);
        object3->field_8 = object2->field_0;
        object3->field_C = object2->field_4;
        object3->field_10 = object2->field_8;
        object3->field_14 = object2->field_C;
        object3->field_18 = object2->field_10;
        object3->field_1C = object2->field_14;
        object3->field_20 = object2->field_18;
        object3->field_24 = object2->field_1C;
        object3->field_28 = object2->field_20;
        object3->field_2C = object2->field_24;
        object3->field_30 = object2->field_28;
        object3->field_34 = object2->field_2C;
        object3->field_38 = object2->field_30;
        object3->field_3C = object2->field_34;
        object3->field_40 = object2->field_38;
        object3->field_44 = object2->field_3C;
        object3->field_48 = object2->field_40;
        object3->field_4C = object2->field_44;
        object3->field_50 = object2->field_48;
        object3->field_54 = object2->field_4C;
        object3->field_58 = object2->field_50;
        object3->field_5C = object2->field_54;
        object3->field_60 = object2->field_58;
        object3->field_64 = object2->field_5C;
        object3->field_68 = object2->field_60;
        object3->field_6C = object2->field_64;
        object3->field_70 = object2->field_68;
        object3->field_74 = object2->field_6C;
        object3->field_78 = object2->field_70;
        object3->field_7C = object2->field_74;
        object3->field_80 = object2->field_78;
        object3->field_84 = object2->field_7C;
        object3->field_88 = object2->field_80;
        object3->field_8C = object2->field_84;
        object3->field_90 = object2->field_88;
        object3->field_94 = object2->field_8C;
        object3->field_98 = object2->field_90;
        object3->field_9C = object2->field_94;
        object2 = advance(object2, 240);
        object3 = advance(object3, 240);
        const s32 value3 = value2 - 1;
        at<float>(object3, -80) = at<float>(object2, -88);
        at<float>(object3, -76) = at<float>(object2, -84);
        at<float>(object3, -72) = at<float>(object2, -80);
        at<float>(object3, -68) = at<float>(object2, -76);
        at<float>(object3, -64) = at<float>(object2, -72);
        at<float>(object3, -60) = at<float>(object2, -68);
        at<float>(object3, -56) = at<float>(object2, -64);
        at<float>(object3, -52) = at<float>(object2, -60);
        at<float>(object3, -48) = at<float>(object2, -56);
        at<float>(object3, -44) = at<float>(object2, -52);
        at<float>(object3, -40) = at<float>(object2, -48);
        at<float>(object3, -36) = at<float>(object2, -44);
        at<float>(object3, -32) = at<float>(object2, -40);
        at<float>(object3, -28) = at<float>(object2, -36);
        at<float>(object3, -24) = at<float>(object2, -32);
        at<float>(object3, -20) = at<float>(object2, -28);
        at<float>(object3, -16) = at<float>(object2, -24);
        at<float>(object3, -12) = at<float>(object2, -20);
        at<float>(object3, -8) = at<float>(object2, -16);
        if (value2 == 1) return;
        value2 = value3;
    }
}

// 815E20
// to polish: 2 places without a name
void UnitWake_HandoffPoseAndTrail(UnitWake* self, Object_8* refreshWorld, EntityPose* entityPose) {
    const float x_FA0 = entityPose->field_FA0;
    const float x_FA8 = entityPose->field_FA8;
    if (self->field_C.field_BC == 0) refreshWorld = exe::EntityPose_RefreshWorld(self, refreshWorld);
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, refreshWorld);
    auto* object = &entityPose->field_BD0;
    const float x = entityPose->field_FC - self->field_C.field_F0 + x_FA0;
    const float x2 = at<float>(object, -2764) - self->field_104 + x_FA8;
    exe::UnitWake_CopySamples(advance(self, 3024), object);
    self->field_FA0 = x;
    self->field_FA4 = 0.0f;
    self->field_FA8 = x2;
}

// 834820
void UnitInstance_UpdateBowWave(UnitInstance* self, float x1) {
    auto* pointEffect_9E8 = self->pointEffect_9E8.get();
    if (pointEffect_9E8) {
        auto* object_8 = g_E188A8.get();
        if (object_8 && object_8->gameWorld_19F0) {
            if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, object_8);
            void* p = &self->field_CC;
            Object_35 local{};
            auto* transformProjectPoint = exe::Vector3f_TransformProjectPoint(&local.field_8, &self->field_1054, p, 0);
            if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, transformProjectPoint);
            exe::Vector3f_TransformProjectPoint(&local.field_20, &self->field_1060, p, 0);
            auto* gameWorld_19F0 = g_E188A8->gameWorld_19F0.get();
            local.field_0 = double(local.field_24) - local.field_C;
            const double sampleWaterHeight = exe::GameWorld_SampleWaterHeight(gameWorld_19F0, local.field_8.field_0, local.field_10);
            const double value_C = local.field_C;
            const double value_0 = local.field_0;
            part<float>(local.field_0, 0) = float((sampleWaterHeight - value_C) / value_0);
            const double value_02 = local.field_8.field_0;
            local.field_14 = float(local.field_20.field_0 - value_02);
            local.field_18 = float(value_0);
            const double value_10 = local.field_10;
            local.field_1C = float(local.field_28 - value_10);
            const double value = part<float>(local.field_0, 0);
            local.field_8.field_0 = float(local.field_14 * value);
            local.field_C = float(local.field_18 * value);
            local.field_10 = float(value * local.field_1C);
            local.field_2C = float(value_02 + local.field_8.field_0);
            local.field_30 = float(local.field_C + value_C);
            local.field_34 = float(value_10 + local.field_10);
            const double value_24 = local.field_24;
            const double value_30 = local.field_30;
            if ((!(value_30 > value_24) || !(value_C > value_30)) && (!(value_24 > value_30) || !(value_30 > value_C))) {
                const double value2 = float(double(self->field_9F8) + x1);
                self->field_9F8 = float(value2);
                if (value2 > 0.800000011920929) {
                    exe::PointEffect_StopChildren(pointEffect_9E8);
                    return;
                }
            }
            else {
                self->field_9F8 = float(0.0);
            }
            exe::EffectHandle_RequestStop(pointEffect_9E8);
            pointEffect_9E8->field_54 = callVirtualFloat(self, 14 /* GetBodyAxisSpeed */);
            pointEffect_9E8->field_58 = self->field_984;
            pointEffect_9E8->field_50 = float(1.0 / self->field_538->field_500);
            exe::PointEffect_SetWorldPoint(pointEffect_9E8, &local.field_2C);
            auto* worldMatrix = exe::EntityPose_GetWorldMatrix(self);
            const double value_242 = worldMatrix->field_24;
            const double value_28 = worldMatrix->field_28;
            pointEffect_9E8->field_68 = worldMatrix->field_20;
            pointEffect_9E8->field_6C = float(value_242);
            pointEffect_9E8->field_70 = float(value_28);
            pointEffect_9E8->field_2C = 0;
            auto* child_538 = self->field_538.get();
            const double value_A8 = child_538->field_A8;
            const double value_A0 = child_538->field_A0;
            pointEffect_9E8->field_74 = child_538->field_A4;
            pointEffect_9E8->field_78 = float(value_A8);
            pointEffect_9E8->field_7C = float(value_A0);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_815E20(Cpu& c) { enterPrivate(c, 1, [&] { return UnitWake_HandoffPoseAndTrail(incoming<UnitWake*>(c.ecx), incoming<Object_8*>(c.eax), incomingArgument<EntityPose*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::swimStep), "auto_ocean", "Plane_WaterSurfaceStep", GAME_MEMBER(Plane_WaterSurfaceStep)},
    {EXE_ROW(fn::ocean::PlaneControlMode_OnWaterContact), "auto_ocean", "PlaneControlMode_OnWaterContact", GAME_MEMBER(PlaneControlMode_OnWaterContact)},
    {EXE_ROW(fn::ocean::fn_7CCD80), "auto_ocean", "function_7CCD80", GAME_CDECL(function_7CCD80)},
    {EXE_ROW(fn::planes::BSP_PlaneBowWaveDefinition_FillRetainedCopies), "auto_ocean", "PlaneBowWaveDefinition_FillRetainedCopies", GAME_REGISTERS(PlaneBowWaveDefinition_FillRetainedCopies)},
    {EXE_ROW(fn::planes::BSP_PlaneBowWave_FillCopiesAt), "auto_ocean", "PlaneBowWave_FillCopiesAt", GAME_MEMBER(PlaneBowWave_FillCopiesAt)},
    {EXE_ROW(fn::ocean::PlaneBowWaveVector_InsertN), "auto_ocean", "PlaneBowWaveVector_InsertN", GAME_MEMBER(PlaneBowWaveVector_InsertN)},
    {EXE_ROW(fn::planes::BSP_Plane_CreateBowWaveEffects), "auto_ocean", "Plane_CreateBowWaveEffects", GAME_MEMBER(Plane_CreateBowWaveEffects)},
    {EXE_ROW(fn::unitMessage::setFireOrWaterDamageConstruct), "auto_ocean", "UnitMessage_SetFireOrWaterDamage_Construct", GAME_MEMBER(UnitMessage_SetFireOrWaterDamage_Construct)},
    {EXE_ROW(fn::ocean::ShipUnit_RouteLeakCheatWater), "auto_ocean", "ShipUnit_RouteLeakCheatWater", GAME_MEMBER(ShipUnit_RouteLeakCheatWater)},
    {EXE_ROW(fn::ocean::BSP_UnitWake_CopySamples), "auto_ocean", "UnitWake_CopySamples", GAME_MEMBER(UnitWake_CopySamples)},
    {s32(game::exe::fn::ocean::BSP_UnitWake_HandoffPoseAndTrail), "auto_ocean", "UnitWake_HandoffPoseAndTrail", enter_815E20},
    {EXE_ROW(fn::ocean::UnitInstance_UpdateBowWave), "auto_ocean", "UnitInstance_UpdateBowWave", GAME_MEMBER(UnitInstance_UpdateBowWave)},
};
extern "C" const x32::Fn k3a_007CCD80 = GAME_CDECL(function_7CCD80); extern "C" void k3_007CCD80(x32::Cpu& c) { k3a_007CCD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CD2F0 = GAME_REGISTERS(PlaneBowWaveDefinition_FillRetainedCopies); extern "C" void k3_007CD2F0(x32::Cpu& c) { k3a_007CD2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CDDB0 = GAME_MEMBER(PlaneBowWave_FillCopiesAt); extern "C" void k3_007CDDB0(x32::Cpu& c) { k3a_007CDDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080FA50 = GAME_MEMBER(UnitMessage_SetFireOrWaterDamage_Construct); extern "C" void k3_0080FA50(x32::Cpu& c) { k3a_0080FA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00815680 = GAME_MEMBER(UnitWake_CopySamples); extern "C" void k3_00815680(x32::Cpu& c) { k3a_00815680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00815E20 = &::game::xocean7cba50e::enter_815E20; extern "C" void k3_00815E20(x32::Cpu& c) { k3a_00815E20(c); }   // K3 direct target (batch 6: adapter of this module)
