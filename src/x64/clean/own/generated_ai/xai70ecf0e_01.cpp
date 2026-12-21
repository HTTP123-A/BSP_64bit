// xai70ecf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai70ecf0e_calls.h"
#include "own/weapons/crews/state/target.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai70ecf0e {
namespace {
// 70ECF0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_70ECF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    wordC = 0x508u;
    edi = ecx;
    enter(c, entry - 0xC, game::exe::fn::crt::newMemory, game::exe::fn::ai::UnitGroup_CreateFromScene + 0xE);  // operator_new_00bf681b
    if (eax == 0) goto at70ED1B;
    ecx = eax;
    enter(c, entry - 8, game::exe::fn::other::BSP_UnitGroup_Construct, game::exe::fn::ai::UnitGroup_CreateFromScene + 0x1C);  // UnitGroup_Construct
    esi = eax;
    wordC = edi;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields, game::exe::fn::ai::UnitGroup_CreateFromScene + 0x26);  // UnitGroup_ReadSceneFields
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
at70ED1B:
    esi = 0;
    wordC = edi;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_UnitGroup_ReadSceneFields, game::exe::fn::ai::UnitGroup_CreateFromScene + 0x35);  // UnitGroup_ReadSceneFields
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}


// 70ED30
// to polish: 7 places without a name
void UnitGroup_ProduceMemberSlots(UnitGroup* self, s32 arg1) {
    EntityPose* entityPose = pointer<EntityPose>(arg1 * 52);
    auto* object = as<Object_6>(advance(self, s32(addressOf(entityPose)) + 24));
    auto* entityPose_0 = object->entityPose_0.get();
    if (!entityPose_0) return;
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(entityPose_14, entityPose);
        entityPose_14->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_14->field_110, &entityPose_14->world);
        entityPose = entityPose_14;
    }
    if (entityPose_0->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_0, entityPose);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&entityPose_0->field_FC, &place, &entityPose_14->field_110);
    auto* geometry = &object->field_4;
    geometry->field_0 = place.x;
    geometry->field_4 = place.y;
    geometry->field_8 = place.z;
    auto* singleton = exe::GameSettings_GetSingleton(0);
    const float x_424 = singleton->field_424;
    const float x_4 = geometry->field_4;
    const float x_0 = geometry->field_0;
    const float x_8 = geometry->field_8;
    if (x_4 * x_4 + x_0 * x_0 + x_8 * x_8 > x_424 * x_424) {
        singleton = exe::Geometry_NormalizeVectorWithFloor(geometry);
        geometry->field_0 = x_424 * geometry->field_0;
        geometry->field_4 = x_424 * geometry->field_4;
        geometry->field_8 = x_424 * geometry->field_8;
    }
    auto* entityPose_142 = self->entityPose_14.get();
    Matrix* matrix{};
    if (entityPose_142->worldValid == 0) {
        exe::EntityPose_RefreshWorld(entityPose_142, singleton);
        matrix = &entityPose_142->world;
    }
    else {
        matrix = &entityPose_142->world;
    }
    exe::Vector3f_TransformAffinePoint(geometry, &place, matrix);
    Vec3 place2{};
    place2.x = place.x;
    auto* entityPose_143 = self->entityPose_14.get();
    place2.y = place.y;
    place2.z = place.z;
    float local{};
    float local2{};
    exe::Unit_DecomposeAgainstWake(entityPose_143, &place2, &local2, &local);
    object->field_20 = local;
    object->field_10 = local2;
    auto* singleton2 = exe::GameSettings_GetSingleton(0);
    const float x_42C = singleton2->field_42C;
    object->field_14 = at<float>(game::exe::var::data::data_E08FE0, arg1 * 8) * x_42C;
    object->field_24 = at<float>(game::exe::var::data::data_E08FE4, arg1 * 8) * x_42C;
    object->field_18 = at<float>(game::exe::var::data::data_E090A8, arg1 * 8) * x_42C;
    object->field_28 = at<float>(game::exe::var::data::data_E090AC, arg1 * 8) * x_42C;
    object->field_1C = at<float>(game::exe::var::data::data_E09170, arg1 * 8) * x_42C;
    object->field_2C = x_42C * at<float>(game::exe::var::data::data_E09174, arg1 * 8);
}

