// xnetwork76cc40t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76cc40t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork76cc40t {
namespace {
// 76CC40
// to be polished: plain form, because: plain form asked for
void enter_76CC40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Session_SetSlotAiSkillLevel;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::theGame);
    word30 = ebx;
    ebx = arg2;
    word34 = esi;
    word38 = edi;
    edi = arg1;
    eax = memory<u32>(eax + edi * 4 + 0x18CC);
    esi = ecx;
    memory<u32>(eax + 0x2C) = ebx;
    if (memory<u32>(esi + 0xF4) != 1) goto at76CCBA;
    word3C = 0x1Fu;
    ecx = entry - 0x2C;
    enter(c, entry - 0x3C, game::exe::fn::message::construct, game::exe::fn::network::BSP_Session_SetSlotAiSkillLevel + 0x48);  // SessionMessage_ConstructBase
    word28 = 1;
    word2C = game::exe::var::rdata::rdata_D03110;
    word14 = edi;
    word10 = ebx;
    word3C = 0;
    ecx = entry - 0x2C;
    word40 = ecx;
    ecx = memory<u32>(esi + 0x188);
    word4 = 0;
    enter(c, entry - 0x40, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, game::exe::fn::network::BSP_Session_SetSlotAiSkillLevel + 0x7A);  // SessionTransport_BroadcastExcept
at76CCBA:
    ecx = wordC;
    edi = word38;
    esi = word34;
    ebx = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 771630
// to be polished: plain form, because: plain form asked for
void enter_771630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MMultiPlayer_SetMuted;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word44 = esi;
    esi = memory<u32>(game::exe::var::users);
    word48 = edi;
    eax = entry - 0x40;
    word4C = eax;
    edi = ecx;
    word50 = 0xFCu;
    ecx = esi;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x33);  // XenonSystemManager_GetActiveUserSlot
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::network::fn_A4D482, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x39);
    if (eax != 0) goto at7716C7;
    if (word40 != eax) goto at7716D5;
    ecx = entry - 0x40;
    word4C = ecx;
    word50 = 0xFBu;
    ecx = esi;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x54);  // XenonSystemManager_GetActiveUserSlot
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::network::fn_A4D482, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x5A);
    if (eax != 0) goto at7716C7;
    if (word40 == eax) goto at7716B8;
    word4C = eax;
    edx = entry - 0x40;
    word50 = edx;
    word54 = 1;
    eax = entry + 4;
    word58 = eax;
    ecx = esi;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x78);  // XenonSystemManager_GetActiveUserSlot
    word5C = eax;
    enter(c, entry - 0x5C, game::exe::fn::network::fn_A4D47C, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x7E);
    if (eax != 0) goto at7716BF;
    if (word40 != eax) goto at7716D5;
at7716B8:
    part<u8>(arg3, 0) = u8(1);
    goto at7716D5;
at7716BF:
    word4C = eax;
    word50 = game::exe::var::text::MMultiPlayer_SetMuted_XUserAreUsersFrien;  // "MMultiPlayer::SetMuted(), XUserAreUsersFriends return: %d"
    goto at7716CD;
at7716C7:
    word4C = eax;
    word50 = game::exe::var::text::MMultiPlayer_SetMuted_XUserCheckPrivileg;  // "MMultiPlayer::SetMuted(), XUserCheckPrivilege return: %d"
at7716CD:
    enter(c, entry - 0x50, game::exe::fn::planes::complain, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0xA2);
at7716D5:
    if (memory<u32>(edi + 0xF4) != 2) goto at771731;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0xB5);  // XenonSystemManager_GetActiveXuid
    ecx = arg1;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    eax = arg2;
    if (!zero) goto at7716F5;
    if (edx == eax) goto at771739;
at7716F5:
    edx = arg3;
    word4C = edx;
    word50 = eax;
    word54 = ecx;
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0xD3);  // XenonSystemManager_GetActiveXuid
    word58 = edx;
    word5C = eax;
    ecx = entry - 0x3C;
    enter(c, entry - 0x5C, game::exe::fn::sound::BSP_SessionMessage40_BuildMuteRemoteVoice, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0xDE);  // SessionMessage40_BuildMuteRemoteVoice
    word4C = eax;
    ecx = edi;
    word4 = 0;
    enter(c, entry - 0x4C, game::exe::fn::planes::sendBySecondWay, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0xEE);  // Session_SendMessageToSecondaryFirstPeer
    edi = word48;
    esi = word44;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
at771731:
    eax = arg2;
    ecx = arg1;
at771739:
    word4C = ebx;
    setLow(ebx, part<u8>(arg3, 0));
    word50 = eax;
    word54 = ecx;
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x117);  // XenonSystemManager_GetActiveXuid
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    word58 = edx;
    ecx = edi + 0x190;
    word5C = eax;
    if (zero) goto at77175A;
    enter(c, entry - 0x5C, game::exe::fn::sound::BSP_VoiceMuteTable_SetMuted, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x128);  // VoiceMuteTable_SetMuted
    goto at77175F;
at77175A:
    enter(c, entry - 0x5C, game::exe::fn::sound::BSP_VoiceMuteTable_ClearMuted, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x12F);  // VoiceMuteTable_ClearMuted
at77175F:
    ecx = arg2;
    edx = arg1;
    eax = u8(ebx);
    word50 = eax;
    word54 = ecx;
    word58 = edx;
    ecx = esi;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x144);  // XenonSystemManager_GetActiveXuid
    word5C = edx;
    word60 = eax;
    word64 = game::exe::var::text::SetLocal_VOICE_MUTE_llx_llx_d;  // "__SetLocal_VOICE__  MUTE(%llx, %llx) %d"
    enter(c, entry - 0x64, game::exe::fn::planes::complain, game::exe::fn::network::BSP_MMultiPlayer_SetMuted + 0x150);
    ecx = wordC;
    ebx = word4C;
    edi = word48;
    esi = word44;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_Session_SetSlotAiSkillLevel), "auto_network", "Session_SetSlotAiSkillLevel", enter_76CC40},
    {s32(game::exe::fn::network::BSP_MMultiPlayer_SetMuted), "auto_network", "MMultiPlayer_SetMuted", enter_771630},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0076CC40 = &::game::xnetwork76cc40t::enter_76CC40; extern "C" void k3_0076CC40(x32::Cpu& c) { k3a_0076CC40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00771630 = &::game::xnetwork76cc40t::enter_771630; extern "C" void k3_00771630(x32::Cpu& c) { k3a_00771630(c); }   // K3 direct target (batch 6: adapter of this module)
