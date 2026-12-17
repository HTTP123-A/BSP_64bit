// xai72bce0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai72bce0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai72bce0e {
namespace {
// 72BCE0
// to polish: 3 places without a name
void GunBot_OnTargetDestroyed(GunBot* self, Observer* observer) {
    if (exe::CommandTarget_ResolveObject(&self->field_1C) == observer) {
        call(u32(at<s32>(pointer<u8>(at<s32>(self, -28)), 48)), advance(self, -28));
    }
}

// 72BD10
s32 GunBot_HasFireTarget(GunBot* self) {
    if (self->field_38.isPlace == 0 && self->field_38.isUnit == 0) return 0;
    return 1;
}

// 72BD30
Observer* GunBot_GetFireTargetEntity(GunBot* self) {
    auto* commandTarget = &self->field_38;
    if (commandTarget->isUnit == 0) return nullptr;
    return exe::CommandTarget_ResolveObject(commandTarget);
}

// 72BD40
TickSubnodeOwner* function_72BD40(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 72BD50
void GunBot_ClearFireTarget(GunBot* self) {
    auto* commandTarget = &self->field_38;
    if (exe::CommandTarget_ResolveObject(commandTarget)) {
        auto* commandTarget2 = !self ? nullptr : &self->field_1C;
        exe::Observer_UnregisterPair(exe::CommandTarget_ResolveObject(commandTarget), commandTarget2);
    }
    commandTarget->place = g_F87574;
    commandTarget->field_C = g_F87578;
    commandTarget->field_10 = g_F8757C;
    at<u16>(commandTarget, 0) = 0;
    commandTarget->unit = 0;
    commandTarget->isUnit = 0;
    commandTarget->unitId = 0;
    commandTarget->radius = 0.0f;
}

// 72BDD0
bool GunBot_SetFireTargetPoint(GunBot* self, float x1, float x2, float x3) {
    callVirtual(self, 12 /* ClearFireTarget */);
    at<u16>(&self->field_38, 0) = 0;
    self->field_38.isPlace = 1;
    self->field_38.place = x1;
    self->field_38.field_C = x2;
    self->field_38.field_10 = x3;
    self->field_38.unit = 0;
    self->field_38.isUnit = 0;
    self->field_38.unitId = 0;
    self->field_38.radius = 0.0f;
    return false;
}

// 72BE40
GunBot* GunBot_ConstructMuzzleClass(GunBot* self) {
    exe::GunBot_ConstructBase(self, g_E19990);
    self->table = kTable_GunBot;
    at<s32>(&self->field_1C, 0) = kTable_GunBot_;
    self->field_58 = 0;
    self->field_7C = 0;
    self->field_84 = g_F87574;
    self->field_88 = g_F87578;
    self->field_8C = g_F8757C;
    self->field_90 = self->field_84;
    self->field_94 = self->field_88;
    self->field_98 = self->field_8C;
    self->field_B4 = -1.0f;
    return self;
}

// 72C6A0
// to polish: block left with break
void Gun_CreateAiBots(Gun* self) {
    if (self->gunClass->field_80 == 1 && !self->botSlot1 && callVirtual<bool>(self, 23 /* IsKindOf */, {34})) {
        Object_7* constructLeadClass{};
        do {
            if (exe::Entity_FindAncestorOfKind(self, 15) == 0) {
                auto* allocate2 = as<GunBot>(allocate(116u));
                if (allocate2) {
                    constructLeadClass = exe::GunBot_ConstructLeadClass(allocate2);
                    break;
                }
            }
            else {
                auto* allocate3 = as<GunBot>(allocate(148u));
                if (allocate3) {
                    constructLeadClass = exe::GunBot_ConstructTurretClass(allocate3);
                    break;
                }
            }
            constructLeadClass = nullptr;
        } while (false);
        self->botSlot1.address = addressOf(constructLeadClass);
        callVirtual(constructLeadClass, 1, {&self->field_310});
    }
    const s32 value_80 = self->gunClass->field_80;
    if ((value_80 == 5 || value_80 == 6) && !self->botSlot16) {
        void* p = &self->field_310;
        auto* allocate4 = as<GunBot>(allocate(108u));
        Object_8* constructBallisticClass{};
        if (!allocate4) {
            constructBallisticClass = nullptr;
        }
        else {
            constructBallisticClass = exe::GunBot_ConstructBallisticClass(allocate4);
        }
        self->botSlot16.address = addressOf(constructBallisticClass);
        callVirtual(constructBallisticClass, 1, {p});
        auto* botSlot1 = self->botSlot1.get();
        if (botSlot1) {
            callVirtual(botSlot1, 0, {1});
            self->botSlot1.address = 0;
        }
    }
    const s32 value_802 = self->gunClass->field_80;
    if ((value_802 == 2 || value_802 == 3 || value_802 == 4 || value_802 == 6) && !self->botSlot4) {
        void* p2 = &self->field_310;
        auto* allocate5 = as<GunBot>(allocate(184u));
        GunBot* constructMuzzleClass{};
        if (!allocate5) {
            constructMuzzleClass = nullptr;
        }
        else {
            constructMuzzleClass = exe::GunBot_ConstructMuzzleClass(allocate5);
        }
        self->botSlot4.address = addressOf(constructMuzzleClass);
        callVirtual(constructMuzzleClass, 1 /* AttachMuzzleClass */, {p2});
    }
    if (self->gunClass->field_80 == 7 && !self->torpedoTarget) {
        void* p3 = &self->field_310;
        auto* allocate6 = as<GunBot>(allocate(112u));
        Object_9* constructTorpedoClass{};
        if (!allocate6) {
            constructTorpedoClass = nullptr;
        }
        else {
            constructTorpedoClass = exe::GunBot_ConstructTorpedoClass(allocate6);
        }
        self->torpedoTarget.address = addressOf(constructTorpedoClass);
        callVirtual(constructTorpedoClass, 1, {p3});
    }
    if (self->gunClass->field_80 == 8 && !self->field_3A0) {
        void* p4 = &self->field_310;
        auto* allocate7 = as<GunBot>(allocate(100u));
        Object_10* result{};
        if (!allocate7) {
            result = nullptr;
        }
        else {
            result = exe::GunBot_ConstructDepthChargeClass(allocate7);
        }
        self->field_3A0.address = addressOf(result);
        callVirtual(result, 1, {p4});
    }
    if (self->gunClass->field_80 == 9 && !self->gunBot_3A4) {
        void* p5 = &self->field_310;
        auto* allocate8 = as<GunBot>(allocate(184u));
        GunBot* constructMuzzleClass2{};
        if (!allocate8) {
            constructMuzzleClass2 = nullptr;
        }
        else {
            constructMuzzleClass2 = exe::GunBot_ConstructMuzzleClass(allocate8);
        }
        self->gunBot_3A4.address = addressOf(constructMuzzleClass2);
        callVirtual(constructMuzzleClass2, 1 /* AttachMuzzleClass */, {p5});
    }
    auto* owner = self->owner.get();
    if (owner) callVirtual(self, 113 /* SetBotSkill */, {callVirtual<s32>(owner, 75)});
}

// 779820
bool Entity_SharesUnitGroup(Entity* self, Entity* entity) {
    if (self != entity) {
        const s32 formation = self->formation;
        if (formation == 0 || formation != entity->formation) return false;
    }
    return true;
}

// 779AA0
bool Unit_ClassHasAttackSlot(Unit* self) {
    auto* unitClass = self->unitClass.get();
    if (!(unitClass->field_510 > 0.0f) && !(unitClass->field_514 > 0.0f)) return false;
    return true;
}

// 77BD70
void UnitGroup_HandOverLeadership(UnitGroup* self, UnitGroup* successor) {
    auto* unitGroup_284 = self->unitGroup_284.get();
    if (!unitGroup_284) return;
    if (successor != self && successor) {
        if (successor->field_5C == 0 || successor->field_5D != 0 || successor->field_60 != 0 || successor->field_5E != 0 || successor->unitGroup_284.get() != unitGroup_284) {
            return;
        }
    }
    else {
        successor = exe::UnitGroup_SelectSuccessor(unitGroup_284, self);
        if (successor == self) successor = exe::UnitGroup_SelectSuccessor(self->unitGroup_284, self);
    }
    if (callVirtual<s32>(self, 69) != 0) callVirtual(callVirtual<Object_16*>(self, 69), 23, {successor});
    if (successor && self->unitGroup_284->unitGroup_14.get() != successor) {
        const bool result = callVirtual<bool>(self, 23, {6});
        auto* unitGroup = callVirtual<bool>(successor, 23, {6}) ? successor : nullptr;
        exe::UnitGroup_SetLeader(self->unitGroup_284, unitGroup, result ? self : nullptr);
    }
    exe::UnitGroup_DetachMember(self->unitGroup_284, successor, self, 0);
    self->unitGroup_284.address = 0;
}

// 77C980
void UnitGroup_ReleaseMember(UnitGroup* self, Object_17* other) {
    auto* unitGroup_284 = self->unitGroup_284.get();
    if (!unitGroup_284 || (other && (other->field_5C == 0 || other->field_5D != 0 || other->field_60 != 0 || other->field_5E != 0 || other->unitGroup_284.get() != unitGroup_284))) {
        return;
    }
    const u32 value_1AC = self->field_1AC;
    if (value_1AC <= 7u) exe::SlotCounter_Increment(g_E188A8->slotCounter_21A0, value_1AC);
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 119);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_UnitGroup;
    if (!other) {
        sessionMessage.entries = 0;
    }
    else {
        sessionMessage.entries = other->field_174;
    }
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::GunBot_OnTargetDestroyed), "auto_ai", "GunBot_OnTargetDestroyed", GAME_MEMBER(GunBot_OnTargetDestroyed)},
    {EXE_ROW(fn::ai::GunBot_HasFireTarget), "auto_ai", "GunBot_HasFireTarget", GAME_MEMBER(GunBot_HasFireTarget)},
    {EXE_ROW(fn::ai::GunBot_GetFireTargetEntity), "auto_ai", "GunBot_GetFireTargetEntity", GAME_MEMBER(GunBot_GetFireTargetEntity)},
    {EXE_ROW(fn::ai::function_72BD40), "auto_ai", "function_72BD40", GAME_MEMBER(function_72BD40)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ClearFireTarget), "auto_ai", "GunBot_ClearFireTarget", GAME_MEMBER(GunBot_ClearFireTarget)},
    {EXE_ROW(fn::ai::GunBot_SetFireTargetPoint), "auto_ai", "GunBot_SetFireTargetPoint", GAME_MEMBER(GunBot_SetFireTargetPoint)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructMuzzleClass), "auto_ai", "GunBot_ConstructMuzzleClass", GAME_MEMBER(GunBot_ConstructMuzzleClass)},
    {EXE_ROW(fn::gun::createBots), "auto_ai", "Gun_CreateAiBots", GAME_MEMBER(Gun_CreateAiBots)},
    {EXE_ROW(fn::ai::Entity_SharesUnitGroup), "auto_ai", "Entity_SharesUnitGroup", GAME_MEMBER(Entity_SharesUnitGroup)},
    {EXE_ROW(fn::plane::isKamikaze), "auto_ai", "Unit_ClassHasAttackSlot", GAME_MEMBER(Unit_ClassHasAttackSlot)},
    {EXE_ROW(fn::ships::BSP_UnitGroup_HandOverLeadership), "auto_ai", "UnitGroup_HandOverLeadership", GAME_MEMBER(UnitGroup_HandOverLeadership)},
    {EXE_ROW(fn::unitLife::leaveGroup), "auto_ai", "UnitGroup_ReleaseMember", GAME_MEMBER(UnitGroup_ReleaseMember)},
};
extern "C" const x32::Fn k3a_0077BD70 = GAME_MEMBER(UnitGroup_HandOverLeadership); extern "C" void k3_0077BD70(x32::Cpu& c) { k3a_0077BD70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072BD50 = GAME_MEMBER(GunBot_ClearFireTarget); extern "C" void k3_0072BD50(x32::Cpu& c) { k3a_0072BD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072BE40 = GAME_MEMBER(GunBot_ConstructMuzzleClass); extern "C" void k3_0072BE40(x32::Cpu& c) { k3a_0072BE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072C6A0 = GAME_MEMBER(Gun_CreateAiBots); extern "C" void k3_0072C6A0(x32::Cpu& c) { k3a_0072C6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077C980 = GAME_MEMBER(UnitGroup_ReleaseMember); extern "C" void k3_0077C980(x32::Cpu& c) { k3a_0077C980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00779AA0 = GAME_MEMBER(Unit_ClassHasAttackSlot); extern "C" void k3_00779AA0(x32::Cpu& c) { k3a_00779AA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
