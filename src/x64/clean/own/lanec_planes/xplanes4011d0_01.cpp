// xplanes4011d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/lever_rates.h"
#include "own/weapons/director/state/settings.h"
#include "own/weapons/clock.h"
#include "own/auto/checked_iterators.h"
#include "xplanes4011d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/weapons/realism.h"    // ours: [realism] sensor_env (Recon_EvaluateSensors)
#include "own/ships/sub_realism.h"     // ours: [realism] sub_sensors (Recon_EvaluateSensors; the observer and the boat are read in ships/motion.cpp)
#include "own/ships/sonar_arc.h"       // ours: [realism] sonar_arc (Recon_EvaluateSensors: sweep, hold, baffles, blind of a ship's sonar)
#include "own/fx/night_light.h"        // ours: [night] star shells / searchlights (Recon_EvaluateSensors: lit targets, light users, the crews' choice)

namespace game::xplanes4011d0 {
namespace {
// 4011D0
float Math_SqrtFloat(float x1) {
    return std::sqrt(x1);
}

// 427C90
Vec3* Vector3f_SubtractTo(Vector3f* self, Vec3* out, Vec3* b) {
    out->x = self->field_0 - b->x;
    out->y = self->field_4 - b->y;
    out->z = self->field_8 - b->z;
    return out;
}

// 42AEB0
Vector3f* Vector3f_AddInPlace(Vector3f* self, Vec3* to) {
    self->field_0 = to->x + self->field_0;
    self->field_4 = to->y + self->field_4;
    self->field_8 = to->z + self->field_8;
    return self;
}

// 4B3FC0
// to polish: 2 places without a name, block left with break
s32 STL_UnsignedByteSequence_Compare(Object_15* object, Object_18* object2, u32 arg3) {
    s32 value{};
    bool leave{};
    do {
        leave = false;
        s32 value_0{};
        s32 value_02{};
        if (arg3 < 4u) {
            if (arg3 == 0u) return 0;
        }
        else {
            bool leave2 = false;
            do {
                if (at<s32>(object, 0) != at<s32>(object2, 0)) {
                    leave2 = true;
                    break;
                }
                arg3 -= 4;
                object2 = advance(object2, 4);
                object = advance(object, 4);
            } while (arg3 >= 4u);
            if (leave2) {
                value_0 = object->field_0;
                value_02 = object2->field_0;
                value = value_0 - value_02;
                if (value_0 == value_02) break;
                leave = true;
                break;
            }
            if (arg3 == 0u) return 0;
        }
        value_0 = object->field_0;
        value_02 = object2->field_0;
        value = value_0 - value_02;
        if (value_0 != value_02) leave = true;
    } while (false);
    if (!leave) {
        const s32 value2 = arg3 - 1;
        auto* object3 = as<Object_19>(object2->items_1);
        auto* object4 = as<Object_16>(object->items_1);
        if (value2 == 0) return 0;
        const s32 value_03 = object4->field_0;
        const s32 value_04 = object3->field_0;
        value = value_03 - value_04;
        if (value_03 == value_04) {
            const s32 value3 = value2 - 1;
            auto* object5 = &object3->field_1;
            auto* object6 = &object4->field_1;
            if (value3 == 0) return 0;
            const s32 value_05 = object6->field_0;
            const s32 value_06 = object5->field_0;
            value = value_05 - value_06;
            if (value_05 == value_06) {
                auto* p = &object5->field_1;
                auto* p2 = &object6->field_1;
                if (value3 == 1) return 0;
                const s32 p22 = *p2;
                const s32 p3 = *p;
                value = p22 - p3;
                if (p22 == p3) return 0;
            }
        }
    }
    if (value > 0) return 1;
    return -1;
}

// 4BEB60
s32 STL_LegacySboString_CompareSubstring(Object_23* self, u32 arg1, u32 arg2, s32 arg3, u32 arg4) {
    if (self->field_14 < arg1) exe::function_BF56D4(arg1);
    const u32 value = self->field_14 - arg1;
    const u32 value2 = value < arg2 ? value : arg2;
    const u32 value3 = value2 < arg4 ? value2 : arg4;
    auto* object = self->field_18 < 16u ? &self->field_4 : pointer<Object_24>(at<s32>(&self->field_4, 0));
    const s32 compare = exe::STL_UnsignedByteSequence_Compare(addressOf(object) + arg1, arg3, value3);
    if (compare != 0) return compare;
    if (value2 < arg4) return -1;
    const bool yes = value2 != arg4;
    return yes;
}

// 4C2C40
Ref<Object_8>* TMPL_RefPtr_Reset(Ref<Object_8>* self, Object_8* object) {
    auto* object2 = (*self).get();
    if (!object2) {
        (*self).address = addressOf(object);
        return self;
    }
    letGo(object2);
    (*self).address = 0;
    (*self).address = addressOf(object);
    return self;
}

// 644290
s32 function_644290(Object_48* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return self->field_4 + arg1 * 4;
}

// 6FBEB0
RetainedReference* RetainedReference_AssignFromSlot(RetainedReference* self, Ref<Object_45>* source) {
    auto* source2 = (*source).get();
    auto* child_0 = self->field_0.get();
    if (child_0 != source2) {
        self->field_0.address = addressOf(source2);
        hold(source2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

// 7DDF80
s32 function_7DDF80(Object_9* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return self->field_4 + arg1 * 4;
}

// 7DE9A0
// to polish: block left with break
void ActuatorBlock_PushPartAnimFrame(ActuatorBlock* self) {
    if (self->field_1C->field_5D == 0) {
        float animTime{};
        float x_7C{};
        do {
            x_7C = self->field_7C;
            auto* actuatorChannel = &self->field_44;
            if (self->field_44.enabled == 0 || actuatorChannel->position == 1.0f) {
                auto* actuatorChannel2 = &self->field_28;
                if (self->field_28.enabled == 0) {
                    animTime = x_7C;
                }
                else {
                    animTime = exe::ActuatorChannel_AnimTime(actuatorChannel2);
                    if (actuatorChannel2->enabled != 0 && actuatorChannel2->position != 0.0f) break;
                }
                actuatorChannel = &self->field_60;
                if (self->field_60.enabled == 0) break;
            }
            animTime = exe::ActuatorChannel_AnimTime(actuatorChannel);
        } while (false);
        if (x_7C != animTime) {
            self->field_7C = animTime;
            callVirtual(self->field_20.get(), 9, {self->field_24, animTime, 1});
        }
    }
}

// 8048A0
// to polish: block left with break
u8 Recon_EvaluateSensors(Recon* self, Entity* entity, u32 arg1, float x2, float* to) {
    auto* child_538 = self->field_538.get();
    if (child_538->field_B4 == 0) return 0;
    const auto kindResult = [entity](s32 kind) { return callVirtual<s32>(entity, 23, {kind}); };
    auto* entity2 = u8(kindResult(5)) ? entity : nullptr;
    const float x = !entity2 ? 1.0f : entity2->unitClass->field_B8;
    float productForUnit{};
    do {
        if (g_E0C978 != 0) {
            auto* gameplayModifiers = g_F88C30.get();
            if (gameplayModifiers->field_118 != 0) {
                productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 12, self);
                break;
            }
        }
        productForUnit = 1.0f;
    } while (false);
    const auto* clock = g_E188A8->field_21C4.get();
    const float x_74 = clock->field_74;
    float x3 = productForUnit * productForUnit * x * x_74 * x_74;
    s32 result = kindResult(8);
    const bool isBoat = u8(result) != 0;                                    // ours [realism] sub_sensors
    if (u8(result) != 0) {
        result = exe::Entity_IsSurfaceTargetThunk(entity);
        if (u8(result) == 0) {
            const float x_78 = clock->field_78;
            x3 = x_78 * x_78 * x3;
        }
    }
    if (entity->worldIsFresh == 0) result = exe::EntityPose_RefreshWorld(entity, result);
    const float worldPosition = entity->worldPosition;
    const float x_104 = entity->field_104;
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, result);
    const s32 value_B4 = child_538->field_B4;
    const float x4 = worldPosition - self->field_FC;
    const float x5 = x_104 - self->field_104;
    const float x6 = (x4 * x4 + x5 * x5) / x3;
    // ours [realism] sensor_env: night and weather of the day clock shorten vision entries only (realism.h sensorRangeFactor); off = 1
    float rangeSq[3] = {1.0f, 1.0f, 1.0f};
    const auto& options = ::realism::settings();
    if (options.radarSize && entity2)
        rangeSq[::realism::kRadar] = ::realism::radarRatioSq(entity2->unitClass->classId, x);
    float visionNow = 1.0f;                                                 // ours: the vision range factor of this pair (1 = the day range)
    if (options.sensorEnv || options.nightLookout || options.gunFlash) {
        const auto day = ::realism::dayOf(*clock);
        for (int raw = 0; raw < 3; ++raw) { const float f = ::realism::sensorRangeFactor(raw, day); rangeSq[raw] *= f * f; }
        float visual = ::realism::lookoutFactor(child_538->classId, day);
        if (options.gunFlash && ::realism::atNight(day) && entity2 && u8(kindResult(6))) {
            const u32 director = callVirtual<u32>(entity, 69);
            if (director) visual *= ::realism::flashFactor(day, clock->fireMax, ::weapons::gameTime(),
                                                          ::weapons::director::settingsOf(director).lastMainShot);
        }
        rangeSq[::realism::kVision] *= visual * visual;
        visionNow = ::realism::sensorRangeFactor(::realism::kVision, day) * visual;
    }
    // ours [night] star shells / searchlights (fx/night_light.h): a target under a flare or in a beam, or with its own searchlight on, is seen
    // farther (never past the day range); the observer's crew then chooses a star shell or its searchlight (after the entries below)
    const bool nightLights = ::night_light::active();
    ::night_light::Pair nightPair{};
    if (nightLights) {
        nightPair = {self, entity, self->field_FC, at<float>(self, 0x100), self->field_104, worldPosition, at<float>(entity, 0x100), x_104};
        const float bonus = ::night_light::reconVision(nightPair, visionNow);
        rangeSq[::realism::kVision] *= bonus * bonus;
    }
    u32 nightPassed = 0u;                                                   // ours: raw sensor types that hold the target (night_light)
    const s32 result2 = call<s32>(u32(entity->field_1E4->field_4), &entity->field_1E4);
    Object_42* object = pointer<Object_42>(value_B4 + (result2 + callVirtual<s32>(&self->field_1E4, 1) * 8) * 12 + 8);
    auto* child_0 = object->field_0.get();
    // ours [realism] sub_sensors: against a submerged boat its entries keep another Dist^2 (sub_realism.h boatDistSq); off or any other target = the game's
    const bool hunts = ::sub_realism::settings().sensors && isBoat && result2 != ::sub_realism::kBoatSurfaced && object->field_4 != 0;
    const ::sub_realism::Hunt hunt = hunts ? ::sub_realism::huntOf(self, entity, result2, x4 * x4 + x5 * x5, x) : ::sub_realism::Hunt{};
    // ours [realism] sonar_arc: a surface ship's sonar against a submerged boat (sonar_arc.h); the bearing off the bow and the depth, once
    const bool sweeps = hunts && hunt.byShip && ::sonar_arc::settings().on;
    ::sonar_arc::Look look{};
    // the bearing of the target off the observer's heading (the game's arc test below asks the same; ours asks it once more for the sweep)
    const auto offTheBow = [&] { return exe::Math_SubtractWrappedAngle(float(std::atan2(double(x4), double(x5))), callVirtualFloat(self, 20)); };
    if (sweeps) {
        look.now = ::weapons::gameTime();
        look.rel = offTheBow();
        look.metres = std::sqrt(x4 * x4 + x5 * x5);
        look.depth = -at<float>(entity, 0x100);                             // world place y (+FC x, +104 z)
        look.deep = result2 == ::sub_realism::kBoatUnder;
    }
    u32 value{};
    float x7{};
    if (child_0 == advance(child_0, object->field_4 * 28)) {
        x7 = 0.0f;
        value = 0u;
    }
    else {
        value = 0u;
        x7 = 0.0f;
        float x8{};
        float x_C{};
        float subtractWrappedAngle{};
        float x9{};
        do {
            do {
                const float distSq = hunts ? ::sub_realism::boatDistSq(s32(child_0->field_10), child_0->field_4, hunt, ::sub_realism::numbers()) : child_0->field_4;
                if (hunts) ::sub_realism::tellSonar(s32(child_0->field_10), distSq, distSq >= 0.0f && !(x6 > distSq * (child_0->field_10 < 3u ? rangeSq[child_0->field_10] : 1.0f)),
                                                    hunt, ::sub_realism::numbers());   // ours: event lines (B20.8)
                if ((!hunts || distSq >= 0.0f) && !(x6 > distSq * (child_0->field_10 < 3u ? rangeSq[child_0->field_10] : 1.0f)) && arg1 & (1u << s32(child_0->field_10 & 0x1Fu))) {
                    ::sonar_arc::Heard heard = ::sonar_arc::kHeard;
                    if (sweeps && child_0->field_10 == u32(::sub_realism::kSound)) {
                        look.arcHalf = child_0->field_18 != 0 ? child_0->field_14 : 0.0f;
                        look.tableDist = std::sqrt(child_0->field_4);
                        heard = ::sonar_arc::hear(self, entity, look);
                        if (heard == ::sonar_arc::kDeaf) break;
                    }
                    if (child_0->field_18 != 0 && heard != ::sonar_arc::kHeld) {
                        subtractWrappedAngle = offTheBow();
                        if (std::fabs(subtractWrappedAngle) > child_0->field_14) break;
                    }
                    x9 = child_0->field_8 * x2;
                    value = (value & 0xFFFFFFu) | 0x1000000u;
                    nightPassed |= 1u << (child_0->field_10 & 0x1Fu);
                    x_C = child_0->field_C;
                    x8 = at<float>(entity, self->field_54 * 52 + 500) + x9;
                    if (x8 > x_C) x9 = x9 - (x8 - x_C);
                    if (x9 > x7) x7 = x9;
                }
            } while (false);
            child_0 = advance(child_0, 28);
        } while (child_0 != advance(object->field_0.get(), object->field_4 * 28));
    }
    if (nightLights) ::night_light::reconSeen(nightPair, nightPassed, std::sqrt(x4 * x4 + x5 * x5));   // ours [night]: the crew's choice
    if (to) *to = x7;
    return u8(value >> 24);
}

// 8ED660
Object_25* STL_List_CopyConstruct(Object_25* self, Object_26* srcList) {
    auto* allocateHead = exe::STL_PowerupList36_AllocateHead();
    self->field_4.address = addressOf(allocateHead);
    self->field_8 = 0;
    auto* child_4 = srcList->field_4.get();
    exe::function_8EC300(self, self, *allocateHead, srcList, *child_4, srcList, child_4, srcList);
    return self;
}

// 902290
// to polish: block left with break, long
void GunBot_TurningShipLead_Provisional(GunBot* self, EntityPose* entityPose, float x1, Vec3* to, Vec3* to2, Matrix* matrix, float* to3) {
    const float x = entityPose->field_9DC * ::ships::controlsOf(entityPose).rudder;
    struct { Object_31 part; u8 rest[60]; } local2_{};
    Object_31& local2 = local2_.part;
    local2.gunBot_4C.address = addressOf(self);
    Object_30 local{};
    local.field_0 = x;
    if (local.field_0 == 0.0f) {
        local2.field_C.row = 1.0f;
        local2.field_C.field_4 = 0.0f;
        local2.field_C.field_8 = 0.0f;
        local2.field_C.w0 = 0.0f;
        local2.field_C.up = 0.0f;
        local2.field_C.field_14 = 1.0f;
        local2.field_C.field_18 = 0.0f;
        local2.field_C.w1 = 0.0f;
        local2.field_C.forward = 0.0f;
        local2.field_C.field_24 = 0.0f;
        local2.field_C.field_28 = 1.0f;
        local2.field_C.w2 = 0.0f;
        local2.field_C.place.x = 0.0f;
        local2.field_C.place.y = 0.0f;
        local2.field_C.place.z = 0.0f;
        local2.field_C.one = 1.0f;
        exe::Matrix_Copy4x4X87(matrix, &local2.field_C);
        exe::GunBot_InterceptSolution(self, entityPose, x1, to, to2, to3);
        return;
    }
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, 0);
    Vector3 vector3{};
    Vector3 vector32{};
    do {
        const float y = entityPose->world.place.y;
        local.field_4 = entityPose->world.place.x;
        local.field_8 = y;
        local.field_C = entityPose->world.place.z;
        callVirtual(entityPose, 13, {&local2});
        const float x2 = local2.field_0 - to->x;
        local2.field_4 = 0.0f;
        local2.field_0 = x2;
        local2.field_8 -= to->z;
        vector32.field_0 = local.field_4 - self->field_0;
        vector32.field_4 = local.field_8 - self->field_4;
        vector32.field_8 = local.field_C - self->field_8;
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector32);
        if (lengthFloatThreshold > 1.0f) {
            vector3.field_0 = vector32.field_0 / lengthFloatThreshold;
            vector3.field_4 = vector32.field_4 / lengthFloatThreshold;
            vector3.field_8 = vector32.field_8 / lengthFloatThreshold;
            const float x_0 = local2.field_0;
            const float x_8 = local2.field_8;
            const float x3 = vector3.field_8 * x_8 + vector3.field_4 * 0.0f + x_0 * vector3.field_0;
            const float x4 = x_8 * x_8 + 0.0f * 0.0f + x_0 * x_0;
            float x_10{};
            if (0.01f > x4 - x3 * x3) {
                x_10 = lengthFloatThreshold / (x1 - x3);
                if (0.0f > x_10) break;
            }
            else {
                local.field_10 = 0.0f;
                const float x5 = x4 - x1 * x1;
                const float x6 = x3 * (lengthFloatThreshold + lengthFloatThreshold);
                const float x7 = x6 * x6 - lengthFloatThreshold * lengthFloatThreshold * x5 * 4.0f;
                float x8{};
                if (x7 >= 0.0f) {
                    const float x9 = x5 + x5;
                    const float x10 = -x6;
                    const float x11 = std::sqrt(x7);
                    x8 = (x10 + x11) / x9;
                    local.field_10 = (x10 - x11) / x9;
                    x_10 = local.field_10;
                }
                else {
                    x8 = 0.0f;
                    x_10 = 0.0f;
                }
                if (!(0.0f > x8) && (!(x_10 >= 0.0f) || !(x8 > local.field_10))) x_10 = x8;
                if (0.0f > x_10) break;
            }
            if (x_10 > 0.0f) {
                const float x12 = 0.05f + x_10;
                const float rudderCurveDenominator = exe::ShipClass_ComputeRudderCurveDenominator(std::fabs(::ships::controlsOf(entityPose).throttle));
                const float x13 = entityPose->field_538->field_520 / local.field_0 * rudderCurveDenominator;
                if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, 0);
                auto* matrix2 = &entityPose->world;
                vector3.field_0 = matrix2->forward;
                vector3.field_8 = matrix2->field_28;
                vector32.field_0 = -vector3.field_8 * x13;
                vector32.field_8 = x13 * vector3.field_0;
                vector3.field_0 = vector32.field_0 + local.field_4;
                vector3.field_4 = local.field_8 + 0.0f;
                vector3.field_8 = vector32.field_8 + local.field_C;
                local.field_0 = callVirtualFloat(entityPose, 14) * x12 / x13;
                local.field_0 = -local.field_0;
                exe::Matrix_Copy4x4X87(&local2.field_50, exe::Matrix_BuildRotationY(&local2.field_C, &local));
                const s32 copy4x4X87 = exe::Matrix_Copy4x4X87(matrix, &local2.field_50);
                const float x_02 = vector3.field_0;
                const float x_4 = vector3.field_4;
                const float x_82 = vector3.field_8;
                local2.field_C.place.x = x_02;
                local2.field_C.row = 1.0f;
                local2.field_C.field_4 = 0.0f;
                local2.field_C.field_8 = 0.0f;
                local2.field_C.w0 = 0.0f;
                local2.field_C.up = 0.0f;
                local2.field_C.field_14 = 1.0f;
                local2.field_C.field_18 = 0.0f;
                local2.field_C.w1 = 0.0f;
                local2.field_C.forward = 0.0f;
                local2.field_C.field_24 = 0.0f;
                local2.field_C.field_28 = 1.0f;
                local2.field_C.w2 = 0.0f;
                local2.field_C.place.y = x_4;
                local2.field_C.place.z = x_82;
                local2.field_C.one = 1.0f;
                local2.field_50.row = 1.0f;
                local2.field_50.field_4 = 0.0f;
                local2.field_50.field_8 = 0.0f;
                local2.field_50.w0 = 0.0f;
                local2.field_50.up = 0.0f;
                local2.field_50.field_14 = 1.0f;
                local2.field_50.field_18 = 0.0f;
                local2.field_50.w1 = 0.0f;
                const s32 worldValid = entityPose->worldValid;
                local2.field_50.forward = 0.0f;
                local2.field_50.field_24 = 0.0f;
                local2.field_50.field_28 = 1.0f;
                local2.field_50.w2 = 0.0f;
                local2.field_50.place.x = -0.0f - x_02;
                local2.field_50.place.y = -0.0f - x_4;
                local2.field_50.place.z = -0.0f - x_82;
                local2.field_50.one = 1.0f;
                if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, copy4x4X87);
                auto* multiply4x4 = exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(matrix2, &local2.field_110, &local2.field_50), &local2.field_D0, matrix), &local2.field_90, &local2.field_C);
                to2->x = multiply4x4->place.x;
                auto* p = &multiply4x4->place;
                self = local2.gunBot_4C.get();
                to2->y = p->y;
                to2->z = p->z;
                vector3.field_0 = to->x * x12;
                vector3.field_4 = to->y * x12;
                vector3.field_8 = x12 * to->z;
                to2->x -= vector3.field_0;
                to2->y -= vector3.field_4;
                to2->z -= vector3.field_8;
                vector3.field_0 = to2->x - self->field_0;
                vector3.field_4 = to2->y - self->field_4;
                vector3.field_8 = to2->z - self->field_8;
                *to3 = exe::Vector3_LengthFloatThreshold(&vector3);
                return;
            }
        }
    } while (false);
    to2->x = local.field_4;
    to2->y = local.field_8;
    to2->z = local.field_C;
    vector3.field_0 = to2->x - self->field_0;
    vector3.field_4 = to2->y - self->field_4;
    vector3.field_8 = to2->z - self->field_8;
    *to3 = exe::Vector3_LengthFloatThreshold(&vector3);
}

