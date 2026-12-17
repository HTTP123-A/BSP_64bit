// xnetworka49220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka49220e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka49220e {
namespace {
// A49220
s32 XLiveVoice_IsLocalTalking(XLiveVoice* self) {
    return callInterface<s32>(self->field_78.get(), 14, {self->field_118});
}

// A49270
s32 XLiveVoice_Shutdown(XLiveVoice* self) {
    exe::XLiveVoice_UnregisterAllRemoteTalkers(self);
    auto* child_80 = self->field_80.get();
    if (child_80) {
        exe::free(child_80);
        self->field_80.address = 0;
    }
    if (self->field_84 != 0) {
        self->field_84 = 0;
        callInterface(self->field_78.get(), 9, {0});
    }
    auto* child_78 = self->field_78.get();
    if (child_78) {
        callInterface(child_78, 1, {});
        self->field_78.address = 0;
    }
    self->field_7C = 0u;
    self->field_104 = 0;
    return 0;
}

// A492D0
void XLiveVoice_RegisterActiveLocalTalker(XLiveVoice* self) {
    self->field_114 = self->field_118;
    self->field_118 = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    if (self->field_108 == 0) callInterface(self->field_78.get(), 8, {0});
    callInterface(self->field_78.get(), 3, {0, s32(game::exe::var::rdata::rdata_D24A34), 1});
    callInterface(self->field_78.get(), 4, {0, s32(game::exe::var::rdata::rdata_D24A30), 1});
    self->field_108 = 1;
    self->field_6C = 0;
}

// A49340
s32 XLiveVoice_FindRemoteTalker(XLiveVoice* self, u32 arg1, s32 arg2, Object_5* object) {
    const u32 value_7C = self->field_7C;
    if (value_7C == 0u) return -0x7FFFBFFB;
    auto* child_80 = self->field_80.get();
    u32 value = 0u;
    while (child_80->items_0[0].field_0 != arg1 || child_80->items_0[0].field_4 != arg2) {
        ++value;
        child_80 = advance(child_80, 56);
        if (value >= value_7C) return -0x7FFFBFFB;
    }
    if (object) object->field_0 = value;
    return 0;
}

// A493A0
void XLiveVoice_Destroy(XLiveVoice* self) {
    exe::XLiveVoice_Shutdown(self);
    call(imported(kImport_CloseHandle), 0, {self->field_10C});
}

// A493C0
s32 XLiveVoice_Initialize(XLiveVoice* self) {
    Object_6 local{};
    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8) || (exe::XenonSystemManager_GetSelectedSignInState(g_F8ABE8) == 2 && !exe::XenonSystemManager_GetCommunicationPrivilege(g_F8ABE8, &local.field_3))) {
        return 0;
    }
    Object_8 local3{};
    local3.field_8.address = 0;
    self->field_84 = 0;
    self->field_C4 = 0;
    self->field_108 = 0;
    self->field_4 = 0;
    self->field_0 = 0;
    Object_7 local2{};
    local3.field_8.address = addressOf(&local2);
    local3.field_4 = 0;
    local3.field_C = 0;
    local3.field_10.address = 0;
    local3.field_14 = 0;
    local3.field_18 = 0;
    local3.field_1C = 0;
    local3.field_20 = 0;
    local3.field_24 = 0;
    local3.field_4 = 1;
    local3.field_0 = 16;
    local2.field_0 = 2;
    local2.field_4 = 1;
    at<s32>(&local.field_3, 1) = 2;
    local3.field_10.address = addressOf(advance(&local.field_3, 1));
    local3.field_C = 2;
    local3.field_14 = 1;
    const s32 provisional = exe::Platform_GetWindow_Provisional(g_109CF04);
    auto* p = &self->field_78;
    local3.field_24 = provisional;
    const s32 xhvCreateEngine = exe::XHVCreateEngine(&local3, 0, p);
    if (xhvCreateEngine < 0) return xhvCreateEngine;
    self->field_70 = call<s32>(imported(kImport_GetTickCount), 0);
    const s32 xNotifyCreateListener = exe::XNotifyCreateListener(1, 0);
    self->field_10C = xNotifyCreateListener;
    if (xNotifyCreateListener != 0 && xNotifyCreateListener != -1) {
        auto* new_ = exe::operator_new(896);
        self->field_80.address = addressOf(new_);
        if (new_) {
            self->field_74 = 0;
            self->field_104 = 1;
            if (exe::XenonSystemManager_GetSlotState8C(g_F8ABE8, 0) != 0) {
                self->field_4 = callInterface<s32>((*p).get(), 13, {0});
                self->field_0 = 1;
            }
            return 0;
        }
    }
    exe::XLiveVoice_Shutdown(self);
    return -0x7FF8FFF2;
}

