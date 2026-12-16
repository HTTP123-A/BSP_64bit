// xnetworka430e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka430e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka430e0e {
namespace {
// A430E0
// to be polished: plain form, because: plain form asked for
void enter_A430E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::users);
    enter(c, entry - 4, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, game::exe::fn::network::fn_A430E0 + 0xC);  // XenonSystemManager_GetActiveUserSlot
    ecx = memory<u32>(game::exe::var::users);
    enter(c, entry - 4, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, game::exe::fn::network::fn_A430E0 + 0x17);  // XenonSystemManager_GetActiveUserSlot
    if (eax > 1) goto atA43126;
    ecx = arg2;
    edx = arg1;
    eax = entry - 4;
    word8 = eax;
    wordC = ecx;
    ecx = memory<u32>(game::exe::var::users);
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, game::exe::fn::network::fn_A430E0 + 0x35);  // XenonSystemManager_GetActiveUserSlot
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::XUserMuteListQuery, game::exe::fn::network::fn_A430E0 + 0x3B);  // XUserMuteListQuery
    setLow(eax, (word4 != 0) ? 1 : 0);
    ecx = word4;
    c.esp = entry + 0xC; return;
atA43126:
    setLow(eax, 1);
    ecx = word4;
    c.esp = entry + 0xC; return;
}

// A43130
void XLiveSystem_RefreshMuteForPlayer(s32 arg1, s32 arg2) {
    Object_1& local = argumentObject<Object_1>(1);
    const s32 value_4 = local.field_4;
    const s32 value_0 = local.field_0;
    exe::XUserMuteListQuery(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), value_0, value_4, &local);
    exe::MMultiPlayer_SetMuted(&g_E188A8->field_1EF0, value_0, value_4, local.field_0 != 0);
}

// A43180
void function_A43180(XLiveSystem* self) {
    if (g_E188A8->field_1FE4 != 0 && exe::XenonSystemManager_HasSelectedUser(g_F8ABE8) != 0) {
        s32 value = 0;
        auto* xLiveSystem = self;
        do {
            auto* object = as<Object_4>(&g_E188A8->items_748[value]);
            if (object && object->field_9 == 0 && object->field_8 != 0) {
                const s32 value_84 = object->field_84;
                const s32 value_80 = object->field_80;
                xLiveSystem = pointer<XLiveSystem>((addressOf(xLiveSystem) & 0xFFFFFF00u) | u8(callVirtual<s32>(self, 9, {value_80, value_84})));
                exe::MMultiPlayer_SetMuted(&g_E188A8->field_1EF0, value_80, value_84, xLiveSystem);
            }
            value += 280;
        } while (value < 2240);
    }
}

// A43220
s32 XLiveSystem_ArbitrationRegister(XLiveSystem* self) {
    const s32 result = callVirtual<s32>(self, 103 /* IsSystemLinkMode */);
    if (u8(result) != 0 || self->field_4D == u8(result)) return 0;
    auto* object_2 = g_E188A8.get();
    const s32 value_207C = object_2->field_207C;
    if (value_207C != 0) return exe::cNetworkClient_ArbitrationRegister(value_207C + 200);
    if (object_2->field_2078 == 0) return -0x7FFF0001;
    return exe::XLiveSession_ArbitrationRegister(&self->field_2098);
}

// A43280
bool XLiveSystem_CancelSessionSearch(XLiveSystem* self) {
    if (self->field_ED == 0) return false;
    if (callVirtual<bool>(self, 103 /* IsSystemLinkMode */)) {
        exe::function_76A700(advance(self->field_2210.get(), 7920));
        self->field_ED = 0;
        return true;
    }
    const s32 value_1B74 = self->field_1B74;
    auto* xLiveHostQos = &self->field_1AE8;
    if (value_1B74 == 1 || value_1B74 == 2) exe::XLiveHostQos_Cancel(xLiveHostQos);
    const s32 value_1AC0 = self->field_1AC0;
    auto* xLiveMatchmaking = &self->field_184;
    if (value_1AC0 == 1 || value_1AC0 == 2) exe::XLiveMatchmaking_Reset(xLiveMatchmaking);
    self->field_ED = 0;
    return true;
}

// A43310
s32 XLiveSystem_ClearLastError(XLiveSystem* self, s32 keep) {
    if (u8(keep) == 0) {
        self->field_1BD5 = 0;
        self->lastError = 0;
    }
    return 0;
}

// A43330
bool XLiveSystem_HostCreateSession(XLiveSystem* self, s32 extra, Object_11* object) {
    const s32 value_21F0 = self->field_21F0;
    auto* xLiveSession = &self->field_2098;
    if ((value_21F0 == 4 || value_21F0 == 2) && !callVirtual<bool>(self, 92 /* DeleteSession */, {0})) {
        while (self->field_21F0 == 2) exe::XLiveSession_PollOverlapped(xLiveSession);
        callVirtual(self, 92 /* DeleteSession */, {0});
    }
    self->field_2150 = 0;
    self->field_2154 = 0;
    exe::XLiveSessionInfo_FillFromGameSetup(xLiveSession, extra, object);
    self->field_220C = s8(object->field_27) == s8(object->field_29);
    const s32 create = exe::XLiveSession_Create(xLiveSession);
    self->field_220D = 0;
    if (create < 0) {
        exe::XLiveSession_TerminateXNet(xLiveSession);
        self->lastError = create;
        self->field_1BD5 = 0;
    }
    self->field_1C24.field_0 = 1;
    return create >= 0;
}

