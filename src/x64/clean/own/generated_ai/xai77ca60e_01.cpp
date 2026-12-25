// xai77ca60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include <vector>
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai77ca60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai77ca60e {
namespace {
// 77CA60
void UnitGroup_SnapshotMembers(UnitGroup* self) {
    auto* unitGroup_284 = pointer<UnitGroup>(::units::roleOf(self).group);
    if (!unitGroup_284) return;
    const s32 memberCount = unitGroup_284->memberCount;
    auto* new_ = exe::operator_new((highProductUnsigned(u32(memberCount), 4u) != 0u ? -1 : 0) | memberCount * 4);
    auto* session_14 = pointer<UnitGroup>(::units::roleOf(self).group)->session_14.get();
    s32 value{};
    if (memberCount <= 0) {
        value = 0;
    }
    else {
        s32 value2 = 0;
        value = 0;
        do {
            auto* memberAt = exe::UnitGroup_MemberAt(pointer<UnitGroup>(::units::roleOf(self).group), value2);
            if (memberAt && memberAt != session_14) {
                new_[value].address = addressOf(memberAt);
                ++value;
            }
            ++value2;
        } while (value2 < memberCount);
    }
    new_[value].address = addressOf(session_14);
    const s32 value3 = value + 1;
    SessionMessage sessionMessage{};
    for (s32 i = 0; i < value3; ++i) {
        auto* new_2 = new_[i].get();
        if (::units::roleOf(new_2).group != 0) {
            const u32 value_1AC = new_2->field_1AC;
            if (value_1AC <= 7u) exe::SlotCounter_Increment(g_E188A8->slotCounter_21A0, value_1AC);
            exe::SessionMessage_ConstructBase(&sessionMessage, 119);
            sessionMessage.name = 0;
            sessionMessage.field_1A = 0;
            sessionMessage.field_4 = 1;
            sessionMessage.direction = 0;
            sessionMessage.vtable = kTable_UnitGroup;
            sessionMessage.entries = 0;
            exe::Session_RouteMessage(new_2, &sessionMessage, 7, 0);
            sessionMessage.vtable = kTable_SessionMessageRoot;
        }
    }
    exe::free(new_);
}

// 77F940
void UnitGroup_JoinOrMerge(UnitGroup* self, UnitGroup* other) {
    if (self->field_5D == 0 && other->field_5D == 0) {
        auto* unitGroup_284 = pointer<UnitGroup>(::units::roleOf(other).group);
        auto* unitGroup_2842 = pointer<UnitGroup>(::units::roleOf(self).group);
        if (!unitGroup_2842 || unitGroup_2842 != unitGroup_284) {
            s32 value{};
            UnitGroup* unitGroup{};
            if (!unitGroup_2842) {
                unitGroup = self;
                value = 1;
            }
            else {
                unitGroup = pointer<UnitGroup>((addressOf(self) & 0xFFFFFF00u) | (addressOf(unitGroup_2842->session_14.get()) == addressOf(self)));
                value = u8(addressOf(unitGroup)) == 0 ? 1 : unitGroup_2842->memberCount;
            }
            const s32 value2 = !unitGroup_284 ? 1 : unitGroup_284->memberCount;
            auto* singleton = exe::GameSettings_GetSingleton(unitGroup);
            constexpr float kPlaces = 24.0f;                              // memreview: of a group (formation_members_on_station.cpp Slot slots[24]); FormationMaxCount of shipglobals.lua may say more
            if (!(float(value2 + value) > std::min(singleton->field_420, kPlaces))) {
                if (!unitGroup_284) {
                    unitGroup_284 = exe::UnitGroup_CreateForLeader(other);
                }
                else {
                    other = as<UnitGroup>(unitGroup_284->session_14.get());
                }
                std::vector<UnitGroup*> local;
                local.push_back(self);
                if (value <= 1) {
                    auto* unitGroup_2843 = pointer<UnitGroup>(::units::roleOf(self).group);
                    if (unitGroup_2843) exe::UnitGroup_HandOverLeadership(self, unitGroup_2843->session_14);
                }
                else {
                    const s32 memberCount = pointer<UnitGroup>(::units::roleOf(self).group)->memberCount;
                    for (s32 i = 0; i < memberCount; ++i) {
                        auto* member = exe::UnitGroup_MemberAt(pointer<UnitGroup>(::units::roleOf(self).group), i);
                        if (member && addressOf(member) != addressOf(self)) local.push_back(as<UnitGroup>(member));
                    }
                    for (size_t i = local.size(); i > 1; --i) exe::UnitGroup_HandOverLeadership(local[i - 1], self);
                    exe::UnitGroup_HandOverLeadership(local.front(), 0);
                }
                if (value > 0 && local.size() < size_t(value)) local.resize(value);
                for (s32 j = 0; j < value; ++j) {
                    exe::UnitGroup_AddMember(unitGroup_284, local[j]);
                    if (callVirtual<s32>(self, 69) != 0) callVirtual(callVirtual<Object_6*>(self, 69), 22, {other});
                }
            }
        }
    }
}

// 7B3BA0
void PilotPlanElement_Destruct(PilotPlanElement* self) {
    self->field_0 = kTable_PilotPlanElement;
}

// 7B3CD0
void BotObserverHolder_Destruct(BotObserverHolder* self) {
    self->field_0 = kText__0;
    auto* observer_14 = self->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
    exe::CallbackOwner_Destroy(self);
}

// 7B3DA0
void Vt00D056D0_Destruct(Vt00D056D0* self) {
    self->field_0 = kTable_Vt00D056D0;
}

// 7B3E00
Vt00D056D0* function_7B3E00(Vt00D056D0* self, u32 arg1) {
    self->field_0 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7B3E20
void OwnedObjectHolder_Destruct(OwnedObjectHolder* self) {
    self->field_0 = kText_x;
    auto* child_4 = self->field_4.get();
    if (child_4) callVirtual(child_4, 2);
}

// 7B3E40
PilotPlanElement* function_7B3E40(PilotPlanElement* self, u32 arg1) {
    auto* child_4 = self->field_4.get();
    self->field_0 = kText_x;
    if (child_4) callVirtual(child_4, 2);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7B3EA0
void BotApproachRocket_SeedGlide(BotApproachRocket* self) {
    const float x = float(std::atan2(double(self->field_C->field_398), double(self->field_34)));
    float x_100 = self->field_14->field_100;
    if (x_100 > x) x_100 = x;
    const float x2 = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.2f))) * x_100;
    self->field_2C = x2;
    self->field_30 = exe::Math_TangentX87Float(x2);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -1e+01f, 4e+01f);
    self->field_40 = uniformFloatRange + self->field_30 * self->field_34;
}