// 70EF30
// to polish: 4 places without a name
void UnitGroup_AddMember(UnitGroup* self, Observer* observer) {
    ::units::roleOf(observer).group = addressOf(self);
    const s32 memberCount = self->memberCount;
    if (memberCount <= 0) {
        at<s32>(&self->field_18, memberCount * 52) = addressOf(observer);
        at<float>(&self->field_18, self->memberCount * 52 + 48) = 999.0f;
        exe::UnitGroup_ProduceMemberSlots(self, self->memberCount);
        ++self->memberCount;
        exe::Observer_RegisterPair(observer, self);
        exe::UnitGroup_RefreshSpeedCeiling(self);
        return;
    }
    auto* object = &self->field_18;
    s32 value = 0;
    bool leave = false;
    do {
        if (object->observer_0.get() == observer) {
            leave = true;
            break;
        }
        ++value;
        object = advance(object, 52);
    } while (value < memberCount);
    if (leave) {
        if (!exe::Observer_IsPairRegistered(observer, self)) exe::Observer_RegisterPair(observer, self);
        return;
    }
    at<s32>(&self->field_18, memberCount * 52) = addressOf(observer);
    at<float>(&self->field_18, self->memberCount * 52 + 48) = 999.0f;
    exe::UnitGroup_ProduceMemberSlots(self, self->memberCount);
    ++self->memberCount;
    exe::Observer_RegisterPair(observer, self);
    exe::UnitGroup_RefreshSpeedCeiling(self);
}

