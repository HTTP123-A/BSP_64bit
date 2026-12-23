// xai862820e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai862820e_calls.h"
#include <cmath>
#include "own/ai/craft_guns.h"   // ours: [assault] craft_mg (the landing craft machine guns)
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai862820e {
namespace {
// 862820
bool UnitGunneryAi_TargetClassAllowed(UnitGunneryAi* self, s32 arg1, Entity* entity) {
    if (entity->inWorld == 0 || entity->gone != 0 || entity->dying != 0 || entity->isRemoved != 0) return false;
    const s32 value = arg1 * 97 + entity->scriptKind;
    if (s32(self->items_CC[value]) == 0 || table_E19BF8[value] == 0 || (arg1 == 7 && (!callVirtual<bool>(entity, 23 /* IsKindOf */, {6}) || callVirtual<bool>(entity, 23 /* IsKindOf */, {14})))) {
        return false;
    }
    if (callVirtual<bool>(entity, 23 /* IsKindOf */, {8})) {
        if (arg1 != 8 && arg1 != 9) {
            if (arg1 != 7 && !exe::Entity_IsAboveDepthChargeDepth(entity)) return false;
        }
        else if (exe::Entity_IsAboveDepthChargeDepth(entity)) return false;
    }
    return true;
}

// 8636A0
void UnitGunneryAi_InstallPolicies(UnitGunneryAi* self, Object_6* object) {
    if (callVirtual<bool>(object, 23, {2})) {
        auto* result = callVirtual<Object_7*>(object, 69);
        if (result && callVirtual<bool>(result, 18, {2})) {
            auto* allocate2 = as<Object_8>(allocate(8u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->table = kTable_UnitGunneryAi;
                allocate2->field_4.address = addressOf(result);
            }
            self->field_5C.address = addressOf(allocate2);
        }
    }
    if (!self->field_5C) {
        auto* allocate3 = as<Object_8>(allocate(4u));
        if (!allocate3) {
            allocate3 = nullptr;
        }
        else {
            allocate3->table = kTable_Vt00D0D314;
        }
        self->field_5C.address = addressOf(allocate3);
    }
    if (callVirtual<bool>(object, 23, {8})) {
        auto* allocate4 = as<Object_9>(allocate(8u));
        if (!allocate4) {
            allocate4 = nullptr;
        }
        else {
            allocate4->table = kTable_UnitGunneryAi_;
            allocate4->field_4.address = addressOf(object);
        }
        self->field_60.address = addressOf(allocate4);
    }
    if (!self->field_60) {
        auto* allocate5 = as<Object_9>(allocate(4u));
        if (!allocate5) {
            self->field_60.address = 0;
            return;
        }
        allocate5->table = kTable_CG;
        self->field_60.address = addressOf(allocate5);
    }
}

// 863780
void UnitGunneryAi_SetFlag7DClearGunTargets(UnitGunneryAi* self, s32 arg1) {
    const s32 value = u8(arg1);
    if (self->items_70[13] != u8(value)) {
        self->items_70[13] = u8(value);
        if (u8(value) == 0) {
            auto* entityPose_50 = self->entityPose_50.get();
            if (entityPose_50 && callVirtual<bool>(entityPose_50, 23, {5})) {
                auto* child_3EC = entityPose_50->field_3EC.get();
                while (child_3EC) {
                    exe::Gun_ClearBotFireTarget(child_3EC->gun_8);
                    child_3EC = child_3EC->field_4.get();
                }
            }
        }
    }
}

// 8637D0
bool UnitGunneryAi_AnyCategoryAcceptsTarget(UnitGunneryAi* self, EntityPose* entityPose) {
    auto* p = pointer<s32>(game::exe::var::categories::antiAir);
    s32 value = 0;
    while (table_E0A510[value] < 12) {
        const s32 p2 = *p;
        if (self->items_70[p2] != 0 && callVirtual<bool>(self->field_60.get(), 1, {p2}) && exe::UnitGunneryAi_CategoryAcceptsTarget(self, *p, entityPose)) {
            return true;
        }
        ++value;
        p = pointer<s32>(value * 4 + game::exe::var::categories::antiAir);
    }
    return false;
}

// 863840
bool UnitGunneryAi_ArtilleryGroupAcceptsTarget(UnitGunneryAi* self, EntityPose* entityPose) {
    auto* p = pointer<s32>(game::exe::var::categories::artillery);
    s32 value = 0;
    while (table_E0A4F8[value] < 12) {
        const s32 p2 = *p;
        if (self->items_70[p2] != 0 && callVirtual<bool>(self->field_60.get(), 1, {p2}) && exe::UnitGunneryAi_CategoryAcceptsTarget(self, *p, entityPose)) {
            return true;
        }
        ++value;
        p = pointer<s32>(value * 4 + game::exe::var::categories::artillery);
    }
    return false;
}

// 8638B0
bool UnitGunneryAi_DepthChargeGroupAcceptsTarget(UnitGunneryAi* self, EntityPose* entityPose) {
    auto* p = pointer<s32>(game::exe::var::categories::depthCharges);
    s32 value = 0;
    while (table_E0A528[value] < 12) {
        const s32 p2 = *p;
        if (self->items_70[p2] != 0 && callVirtual<bool>(self->field_60.get(), 1, {p2}) && exe::UnitGunneryAi_CategoryAcceptsTarget(self, *p, entityPose)) {
            return true;
        }
        ++value;
        p = pointer<s32>(value * 4 + game::exe::var::categories::depthCharges);
    }
    return false;
}

// 863920
bool UnitGunneryAi_TorpedoGroupAcceptsTarget(UnitGunneryAi* self, EntityPose* entityPose) {
    auto* p = pointer<s32>(game::exe::var::categories::torpedoes);
    s32 value = 0;
    while (table_E0A520[value] < 12) {
        const s32 p2 = *p;
        if (self->items_70[p2] != 0 && callVirtual<bool>(self->field_60.get(), 1, {p2}) && exe::UnitGunneryAi_CategoryAcceptsTarget(self, *p, entityPose)) {
            return true;
        }
        ++value;
        p = pointer<s32>(value * 4 + game::exe::var::categories::torpedoes);
    }
    return false;
}

// 863990
bool UnitGunneryAi_ScoreCandidate(UnitGunneryAi* self, s32 arg1, EntityPose* entityPose, float* to) {
    const s32 craft = s32(::game::ai::craftGunAim(reinterpret_cast<const ::game::ai::Unit*>(self->entityPose_50.get()), arg1,
                                                    reinterpret_cast<const ::game::ai::Unit*>(entityPose)));   // ours [assault] (ai/craft_guns.h)
    if (craft == 2) return false;
    if (craft == 1 || exe::UnitGunneryAi_CategoryAcceptsTarget(self, arg1, entityPose)) {
        auto* entityPose_50 = self->entityPose_50.get();
        if (entityPose_50) {
            s32 result = callVirtual<s32>(entityPose_50, 23, {5});
            Vector3 vector3{};
            if (u8(result) != 0) {
                if (entityPose->worldValid == 0) result = exe::EntityPose_RefreshWorld(entityPose, result);
                if (entityPose_50->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_50, result);
                vector3.field_0 = entityPose_50->field_FC - entityPose->field_FC;
                vector3.field_4 = entityPose_50->field_100 - entityPose->field_100;
                vector3.field_8 = entityPose_50->field_104 - entityPose->field_104;
                const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
                *to = lengthFloatThreshold;
                if (!(lengthFloatThreshold >= entityPose_50->items_430[arg1])) {
                    if (callVirtual<bool>(entityPose, 23, {15}) && exe::Unit_IsSquadronFlightLeader(entityPose)) *to += 1e+02f;
                    return true;
                }
            }
        }
    }
    return false;
}

// 863A80
void UnitGunneryAi_CreateDirectorBridge(UnitGunneryAi* self) {
    auto* entityPose_50 = self->entityPose_50.get();
    if (entityPose_50 && callVirtual<bool>(entityPose_50, 23, {2})) {
        const s32 result = callVirtual<s32>(callVirtual<Object_13*>(entityPose_50, 80), 69);
        if (result != 0) {
            auto* allocate2 = as<UnitGunneryDirectorBridge>(allocate(20u));
            if (!allocate2) {
                self->unitGunneryDirectorBridge_64.address = 0;
                exe::UnitGunneryDirectorBridge_Apply(0, 1);
            }
            else {
                allocate2->unitGunneryAi_0.address = addressOf(self);
                allocate2->field_4 = result;
                allocate2->field_8 = 0;
                allocate2->field_C = 0;
                allocate2->field_D = 0;
                allocate2->field_E = 0;
                allocate2->field_F = 0;
                allocate2->field_10 = 0;
                self->unitGunneryDirectorBridge_64.address = addressOf(allocate2);
                exe::UnitGunneryDirectorBridge_Apply(allocate2, 1);
            }
        }
    }
}

// 864380
void UnitGunneryAi_Destruct(UnitGunneryAi* self) {
    self->field_0 = kTable_UnitGunneryAi__;
    self->field_1C = kTable_UnitGunneryAi___;
    auto* child_5C = self->field_5C.get();
    if (child_5C) callVirtual(child_5C, 0, {1});
    auto* child_60 = self->field_60.get();
    if (child_60) callVirtual(child_60, 0, {1});
    auto* child_68 = self->field_68.get();
    if (child_68) {
        const s32 value_4 = child_68->field_4;
        if (value_4 != 0) exe::free(value_4);
        exe::free_BF65AC(child_68);
    }
    exe::free_BF65AC(self->unitGunneryDirectorBridge_64);
    auto* child_0 = self->field_B0.field_4->field_0.get();
    auto* object = &self->field_B0;
    auto* child_02 = object;
    Object_15 local{};
    u32 local2[2]{};
    for (;;) {
        local.field_C.address = object->field_4.address;
        checked::checkIteratorOwner(addressOf(child_02), addressOf(object));
        if (child_0 == local.field_C.get()) break;
        checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_10 = child_0->field_10.get();
        if (child_10) callVirtual(child_10, 0, {1});
        local.field_0.address = addressOf(child_02);
        local.field_4.address = addressOf(child_0);
        exe::function_862110(&local);
        exe::STL_Tree_Erase(object, local2, child_02, child_0);
        child_02 = local.field_0.get();
        child_0 = local.field_4.get();
    }
    const s32 value_C0 = self->field_C0;
    if (value_C0 != 0) exe::free_BF65AC(value_C0);
    self->field_C0 = 0;
    self->field_C4 = 0;
    self->field_C8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_864090(object, local2, object, child_4->field_0, object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::TickSubnodeOwner_DestructBase(self);
}

// 864500
UnitGunneryAi* function_864500(UnitGunneryAi* self, u32 arg1) {
    auto* unitGunneryAi = advance(self, -28);
    exe::UnitGunneryAi_Destruct(unitGunneryAi);
    if (arg1 & 1) exe::free_BF65AC(unitGunneryAi);
    return unitGunneryAi;
}

// 864580
UnitGunneryAi* UnitGunneryAi_Construct(UnitGunneryAi* self) {
    Object_19 local{};
    local.unitGunneryAi_4.address = addressOf(self);
    exe::GunBot_ConstructBase(self, 0);
    auto* object = &self->field_B0;
    self->field_0 = kTable_UnitGunneryAi__;
    self->field_1C = kTable_UnitGunneryAi___;
    self->field_58 = 1;
    self->field_59 = 0;
    self->field_5C.address = 0;
    self->field_60.address = 0;
    self->unitGunneryDirectorBridge_64.address = 0;
    self->field_68.address = 0;
    self->items_70[13] = 1;
    auto* result = exe::function_863570();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    local.field_0 = 0;
    exe::STL_Vector_ConstructN(&self->field_BC, &local, 40, &local);
    auto* object2 = &self->field_80;
    auto* object3 = as<Object_4>(self->items_CC);
    s32 value = 0;
    for (;;) {
        std::memset(object3, 1, 97u);
        self->items_70[value] = 1;
        object2->field_0 = 3;
        ++value;
        object2 = advance(object2, 4);
        object3 = advance(object3, 97);
        if (value >= 12) return self;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_TargetClassAllowed), "auto_ai", "UnitGunneryAi_TargetClassAllowed", GAME_MEMBER(UnitGunneryAi_TargetClassAllowed)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_InstallPolicies), "auto_ai", "UnitGunneryAi_InstallPolicies", GAME_MEMBER(UnitGunneryAi_InstallPolicies)},
    {EXE_ROW(fn::unitGunneryAi::setFlag7DClearGunTargets), "auto_ai", "UnitGunneryAi_SetFlag7DClearGunTargets", GAME_MEMBER(UnitGunneryAi_SetFlag7DClearGunTargets)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_AnyCategoryAcceptsTarget), "auto_ai", "UnitGunneryAi_AnyCategoryAcceptsTarget", GAME_MEMBER(UnitGunneryAi_AnyCategoryAcceptsTarget)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_ArtilleryGroupAcceptsTarget), "auto_ai", "UnitGunneryAi_ArtilleryGroupAcceptsTarget", GAME_MEMBER(UnitGunneryAi_ArtilleryGroupAcceptsTarget)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_DepthChargeGroupAcceptsTarget), "auto_ai", "UnitGunneryAi_DepthChargeGroupAcceptsTarget", GAME_MEMBER(UnitGunneryAi_DepthChargeGroupAcceptsTarget)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_TorpedoGroupAcceptsTarget), "auto_ai", "UnitGunneryAi_TorpedoGroupAcceptsTarget", GAME_MEMBER(UnitGunneryAi_TorpedoGroupAcceptsTarget)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_ScoreCandidate), "auto_ai", "UnitGunneryAi_ScoreCandidate", GAME_MEMBER(UnitGunneryAi_ScoreCandidate)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_CreateDirectorBridge), "auto_ai", "UnitGunneryAi_CreateDirectorBridge", GAME_MEMBER(UnitGunneryAi_CreateDirectorBridge)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_Destruct), "auto_ai", "UnitGunneryAi_Destruct", GAME_MEMBER(UnitGunneryAi_Destruct)},
    {EXE_ROW(fn::ai::function_864500), "auto_ai", "function_864500", GAME_MEMBER(function_864500)},
    {EXE_ROW(fn::units::gunners), "auto_ai", "UnitGunneryAi_Construct", GAME_MEMBER(UnitGunneryAi_Construct)},
};
extern "C" const x32::Fn k3a_00862820 = GAME_MEMBER(UnitGunneryAi_TargetClassAllowed); extern "C" void k3_00862820(x32::Cpu& c) { k3a_00862820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008636A0 = GAME_MEMBER(UnitGunneryAi_InstallPolicies); extern "C" void k3_008636A0(x32::Cpu& c) { k3a_008636A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00863780 = GAME_MEMBER(UnitGunneryAi_SetFlag7DClearGunTargets); extern "C" void k3_00863780(x32::Cpu& c) { k3a_00863780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00863990 = GAME_MEMBER(UnitGunneryAi_ScoreCandidate); extern "C" void k3_00863990(x32::Cpu& c) { k3a_00863990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00863A80 = GAME_MEMBER(UnitGunneryAi_CreateDirectorBridge); extern "C" void k3_00863A80(x32::Cpu& c) { k3a_00863A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00864380 = GAME_MEMBER(UnitGunneryAi_Destruct); extern "C" void k3_00864380(x32::Cpu& c) { k3a_00864380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00864580 = GAME_MEMBER(UnitGunneryAi_Construct); extern "C" void k3_00864580(x32::Cpu& c) { k3a_00864580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
