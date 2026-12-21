// xai70d100e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai70d100e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai70d100e {
namespace {
// 70D100
// to polish: 2 places without a name
void UnitGroup_PublishMemberSpeed(UnitGroup* self, s32 arg1, float x2) {
    auto* object = as<Object_4>(&self->field_18.field_30);
    for (s32 i = 0; i < self->memberCount; ++i) {
        if (at<s32>(object, i * 52 + -48) == arg1) at<float>(object, i * 52) = x2;
    }
}

// 70D140
float UnitGroup_ReduceMemberSpeeds(UnitGroup* self) {
    s32 memberCount = self->memberCount;
    if (memberCount <= 0) return 9999999.0f;
    auto* object = as<Object_4>(&self->field_18.field_30);
    float x = 9999999.0f;
    for (;;) {
        if (at<s32>(object, -48) == 0) {
            object->field_0 = 999.0f;
        }
        else {
            const float x_0 = object->field_0;
            if (x > x_0) x = x_0;
        }
        object = advance(object, 52);
        const s32 value = memberCount - 1;
        if (memberCount == 1) return x;
        memberCount = value;
    }
}

// 70D260
UnitGroup* CG_scalar_deleting_dtor(UnitGroup* self, u32 arg1) {
    self->table = kTable_UnitGroup;
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 70D7B0
// to polish: 8 places without a name
void UnitGroup_InitWithLeader(UnitGroup* self, Observer* leader) {
    self->observer_14.address = addressOf(leader);
    ::units::roleOf(leader).group = addressOf(self);
    self->field_18.observer_0.address = self->observer_14.address;
    self->field_18.field_4 = g_F87574;
    at<float>(&self->field_18, 8) = g_F87578;
    at<float>(&self->field_18, 12) = g_F8757C;
    self->field_18.field_30 = 999.0f;
    self->field_18.field_10.field_0 = 0.0f;
    self->field_18.field_10.field_10 = 0.0f;
    at<float>(&self->field_18.field_10.field_4, 0) = 0.0f;
    at<float>(&self->field_18, 36) = 0.0f;
    at<float>(&self->field_18.field_10, 8) = 0.0f;
    at<float>(&self->field_18, 40) = 0.0f;
    at<float>(&self->field_18.field_10, 12) = 0.0f;
    at<float>(&self->field_18, 44) = 0.0f;
    self->memberCount = 1;
    exe::Observer_RegisterPair(leader, self);
    if (callVirtual<bool>(leader, 23, {6})) {
        self->field_4FC = 6;
        self->field_504 = leader->shipClass_538->topSpeed;
    }
}

// 70D8D0
// to polish: 5 places without a name
Observer* UnitGroup_SelectSuccessor(UnitGroup* self, Observer* observer) {
    if (observer) {
        auto* observer_14 = self->observer_14.get();
        if (observer_14 && observer != observer_14) return observer_14;
    }
    if (self->field_4FC != 24) {
        self->field_500 = 0;
        if (self->memberCount > 0) {
            auto* object = as<Object_7>(&self->field_18.field_10.field_10);
            const s32 value = -56 - s32(addressOf(self));
            s32 value2 = -1;
            void* p = pointer<void>(u32(-52));
            s32 value3 = 0;
            bool leave = false;
            Observer* observer2{};
            do {
                observer2 = pointer<Observer>(at<s32>(object, -32));
                if (observer2 && observer2->field_5D == 0 && observer2 != observer) {
                    if (observer2 == self->observer_14.get()) {
                        leave = true;
                        break;
                    }
                    if (value2 == -1 || at<float>(p, s32(addressOf(self)) + 56) > part<float>(object->items_0, 0)) {
                        p = as<void>(&object->items_0[value]);
                        value2 = value3;
                    }
                }
                ++value3;
                object = advance(object, 52);
            } while (value3 < self->memberCount);
            if (!leave) {
                observer2 = nullptr;
                if (value2 < 0) return observer2;
            }
            else if (value2 < 0) return observer2;
            Observer* observer3 = pointer<Observer>(at<s32>(&self->field_18, value2 * 52));
            return observer3;
        }
    }
    return nullptr;
}

// 70D980
// to polish: 2 places without a name
Vec3* UnitGroup_CopyRawMemberVector(UnitGroup* self, Vec3* to, Observer* observer) {
    const s32 memberCount = self->memberCount;
    if (memberCount <= 0) {
        to->x = g_F87574;
        to->y = g_F87578;
        to->z = g_F8757C;
        return to;
    }
    auto* object = &self->field_18;
    s32 value = 0;
    while (object->observer_0.get() != observer) {
        ++value;
        object = advance(object, 52);
        if (value >= memberCount) {
            to->x = g_F87574;
            to->y = g_F87578;
            to->z = g_F8757C;
            return to;
        }
    }
    const s32 value2 = value * 52;
    auto* p = as<Vec3>(advance(self, value2 + 28));
    to->x = at<float>(&self->field_18, value2 + 4);
    to->y = p->y;
    to->z = p->z;
    return to;
}

// 70DA00
// to polish: 3 places without a name
void UnitGroup_RefreshSpeedCeiling(UnitGroup* self) {
    self->field_504 = 9999999.0f;
    auto* object = &self->field_18;
    for (s32 i = 0; i < self->memberCount; ++i) {
        Object_8* object2 = pointer<Object_8>(at<s32>(object, i * 52));
        if (!object2) {
            at<float>(object, i * 52 + 48) = 999.0f;
        }
        else {
            float x_188{};
            if (!callVirtual<bool>(object2, 23, {6})) {
                x_188 = object2->field_3D0->field_538->field_188;
            }
            else {
                x_188 = object2->field_538->field_500;
            }
            if (self->field_504 > x_188) self->field_504 = x_188;
        }
    }
}

// 70DAB0
UnitGroup* UnitGroup_Construct(UnitGroup* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->table = kTable_UnitGroup;
    auto* object = &self->field_18;
    s32 value = 23;
    s32 value2{};
    for (;;) {
        object->observer_0.address = 0;
        object->field_30 = 999.0f;
        auto* object2 = &object->field_10;
        s32 value3 = 4;
        for (;;) {
            object2->field_10 = 0.0f;
            object2->field_0 = 0.0f;
            object2 = advance(object2, 4);
            value2 = value3 - 1;
            if (value3 == 1) break;
            value3 = value2;
        }
        object = advance(object, 52);
        const s32 value4 = value - 1;
        if (value - 1 < 0) break;
        value = value4;
    }
    self->observer_14.address = 0;
    self->field_500 = 0;
    self->memberCount = 0;
    return self;
}

// 70DB20
UnitGroup* UnitGroup_CreateForLeader(UnitGroup* self) {
    auto* allocate2 = as<UnitGroup>(allocate(1288u));
    if (!allocate2) {
        exe::UnitGroup_InitWithLeader(0, self);
        return nullptr;
    }
    auto* construct = exe::UnitGroup_Construct(allocate2);
    exe::UnitGroup_InitWithLeader(construct, self);
    return construct;
}

// 70E3C0
float UnitGroup_GetMaxFollowerTurnRadius(UnitGroup* self) {
    if (self->memberCount <= 0) return 1e+02f;
    auto* object = &self->field_18;
    float x = 1e+02f;
    s32 value = 0;
    for (;;) {
        auto* observer_0 = object->observer_0.get();
        if (observer_0 && callVirtual<bool>(observer_0, 23, {6}) && observer_0 != self->observer_14.get()) {
            const float turnRadius = exe::ShipClass_GetTurnRadius(observer_0->shipClass_538);
            if (!(x > turnRadius)) x = turnRadius;
        }
        ++value;
        object = advance(object, 52);
        if (value >= self->memberCount) return x;
    }
}

// 70E4C0
// to polish: 29 places without a name, block left with break
void UnitGroup_DetachMember(UnitGroup* self, Observer* member, u32) {
    if (member == self->observer_14.get() && self->memberCount > 1) {
        Observer* selectSuccessor{};
        bool leave{};
        Observer* observer{};
        do {
            selectSuccessor = exe::UnitGroup_SelectSuccessor(self, member);
            leave = false;
            if (!selectSuccessor && self->memberCount > s32(addressOf(selectSuccessor))) {
                auto* object = &self->field_18;
                auto* observer2 = selectSuccessor;
                bool leave2 = false;
                do {
                    auto* observer_0 = object->observer_0.get();
                    if (observer_0 && observer_0 != member) {
                        leave2 = true;
                        break;
                    }
                    observer2 = advance(observer2, 1);
                    object = advance(object, 52);
                } while (s32(addressOf(observer2)) < self->memberCount);
                if (!leave2) {
                    if (member && callVirtual<bool>(member, 23, {6})) break;
                }
                else {
                    selectSuccessor = pointer<Observer>(at<s32>(&self->field_18, s32(addressOf(observer2)) * 52));
                    if (member && callVirtual<bool>(member, 23, {6})) break;
                }
            }
            else if (member && callVirtual<bool>(member, 23, {6})) break;
            observer = nullptr;
            leave = true;
        } while (false);
        if (!leave) observer = member;
        if (!selectSuccessor || !callVirtual<bool>(selectSuccessor, 23, {6})) selectSuccessor = nullptr;
        if (selectSuccessor != observer) {
            if (observer) exe::UnitWake_HandoffPoseAndTrail(selectSuccessor, observer);
            self->observer_14.address = addressOf(selectSuccessor);
        }
    }
    ::units::roleOf(member).group = 0;
    exe::Observer_UnregisterPair(member, self);
    auto* object2 = as<Object_12>(advance(&self->field_18, 8));
    s32 value = 0;
    for (s32 i = 0; i < self->memberCount; ++i) {
        do {
            if (u8(value) == 0) {
                if (at<s32>(object2, i * 52 + -8) != s32(addressOf(member))) break;
                --self->memberCount;
                value = 1;
            }
            if (i < self->memberCount) {
                at<s32>(object2, i * 52 + -8) = at<s32>(object2, i * 52 + 44);
                at<float>(object2, i * 52 + -4) = at<float>(object2, i * 52 + 48);
                at<float>(object2, i * 52) = at<float>(object2, i * 52 + 52);
                at<float>(object2, i * 52 + 4) = at<float>(object2, i * 52 + 56);
                at<float>(object2, i * 52 + 8) = at<float>(object2, i * 52 + 60);
                at<float>(object2, i * 52 + 12) = at<float>(object2, i * 52 + 64);
                at<float>(object2, i * 52 + 16) = at<float>(object2, i * 52 + 68);
                at<float>(object2, i * 52 + 20) = at<float>(object2, i * 52 + 72);
                at<float>(object2, i * 52 + 24) = at<float>(object2, i * 52 + 76);
                at<float>(object2, i * 52 + 28) = at<float>(object2, i * 52 + 80);
                at<float>(object2, i * 52 + 32) = at<float>(object2, i * 52 + 84);
                at<float>(object2, i * 52 + 36) = at<float>(object2, i * 52 + 88);
                at<float>(object2, i * 52 + 40) = at<float>(object2, i * 52 + 92);
            }
        } while (false);
    }
    if (self->memberCount <= 0) {
        callVirtual(self, 0 /* dtor */, {1});
        return;
    }
    exe::UnitGroup_RefreshSpeedCeiling(self);
}

// 70ECA0
// to polish: 2 places without a name
void UnitGroup_RemoveEntity(UnitGroup* self, Object_8* entity) {
    if (entity) {
        const s32 memberCount = self->memberCount;
        auto* object = &self->field_18;
        for (s32 i = 0; i < memberCount; ++i) {
            if (at<s32>(object, i * 52) == s32(addressOf(entity))) {
                exe::UnitGroup_DetachMember(self, entity, at<s32>(&self->field_18, i * 52), 1);
                return;
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitGroup::publishMemberSpeed), "auto_ai", "UnitGroup_PublishMemberSpeed", GAME_MEMBER(UnitGroup_PublishMemberSpeed)},
    {EXE_ROW(fn::other::BSP_UnitGroup_ReduceMemberSpeeds), "auto_ai", "UnitGroup_ReduceMemberSpeeds", GAME_MEMBER(UnitGroup_ReduceMemberSpeeds)},
    {EXE_ROW(fn::ai::CG_scalar_deleting_dtor), "auto_ai", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::app::BSP_UnitGroup_InitWithLeader), "auto_ai", "UnitGroup_InitWithLeader", GAME_MEMBER(UnitGroup_InitWithLeader)},
    {EXE_ROW(fn::other::BSP_UnitGroup_SelectSuccessor), "auto_ai", "UnitGroup_SelectSuccessor", GAME_MEMBER(UnitGroup_SelectSuccessor)},
    {EXE_ROW(fn::ai::UnitGroup_CopyRawMemberVector), "auto_ai", "UnitGroup_CopyRawMemberVector", GAME_MEMBER(UnitGroup_CopyRawMemberVector)},
    {EXE_ROW(fn::other::BSP_UnitGroup_RefreshSpeedCeiling), "auto_ai", "UnitGroup_RefreshSpeedCeiling", GAME_MEMBER(UnitGroup_RefreshSpeedCeiling)},
    {EXE_ROW(fn::other::BSP_UnitGroup_Construct), "auto_ai", "UnitGroup_Construct", GAME_MEMBER(UnitGroup_Construct)},
    {EXE_ROW(fn::other::BSP_UnitGroup_CreateForLeader), "auto_ai", "UnitGroup_CreateForLeader", GAME_MEMBER(UnitGroup_CreateForLeader)},
    {EXE_ROW(fn::other::BSP_UnitGroup_GetMaxFollowerTurnRadius), "auto_ai", "UnitGroup_GetMaxFollowerTurnRadius", GAME_MEMBER(UnitGroup_GetMaxFollowerTurnRadius)},
    {EXE_ROW(fn::other::BSP_UnitGroup_DetachMember), "auto_ai", "UnitGroup_DetachMember", GAME_MEMBER(UnitGroup_DetachMember)},
    {EXE_ROW(fn::ai::UnitGroup_RemoveEntity), "auto_ai", "UnitGroup_RemoveEntity", GAME_MEMBER(UnitGroup_RemoveEntity)},
};
extern "C" const x32::Fn k3a_0070D7B0 = GAME_MEMBER(UnitGroup_InitWithLeader); extern "C" void k3_0070D7B0(x32::Cpu& c) { k3a_0070D7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070DA00 = GAME_MEMBER(UnitGroup_RefreshSpeedCeiling); extern "C" void k3_0070DA00(x32::Cpu& c) { k3a_0070DA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070DB20 = GAME_MEMBER(UnitGroup_CreateForLeader); extern "C" void k3_0070DB20(x32::Cpu& c) { k3a_0070DB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070E3C0 = GAME_MEMBER(UnitGroup_GetMaxFollowerTurnRadius); extern "C" void k3_0070E3C0(x32::Cpu& c) { k3a_0070E3C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D100 = GAME_MEMBER(UnitGroup_PublishMemberSpeed); extern "C" void k3_0070D100(x32::Cpu& c) { k3a_0070D100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D140 = GAME_MEMBER(UnitGroup_ReduceMemberSpeeds); extern "C" void k3_0070D140(x32::Cpu& c) { k3a_0070D140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D8D0 = GAME_MEMBER(UnitGroup_SelectSuccessor); extern "C" void k3_0070D8D0(x32::Cpu& c) { k3a_0070D8D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070DAB0 = GAME_MEMBER(UnitGroup_Construct); extern "C" void k3_0070DAB0(x32::Cpu& c) { k3a_0070DAB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