// 7B3F70
void BotObserverHolder_DestructFull(BotObserverHolder* self) {
    exe::BotObserverHolder_Destruct(advance(self, 68));
    exe::ObserverLink_DestroyBase(&self->field_24);
}

// 7B4030
void BotTask_DestructBase(BotTask* self) {
    self->kind = kTable_BotTask;
    exe::BotObserverHolder_DestructFull(&self->field_38C);
    auto* child_310 = self->field_310.get();
    self->field_30C = kText_x;
    if (child_310) callVirtual(child_310, 2);
    exe::destroyArray(&self->ownerBot, 200, 3, kFunction_PilotPlanElement_Destruct);
}

// 7B40E0
s32 BotTask_Base_GetName() {
    return kText_not_defined;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitGroup::snapshotMembers), "auto_ai", "UnitGroup_SnapshotMembers", GAME_MEMBER(UnitGroup_SnapshotMembers)},
    {EXE_ROW(fn::other::BSP_UnitGroup_JoinOrMerge), "auto_ai", "UnitGroup_JoinOrMerge", GAME_MEMBER(UnitGroup_JoinOrMerge)},
    {EXE_ROW(fn::planes::BSP_PilotPlanElement_Destruct), "auto_ai", "PilotPlanElement_Destruct", GAME_MEMBER(PilotPlanElement_Destruct)},
    {EXE_ROW(fn::other::BSP_BotObserverHolder_Destruct), "auto_ai", "BotObserverHolder_Destruct", GAME_MEMBER(BotObserverHolder_Destruct)},
    {EXE_ROW(fn::ai::Vt00D056D0_Destruct), "auto_ai", "Vt00D056D0_Destruct", GAME_MEMBER(Vt00D056D0_Destruct)},
    {EXE_ROW(fn::ai::function_7B3E00), "auto_ai", "function_7B3E00", GAME_MEMBER(function_7B3E00)},
    {EXE_ROW(fn::ai::OwnedObjectHolder_Destruct), "auto_ai", "OwnedObjectHolder_Destruct", GAME_MEMBER(OwnedObjectHolder_Destruct)},
    {EXE_ROW(fn::ai::function_7B3E40), "auto_ai", "function_7B3E40", GAME_MEMBER(function_7B3E40)},
    {EXE_ROW(fn::weapons::BSP_BotApproachRocket_SeedGlide), "auto_ai", "BotApproachRocket_SeedGlide", GAME_MEMBER(BotApproachRocket_SeedGlide)},
    {EXE_ROW(fn::other::BSP_BotObserverHolder_DestructFull), "auto_ai", "BotObserverHolder_DestructFull", GAME_MEMBER(BotObserverHolder_DestructFull)},
    {EXE_ROW(fn::ai::BSP_BotTask_DestructBase_007b4030), "auto_ai", "BotTask_DestructBase", GAME_MEMBER(BotTask_DestructBase)},
    {EXE_ROW(fn::ai::BotTask_Base_GetName), "auto_ai", "BotTask_Base_GetName", GAME_STDCALL(BotTask_Base_GetName)},
};
extern "C" const x32::Fn k3a_0077F940 = GAME_MEMBER(UnitGroup_JoinOrMerge); extern "C" void k3_0077F940(x32::Cpu& c) { k3a_0077F940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B3CD0 = GAME_MEMBER(BotObserverHolder_Destruct); extern "C" void k3_007B3CD0(x32::Cpu& c) { k3a_007B3CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B3EA0 = GAME_MEMBER(BotApproachRocket_SeedGlide); extern "C" void k3_007B3EA0(x32::Cpu& c) { k3a_007B3EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B3F70 = GAME_MEMBER(BotObserverHolder_DestructFull); extern "C" void k3_007B3F70(x32::Cpu& c) { k3a_007B3F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B4030 = GAME_MEMBER(BotTask_DestructBase); extern "C" void k3_007B4030(x32::Cpu& c) { k3a_007B4030(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
