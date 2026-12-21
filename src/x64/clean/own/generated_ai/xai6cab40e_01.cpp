// xai6cab40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/unit_state.h"   // the launches and locked guns of a unit live in its owner
#include "own/auto/checked_iterators.h"
#include "xai6cab40e_calls.h"
#include "own/weapons/crews/state/target.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai6cab40e {
namespace {
// 6CAB40
void* function_6CAB40(Object_1* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_6CA1D0(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 6D1EC0
s32 Unit_GetBot390(DummyTargetVehicle* self) {
    return self->field_390;
}

// 6D2850
void air_field_target_order(AirField* self, CommandRegistry* commandRegistry) {
    exe::CommandRegistry_FindByIdByte(commandRegistry);
    const s32 value_26 = commandRegistry->field_26;
    const s32 value_24 = commandRegistry->field_24;
    auto* observer_28 = commandRegistry->observer_28.get();
    CommandTarget commandTarget{};
    commandTarget.place = commandRegistry->field_2C;
    commandTarget.field_C = commandRegistry->field_30;
    const float x_34 = commandRegistry->field_34;
    commandTarget.unitId = u16(value_26);
    commandTarget.field_10 = x_34;
    const float x_38 = commandRegistry->field_38;
    commandTarget.isUnit = u16(value_24);
    commandTarget.unit.address = addressOf(observer_28);
    commandTarget.radius = x_38;
    if (exe::EntityOrderMessage_CommandFromOrdinal(commandRegistry) == game::exe::var::orders) {
        auto* resolveObject = exe::CommandTarget_ResolveObject(&commandTarget);
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_8C8, resolveObject, 1);
        return;
    }
    if (exe::EntityOrderMessage_CommandFromOrdinal(commandRegistry) == game::exe::var::planes::orderCancel || exe::EntityOrderMessage_CommandFromOrdinal(commandRegistry) == game::exe::var::ai::stopOrder) {
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_8C8, 0, 1);
    }
}

// 6DEE00
float ArtilleryGunnerBot_GetBulletThrowMul(GunBot* self) {
    return at<float>(g_E19994, self->field_34 * 40 + 48);
}

// 6DEF30
u8 ArtilleryGunnerBot_AcceptsTarget(GunBot* self, s32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    const s32 local22 = bitsOf(local2);
    if (local22 != 0) {
        const s32 value_50 = self->field_50;
        if (value_50 != 0 && pointer<EntityPose>(value_50)->parent) {
            const s32 value_58 = self->field_58;
            s32 value_3F8 = pointer<EntityPose>(value_58)->field_3F8;
            auto* child_34 = pointer<EntityPose>(value_3F8)->field_34.get();
            if (pointer<EntityPose>(value_58)->worldValid == 0) value_3F8 = exe::EntityPose_RefreshWorld(value_58, value_3F8);
            if (pointer<EntityPose>(local22)->worldValid == 0) exe::EntityPose_RefreshWorld(local22, value_3F8);
            Vec3* p = pointer<Vec3>(value_58 + 252);
            Vec3* p2 = pointer<Vec3>(local22 + 252);
            float local{};
            if (exe::Gun_SolveGravityArc(at<s32>(pointer<u8>(self->field_50), 60), p2, p, child_34->field_50, &local2, &local) != 0 && exe::TurningGun_CanReachAngles(self->field_58, local22, local, local2)) {
                return u8(callVirtual<s32>(pointer<void>(self->field_58), 117, {local22}));
            }
        }
    }
    return 0;
}

// 6DF170
void GunBot_SetFireTarget(GunBot* self, Observer* observer) {
    auto& target = ::weapons::crewTargetOf(self);
    if (static_cast<void*>(target.resolve()) != observer) {
        callVirtual(self, 12 /* ClearFireTarget */);
        if (observer) {
            target = ::weapons::OrderTarget::none();
            target.entity.address = addressOf(observer);
            target.isEntity = 1;
            target.id = observer->field_174;
            exe::Observer_RegisterPair(observer, &self->field_1C);
        }
    }
}

// 6DF1F0
void GunBot_AttachMuzzleClass(GunBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    self->field_58 = self->field_50;
    self->field_84 = g_F87574;
    self->field_88 = g_F87578;
    self->field_8C = g_F8757C;
    self->field_74 = 0.0f;
    self->field_78 = 1.0f;
    exe::GunBot_RerollAimErrorEnvelope(self);
}

// 6DF260
s32 GunBot_ReadProperties(GunBot* self, Object_17* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_ReadBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 4, {0, kText_Error, 6, &self->field_5C});
    callVirtual(object, 4, {0, kText_calcErrTick, 2, &self->field_74});
    callVirtual(object, 4, {0, kText_delayedFire, 3, &self->field_7C});
    callVirtual(object, 4, {0, kText_fireDelayTime, 2, &self->field_80});
    const s32 result = callVirtual<s32>(object, 4, {0, kText_ErrorOffset, 5, &self->field_84});
    self->field_58 = self->field_50;
    return result;
}