// A49530
s32 XLiveVoice_Update(XLiveVoice* self) {
    const s32 value_74 = self->field_74;
    if (value_74 == 20) {
        exe::XLiveVoice_RegisterActiveLocalTalker(self);
        ++self->field_74;
    }
    else {
        self->field_74 = value_74 + 1;
    }
    Object_9 local{};
    if (exe::XNotifyGetNext(self->field_10C, 0, &local, &local.field_4) != 0 && local.field_0 == 17) {
        exe::XLiveVoice_ApplyMuteListToRemoteTalkers(self);
        callVirtual(g_F8A2FC.get(), 10);
    }
    if (exe::XenonSystemManager_GetSlotState8C(g_F8ABE8, 0) == 0) {
        self->field_4 = 0;
        self->field_0 = 0;
        return 1;
    }
    const s32 result = callInterface<s32>(self->field_78.get(), 13, {0});
    if (result != self->field_4) {
        self->field_4 = result;
        self->field_0 = 1;
    }
    return 1;
}

// A495E0
s32 XLiveVoice_AddRemoteTalker(XLiveVoice* self, u32 arg1, s32 arg2) {
    if (self->field_7C != 0u) {
        auto* child_80 = self->field_80.get();
        u32 value = 0u;
        do {
            if (child_80->items_0[0].field_0 == arg1 && child_80->items_0[0].field_4 == arg2) return 0;
            ++value;
            child_80 = advance(child_80, 56);
        } while (value < self->field_7C);
    }
    const s32 result = callInterface<s32>(self->field_78.get(), 10, {arg1, arg2, 0, 0, 0});
    if (result < 0) return result;
    callInterface(self->field_78.get(), 5, {arg1, arg2, s32(game::exe::var::rdata::rdata_D24A34), 1});
    auto* object = as<Object_3>(advance(self->field_80.get(), s32(self->field_7C) * 56));
    object->field_0 = arg1;
    object->field_4 = arg2;
    object->items_18[0] = 0;
    object->items_28[0] = 0;
    object->items_8[0] = -1;
    ++self->field_7C;
    return 0;
}

// A49680
// to polish: 2 places without a name
s32 XLiveVoice_RemoveRemoteTalker(XLiveVoice* self, u32 arg1, s32 arg2) {
    Object_5 local{};
    if (exe::XLiveVoice_FindRemoteTalker(self, arg1, arg2, &local) < 0) return -0x7FFFBFFB;
    auto* child_80 = self->field_80.get();
    std::memcpy(advance(child_80, s32(local.field_0) * 56), advance(child_80, s32(self->field_7C) * 56 + -56), 56u);
    --self->field_7C;
    const s32 result = callInterface<s32>(self->field_78.get(), 11, {arg1, arg2});
    return result & ((result >= 0) - 1);
}

// A49710
// to polish: 2 places without a name
s32 XLiveVoice_SetTalkerPriority(XLiveVoice* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_5& local = argumentObject<Object_5>(1);
    if (exe::XLiveVoice_FindRemoteTalker(self, local.field_0, local.field_4, &local) < 0) return -0x7FFFBFFB;
    auto* object = as<Object_3>(advance(self->field_80.get(), s32(local.field_0) * 56));
    at<s32>(object, local.field_8 * 4 + 8) = local.field_C;
    return ((exe::XLiveVoice_ApplyTalkerPriority(self, object) >= 0) - 1) & 0x80004005u;
}

// A49780
// to polish: 2 places without a name
s32 XLiveVoice_SetTalkerMuteListFlag(XLiveVoice* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_5& local = argumentObject<Object_5>(1);
    if (exe::XLiveVoice_FindRemoteTalker(self, local.field_0, local.field_4, &local) < 0) return -0x7FFFBFFB;
    auto* object = as<Object_3>(advance(self->field_80.get(), s32(local.field_0) * 56));
    at<s32>(object, local.field_8 * 4 + 24) = local.field_C;
    exe::XLiveVoice_ApplyTalkerPriority(self, object);
    return 0;
}

