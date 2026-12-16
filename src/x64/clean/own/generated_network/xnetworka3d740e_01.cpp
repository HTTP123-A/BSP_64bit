// xnetworka3d740e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3d740e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka3d740e {
namespace {
// A3D740
Object_4* cNetworkServer_SetKey(BSP* self, Object_4* object, Object_5* object2) {
    if (self->field_861 == 0) {
        const s32 value = self->field_840.field_0 & 0xE0u;
        const s32 value2 = u8(value);
        auto* object3 = &self->field_840;
        if (value == 0 || u8(value2) == 64) exe::function_A4D488(object3);
    }
    at<s32>(&self->field_840, 0) = object2->field_0;
    self->field_844 = object2->field_4;
    self->field_848 = object->field_0;
    self->field_84C = object->field_4;
    self->field_850 = object->field_8;
    self->field_854 = object->field_C;
    return object;
}

// A3DB10
Object_8* cNetworkServer_ResolvePacketSource(BSP* self, Object_6* object) {
    if (object) {
        auto* child_0 = self->field_868.field_4->field_0.get();
        auto* object2 = &self->field_868;
        self->field_874.address = addressOf(object2);
        self->field_878.address = addressOf(child_0);
        for (;;) {
            auto* child_4 = object2->field_4.get();
            if (self->field_878.get() == child_4) break;
            if (self->field_878->field_8->field_D78 == object->field_4 && self->field_878->field_8->field_D74.field_2 == object->field_2) {
                return self->field_878->field_8.get();
            }
            self->field_878.address = self->field_878->field_0.address;
        }
    }
    return nullptr;
}

// A3DC80
BSP* cNetworkServer_Construct(BSP* self) {
    exe::cNetworkConsole_Construct(self);
    auto* object = &self->field_868;
    self->model = kTable_BSP;
    object->field_4.address = addressOf(exe::function_A3D980());
    object->field_8 = 0;
    self->field_874.address = 0;
    self->field_878.address = 0;
    self->field_819 = 0;
    return self;
}

// A3DCF0
void cNetworkServer_Destruct(BSP* self) {
    self->model = kTable_BSP;
    self->field_819 = 1;
    if (self->field_868.field_8 != 0) {
        auto* child_0 = self->field_868.field_4->field_0.get();
        auto* object = &self->field_868;
        self->field_874.address = addressOf(object);
        for (;;) {
            self->field_878.address = addressOf(child_0);
            auto* child_4 = object->field_4.get();
            if (self->field_878.get() == child_4) break;
            auto* object2 = &self->field_878->field_8->field_D74;
            exe::NetworkConsoleSend_EnqueuePacket(g_F8ABDC, self->field_858, object2, 7, 0, 0, 0);
            exe::NetworkConsoleSend_RequestDisconnectByIpv4(g_F8ABDC, &self->field_878->field_8->field_D74, 2.0f);
            child_0 = self->field_878->field_0.get();
        }
    }
    auto* object_10 = g_F8A2FC.get();
    if (object_10 && callVirtual<bool>(object_10, 103)) exe::cNetworkConsole_UnregisterKey(self);
    exe::cNetworkConsole_CloseSockets(self);
    self->field_818 = 0;
    auto* child_42 = self->field_868.field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_868.field_4.get();
    child_43->field_4.address = addressOf(child_43);
    self->field_868.field_8 = 0;
    if (child_02 != self->field_868.field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == self->field_868.field_4.get()) break;
            child_02 = child_03;
        }
    }
    exe::free(self->field_868.field_4);
    self->field_868.field_4.address = 0;
    exe::function_A39550(self);
}

