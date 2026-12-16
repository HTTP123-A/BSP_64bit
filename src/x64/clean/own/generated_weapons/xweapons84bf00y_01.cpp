// xweapons84bf00y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons84bf00y_calls.h"

namespace game::xweapons84bf00y {
namespace {
// 84BF00
// to polish: block left with break, long
s32 Projectile_TraceSegmentAndImpact(Projectile* self, s32 extra, ProjectileTrace* projectileTrace, Object_3* object, Object_4* object2, Object_5* object3, s32 arg5, u32) {
    struct { Object_6 part; u8 rest[64]; } local_{};
    Object_6& local = local_.part;
    s32 value{};
    Plane* plane_CC{};
    u32 value2{};
    do {
        local.field_18 = extra;
        value = u8(addressOf(self));
        local.field_20 = 0;
        if (object) {
            plane_CC = object->plane_CC.get();
            if (plane_CC && callVirtual<bool>(plane_CC, 23, {15})) {
                local.field_20 = plane_CC->squadron;
                value2 = 256u;
                break;
            }
        }
        value2 = 0u;
        plane_CC = nullptr;
    } while (false);
    const float x_8 = projectileTrace->field_8;
    local.field_8.field_0 = projectileTrace->field_0;
    const float x_4 = projectileTrace->field_4;
    local.field_10 = x_8;
    local.field_C = x_4;
    local.field_2C = projectileTrace->field_C;
    local.field_30 = projectileTrace->field_10;
    local.field_34 = projectileTrace->field_14;
    exe::HitRecord_Reset(&local.field_54);
    std::memset(&local.field_38, 0, 112u);
    local.field_24 = local.field_2C - local.field_8.field_0;
    const float x_24 = local.field_24;
    local.field_3C.address = addressOf(object2);
    local.field_40.address = addressOf(object3);
    local.field_1C = local.field_30 - local.field_C;
    local.field_38.address = addressOf(object);
    const float x_1C = local.field_1C;
    local.field_8.field_0 = x_24;
    local.field_28 = local.field_34 - local.field_10;
    local.field_C = x_1C;
    const float x_28 = local.field_28;
    local.field_0 = x_28;
    local.field_10 = x_28;
    const float length2 = exe::Vector3f_Length(&local.field_8);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    auto* plane_CC2 = object->plane_CC.get();
    local.field_0 = x * local.field_0;
    local.field_48 = x_24 * x;
    local.field_4C = x_1C * x;
    local.field_50 = local.field_0;
    exe::HitRecord_SetShot(&local.field_54, plane_CC2);
    local.field_0 = local.field_1C;
    const float x_0 = local.field_0;
    const float x_242 = local.field_24;
    const float x_282 = local.field_28;
    local.field_0 = x_0 * x_0 + x_242 * x_242 + x_282 * x_282;
    s32 onImpact{};
    if (local.field_0 > 1e-07f) {
        u32 value3 = value2 & 0xFFFFFFu;
        Object_10* traceWaterSurfaceExit{};
        if (callVirtual<s32>(object, 11) != 0 && object3->field_74 == 0) {
            traceWaterSurfaceExit = exe::Projectile_TraceWaterSurfaceExit(&local.field_8, projectileTrace);
        }
        else {
            traceWaterSurfaceExit = exe::Projectile_TraceWaterSurfaceEntry(&local.field_8, projectileTrace);
        }
        const float x_02 = traceWaterSurfaceExit->field_0;
        const float x_42 = traceWaterSurfaceExit->field_4;
        const float x_82 = traceWaterSurfaceExit->field_8;
        if (traceWaterSurfaceExit->field_C != 0) {
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
            local.field_8.field_0 = x_02;
            local.field_C = x_42;
            local.field_10 = x_82;
        }
        exe::ProjectileTrace_HitLandingTroops(projectileTrace, exe::Random_UniformFloatRange(1, object3->field_AC, object3->field_B0));
        s32 result{};
        if (!object2) {
            result = 0;
        }
        else {
            result = callVirtual<s32>(object2, 44);
        }
        const bool sweepSegments = exe::SpatialIndex_SweepSegments(exe::SpatialIndex_GetSingleton(0), projectileTrace, result, &local.field_54);
        const s32 value_20 = local.field_20;
        auto* unit2 = local.field_54.unit.get();
        s32 value4 = sweepSegments;
        if (value_20 != 0 && u8(value4) != 0 && unit2) {
            const bool result2 = callVirtual<bool>(unit2, 23, {15});
            auto* unit3 = local.field_54.unit.get();
            if (result2 && local.field_40->field_8 == 17 && unit3->field_9D4 == value_20) value4 = 0;
            if (2.0f > plane_CC->flightTime) {
                auto* base = plane_CC->base.get();
                if (base && plane_CC->launchSteps > 0 && base->field_4->projectile_7C.get() == unit3) {
                    plane_CC->launchSteps = 5;
                    value4 = 0;
                }
            }
        }
        else if (plane_CC && plane_CC->launchSteps > 0 && call<bool>(u32(plane_CC->wheels->field_38), &plane_CC->wheels)) {
            --plane_CC->launchSteps;
        }
        auto* object_15 = g_E188A8.get();
        u32 value5 = value3 & 0xFF00FFFFu;
        if (object_15 && object_15->field_1FE4 == 2) {
            auto* child_38 = local.field_38.get();
            if (child_38) {
                auto* plane_CC3 = child_38->plane_CC.get();
                if (plane_CC3 && callVirtual<bool>(plane_CC3, 23, {42})) value5 = (value5 & 0xFF00FFFFu) | 0x10000u;
            }
        }
        if (u8(value4) != 0 && u8(value5 >> 16) == 0) {
            const s32 value6 = u8(value);
            if (u8(value6) != 0) {
                auto* unit4 = local.field_54.unit.get();
                if (unit4) {
                    auto* plane_CC4 = object->plane_CC.get();
                    local.field_0 = 1e-45f;
                    local.plane_4.address = addressOf(plane_CC4);
                    exe::Projectile_NotifyEntityHitChain(unit4, &local);
                }
            }
            onImpact = exe::Projectile_OnImpact(u8(value6), local.field_18, &local.field_38, 1, arg5);
            exe::HitRecord_Destroy(&local.field_54);
            return onImpact;
        }
        if (value5 >> 24 != 0u) {
            s32 value7{};
            if (u8(value5 >> 8) == 0) {
                value7 = u8(value);
            }
            else {
                part<u8>(local.field_18, 0) = 0;
                if (plane_CC && (plane_CC->dying != 0 || plane_CC->dead != 0)) {
                    exe::Plane_BindCrashEffect(plane_CC);
                    value7 = 0;
                }
                else {
                    value7 = 0;
                }
            }
            if (callVirtual<s32>(object, 11) == 0 && callVirtual<bool>(object, 12)) {
                local.field_5C = local.field_8.field_0;
                local.field_60 = local.field_C;
                local.field_64 = local.field_10;
                if (u8(value5 >> 16) == 0) {
                    if (u8(value5 >> 8) == 0) {
                        onImpact = exe::Projectile_OnImpact(u8(value7), local.field_18, &local.field_38, 2, arg5);
                        exe::HitRecord_Destroy(&local.field_54);
                        return onImpact;
                    }
                    onImpact = 2;
                    exe::HitRecord_Destroy(&local.field_54);
                    return onImpact;
                }
            }
            else {
                const s32 result3 = callVirtual<s32>(object, 11);
                Object_16* table = pointer<Object_16>(object->table);
                const s32 value8 = result3 == 0 ? table->field_28 : table->field_24;
                call(u32(value8), object, {1});
            }
        }
    }
    onImpact = 0;
    exe::HitRecord_Destroy(&local.field_54);
    return onImpact;
}

// 872790
// to polish: block left with break
void RegisteredType4Effect_Update_Provisional(RegisteredType4Effect* self, float x1, u32) {
    auto* owner = self->owner.get();
    auto* definition = self->definition.get();
    const s32 waiting = self->waiting;
    self->time += x1;
    Vec3 place{};
    place.x = owner->field_68;
    place.y = owner->field_6C;
    place.z = owner->field_70;
    const float x_54 = owner->field_54;
    if (waiting != 0 && self->running != 0) {
        do {
            if (x_54 > definition->field_7C) {
                if (x_54 > 0.1f) {
                    if (definition->field_20 != 0) {
                        if (0.0f > self->startTime) self->startTime = 0.0f;
                        self->startTime = x1 + self->startTime;
                        break;
                    }
                }
                else if (definition->field_24 != 0) {
                    if (self->startTime > 0.0f) self->startTime = 0.0f;
                    self->startTime -= x1;
                    break;
                }
            }
            self->startTime = 0.0f;
        } while (false);
        const float startTime = self->startTime;
        if (std::fabs(startTime) > definition->field_78) {
            const bool yes = startTime > 0.0f;
            self->forwards = yes;
            self->waiting = 0;
            call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_F87684});
            ++g_F8769C;
            auto* allocateStaticRawSlot = exe::NativeTracerPool_AllocateStaticRawSlot();
            RegisteredType4Tracer* construct{};
            if (!allocateStaticRawSlot) {
                construct = nullptr;
            }
            else {
                auto* object_15 = g_E188A8.get();
                const s32 value_A8 = object_15->field_19F0->field_A8;
                const s32 value_98 = definition->field_98;
                construct = exe::NativeTracer_Construct(allocateStaticRawSlot, value_A8, object_15->field_19EC, value_98, definition->field_9C, definition->field_A4);
            }
            self->trail.address = addressOf(construct);
            --g_F8769C;
            call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_F87684});
            const float x = definition->field_B8 / (1.0f / self->owner->field_50) + 0.5f;
            exe::RegisteredType4Tracer_SetReciprocal(self->trail, x);
            exe::RegisteredType4Tracer_SetLocalSpace(self->trail, definition->field_A0);
            exe::RegisteredType4Tracer_SetTextureRate(self->trail, definition->field_44);
            exe::RegisteredType4Tracer_SetAlphaScale(self->trail, definition->field_58);
            exe::RegisteredType4Tracer_SetWidthScale(self->trail, definition->field_5C);
            exe::RegisteredType4Tracer_SetWidthScaler(self->trail, definition->field_AC);
            exe::RegisteredType4Tracer_SetWidthOffset(self->trail, definition->field_A8);
            exe::RegisteredType4Tracer_SetBoneLength(self->trail, definition->field_B0);
            exe::RegisteredType4Tracer_SetHeightScale(self->trail, definition->field_60);
            exe::RegisteredType4Tracer_SetFadeIn(self->trail, definition->field_74);
            auto* child_8C = definition->field_8C.get();
            const float result = callVirtualFloat(child_8C, 2, {1.0f});
            const float result2 = callVirtualFloat(child_8C, 2, {0});
            exe::RegisteredType4Tracer_SetWidthEndpoints(self->trail, result2, result);
        }
    }
    if (self->waiting != 0) return;
    auto* owner2 = self->owner.get();
    float x2 = owner2->field_50 * x_54;
    if (x2 > 1.0f) x2 = 1.0f;
    if (self->trail) {
        auto* transform_110 = owner2->transform_110.get();
        const s32 value_58 = owner2->field_58;
        if (!(transform_110->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_110);
        struct { Object_18 part; u8 rest[12]; } local_{};
        Object_18& local = local_.part;
        std::memcpy(&local, &transform_110->world, 64u);
        auto* transform_1102 = self->owner->transform_110.get();
        if (!(transform_1102->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_1102);
        u32 local2[16]{};
        std::memcpy(local2, &transform_1102->world, 64u);
        exe::SkinedWaterTracer_Update(self->trail, local2, self->time, &local.field_30, &place, x2, value_58);
    }
    if (self->running == 1) {
        if (definition->field_84 > x_54) {
            self->stopTime += x1;
        }
        else {
            self->stopTime = 0.0f;
        }
        if (self->stopTime > definition->field_80) {
            self->running = 0;
            callVirtual(self, 12 /* Provisional */);
        }
        else if (x_54 > 0.1f && self->forwards == 0) {
            self->running = 0;
            callVirtual(self, 12 /* Provisional */);
        }
    }
    auto* trail = self->trail.get();
    if (trail && exe::SkinedWaterTracer_IsComplete(trail)) {
        self->idle = 0.0f;
        return;
    }
    self->idle += x1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hit::testLines), "auto_weapons", "Projectile_TraceSegmentAndImpact", GAME_REGISTERS(Projectile_TraceSegmentAndImpact)},
    {EXE_ROW(fn::fx::foamUpdate), "auto_weapons", "RegisteredType4Effect_Update_Provisional", GAME_MEMBER(RegisteredType4Effect_Update_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
