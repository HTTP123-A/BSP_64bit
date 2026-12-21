// xnetworka44920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka44920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta44920e {
namespace {
// A45010
bool XLiveSystem_SetVoiceMaskByName(XLiveSystem* self, Object_6* object, s32 arg2) {
    if (self->field_1D28 != 0) {
        Object_9* object2 = nullptr;
        do {
            const s32 value_D24734 = object2->field_D24734;
            const s32 compareSubstring = exe::STL_LegacySboString_CompareSubstring(object, 0, object->field_14, value_D24734, s32(std::strlen(as<char>(pointer<void>(value_D24734)))));
            if (compareSubstring == 0) exe::LegacySboString_AssignSubstring(&self->items_1D5C[u8(arg2)], object, compareSubstring, -1);
            object2 = advance(object2, 4);
        } while (object2 < pointer<Object_9>(0x30));
    }
    return false;
}

// A45240
// to polish: 5 places without a name
void function_A45240(XLiveStatRecord* self, XLiveStatRecord* xLiveStatRecord, XLiveStatRecord* xLiveStatRecord2) {
    const s32 value = s32(addressOf(xLiveStatRecord2) - addressOf(self)) / 80;
    const s32 value2 = value;
    if (value2 <= 40) {
        if (xLiveStatRecord->field_48 > self->field_48) exe::function_A44920(xLiveStatRecord, self);
        if (xLiveStatRecord2->field_48 > xLiveStatRecord->field_48) exe::function_A44920(xLiveStatRecord2, xLiveStatRecord);
        if (xLiveStatRecord->field_48 > self->field_48) exe::function_A44920(xLiveStatRecord, self);
    }
    else {
        const s32 value3 = value2 + 1;
        const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
        const s32 value5 = value4 * 80;
        auto* xLiveStatRecord3 = advance(self, value5);
        const s32 value6 = value4 * 160;
        if (xLiveStatRecord3->field_48 > self->field_48) exe::function_A44920(xLiveStatRecord3, self);
        auto* xLiveStatRecord4 = advance(self, value6);
        if (at<s32>(self, value6 + 72) > xLiveStatRecord3->field_48) exe::function_A44920(xLiveStatRecord4, xLiveStatRecord3);
        if (xLiveStatRecord3->field_48 > self->field_48) exe::function_A44920(xLiveStatRecord3, self);
        XLiveStatRecord* xLiveStatRecord5 = pointer<XLiveStatRecord>(s32(addressOf(xLiveStatRecord)) - value5);
        if (xLiveStatRecord->field_48 > xLiveStatRecord5->field_48) exe::function_A44920(xLiveStatRecord, xLiveStatRecord5);
        auto* xLiveStatRecord6 = advance(xLiveStatRecord, value5);
        if (at<s32>(xLiveStatRecord, value5 + 72) > xLiveStatRecord->field_48) exe::function_A44920(xLiveStatRecord6, xLiveStatRecord);
        if (xLiveStatRecord->field_48 > xLiveStatRecord5->field_48) exe::function_A44920(xLiveStatRecord, xLiveStatRecord5);
        XLiveStatRecord* xLiveStatRecord7 = pointer<XLiveStatRecord>(s32(addressOf(xLiveStatRecord2)) - value5);
        XLiveStatRecord* xLiveStatRecord8 = pointer<XLiveStatRecord>(s32(addressOf(xLiveStatRecord2)) - value6);
        if (xLiveStatRecord7->field_48 > xLiveStatRecord8->field_48) exe::function_A44920(xLiveStatRecord7, xLiveStatRecord8);
        if (xLiveStatRecord2->field_48 > xLiveStatRecord7->field_48) exe::function_A44920(xLiveStatRecord2, xLiveStatRecord7);
        if (xLiveStatRecord7->field_48 > xLiveStatRecord8->field_48) exe::function_A44920(xLiveStatRecord7, xLiveStatRecord8);
        if (xLiveStatRecord->field_48 > xLiveStatRecord3->field_48) exe::function_A44920(xLiveStatRecord, xLiveStatRecord3);
        if (xLiveStatRecord7->field_48 > xLiveStatRecord->field_48) exe::function_A44920(xLiveStatRecord7, xLiveStatRecord);
        if (xLiveStatRecord->field_48 > xLiveStatRecord3->field_48) exe::function_A44920(xLiveStatRecord, xLiveStatRecord3);
    }
}

// A453C0
// to polish: 6 places without a name
void function_A453C0(XLiveStatRecord* self, s32 extra, u32, u32) {
    const s32 value = (extra - s32(addressOf(self))) / 80;
    const s32 value2 = value;
    s32 value3 = value2 - (value2 >> 31) >> 1;
    Object_10 local{};
    if (value3 > 0) {
        auto* string = as<String>(advance(self, value3 * 80 + 8));
        for (;;) {
            auto* string2 = advance(string, -80);
            local.field_0 = at<s32>(string, -88);
            --value3;
            local.field_4 = at<s32>(string2, -4);
            local.field_8.length = 0;
            local.field_8.characters.address = 0;
            local.field_8.assign(*string2);
            local.field_10 = at<s32>(string2, 8);
            std::memcpy(&local.field_18, advance(string2, 16), 56u);
            const s32 value_0 = local.field_0;
            const s32 value_4 = local.field_4;
            const s32 length2 = local.field_8.length;
            auto* characters = local.field_8.characters.get();
            const s32 value_10 = local.field_10;
            const s32 value_14 = local.field_14;
            const s32 value_18 = local.field_18;
            const s32 value_1C = local.field_1C;
            const s32 value_20 = local.field_20;
            const s32 value_24 = local.field_24;
            const s32 value_28 = local.field_28;
            const s32 value_2C = local.field_2C;
            const s32 value_30 = local.field_30;
            const s32 value_34 = local.field_34;
            const s32 value_38 = local.field_38;
            const s32 value_3C = local.field_3C;
            const s32 value_40 = local.field_40;
            const s32 value_44 = local.field_44;
            const s32 value_48 = local.field_48;
            const s32 value_4C = local.field_4C;
            exe::function_A44C20(self, value3, value2, value_0, value_4, length2, characters, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C);
            if (value3 <= 0) break;
            string = string2;
        }
    }
}

// A454F0
s32 XLiveSystem_SetStringAndRefresh_Slot1C(XLiveSystem* self, s32 arg1) {
    exe::OnlinePlayerInfo_Assign(&self->field_8, arg1);
    return callVirtual<s32>(self, 8 /* StopVoice */);
}

// A45C60
void XLiveSystem_RefreshFriends(XLiveSystem* self) {
    Object_21 local{};
    local.xLiveSystem_4.address = addressOf(self);
    exe::XLiveSystem_ClearFriendsList(self);
    auto* child_16C = self->field_16C.get();
    auto* child_0 = child_16C->field_0.get();
    local.field_1C.address = addressOf(child_16C);
    if (exe::XenonSystemManager_HasSelectedUser(g_F8ABE8) && exe::XenonSystemManager_GetSelectedSignInState(g_F8ABE8) == 2) {
        const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
        for (;;) {
            if (child_0 == local.field_1C.get()) {
                self->field_E8 = 0.0f;
                return;
            }
            const s32 value_C = child_0->field_C;
            local.field_8 = child_0->field_8;
            local.field_C = value_C;
            if (exe::function_A4D47C(activeUserSlot, &local.field_8, 1, &local, 0) >= 0 && local.field_0 != 0) {
                auto* child_E0 = self->field_E0.get();
                local.field_10 = local.field_8;
                auto* child_4 = child_E0->field_4.get();
                local.field_14 = local.field_C;
                auto* allocateNode = exe::STL_ParticipantPairList_AllocateNode(child_E0, child_4, &local.field_10);
                exe::STL_ParticipantPairList_GrowCountChecked(&self->field_DC, 1);
                self = local.xLiveSystem_4.get();
                child_E0->field_4.address = addressOf(allocateNode);
                (*allocateNode->field_4.get()).address = addressOf(allocateNode);
            }
            child_0 = child_0->field_0.get();
        }
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_SetVoiceMaskByName), "auto_network", "XLiveSystem_SetVoiceMaskByName", GAME_MEMBER(XLiveSystem_SetVoiceMaskByName)},
    {EXE_ROW(fn::network::fn_A45240), "auto_network", "function_A45240", GAME_REGISTERS(function_A45240)},
    {EXE_ROW(fn::network::fn_A453C0), "auto_network", "function_A453C0", GAME_REGISTERS(function_A453C0)},
    {EXE_ROW(fn::network::XLiveSystem_SetStringAndRefresh_Slot1C), "auto_network", "XLiveSystem_SetStringAndRefresh_Slot1C", GAME_MEMBER(XLiveSystem_SetStringAndRefresh_Slot1C)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_RefreshFriends), "auto_network", "XLiveSystem_RefreshFriends", GAME_MEMBER(XLiveSystem_RefreshFriends)},
};
extern "C" const x32::Fn k3a_00A453C0 = GAME_REGISTERS(function_A453C0); extern "C" void k3_00A453C0(x32::Cpu& c) { k3a_00A453C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45C60 = GAME_MEMBER(XLiveSystem_RefreshFriends); extern "C" void k3_00A45C60(x32::Cpu& c) { k3a_00A45C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