// 6DF390
s32 GunBot_WriteProperties(GunBot* self, Object_18* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_WriteBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_Error, 6, &self->field_5C});
    callVirtual(object, 3, {0, kText_calcErrTick, 2, self->field_74});
    callVirtual(object, 3, {0, kText_delayedFire, 3, self->field_7C});
    callVirtual(object, 3, {0, kText_fireDelayTime, 2, self->field_80});
    return callVirtual<s32>(object, 3, {0, kText_ErrorOffset, 5, &self->field_84});
}

// 6DF4C0
// to polish: 2 places without a name
s32 GunBot_SetFireTargetArtilleryGunnerClass(GunBot* self, Observer* observer) {
    exe::GunBot_SetFireTarget(self, observer);
    const s32 value = at<s32>(pointer<u8>(self->field_50), 428);
    if (value == 8 || exe::PartySlot_IsAiHeld(value)) exe::Gun_SelectFireMode(self->field_58, 0, 0);
    const s32 result = callVirtual<s32>(self, 17 /* GetFireTargetEntity */);
    if (result != 0) return result;
    return callVirtual<s32>(pointer<void>(self->field_58), 122, {result});
}

// 6DF520
// to polish: 31 places without a name, long
u8 GunBot_MuzzleSolutionAimTick(GunBot* self, float x1) {
    const auto& target = ::weapons::crewTargetOf(self);
    if (target.resolve()) {
        auto* resolveObject = target.resolve();
        if (!exe::Entity_IsLiveOtherParty(self->field_50, resolveObject)) {
            callVirtual(self, 14 /* SetFireTargetArtilleryGunnerClass */, {0});
        }
    }
    exe::GunBot_IdleRestTimer(self, x1, self->field_58);
    s32 isAiHeld = at<s32>(pointer<u8>(self->field_50), 428);
    if (isAiHeld != 8) {
        isAiHeld = exe::PartySlot_IsAiHeld(isAiHeld);
        if (u8(isAiHeld) == 0) return u8(isAiHeld);
    }
    if (self->field_58 == 0) return u8(isAiHeld);
    isAiHeld = callVirtual<s32>(self, 16 /* HasFireTarget */);
    if (u8(isAiHeld) == 0) return u8(isAiHeld);
    Object_19 local3{};
    local3.field_0 = float(double(self->field_74) - x1);
    const double value_0 = local3.field_0;
    self->field_74 = float(value_0);
    if (0.0 > value_0) {
        local3.field_0 = exe::Random_UniformFloatRange(1, 3.0f, 8.0f);
        const double value_02 = local3.field_0;
        self->field_78 = float(value_02);
        self->field_74 = float(value_02);
        exe::GunBot_RerollAimErrorEnvelope(self);
    }
    float local2{};
    local2 = self->field_74;
    float local{};
    local = self->field_78;
    self->field_5C = exe::Math_InterpolateClamped(0, self->field_6C, local, self->field_64, local2);
    self->field_60 = exe::Math_InterpolateClamped(0, self->field_70, local, self->field_68, local2);
    Vec3 place{};
    struct { Object_20 part; u8 rest[8]; } local4_{};
    Object_20& local4 = local4_.part;
    s32 orDefault{};
    if (callVirtual<s32>(self, 17 /* GetFireTargetEntity */) == 0) {
        const ::weapons::LentTarget lent(::weapons::crewTargetOf(self));    // the answer may point into the copy
        orDefault = exe::OptionalVector3_GetOrDefault(lent.get(), &local4.field_18);
        place.x = pointer<EntityPose>(orDefault)->field_0;
        place.y = pointer<EntityPose>(orDefault)->field_4;
        place.z = pointer<EntityPose>(orDefault)->field_8;
        self->field_90.field_0 = g_F87574;
        self->field_90.field_4 = g_F87578;
        self->field_90.field_8 = g_F8757C;
        self->field_B4 = float(-1.0);
    }
    else {
        auto* math = &self->field_90;
        local2 = float(x1 * 30.0);
        exe::Math_StepTowards(math, self->field_84, local2);
        exe::Math_StepTowards(&self->field_90.field_4, self->field_88, local2);
        exe::Math_StepTowards(&self->field_90.field_8, self->field_8C, local2);
        local3.field_0 = float(double(self->field_B4) - x1);
        const double value_03 = local3.field_0;
        self->field_B4 = float(value_03);
        if (0.0 > value_03) {
            const s32 value = self->field_34 * 28;
            self->field_B4 = at<float>(g_E19990, value + 20);
            auto* object_23 = g_E19990.get();
            local3.field_C = at<float>(object_23, value + 24);
            local = at<float>(object_23, value + 28);
            local2 = at<float>(object_23, value + 32);
            local3.field_0 = at<float>(object_23, value + 36);
            local4.field_C.field_0 = float(0.6000000238418579);
            local4.field_10 = float(0.6000000238418579);
            local4.field_14 = float(0.6000000238418579);
            auto* result = callVirtual<Object_24*>(self, 17 /* GetFireTargetEntity */);
            auto* result2 = callVirtual<Vec3*>(result, 64, {&local4.field_18, &local4.field_C, game::exe::var::nowhere, local3.field_C, local, local2, local3.field_0});
            self->field_A8 = result2->x;
            self->field_AC = result2->y;
            self->field_B0 = result2->z;
        }
        const s32 result3 = callVirtual<s32>(self, 17 /* GetFireTargetEntity */);
        if (pointer<EntityPose>(result3)->worldValid == 0) exe::EntityPose_RefreshWorld(result3, result3);
        const s32 result4 = exe::Vector3f_TransformAffinePointViaScratch(&local4.field_18, &self->field_A8, result3 + 204);
        place.x = pointer<EntityPose>(result4)->field_0;
        place.y = pointer<EntityPose>(result4)->field_4;
        place.z = pointer<EntityPose>(result4)->field_8;
        place.x = float(double(math->field_0) + place.x);
        place.y = float(double(math->field_4) + place.y);
        const s32 value_58 = self->field_58;
        place.z = float(double(math->field_8) + place.z);
        if (pointer<EntityPose>(value_58)->worldValid == 0) exe::EntityPose_RefreshWorld(value_58, result4);
        local4.field_C.field_0 = float(double(place.x) - pointer<EntityPose>(value_58)->field_FC.x);
        local4.field_10 = float(double(place.y) - pointer<EntityPose>(value_58)->field_FC.y);
        local4.field_14 = float(double(place.z) - pointer<EntityPose>(value_58)->field_FC.z);
        const double lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&local4.field_C);
        const s32 value_582 = self->field_58;
        local3.field_0 = float(lengthFloatThreshold);
        local3.field_C = at<float>(pointer<u8>(at<s32>(pointer<u8>(pointer<EntityPose>(value_582)->field_3F8), 52)), 80);
        const double value_C = local3.field_C;
        local3.field_C = float(value_C * value_C);
        local3.field_C = float(local3.field_0 * 9.8100004196167 / local3.field_C);
        const double value_C2 = local3.field_C;
        if (value_C2 > 1.0) {
            local2 = float(0.7853981852531433);
        }
        else {
            local2 = float(exe::Geometry_AsinClamped(value_C2) * 0.5);
        }
        local = float(std::cos(local2));
        Object_16* object = pointer<Object_16>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(self->field_58), 1016)), 52));
        local3.field_C = float(double(object->field_50) * local * object->field_5C);
        orDefault = callVirtual<s32>(callVirtual<Object_25*>(self, 17 /* GetFireTargetEntity */), 13, {&local4});
        local3.field_C = float(double(local3.field_0) / local3.field_C);
        const double value_C3 = local3.field_C;
        local3.field_0 = float(local4.field_0 * value_C3);
        local3.field_4 = float(0.0 * value_C3);
        local3.field_8 = float(value_C3 * local4.field_8);
        local4.field_0 = float(double(local3.field_0) + place.x);
        local4.field_4 = float(double(local3.field_4) + place.y);
        local4.field_8 = float(double(local3.field_8) + place.z);
        place.x = local4.field_0;
        place.y = local4.field_4;
        place.z = local4.field_8;
    }
    const s32 value_583 = self->field_58;
    if (pointer<EntityPose>(value_583)->worldValid == 0) exe::EntityPose_RefreshWorld(value_583, orDefault);
    Object_16* object2 = pointer<Object_16>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(self->field_58), 1016)), 52));
    local4.field_C.field_0 = float(double(place.x) - pointer<EntityPose>(value_583)->field_FC.x);
    local4.field_14 = float(double(place.z) - pointer<EntityPose>(value_583)->field_FC.z);
    local3.field_C = object2->field_50;
    const double value_14 = local4.field_14;
    const double value_04 = local4.field_C.field_0;
    at<double>(&local3, 0) = local3.field_C;
    local3.field_C = float(value_14 * value_14 + value_04 * value_04);
    local3.field_C = float(std::sqrt(local3.field_C));
    const double value2 = local3.field_C * 9.8100004196167;
    const double value3 = at<double>(&local3, 0);
    local3.field_C = float(value3 * value3);
    local3.field_C = float(value2 / local3.field_C);
    if (1.0 >= local3.field_C) {
        const s32 value_50 = self->field_50;
        if (value_50 != 0 && pointer<EntityPose>(value_50)->parent && callVirtual<bool>(pointer<EntityPose>(value_50)->parent.get(), 23 /* IsKindOf */, {5})) {
            const s32 value_584 = self->field_58;
            const s32 value4 = at<s32>(pointer<u8>(at<s32>(pointer<u8>(pointer<EntityPose>(value_584)->field_3F8), 52)), 80);
            auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(value_584);
            const s32 value5 = exe::Gun_SolveGravityArc(at<s32>(pointer<u8>(self->field_50), 60), &place, worldPositionRefreshed, value4, &local2, &local);
            Vec3* p = pointer<Vec3>(self->field_58 + 1032);
            p->x = place.x;
            p->y = place.y;
            p->z = place.z;
            if (u8(value5) != 0) {
                local = exe::Math_AddWrappedAngle(local, self->field_5C);
                const double addWrappedAngle = exe::Math_AddWrappedAngle(local2, self->field_60);
                const s32 value_585 = self->field_58;
                local2 = float(addWrappedAngle);
                if (u8(value5) & exe::TurningGun_SetTargetAngles(value_585, local, local2) && self->field_7C == 0 && exe::GunBot_AngleWithinTolerance(at<s32>(pointer<u8>(self->field_58), 1152), local, 0x3ae4c389) && exe::GunBot_AngleWithinTolerance(at<s32>(pointer<u8>(self->field_58), 1156), local2, 0x3ae4c389)) {
                    local3.field_C = exe::Random_UniformFloatRange(1, 0, s32(floatBits(0.1f)));
                    const double value_C4 = local3.field_C;
                    self->field_7C = 1;
                    self->field_80 = float(value_C4);
                }
            }
        }
    }
    const s32 value_586 = self->field_58;
    auto* child_3F0 = pointer<EntityPose>(value_586)->field_3F0.get();
    if (!child_3F0) {
        isAiHeld = 0;
    }
    else {
        const s32 value6 = at<s32>(pointer<u8>(at<s32>(pointer<u8>(pointer<EntityPose>(value_586)->field_3F8), 52)), 8);
        u32 value7{};
        if (value6 == 11) {
            value7 = u8(::units::stateOf(child_3F0).lockedWeapons) >> 3;
        }
        else {
            const u32 value8 = u8(::units::stateOf(child_3F0).lockedWeapons);
            value7 = value6 != 10 ? u8(value8 >> 1) : u8(value8 >> 2);
        }
        isAiHeld = value7 & 1;
    }
    if (self->field_7C != 0 && u8(isAiHeld) == 0) {
        const double value9 = float(double(self->field_80) - x1);
        self->field_80 = float(value9);
        if (0.0 > value9) {
            isAiHeld = callVirtual<s32>(pointer<void>(value_586), 124);
            self->field_7C = 0;
        }
    }
    return u8(isAiHeld);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_6CAB40), "auto_ai", "function_6CAB40", GAME_MEMBER(function_6CAB40)},
    {EXE_ROW(fn::ai::Unit_GetBot390), "auto_ai", "Unit_GetBot390", GAME_MEMBER(Unit_GetBot390)},
    {EXE_ROW(fn::ai::air_field_target_order), "auto_ai", "air_field_target_order", GAME_MEMBER(air_field_target_order)},
    {EXE_ROW(fn::ai::ArtilleryGunnerBot_GetBulletThrowMul), "auto_ai", "ArtilleryGunnerBot_GetBulletThrowMul", GAME_MEMBER(ArtilleryGunnerBot_GetBulletThrowMul)},
    {EXE_ROW(fn::ai::ArtilleryGunnerBot_AcceptsTarget), "auto_ai", "ArtilleryGunnerBot_AcceptsTarget", GAME_MEMBER(ArtilleryGunnerBot_AcceptsTarget)},
    {EXE_ROW(fn::weapons::BSP_GunBot_SetFireTarget), "auto_ai", "GunBot_SetFireTarget", GAME_MEMBER(GunBot_SetFireTarget)},
    {EXE_ROW(fn::ai::GunBot_AttachMuzzleClass), "auto_ai", "GunBot_AttachMuzzleClass", GAME_MEMBER(GunBot_AttachMuzzleClass)},
    {EXE_ROW(fn::ai::GunBot_ReadProperties), "auto_ai", "GunBot_ReadProperties", GAME_MEMBER(GunBot_ReadProperties)},
    {EXE_ROW(fn::ai::GunBot_WriteProperties), "auto_ai", "GunBot_WriteProperties", GAME_MEMBER(GunBot_WriteProperties)},
    {EXE_ROW(fn::ai::GunBot_SetFireTargetArtilleryGunnerClass), "auto_ai", "GunBot_SetFireTargetArtilleryGunnerClass", GAME_MEMBER(GunBot_SetFireTargetArtilleryGunnerClass)},
    {EXE_ROW(fn::ai::GunBot_MuzzleSolutionAimTick), "auto_ai", "GunBot_MuzzleSolutionAimTick", GAME_MEMBER(GunBot_MuzzleSolutionAimTick)},
};
extern "C" const x32::Fn k3a_006DF170 = GAME_MEMBER(GunBot_SetFireTarget); extern "C" void k3_006DF170(x32::Cpu& c) { k3a_006DF170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
