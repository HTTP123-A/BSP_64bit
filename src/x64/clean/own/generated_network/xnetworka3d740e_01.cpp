// xnetworka3d740e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3d740e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A3DCF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_cNetworkServer_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    esi = ecx;
    word18 = edi;
    word10 = esi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D23F60;
    eax = 1;
    word4 = eax;
    memory<u8>(esi + 0x819) = u8(u8(eax));
    eax = memory<u32>(esi + 0x870);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto atA3DE36;
    eax = memory<u32>(esi + 0x86C);
    eax = memory<u32>(eax);
    word1C = ebp;
    ebp = esi + 0x868;
    memory<u32>(esi + 0x874) = ebp;
atA3DD46:
    memory<u32>(esi + 0x878) = eax;
    eax = memory<u32>(esi + 0x874);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = memory<u32>(ebp + 4);
    if (zero) goto atA3DD5D;
    if (eax == ebp) goto atA3DD62;
atA3DD5D:
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x72);  // LIBCRT_unmatched_00bf6713
atA3DD62:
    if (memory<u32>(esi + 0x878) == edi) goto atA3DE35;
    if (memory<u32>(esi + 0x874) != 0) goto atA3DD7C;
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x8C);  // LIBCRT_unmatched_00bf6713
atA3DD7C:
    eax = memory<u32>(esi + 0x874);
    ecx = memory<u32>(esi + 0x878);
    if (ecx != memory<u32>(eax + 4)) goto atA3DD92;
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0xA2);  // LIBCRT_unmatched_00bf6713
atA3DD92:
    edx = memory<u32>(esi + 0x878);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(esi + 0x858);
    word20 = 0;
    word24 = 0;
    word28 = 0;
    word2C = 7;
    eax += 0xD74u;
    word30 = eax;
    word34 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_F8ABDC);
    enter(c, entry - 0x34, game::exe::fn::network::BSP_NetworkConsoleSend_EnqueuePacket, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0xCB);  // NetworkConsoleSend_EnqueuePacket
    if (memory<u32>(esi + 0x874) != 0) goto atA3DDC9;
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0xD9);  // LIBCRT_unmatched_00bf6713
atA3DDC9:
    edx = memory<u32>(esi + 0x874);
    eax = memory<u32>(esi + 0x878);
    if (eax != memory<u32>(edx + 4)) goto atA3DDDF;
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0xEF);  // LIBCRT_unmatched_00bf6713
atA3DDDF:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    word20 = ecx;
    ecx = memory<u32>(esi + 0x878);
    part<float>(word20, 0) = float(fpu.pop());
    edx = memory<u32>(ecx + 8);
    ecx = memory<u32>(game::exe::var::data::data_F8ABDC);
    edx += 0xD74u;
    word24 = edx;
    enter(c, entry - 0x24, game::exe::fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x114);  // NetworkConsoleSend_RequestDisconnectByIpv4
    if (memory<u32>(esi + 0x874) != 0) goto atA3DE12;
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x122);  // LIBCRT_unmatched_00bf6713
atA3DE12:
    eax = memory<u32>(esi + 0x874);
    ecx = memory<u32>(esi + 0x878);
    if (ecx != memory<u32>(eax + 4)) goto atA3DE28;
    enter(c, entry - 0x1C, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x138);  // LIBCRT_unmatched_00bf6713
atA3DE28:
    edx = memory<u32>(esi + 0x878);
    eax = memory<u32>(edx);
    goto atA3DD46;
atA3DE35:
    ebp = word1C;
atA3DE36:
    ecx = memory<u32>(game::exe::var::networkSession);
    if (ecx == 0) goto atA3DE55;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x19C);
    enter(c, entry - 0x18, eax, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x15A);
    if (u8(eax) == 0) goto atA3DE55;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::network::BSP_cNetworkConsole_UnregisterKey, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x165);  // cNetworkConsole_UnregisterKey
atA3DE55:
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x16C);  // cNetworkConsole_CloseSockets
    memory<u8>(esi + 0x818) = u8(0);
    ecx = memory<u32>(esi + 0x86C);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(esi + 0x86C);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(esi + 0x86C), result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x870) = 0;
    if (zero) goto atA3DE9D;
atA3DE88:
    edi = memory<u32>(eax);
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x1A0);  // _free
    { const u32 left = edi, right = memory<u32>(esi + 0x86C), result = u32(left - right); zero = result == 0; }
    eax = edi;
    if (!zero) goto atA3DE88;
atA3DE9D:
    eax = memory<u32>(esi + 0x86C);
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x1B9);  // _free
    ecx = esi;
    memory<u32>(esi + 0x86C) = 0;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x18, game::exe::fn::network::fn_A39550, game::exe::fn::network::BSP_cNetworkServer_Destruct + 0x1D5);
    ecx = wordC;
    edi = word18;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A3E3A0(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, game::exe::fn::network::BSP_cNetworkServer_HandlePacket); return; }  // cNetworkServer_HandlePacket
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
    {EXE_ROW(fn::network::BSP_cNetworkServer_Destruct), "auto_network", "cNetworkServer_Destruct", enter_A3DCF0},
    {EXE_ROW(fn::network::fn_A3DFC0), "auto_network", "function_A3DFC0", GAME_MEMBER(function_A3DFC0)},
    {EXE_ROW(fn::network::cNetworkServer_HandlePacket_Thunk), "auto_network", "cNetworkServer_HandlePacket_Thunk", enter_A3E3A0},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_IsProfileChangePending), "auto_network", "XenonSystemManager_IsProfileChangePending", GAME_MEMBER(XenonSystemManager_IsProfileChangePending)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_TakeStorageRemoved), "auto_network", "XenonSystemManager_TakeStorageRemoved", GAME_MEMBER(XenonSystemManager_TakeStorageRemoved)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_TakeInviteAccepted), "auto_network", "XenonSystemManager_TakeInviteAccepted", GAME_MEMBER(XenonSystemManager_TakeInviteAccepted)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_GetAcceptedInviteInfo), "auto_network", "XenonSystemManager_GetAcceptedInviteInfo", GAME_MEMBER(XenonSystemManager_GetAcceptedInviteInfo)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_FindSlotForInvitee), "auto_network", "XenonSystemManager_FindSlotForInvitee", GAME_MEMBER(XenonSystemManager_FindSlotForInvitee)},
    {EXE_ROW(fn::other::BSP_XenonSystemManager_FindSlotForInviter), "auto_network", "XenonSystemManager_FindSlotForInviter", GAME_MEMBER(XenonSystemManager_FindSlotForInviter)},
};
extern "C" const x32::Fn k3a_00A3DC80 = GAME_MEMBER(cNetworkServer_Construct); extern "C" void k3_00A3DC80(x32::Cpu& c) { k3a_00A3DC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3DCF0 = enter_A3DCF0; extern "C" void k3_00A3DCF0(x32::Cpu& c) { k3a_00A3DCF0(c); }   // K3 direct target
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