// 9E2FB0
ShipAi* ShipAi_LatchCommandTarget(ShipAi* self, CommandTarget* commandTarget) {
    auto* p = as<Vec3>(advance(commandTarget, 8));
    if (commandTarget->isPlace == 0) p = pointer<Vec3>(game::exe::var::nowhere);
    const float x = p->x;
    const float y = p->y;
    const float z = p->z;
    auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
    auto* deadline158 = self->deadline158.get();
    if (deadline158 != resolveObject) {
        if (deadline158) exe::Observer_UnregisterPair(deadline158, self);
        self->deadline158.address = addressOf(resolveObject);
        if (resolveObject) exe::Observer_RegisterPair(resolveObject, self);
    }
    self->deadline15c = x;
    self->field_1C = y;
    self->value164 = z;
    return self;
}

// ADA0C0
void Landscape_TickTerrainNoOp(u32) {

}

// ADEA70
s32 function_ADEA70(Object_2* self) {
    return self->field_1C;
}

// B4CB20
s32 RenderTextureSurfaceOwner_GetPrimarySurface(RenderTextureSurfaceOwner* self) {
    return self->field_C;
}

// B4CBA0
s32 RenderChild_GetMaterial14(RenderChild* self) {
    return self->field_14;
}

// B62A10
Matrix* Matrix_OrthoOffCenterLH(Matrix* self, float x1, float x2, float x3, float x4, float x5, float x6) {
    self->field_4 = 0.0f;
    self->field_8 = 0.0f;
    self->w0 = 0.0f;
    self->up = 0.0f;
    self->field_18 = 0.0f;
    self->w1 = 0.0f;
    self->forward = 0.0f;
    self->field_24 = 0.0f;
    self->w2 = 0.0f;
    self->one = 1.0f;
    self->row = 2.0f / (x2 - x1);
    self->field_14 = 2.0f / (x4 - x3);
    self->field_28 = 1.0f / (x6 - x5);
    self->place.x = (x1 + x2) / (x1 - x2);
    self->place.y = (x3 + x4) / (x3 - x4);
    self->place.z = x5 / (x5 - x6);
    return self;
}

