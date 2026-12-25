// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "h77fe80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h77fe80 {
namespace {
// 77FE80
// to polish: 9 places without a name
u8 Session_DispatchEntityKindMessage(Session* self, Object_2* object, s32* to) {
    if (!callVirtual<bool>(object, 4)) {
        if (to) *to = 0;
        return 0;
    }
    const s32 value = object->field_10 - 83;
    switch (value) {
    case 0: {
        const s32 value_0 = object->field_20.field_0;
        if (pointer<u8>(at<s32>(g_E188A8, value_0 * 4 + 6348))[9] == 0) {
            callVirtual(self, 81, {value_0});
            exe::WarningManager_ReportNewUnit(g_F8A0C4, object->field_20.field_0);
            auto* object_4 = g_E188A8.get();
            if (object_4 && object_4->field_1FE4 == 1) {
                exe::SessionOwner_BroadcastMessage(self, object, 0);
                exe::UnitGroup_ReleaseMember(self, 0);
            }
        }
        exe::Unit_ApplyRoleOwnerSlots(self);
        return 1;
    }
    case 1: {
        callVirtual(self, 3 /* IsType */, {&object->field_20, part<u8>(object->field_28, 0)});
        return 1;
    }
    case 35: {
        const s32 resolve = exe::EntityHandleTable_Resolve(part<u16>(object->field_20.field_0, 0));
        if (resolve != 0) exe::UnitGroup_JoinOrMerge(self, resolve);
        return 1;
    }
    case 36: {
        EntityHandleTable* entityHandleTable = pointer<EntityHandleTable>(part<u16>(object->field_20.field_0, 0));
        s32 resolve2{};
        if (u16(addressOf(entityHandleTable)) == 0) {
            resolve2 = 0;
        }
        else {
            resolve2 = exe::EntityHandleTable_Resolve(entityHandleTable);
        }
        exe::UnitGroup_HandOverLeadership(self, resolve2);
        return 1;
    }
    case 37: {
        auto* unitGroup_284 = pointer<UnitGroup>(::units::roleOf(self).group);
        if (unitGroup_284) {
            exe::UnitGroup_ApplyFormationShape(unitGroup_284, object->field_20.field_0);
            // memreview: a ship may have joined since the message was written: it brings places for as many as there were then
            const s32 memberCount = std::min(pointer<UnitGroup>(::units::roleOf(self).group)->memberCount, at<s32>(object, 0x24));
            if (memberCount > 0) {
                s32 value2 = 0;
                s32 value3 = 0;
                for (;;) {
                    auto* memberRecordAt = exe::UnitGroup_MemberRecordAt(pointer<UnitGroup>(::units::roleOf(self).group), value2);
                    ++value2;
                    memberRecordAt->field_10 = at<float>(object->field_28, value3);
                    const s32 value4 = value3 + 16;
                    memberRecordAt->field_20 = at<float>(object->field_2C, value3);
                    memberRecordAt->field_14 = at<float>(object->field_28, value4 + -12);
                    memberRecordAt->field_24 = at<float>(object->field_2C, value4 + -12);
                    memberRecordAt->field_18 = at<float>(object->field_28, value4 + -8);
                    memberRecordAt->field_28 = at<float>(object->field_2C, value4 + -8);
                    memberRecordAt->field_1C = at<float>(object->field_28, value4 + -4);
                    memberRecordAt->field_2C = at<float>(object->field_2C, value4 + -4);
                    if (value2 >= memberCount) break;
                    value3 = value4;
                }
            }
        }
        exe::SessionOwner_BroadcastMessage(self, object, object->field_14);
        return 1;
    }
    default: {
        return u8(callVirtual<s32>(self, 89, {object}));
    }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_DispatchEntityKindMessage), "auto_network", "Session_DispatchEntityKindMessage", GAME_MEMBER(Session_DispatchEntityKindMessage)},
};
extern "C" const x32::Fn k3a_0077FE80 = GAME_MEMBER(Session_DispatchEntityKindMessage); extern "C" void k3_0077FE80(x32::Cpu& c) { k3a_0077FE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