// A3DFC0
void function_A3DFC0(Length_error_std* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_A3DA20(child_4, child_4->field_4, arg1);
    exe::function_A3DEE0(self, 1);
    child_4->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// A3E3A0
s32 cNetworkServer_HandlePacket_Thunk(BSP* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return exe::cNetworkServer_HandlePacket(self, arg1, arg2, arg3, arg4);
}

// A3E3B0
bool XenonSystemManager_IsProfileChangePending(XenonSystemManager* self) {
    const bool yes = self->field_3C0 != 997;
    if (self->field_2C != 0 && yes) return true;
    return false;
}

// A3E420
u8 XenonSystemManager_TakeStorageRemoved(XenonSystemManager* self, s32 take) {
    const s32 value_2F = self->field_2F;
    if (u8(take) != 0) self->field_2F = 0;
    return u8(value_2F);
}

// A3E440
u8 XenonSystemManager_TakeInviteAccepted(XenonSystemManager* self, s32 take) {
    const s32 value_31 = self->field_31;
    if (u8(take) != 0) self->field_31 = 0;
    return u8(value_31);
}

// A3E460
s32* XenonSystemManager_GetAcceptedInviteInfo(XenonSystemManager* self) {
    return &self->field_32;
}

// A3E470
s32 XenonSystemManager_FindSlotForInvitee(XenonSystemManager* self) {
    auto* object = &self->field_110;
    auto* object2 = &self->field_8C;
    s32 value = 0;
    for (;;) {
        if (object2->field_0 != 0 && object->field_0 == self->field_32 && object->field_4 == self->field_36) return value;
        ++value;
        object2 = advance(object2, 4);
        object = advance(object, 8);
        if (value != 0) return 1;
    }
}

// A3E4B0
s32 XenonSystemManager_FindSlotForInviter(XenonSystemManager* self) {
    auto* object = &self->field_110;
    auto* object2 = &self->field_8C;
    s32 value = 0;
    for (;;) {
        if (object2->field_0 != 0 && object->field_0 == self->field_3A && object->field_4 == self->field_3E) return value;
        ++value;
        object2 = advance(object2, 4);
        object = advance(object, 8);
        if (value != 0) return 1;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::cNetworkServer_SetKey), "auto_network", "cNetworkServer_SetKey", GAME_MEMBER(cNetworkServer_SetKey)},
    {EXE_ROW(fn::network::cNetworkServer_ResolvePacketSource), "auto_network", "cNetworkServer_ResolvePacketSource", GAME_MEMBER(cNetworkServer_ResolvePacketSource)},
    {EXE_ROW(fn::network::BSP_cNetworkServer_Construct), "auto_network", "cNetworkServer_Construct", GAME_MEMBER(cNetworkServer_Construct)},
    {EXE_ROW(fn::network::BSP_cNetworkServer_Destruct), "auto_network", "cNetworkServer_Destruct", GAME_MEMBER(cNetworkServer_Destruct)},
    {EXE_ROW(fn::network::fn_A3DFC0), "auto_network", "function_A3DFC0", GAME_MEMBER(function_A3DFC0)},
    {EXE_ROW(fn::network::cNetworkServer_HandlePacket_Thunk), "auto_network", "cNetworkServer_HandlePacket_Thunk", GAME_MEMBER(cNetworkServer_HandlePacket_Thunk)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_IsProfileChangePending), "auto_network", "XenonSystemManager_IsProfileChangePending", GAME_MEMBER(XenonSystemManager_IsProfileChangePending)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_TakeStorageRemoved), "auto_network", "XenonSystemManager_TakeStorageRemoved", GAME_MEMBER(XenonSystemManager_TakeStorageRemoved)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_TakeInviteAccepted), "auto_network", "XenonSystemManager_TakeInviteAccepted", GAME_MEMBER(XenonSystemManager_TakeInviteAccepted)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetAcceptedInviteInfo), "auto_network", "XenonSystemManager_GetAcceptedInviteInfo", GAME_MEMBER(XenonSystemManager_GetAcceptedInviteInfo)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_FindSlotForInvitee), "auto_network", "XenonSystemManager_FindSlotForInvitee", GAME_MEMBER(XenonSystemManager_FindSlotForInvitee)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_FindSlotForInviter), "auto_network", "XenonSystemManager_FindSlotForInviter", GAME_MEMBER(XenonSystemManager_FindSlotForInviter)},
};
extern "C" const x32::Fn k3a_00A3DC80 = GAME_MEMBER(cNetworkServer_Construct); extern "C" void k3_00A3DC80(x32::Cpu& c) { k3a_00A3DC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3DCF0 = GAME_MEMBER(cNetworkServer_Destruct); extern "C" void k3_00A3DCF0(x32::Cpu& c) { k3a_00A3DCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3DFC0 = GAME_MEMBER(function_A3DFC0); extern "C" void k3_00A3DFC0(x32::Cpu& c) { k3a_00A3DFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E3B0 = GAME_MEMBER(XenonSystemManager_IsProfileChangePending); extern "C" void k3_00A3E3B0(x32::Cpu& c) { k3a_00A3E3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E420 = GAME_MEMBER(XenonSystemManager_TakeStorageRemoved); extern "C" void k3_00A3E420(x32::Cpu& c) { k3a_00A3E420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E440 = GAME_MEMBER(XenonSystemManager_TakeInviteAccepted); extern "C" void k3_00A3E440(x32::Cpu& c) { k3a_00A3E440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E460 = GAME_MEMBER(XenonSystemManager_GetAcceptedInviteInfo); extern "C" void k3_00A3E460(x32::Cpu& c) { k3a_00A3E460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E470 = GAME_MEMBER(XenonSystemManager_FindSlotForInvitee); extern "C" void k3_00A3E470(x32::Cpu& c) { k3a_00A3E470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3E4B0 = GAME_MEMBER(XenonSystemManager_FindSlotForInviter); extern "C" void k3_00A3E4B0(x32::Cpu& c) { k3a_00A3E4B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
