// xscene4d7970t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4d7970t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene4d7970t {
namespace {
// 4D7970
// to be polished: plain form, because: plain form asked for
void enter_4D7970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Game_EndScene;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word2C = ebx;
    word30 = esi;
    word34 = game::exe::var::text::GGame_EndScene;  // "GGame::EndScene()"
    esi = ecx;
    enter(c, entry - 0x34, game::exe::fn::planes::complain, game::exe::fn::units::endScene + 0x26);
    ebx = arg1;
    { const u8 left = memory<u8>(esi + 0x1EE2), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x1EE1) = u8(u8(ebx));
    if (!zero) goto at4D7A4E;
    ecx = memory<u32>(esi + 0x21A0);
    word34 = ebx;
    enter(c, entry - 0x34, game::exe::fn::other::debrief_bringup_00920a20, game::exe::fn::units::endScene + 0x4C);  // debrief_bringup_00920a20
    if (u8(ebx) != 0) goto at4D7A16;
    eax = memory<u32>(esi + 0x21A0);
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x6B4);
    word34 = edi;
    edi = memory<u32>(eax + 0x1424);
    edi = edi * 0x284u;
    eax = edi + eax + 4;
    word38 = eax;
    edx += 0x2198u;
    word3C = edx;
    enter(c, entry - 0x3C, game::exe::fn::script::BSP_MissionProgress_CommitMissionRecord, game::exe::fn::units::endScene + 0x80);  // MissionProgress_CommitMissionRecord
    { const u32 left = memory<u32>(esi + 0x1FE4), right = 0, result = u32(left - right); zero = result == 0; }
    edi = word34;
    if (zero) goto at4D7A3C;
    if (memory<u8>(esi + 0x218C) != u8(ebx)) goto at4D7A3C;
    if (memory<u32>(esi + 0x624) != 0) goto at4D7A3C;
    word34 = 0;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::script::BSP_Game_AdjustMissionStartCounters, game::exe::fn::units::endScene + 0xA4);  // Game_AdjustMissionStartCounters
    goto at4D7A3C;
at4D7A16:
    word34 = game::exe::fn::session::nothingToDo;
    word38 = 0;
    ecx = esi + 0x650;
    enter(c, entry - 0x38, game::exe::fn::playerProfile::saveThenCall, game::exe::fn::units::endScene + 0xB8);  // PlayerProfile_SaveThenCall
    if (memory<u32>(esi + 0x1FE4) != 0) goto at4D7A3C;
    ecx = memory<u32>(esi + 0x21A0);
    enter(c, entry - 0x30, game::exe::fn::missionPlayerRecords::reset, game::exe::fn::units::endScene + 0xCC);  // MissionPlayerRecords_Reset
at4D7A3C:
    ecx = memory<u32>(game::exe::var::data::data_E1AED4);
    enter(c, entry - 0x30, game::exe::fn::script::BSP_MetricsSystem_ReportMissionEnd, game::exe::fn::units::endScene + 0xD7);  // MetricsSystem_ReportMissionEnd
    memory<u8>(esi + 0x1EE2) = u8(1);
at4D7A4E:
    eax = memory<u32>(esi + 0x5D4);
    if (eax == 0xDu) goto at4D7A62;
    if (eax != 0xFu) goto at4D7AF1;
at4D7A62:
    eax = memory<u32>(esi + 0x1FE4);
    if (eax != 1) goto at4D7A90;
    if (u8(ebx) != 0) goto at4D7A90;
    word34 = eax;
    ecx = esi + 0x1EF0;
    enter(c, entry - 0x34, game::exe::fn::network::BSP_Session_BroadcastEndScene, game::exe::fn::units::endScene + 0x10D);  // Session_BroadcastEndScene
    esi = word30;
    ebx = word2C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at4D7A90:
    if (eax != 2) goto at4D7AD9;
    if (u8(ebx) == 0) goto at4D7AD9;
    word34 = 0x13u;
    ecx = entry - 0x28;
    enter(c, entry - 0x34, game::exe::fn::message::construct, game::exe::fn::units::endScene + 0x134);  // SessionMessage_ConstructBase
    word24 = 1;
    word28 = game::exe::var::rdata::rdata_CE74DC;
    part<u8>(word10, 0) = u8(0);
    ecx = entry - 0x28;
    word34 = ecx;
    ecx = esi + 0x1EF0;
    word4 = 0;
    enter(c, entry - 0x34, game::exe::fn::planes::sendBySecondWay, game::exe::fn::units::endScene + 0x161);  // Session_SendMessageToSecondaryFirstPeer
    word4 = 0xFFFFFFFFu;
at4D7AD9:
    edx = entry + 4;
    word34 = edx;
    ecx = esi + 0x5D8;
    arg1 = 0x10u;
    enter(c, entry - 0x34, game::exe::fn::mission::addState, game::exe::fn::units::endScene + 0x181);  // Game_EnqueueStateRequest
at4D7AF1:
    ecx = wordC;
    esi = word30;
    ebx = word2C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 6881F0
// to be polished: plain form, because: plain form asked for
void enter_6881F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    wordC = ebx;
    word10 = esi;
    ebx = ecx;
    esi = ebx + 0x58;
    word14 = edi;
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at688208;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::popNetworkScreen + 0x18);  // LIBCRT_unmatched_00bf6713
at688208:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word4 = edi;
    if (!carry && !zero) goto at688219;
    if (eax >= memory<u32>(esi + 4)) goto at68821E;
at688219:
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::popNetworkScreen + 0x2E);  // LIBCRT_unmatched_00bf6713
at68821E:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at68822B;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::popNetworkScreen + 0x3B);  // LIBCRT_unmatched_00bf6713
at68822B:
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_E08CD8);
    word18 = ecx;
    word1C = game::exe::var::text::GVMultiMenu_PopRequestInterface_req_s;  // "GVMultiMenu::PopRequestInterface() req:%s"
    enter(c, entry - 0x1C, game::exe::fn::planes::complain, game::exe::fn::menu::popNetworkScreen + 0x4F);
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at68824F;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::popNetworkScreen + 0x5F);  // LIBCRT_unmatched_00bf6713
at68824F:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word4 = edi;
    if (!carry && !zero) goto at688260;
    if (eax >= memory<u32>(esi + 4)) goto at688265;
at688260:
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::popNetworkScreen + 0x75);  // LIBCRT_unmatched_00bf6713
at688265:
    edi += u32(-4);
    if (edi < memory<u32>(esi + 8)) goto at688272;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::popNetworkScreen + 0x82);  // LIBCRT_unmatched_00bf6713
at688272:
    edx = memory<u32>(edi);
    word18 = 0;
    word1C = edx;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::screen::open, game::exe::fn::menu::popNetworkScreen + 0x8E);  // FrontEndManager_PushInterfaceRequest
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at688297;
    ecx = memory<u32>(esi + 8);
    edx = ecx;
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at688297;
    ecx += u32(-4);
    memory<u32>(esi + 8) = ecx;
at688297:
    edi = word14;
    esi = word10;
    ebx = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::units::endScene), "auto_scene", "Game_EndScene", enter_4D7970},
    {s32(game::exe::fn::menu::popNetworkScreen), "auto_scene", "MultiMenu_PopRequestInterface", enter_6881F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004D7970 = &::game::xscene4d7970t::enter_4D7970; extern "C" void k3_004D7970(x32::Cpu& c) { k3a_004D7970(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006881F0 = &::game::xscene4d7970t::enter_6881F0; extern "C" void k3_006881F0(x32::Cpu& c) { k3a_006881F0(c); }   // K3 direct target (batch 6: adapter of this module)