// A433F0
bool XLiveSystem_HostRefreshSessionInfo(XLiveSystem* self, u32) {
    if (self->field_2210->field_1FE4 == 1 && callVirtual<bool>(self, 102 /* IsLiveMode */)) {
        const s32 value_21F0 = self->field_21F0;
        auto* xLiveSession = &self->field_2098;
        if (value_21F0 == 4 || value_21F0 == 2) {
            exe::XLiveSessionInfo_FillFromGameSetup(xLiveSession, 0, as<Object_11>(self->field_2210->items_1FF0));
            if (exe::XLiveSession_FlagRestart_Provisional(xLiveSession) >= 0) return true;
        }
    }
    return false;
}

// A434D0
u8 XLiveSystem_HostFlagSession(XLiveSystem* self, u32) {
    s32 value{};
    if (self->field_2210->field_1FE4 == 1 && callVirtual<bool>(self, 102 /* IsLiveMode */)) {
        const s32 value_21F0 = self->field_21F0;
        auto* xLiveSession = &self->field_2098;
        if ((value_21F0 == 4 || value_21F0 == 2) && exe::XLiveSession_FlagRestart_Provisional(xLiveSession) >= 0) {
            value = 1;
            return u8(value);
        }
    }
    value = 0;
    return u8(value);
}

// A43520
s32 XLiveSystem_RestartVoiceEngine_Unreferenced(XLiveSystem* self) {
    if (self->field_1D28 != 0) exe::XLiveVoice_Shutdown(&self->field_1C24);
    exe::XenonSystemManager_HasSelectedUser(g_F8ABE8);
    exe::XLiveVoice_Initialize(&self->field_1C24);
    return 0;
}

// A43560
s32* XLiveSystem_GetCurrentSessionInfo(XLiveSystem* self) {
    const s32 value_21F0 = self->field_21F0;
    if (value_21F0 == 4 || value_21F0 == 2) return &self->field_2150;
    auto* child_2210 = self->field_2210.get();
    if (child_2210->field_1FE4 == 2) {
        auto* child_207C = child_2210->field_207C.get();
        if (child_207C->field_9C >= 7) return pointer<s32>(callVirtual<s32>(child_207C, 14) + 4);
    }
    return &self->field_8C;
}

// A435B0
s32 XLiveSystem_RestartVoiceEngine(XLiveSystem* self) {
    if (self->field_1D28 != 0) exe::XLiveVoice_Shutdown(&self->field_1C24);
    exe::XenonSystemManager_HasSelectedUser(g_F8ABE8);
    return exe::XLiveVoice_Initialize(&self->field_1C24);
}

// ---- functions whose arguments come in registers
void enter_A43330(Cpu& c) { enterPrivate(c, 1, [&] { return XLiveSystem_HostCreateSession(incoming<XLiveSystem*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_11*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::fn_A430E0), "auto_network", "sub_A430E0", enter_A430E0},
    {EXE_ROW(fn::network::XLiveSystem_RefreshMuteForPlayer), "auto_network", "XLiveSystem_RefreshMuteForPlayer", GAME_STDCALL(XLiveSystem_RefreshMuteForPlayer)},
    {EXE_ROW(fn::network::function_A43180), "auto_network", "function_A43180", GAME_MEMBER(function_A43180)},
    {EXE_ROW(fn::network::XLiveSystem_ArbitrationRegister), "auto_network", "XLiveSystem_ArbitrationRegister", GAME_MEMBER(XLiveSystem_ArbitrationRegister)},
    {EXE_ROW(fn::network::XLiveSystem_CancelSessionSearch), "auto_network", "XLiveSystem_CancelSessionSearch", GAME_MEMBER(XLiveSystem_CancelSessionSearch)},
    {EXE_ROW(fn::network::XLiveSystem_ClearLastError), "auto_network", "XLiveSystem_ClearLastError", GAME_MEMBER(XLiveSystem_ClearLastError)},
    {s32(game::exe::fn::network::BSP_XLiveSystem_HostCreateSession), "auto_network", "XLiveSystem_HostCreateSession", enter_A43330},
    {EXE_ROW(fn::network::XLiveSystem_HostRefreshSessionInfo), "auto_network", "XLiveSystem_HostRefreshSessionInfo", GAME_MEMBER(XLiveSystem_HostRefreshSessionInfo)},
    {EXE_ROW(fn::network::XLiveSystem_HostFlagSession), "auto_network", "XLiveSystem_HostFlagSession", GAME_MEMBER(XLiveSystem_HostFlagSession)},
    {EXE_ROW(fn::network::XLiveSystem_RestartVoiceEngine_Unreferenced), "auto_network", "XLiveSystem_RestartVoiceEngine_Unreferenced", GAME_MEMBER(XLiveSystem_RestartVoiceEngine_Unreferenced)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_GetCurrentSessionInfo), "auto_network", "XLiveSystem_GetCurrentSessionInfo", GAME_MEMBER(XLiveSystem_GetCurrentSessionInfo)},
    {EXE_ROW(fn::network::XLiveSystem_RestartVoiceEngine), "auto_network", "XLiveSystem_RestartVoiceEngine", GAME_MEMBER(XLiveSystem_RestartVoiceEngine)},
};
extern "C" const x32::Fn k3a_00A43560 = GAME_MEMBER(XLiveSystem_GetCurrentSessionInfo); extern "C" void k3_00A43560(x32::Cpu& c) { k3a_00A43560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
