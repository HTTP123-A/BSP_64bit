// xocean7cba50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean7cba50e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_7CC2D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = arg1;
    word4 = esi;
    word8 = eax;
    esi = ecx;
    enter(c, entry - 8, game::exe::fn::ocean::BSP_ProjectileShot_SetWaterMode, game::exe::fn::ocean::PlaneControlMode_OnWaterContact + 0xD);  // ProjectileShot_SetWaterMode
    ecx = esi - 0x72C;
    enter(c, entry - 4, game::exe::fn::planes::touchWater, game::exe::fn::ocean::PlaneControlMode_OnWaterContact + 0x18);  // Plane_OnWaterContact
    esi = word4;
    c.esp = entry + 8; return;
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_834820(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    word3C = esi;
    esi = ecx;
    word40 = edi;
    edi = memory<u32>(esi + 0x9E8);
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE186ECu) == 0) goto at834A66;
    if (edi == 0) goto at834A66;
    eax = memory<u32>(game::exe::var::theGame);
    if (eax == 0) goto at834A66;
    if (memory<u32>(eax + 0x19F0) == 0) goto at834A66;
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word44 = ebx;
    if (!zero) goto at83486F;
    enter(c, entry - 0x44, game::exe::fn::entity::refreshWorld, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x4F);  // EntityPose_RefreshWorld
at83486F:
    word48 = 0;
    ebx = esi + 0xCC;
    word4C = ebx;
    edx = esi + 0x1054;
    ecx = entry - 0x30;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x67);  // Vector3f_TransformProjectPoint
    if (memory<u8>(esi + 0xC8) != 0) goto at834897;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::entity::refreshWorld, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x77);  // EntityPose_RefreshWorld
at834897:
    word48 = 0;
    word4C = ebx;
    edx = esi + 0x1060;
    ecx = entry - 0x18;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x89);  // Vector3f_TransformProjectPoint
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word2C, 0));
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x19F0);
    memory<double>(entry - 0x38) = fpu.pop();
    fpu.push(part<float>(word28, 0));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    part<float>(word4C, 0) = float(fpu.pop());
    enter(c, entry - 0x4C, game::exe::fn::sea::waveHeight, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0xB8);  // GameWorld_SampleWaterHeight
    fpu.push(part<float>(word2C, 0));
    ebx = word44;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<double>(entry - 0x38));
    fpu[2] = fpu.div(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu.push(part<float>(word28, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word1C, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word8, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at834971;
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto at83497F;
    std::swap(fpu[0], fpu[2]);
at834971:
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at834992;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at834996;
    goto at834985;
at83497F:
     fpu.drop();
     fpu.drop();
     fpu.drop();
at834985:
    x0 = {};
    memory<u32>(esi + 0x9F8) = x0.u[0];
    goto at8349C0;
at834992:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at834996:
    fpu.push(memory<float>(esi + 0x9F8));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<float>(esi + 0x9F8) = float(fpu[0]);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at834A5F;
at8349C0:
    ecx = edi;
    enter(c, entry - 0x40, game::exe::fn::effect::stop, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x1A7);  // EffectHandle_RequestStop
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x38);
    ecx = esi;
    enter(c, entry - 0x40, eax, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x1B0);
    memory<float>(edi + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x984));
    edx = entry - 0xC;
    memory<float>(edi + 0x58) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x538);
    fpu.push(memory<float>(ecx + 0x500));
    word44 = edx;
    fpu.push(1.0);
    ecx = edi;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(edi + 0x50) = float(fpu.pop());
    enter(c, entry - 0x44, game::exe::fn::shot::touchWater, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x1DB);  // PointEffect_SetWorldPoint
    ecx = esi;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x1E2);  // EntityPose_GetWorldMatrix
    { const u32 bits = memory<u32>(eax + 0x20); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x28); x2 = {}; x2.u[0] = bits; }
    memory<u32>(edi + 0x68) = x0.u[0];
    memory<u32>(edi + 0x6C) = x1.u[0];
    memory<u32>(edi + 0x70) = x2.u[0];
    memory<u32>(edi + 0x2C) = 0;
    esi = memory<u32>(esi + 0x538);
    { const u32 bits = memory<u32>(esi + 0xA4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0xA8); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0xA0); x2 = {}; x2.u[0] = bits; }
    eax += 0x20u;
    memory<u32>(edi + 0x74) = x0.u[0];
    memory<u32>(edi + 0x78) = x1.u[0];
    memory<u32>(edi + 0x7C) = x2.u[0];
    edi = word40;
    esi = word3C;
    c.esp = entry + 8; return;
at834A5F:
    ecx = edi;
    enter(c, entry - 0x40, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::ocean::UnitInstance_UpdateBowWave + 0x246);  // PointEffect_StopChildren
at834A66:
    edi = word40;
    esi = word3C;
    c.esp = entry + 8; return;
}


// ---- functions whose arguments come in registers
void enter_815E20(Cpu& c) { enterPrivate(c, 1, [&] { return UnitWake_HandoffPoseAndTrail(incoming<UnitWake*>(c.ecx), incoming<Object_8*>(c.eax), incomingArgument<EntityPose*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::swimStep), "auto_ocean", "Plane_WaterSurfaceStep", GAME_MEMBER(Plane_WaterSurfaceStep)},
    {EXE_ROW(fn::ocean::PlaneControlMode_OnWaterContact), "auto_ocean", "PlaneControlMode_OnWaterContact", enter_7CC2D0},
    {EXE_ROW(fn::ocean::fn_7CCD80), "auto_ocean", "function_7CCD80", GAME_CDECL(function_7CCD80)},
    {EXE_ROW(fn::planes::BSP_PlaneBowWaveDefinition_FillRetainedCopies), "auto_ocean", "PlaneBowWaveDefinition_FillRetainedCopies", GAME_REGISTERS(PlaneBowWaveDefinition_FillRetainedCopies)},
    {EXE_ROW(fn::planes::BSP_PlaneBowWave_FillCopiesAt), "auto_ocean", "PlaneBowWave_FillCopiesAt", GAME_MEMBER(PlaneBowWave_FillCopiesAt)},
    {EXE_ROW(fn::ocean::PlaneBowWaveVector_InsertN), "auto_ocean", "PlaneBowWaveVector_InsertN", GAME_MEMBER(PlaneBowWaveVector_InsertN)},
    {EXE_ROW(fn::planes::BSP_Plane_CreateBowWaveEffects), "auto_ocean", "Plane_CreateBowWaveEffects", GAME_MEMBER(Plane_CreateBowWaveEffects)},
    {EXE_ROW(fn::unitMessage::setFireOrWaterDamageConstruct), "auto_ocean", "UnitMessage_SetFireOrWaterDamage_Construct", GAME_MEMBER(UnitMessage_SetFireOrWaterDamage_Construct)},
    {EXE_ROW(fn::ocean::ShipUnit_RouteLeakCheatWater), "auto_ocean", "ShipUnit_RouteLeakCheatWater", GAME_MEMBER(ShipUnit_RouteLeakCheatWater)},
    {EXE_ROW(fn::ocean::BSP_UnitWake_CopySamples), "auto_ocean", "UnitWake_CopySamples", GAME_MEMBER(UnitWake_CopySamples)},
    {s32(game::exe::fn::ocean::BSP_UnitWake_HandoffPoseAndTrail), "auto_ocean", "UnitWake_HandoffPoseAndTrail", enter_815E20},
    {EXE_ROW(fn::ocean::UnitInstance_UpdateBowWave), "auto_ocean", "UnitInstance_UpdateBowWave", enter_834820},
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