// A497E0
s32 XLiveVoice_SetTalkerGameMuteFlag(XLiveVoice* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_5& local = argumentObject<Object_5>(1);
    if (exe::XLiveVoice_FindRemoteTalker(self, local.field_0, local.field_4, &local) < 0) return -0x7FFFBFFB;
    auto* object = as<Object_3>(advance(self->field_80.get(), s32(local.field_0) * 56));
    object->items_28[local.field_8] = local.field_C;
    exe::XLiveVoice_ApplyTalkerPriority(self, object);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_XLiveVoice_IsLocalTalking), "auto_network", "XLiveVoice_IsLocalTalking", GAME_MEMBER(XLiveVoice_IsLocalTalking)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_Shutdown), "auto_network", "XLiveVoice_Shutdown", GAME_MEMBER(XLiveVoice_Shutdown)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_RegisterActiveLocalTalker), "auto_network", "XLiveVoice_RegisterActiveLocalTalker", GAME_MEMBER(XLiveVoice_RegisterActiveLocalTalker)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_FindRemoteTalker), "auto_network", "XLiveVoice_FindRemoteTalker", GAME_MEMBER(XLiveVoice_FindRemoteTalker)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_Destroy), "auto_network", "XLiveVoice_Destroy", GAME_MEMBER(XLiveVoice_Destroy)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_Initialize), "auto_network", "XLiveVoice_Initialize", GAME_MEMBER(XLiveVoice_Initialize)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_Update), "auto_network", "XLiveVoice_Update", GAME_MEMBER(XLiveVoice_Update)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_AddRemoteTalker), "auto_network", "XLiveVoice_AddRemoteTalker", GAME_MEMBER(XLiveVoice_AddRemoteTalker)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_RemoveRemoteTalker), "auto_network", "XLiveVoice_RemoveRemoteTalker", GAME_MEMBER(XLiveVoice_RemoveRemoteTalker)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_SetTalkerPriority), "auto_network", "XLiveVoice_SetTalkerPriority", GAME_MEMBER(XLiveVoice_SetTalkerPriority)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_SetTalkerMuteListFlag), "auto_network", "XLiveVoice_SetTalkerMuteListFlag", GAME_MEMBER(XLiveVoice_SetTalkerMuteListFlag)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_SetTalkerGameMuteFlag), "auto_network", "XLiveVoice_SetTalkerGameMuteFlag", GAME_MEMBER(XLiveVoice_SetTalkerGameMuteFlag)},
};
extern "C" const x32::Fn k3a_00A495E0 = GAME_MEMBER(XLiveVoice_AddRemoteTalker); extern "C" void k3_00A495E0(x32::Cpu& c) { k3a_00A495E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49680 = GAME_MEMBER(XLiveVoice_RemoveRemoteTalker); extern "C" void k3_00A49680(x32::Cpu& c) { k3a_00A49680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49220 = GAME_MEMBER(XLiveVoice_IsLocalTalking); extern "C" void k3_00A49220(x32::Cpu& c) { k3a_00A49220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49270 = GAME_MEMBER(XLiveVoice_Shutdown); extern "C" void k3_00A49270(x32::Cpu& c) { k3a_00A49270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A492D0 = GAME_MEMBER(XLiveVoice_RegisterActiveLocalTalker); extern "C" void k3_00A492D0(x32::Cpu& c) { k3a_00A492D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A493A0 = GAME_MEMBER(XLiveVoice_Destroy); extern "C" void k3_00A493A0(x32::Cpu& c) { k3a_00A493A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A493C0 = GAME_MEMBER(XLiveVoice_Initialize); extern "C" void k3_00A493C0(x32::Cpu& c) { k3a_00A493C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49530 = GAME_MEMBER(XLiveVoice_Update); extern "C" void k3_00A49530(x32::Cpu& c) { k3a_00A49530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49340 = GAME_MEMBER(XLiveVoice_FindRemoteTalker); extern "C" void k3_00A49340(x32::Cpu& c) { k3a_00A49340(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