// B65070
void PlaneSet_SetCount(PlaneSet* self, s32 arg1) {
    self->count = arg1;
}

// B6DAE0
void Transform_SetWorldPosition(Node* self, Vec3* to) {
    self->field_120 = to->x;
    self->field_124 = to->y;
    self->field_128 = to->z;
    callVirtual(self, 13 /* SetWorldMatrix */, {&self->world});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Math_SqrtFloat), "lanec_planes", "Math_SqrtFloat", GAME_STDCALL(Math_SqrtFloat)},
    {EXE_ROW(fn::other::BSP_Vector3f_SubtractTo), "lanec_planes", "Vector3f_SubtractTo", GAME_MEMBER(Vector3f_SubtractTo)},
    {EXE_ROW(fn::other::BSP_Vector3f_AddInPlace), "lanec_planes", "Vector3f_AddInPlace", GAME_MEMBER(Vector3f_AddInPlace)},
    {EXE_ROW(fn::other::STL_UnsignedByteSequence_Compare_004b3fc0), "lanec_planes", "STL_UnsignedByteSequence_Compare", GAME_CDECL(STL_UnsignedByteSequence_Compare)},
    {EXE_ROW(fn::other::STL_LegacySboString_CompareSubstring_004beb60), "lanec_planes", "STL_LegacySboString_CompareSubstring", GAME_MEMBER(STL_LegacySboString_CompareSubstring)},
    {EXE_ROW(fn::other::TMPL_RefPtr_Reset_004c2c40), "lanec_planes", "TMPL_RefPtr_Reset", GAME_MEMBER(TMPL_RefPtr_Reset)},
    {EXE_ROW(fn::menu::fn_644290), "lanec_planes", "function_644290", GAME_MEMBER(function_644290)},
    {EXE_ROW(fn::other::BSP_RetainedReference_AssignFromSlot), "lanec_planes", "RetainedReference_AssignFromSlot", GAME_MEMBER(RetainedReference_AssignFromSlot)},
    {EXE_ROW(fn::effects::fn_7DDF80), "lanec_planes", "function_7DDF80", GAME_MEMBER(function_7DDF80)},
    {EXE_ROW(fn::planes::movePartsOfModel), "lanec_planes", "ActuatorBlock_PushPartAnimFrame", GAME_MEMBER(ActuatorBlock_PushPartAnimFrame)},
    {EXE_ROW(fn::planes::Recon_EvaluateSensors), "lanec_planes", "Recon_EvaluateSensors", GAME_REGISTERS(Recon_EvaluateSensors)},
    {EXE_ROW(fn::planes::STL_List_CopyConstruct), "lanec_planes", "STL_List_CopyConstruct", GAME_MEMBER(STL_List_CopyConstruct)},
    {EXE_ROW(fn::planes::GunBot_TurningShipLead_Provisional), "lanec_planes", "GunBot_TurningShipLead_Provisional", GAME_REGISTERS(GunBot_TurningShipLead_Provisional)},
    {EXE_ROW(fn::ships::BSP_ShipAi_LatchCommandTarget), "lanec_planes", "ShipAi_LatchCommandTarget", GAME_MEMBER(ShipAi_LatchCommandTarget)},
    {EXE_ROW(fn::ocean::BSP_Landscape_TickTerrainNoOp), "lanec_planes", "Landscape_TickTerrainNoOp", GAME_STDCALL(Landscape_TickTerrainNoOp)},
    {EXE_ROW(fn::scene::fn_ADEA70), "lanec_planes", "function_ADEA70", GAME_MEMBER(function_ADEA70)},
    {EXE_ROW(fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface), "lanec_planes", "RenderTextureSurfaceOwner_GetPrimarySurface", GAME_MEMBER(RenderTextureSurfaceOwner_GetPrimarySurface)},
    {EXE_ROW(fn::render::BSP_RenderChild_GetMaterial14), "lanec_planes", "RenderChild_GetMaterial14", GAME_MEMBER(RenderChild_GetMaterial14)},
    {EXE_ROW(fn::matrix::orthoOffCenterLH), "lanec_planes", "Matrix_OrthoOffCenterLH", GAME_MEMBER(Matrix_OrthoOffCenterLH)},
    {EXE_ROW(fn::planes::BSP_PlaneSet_SetCount), "lanec_planes", "PlaneSet_SetCount", GAME_MEMBER(PlaneSet_SetCount)},
    {EXE_ROW(fn::scene::setNodeWorldPosition), "lanec_planes", "Transform_SetWorldPosition", GAME_MEMBER(Transform_SetWorldPosition)},
};
extern "C" const x32::Fn k3a_00B4CB20 = GAME_MEMBER(RenderTextureSurfaceOwner_GetPrimarySurface); extern "C" void k3_00B4CB20(x32::Cpu& c) { k3a_00B4CB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4CBA0 = GAME_MEMBER(RenderChild_GetMaterial14); extern "C" void k3_00B4CBA0(x32::Cpu& c) { k3a_00B4CBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B3FC0 = GAME_CDECL(STL_UnsignedByteSequence_Compare); extern "C" void k3_004B3FC0(x32::Cpu& c) { k3a_004B3FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BEB60 = GAME_MEMBER(STL_LegacySboString_CompareSubstring); extern "C" void k3_004BEB60(x32::Cpu& c) { k3a_004BEB60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C2C40 = GAME_MEMBER(TMPL_RefPtr_Reset); extern "C" void k3_004C2C40(x32::Cpu& c) { k3a_004C2C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00644290 = GAME_MEMBER(function_644290); extern "C" void k3_00644290(x32::Cpu& c) { k3a_00644290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FBEB0 = GAME_MEMBER(RetainedReference_AssignFromSlot); extern "C" void k3_006FBEB0(x32::Cpu& c) { k3a_006FBEB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DDF80 = GAME_MEMBER(function_7DDF80); extern "C" void k3_007DDF80(x32::Cpu& c) { k3a_007DDF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADA0C0 = GAME_STDCALL(Landscape_TickTerrainNoOp); extern "C" void k3_00ADA0C0(x32::Cpu& c) { k3a_00ADA0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADEA70 = GAME_MEMBER(function_ADEA70); extern "C" void k3_00ADEA70(x32::Cpu& c) { k3a_00ADEA70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