// 71C5B0
s32 GunBotBase_AcceptsMessageGameUnitMsg(s32 arg1) {
    if (arg1 != 89 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 721030
Object_10* GameUnitMessage_ReadTargetDescriptor(GameUnitMessage* self, Object_10* outTarget) {
    outTarget->field_0 = self->field_24;
    outTarget->field_2 = self->field_26;
    outTarget->field_4 = self->field_28;
    outTarget->field_8 = self->field_2C;
    outTarget->field_C = self->field_30;
    outTarget->field_10 = self->field_34;
    outTarget->field_14 = self->field_38;
    return outTarget;
}

// 727E70
void Gun_SetBotSkill(TurningGunBase* self, s32 arg1) {
    if (self->field_394) callVirtual(self->field_394.get(), 6, {arg1});
    if (self->field_390) callVirtual(self->field_390.get(), 6, {arg1});
    if (self->field_398) callVirtual(self->field_398.get(), 6, {arg1});
    if (self->field_3A0) callVirtual(self->field_3A0.get(), 6, {arg1});
    if (self->field_3A4) callVirtual(self->field_3A4.get(), 6, {arg1});
    if (self->field_39C) callVirtual(self->field_39C.get(), 6, {arg1});
}

// 727F10
void Gun_SetBotFireTarget(Gun* self, Object_13* object, s32 arg2) {
    if (self->botSlot1) callVirtual(self->botSlot1.get(), 14, {object});
    if (self->torpedoTarget) {
        callVirtual(self->torpedoTarget.get(), 14, {object});
        callVirtual(self->torpedoTarget.get(), 15, {arg2});
    }
    if (self->field_3A0) callVirtual(self->field_3A0.get(), 14, {object});
    if (self->field_3A4) callVirtual(self->field_3A4.get(), 14, {object});
    if (self->botSlot4) {
        const bool result = callVirtual<bool>(object, 23, {15});
        auto* botSlot4 = self->botSlot4.get();
        if (!result) {
            callVirtual(botSlot4, 14, {object});
        }
        else {
            callVirtual(botSlot4, 12);
        }
    }
    if (self->botSlot16) {
        if (!callVirtual<bool>(object, 23, {15}) && !callVirtual<bool>(object, 23, {14})) {
            callVirtual(self->botSlot16.get(), 12);
            return;
        }
        callVirtual(self->botSlot16.get(), 14, {object});
    }
}

// 728000
void Gun_ClearBotFireTarget(Gun* self) {
    if (self->botSlot4) callVirtual(self->botSlot4.get(), 12);
    if (self->botSlot16) callVirtual(self->botSlot16.get(), 12);
    if (self->botSlot1) callVirtual(self->botSlot1.get(), 12);
    if (self->torpedoTarget) callVirtual(self->torpedoTarget.get(), 12);
    if (self->field_3A0) callVirtual(self->field_3A0.get(), 12);
}

// 7293D0
void TickSubnodeOwner_DestructBase(TickSubnodeOwner* self) {
    auto* callbackOwner = !self ? nullptr : &self->field_1C;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::TickSubnode_BaseCleanup(self);
    ::weapons::endCrewTarget(self);                                       // the base of every gun crew: its target ends with it
}

// 729F40
float Gun_TorpedoBotAccuracyOrOne(Gun* self, s32 arg1) {
    if (arg1 == 7 && self->torpedoTarget) return callVirtualFloat(self->torpedoTarget.get(), 8);
    return 1.0f;
}

// 72BC70
s32 GunBot_DefaultSlot14_EmptyName() {
    return s32(game::exe::var::strings::empty);
}

// 72BC80
s32 GunBot_SetSkillIndex(GunBot* self, s32 index) {
    self->field_34 = index;
    return index;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::UnitGroup_CreateFromScene), "auto_ai", "UnitGroup_CreateFromScene", enter_70ECF0},
    {EXE_ROW(fn::other::BSP_UnitGroup_ProduceMemberSlots), "auto_ai", "UnitGroup_ProduceMemberSlots", GAME_MEMBER(UnitGroup_ProduceMemberSlots)},
    {EXE_ROW(fn::other::BSP_UnitGroup_AddMember), "auto_ai", "UnitGroup_AddMember", GAME_MEMBER(UnitGroup_AddMember)},
    {EXE_ROW(fn::ai::GunBotBase_AcceptsMessageGameUnitMsg), "auto_ai", "GunBotBase_AcceptsMessageGameUnitMsg", GAME_STDCALL(GunBotBase_AcceptsMessageGameUnitMsg)},
    {EXE_ROW(fn::ai::BSP_GameUnitMessage_ReadTargetDescriptor), "auto_ai", "GameUnitMessage_ReadTargetDescriptor", GAME_MEMBER(GameUnitMessage_ReadTargetDescriptor)},
    {EXE_ROW(fn::ai::Gun_SetBotSkill), "auto_ai", "Gun_SetBotSkill", GAME_MEMBER(Gun_SetBotSkill)},
    {EXE_ROW(fn::weapons::BSP_Gun_SetBotFireTarget), "auto_ai", "Gun_SetBotFireTarget", GAME_MEMBER(Gun_SetBotFireTarget)},
    {EXE_ROW(fn::gun::forgetTarget), "auto_ai", "Gun_ClearBotFireTarget", GAME_MEMBER(Gun_ClearBotFireTarget)},
    {EXE_ROW(fn::other::BSP_TickSubnodeOwner_DestructBase), "auto_ai", "TickSubnodeOwner_DestructBase", GAME_MEMBER(TickSubnodeOwner_DestructBase)},
    {EXE_ROW(fn::weapons::BSP_Gun_TorpedoBotAccuracyOrOne), "auto_ai", "Gun_TorpedoBotAccuracyOrOne", GAME_MEMBER(Gun_TorpedoBotAccuracyOrOne)},
    {EXE_ROW(fn::ai::GunBot_DefaultSlot14_EmptyName), "auto_ai", "GunBot_DefaultSlot14_EmptyName", GAME_STDCALL(GunBot_DefaultSlot14_EmptyName)},
    {EXE_ROW(fn::ai::GunBot_SetSkillIndex), "auto_ai", "GunBot_SetSkillIndex", GAME_MEMBER(GunBot_SetSkillIndex)},
};
extern "C" const x32::Fn k3a_00728000 = GAME_MEMBER(Gun_ClearBotFireTarget); extern "C" void k3_00728000(x32::Cpu& c) { k3a_00728000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070ED30 = GAME_MEMBER(UnitGroup_ProduceMemberSlots); extern "C" void k3_0070ED30(x32::Cpu& c) { k3a_0070ED30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070EF30 = GAME_MEMBER(UnitGroup_AddMember); extern "C" void k3_0070EF30(x32::Cpu& c) { k3a_0070EF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00727F10 = GAME_MEMBER(Gun_SetBotFireTarget); extern "C" void k3_00727F10(x32::Cpu& c) { k3a_00727F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007293D0 = GAME_MEMBER(TickSubnodeOwner_DestructBase); extern "C" void k3_007293D0(x32::Cpu& c) { k3a_007293D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721030 = GAME_MEMBER(GameUnitMessage_ReadTargetDescriptor); extern "C" void k3_00721030(x32::Cpu& c) { k3a_00721030(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
