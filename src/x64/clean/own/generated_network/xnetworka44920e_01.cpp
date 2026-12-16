// xnetworka44920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka44920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka44920e {
namespace {
// A44920
void function_A44920(XLiveStatRecord* self, XLiveStatRecord* xLiveStatRecord) {
    XLiveStatRecord xLiveStatRecord2{};
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord2, self);
    exe::XLiveStatRecord_Assign(self, xLiveStatRecord);
    exe::XLiveStatRecord_Assign(xLiveStatRecord, &xLiveStatRecord2);
    xLiveStatRecord2.field_8.destroy();
}

// A44B60
void function_A44B60(Object_3* self, Object_5* object) {
    if (!self) return;
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    auto* legacySboString = &self->field_8;
    legacySboString->field_18 = 15;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, &object->field_8, 0, -1);
}

// A44E20
void function_A44E20(XLiveStatRecord* self, s32 extra, XLiveStatRecord* xLiveStatRecord, s32 arg2, s32 arg3, s32 arg4, char* to, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22) {
    XLiveStatRecord& xLiveStatRecord3 = argumentObject<XLiveStatRecord>(2);
    exe::XLiveStatRecord_Assign(xLiveStatRecord, self);
    OnGameStack<XLiveStatRecord, 80> xLiveStatRecord2_;
    XLiveStatRecord& xLiveStatRecord2 = *xLiveStatRecord2_.get();
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord2, &xLiveStatRecord3);
    const s32 value = (extra - s32(addressOf(self))) / 80;
    const s32 value2 = value;
    exe::function_A44C20_placed(self, 0, value2, &xLiveStatRecord2);
    xLiveStatRecord3.field_8.destroy();
}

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

// A45510
void function_A45510(Object_11* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_0->field_28 >= 16u) exe::free(child_0->field_14);
            child_0->field_28 = 15u;
            child_0->field_24 = 0;
            part<u8>(child_0->field_14, 0) = 0;
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// A45620
Object_14* function_A45620(Object_13* self, Object_14* object, s32 arg2, Object_15* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        if (object2->field_28 >= 16u) exe::free(object2->field_14);
        object2->field_28 = 15u;
        object2->field_24 = 0;
        part<u8>(object2->field_14, 0) = 0;
        exe::free(object2);
        --self->field_8;
    }
    object->field_0 = arg2;
    object->field_4.address = addressOf(child_0);
    return object;
}

// A456D0
Object_17* function_A456D0(s32 arg1, s32 arg2, Object_5* object) {
    auto* allocate2 = as<Object_17>(allocate(48u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::function_A44B60(&allocate2->field_8, object);
    return allocate2;
}

// A45C20
void XLiveSystem_AddFriend(XLiveSystem* self, s32 arg1, s32 arg2) {
    Object_18& local = argumentObject<Object_18>(1);
    auto* child_E0 = self->field_E0.get();
    auto* allocateNode = exe::STL_ParticipantPairList_AllocateNode(child_E0, child_E0->field_4, &local);
    exe::STL_ParticipantPairList_GrowCountChecked(&self->field_DC, 1);
    child_E0->field_4.address = addressOf(allocateNode);
    (*allocateNode->field_4.get()).address = addressOf(allocateNode);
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
    {EXE_ROW(fn::network::fn_A44920), "auto_network", "function_A44920", GAME_REGISTERS(function_A44920)},
    {EXE_ROW(fn::network::fn_A44B60), "auto_network", "function_A44B60", GAME_REGISTERS(function_A44B60)},
    {EXE_ROW(fn::network::fn_A44E20), "auto_network", "function_A44E20", GAME_REGISTERS(function_A44E20)},
    {EXE_ROW(fn::network::XLiveSystem_SetVoiceMaskByName), "auto_network", "XLiveSystem_SetVoiceMaskByName", GAME_MEMBER(XLiveSystem_SetVoiceMaskByName)},
    {EXE_ROW(fn::network::fn_A45240), "auto_network", "function_A45240", GAME_REGISTERS(function_A45240)},
    {EXE_ROW(fn::network::fn_A453C0), "auto_network", "function_A453C0", GAME_REGISTERS(function_A453C0)},
    {EXE_ROW(fn::network::XLiveSystem_SetStringAndRefresh_Slot1C), "auto_network", "XLiveSystem_SetStringAndRefresh_Slot1C", GAME_MEMBER(XLiveSystem_SetStringAndRefresh_Slot1C)},
    {EXE_ROW(fn::network::fn_A45510), "auto_network", "function_A45510", GAME_MEMBER(function_A45510)},
    {EXE_ROW(fn::network::fn_A45620), "auto_network", "function_A45620", GAME_MEMBER(function_A45620)},
    {EXE_ROW(fn::network::fn_A456D0), "auto_network", "function_A456D0", GAME_STDCALL(function_A456D0)},
    {EXE_ROW(fn::network::XLiveSystem_AddFriend), "auto_network", "XLiveSystem_AddFriend", GAME_MEMBER(XLiveSystem_AddFriend)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_RefreshFriends), "auto_network", "XLiveSystem_RefreshFriends", GAME_MEMBER(XLiveSystem_RefreshFriends)},
};
extern "C" const x32::Fn k3a_00A44920 = GAME_REGISTERS(function_A44920); extern "C" void k3_00A44920(x32::Cpu& c) { k3a_00A44920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A44B60 = GAME_REGISTERS(function_A44B60); extern "C" void k3_00A44B60(x32::Cpu& c) { k3a_00A44B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A453C0 = GAME_REGISTERS(function_A453C0); extern "C" void k3_00A453C0(x32::Cpu& c) { k3a_00A453C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45510 = GAME_MEMBER(function_A45510); extern "C" void k3_00A45510(x32::Cpu& c) { k3a_00A45510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45620 = GAME_MEMBER(function_A45620); extern "C" void k3_00A45620(x32::Cpu& c) { k3a_00A45620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A456D0 = GAME_STDCALL(function_A456D0); extern "C" void k3_00A456D0(x32::Cpu& c) { k3a_00A456D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A45C60 = GAME_MEMBER(XLiveSystem_RefreshFriends); extern "C" void k3_00A45C60(x32::Cpu& c) { k3a_00A45C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
