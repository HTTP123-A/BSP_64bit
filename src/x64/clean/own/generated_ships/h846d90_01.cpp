// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h846d90_calls.h"
#include "../auto/plain_support.h"

namespace game::h846d90 {
namespace {
// 846D90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_846D90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::launchSlot;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word40 = ebx;
    word44 = ebp;
    word48 = esi;
    word4C = edi;
    edi = ecx;
    eax = memory<u32>(edi + 0x794);
    { const u32 result = u32(eax); zero = result == 0; }
    word3C = edi;
    if (zero) goto at846DDB;
    ecx = memory<u32>(edi + 0x798);
    ecx -= eax;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (arg2 < eax) goto at846DE0;
at846DDB:
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0x50);  // LIBCRT_unmatched_00bf6713
at846DE0:
    ebx = arg2;
    ebp = memory<u32>(edi + 0x774);
    ebx = ebx * 0x4Cu;
    ebx += memory<u32>(edi + 0x794);
    edi += 0x770u;
    esi = 0;
    if (ebp <= memory<u32>(edi + 8)) goto at846E05;
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0x75);  // LIBCRT_unmatched_00bf6713
at846E05:
    eax = memory<u32>(edi + 8);
    { const u32 left = memory<u32>(edi + 4), right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    word38 = eax;
    if (carry || zero) goto at846E16;
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0x86);  // LIBCRT_unmatched_00bf6713
at846E16:
    if (edi == edi) goto at846E1F;
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0x8F);  // LIBCRT_unmatched_00bf6713
at846E1F:
    if (ebp == word38) goto at846E54;
    if (ebp < memory<u32>(edi + 8)) goto at846E2F;
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0x9F);  // LIBCRT_unmatched_00bf6713
at846E2F:
    eax = memory<u32>(ebp + 4);
    if (eax != memory<u32>(ebx + 8)) goto at846E43;
    if (ebp < memory<u32>(edi + 8)) goto at846E41;
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0xB1);  // LIBCRT_unmatched_00bf6713
at846E41:
    esi = ebp;
at846E43:
    if (ebp < memory<u32>(edi + 8)) goto at846E4D;
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0xBD);  // LIBCRT_unmatched_00bf6713
at846E4D:
    ebp += 0x20u;
    if (esi == 0) goto at846E05;
at846E54:
    memory<u32>(ebx + 4) = 2;
    eax = memory<u32>(esi + 0x10);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = memory<u32>(esi + 0x1C);
    if (zero) goto at846E81;
    ecx = memory<u32>(esi + 0x14);
    ecx -= eax;
    eax = 0x92492493u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at846E86;
at846E81:
    enter(c, entry - 0x4C, game::exe::fn::crt::invalidParameter, game::exe::fn::shipyard::launchSlot + 0xF6);  // LIBCRT_unmatched_00bf6713
at846E86:
    edx = memory<u32>(esi + 0x10);
    ecx = edi * 8;
    ecx -= edi;
    word50 = 0xFFFFFFFFu;
    eax = edx + ecx * 4;
    word54 = 0;
    word58 = eax;
    ecx = ebx + 0x10;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, game::exe::fn::shipyard::launchSlot + 0x112);  // LegacySboString_AssignSubstring
    if (part<u8>(arg3, 0) == 0) goto at846EBE;
    eax = word3C;
    ecx = memory<u32>(eax + 0x7A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x2C);
    enter(c, entry - 0x4C, eax, game::exe::fn::shipyard::launchSlot + 0x12A);
    edi = eax;
    goto at846EC0;
at846EBE:
    edi = 0;
at846EC0:
    ecx = memory<u32>(ebx + 0x48);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = ebx + 0x34;
    if (zero) goto at846EE5;
    if (ecx == 0) goto at846ED5;
    edx = ebp;
    enter(c, entry - 0x4C, game::exe::fn::entity::watchEnds, game::exe::fn::shipyard::launchSlot + 0x145);  // Observer_UnregisterPair
at846ED5:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(ebp + 0x14) = edi;
    if (zero) goto at846EE5;
    edx = ebp;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::entity::watch, game::exe::fn::shipyard::launchSlot + 0x155);  // Observer_RegisterPair
at846EE5:
    eax = memory<u32>(esi + 0x10);
    if (eax != 0) goto at846EF0;
    ecx = 0;
    goto at846F08;
at846EF0:
    ecx = memory<u32>(esi + 0x14);
    ecx -= eax;
    eax = 0x92492493u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 4);
    ecx = edx;
    ecx = ecx >> 31;
    ecx += edx;
at846F08:
    eax = memory<u32>(esi + 0x1C);
    eax += 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    word50 = 0xA9u;
    ecx = entry - 0x34;
    memory<u32>(esi + 0x1C) = edx;
    enter(c, entry - 0x50, game::exe::fn::message::construct, game::exe::fn::shipyard::launchSlot + 0x193);  // SessionMessage_ConstructBase
    ecx = arg2;
    setLow(edx, part<u8>(arg3, 0));
    eax = 0;
    part<u16>(word1C, 0) = u16(u16(eax));
    part<u8>(word1C, 2) = u8(u8(eax));
    word30 = 1;
    part<u8>(word18, 0) = u8(u8(eax));
    word34 = game::exe::var::rdata::rdata_CF6500;
    word14 = ecx;
    part<u8>(word10, 0) = u8(u8(edx));
    esi = word3C;
    word4 = eax;
    eax = arg1;
    word50 = eax;
    ecx = entry - 0x34;
    word54 = ecx;
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::unit::sendToOthers, game::exe::fn::shipyard::launchSlot + 0x1DB);  // SessionOwner_BroadcastMessage
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    word34 = game::exe::vtable::Message;
    enter(c, entry - 0x4C, game::exe::fn::ships::BSP_Shipyard_FindFreeLiveHangar, game::exe::fn::shipyard::launchSlot + 0x1F2);  // Shipyard_FindFreeLiveHangar
    if (eax == 0) goto at846FB0;
    word50 = ebx;
    ecx = esi;
    enter(c, entry - 0x50, game::exe::fn::ships::BSP_Shipyard_CreateLaunchedUnit, game::exe::fn::shipyard::launchSlot + 0x1FE);  // Shipyard_CreateLaunchedUnit
    edx = memory<u32>(ebx + 8);
    eax = memory<u32>(edx + 0x70);
    word50 = eax;
    ecx = esi;
    enter(c, entry - 0x50, game::exe::fn::ships::BSP_Shipyard_CountAvailableOfClass, game::exe::fn::shipyard::launchSlot + 0x20C);  // Shipyard_CountAvailableOfClass
    ecx = memory<u32>(ebx + 8);
    edx = memory<u32>(ecx + 0x70);
    ecx = memory<u32>(game::exe::var::missionEvents);
    word50 = eax;
    word54 = edx;
    word58 = esi;
    enter(c, entry - 0x58, game::exe::fn::planes::warnOfStock, game::exe::fn::shipyard::launchSlot + 0x220);  // WarningManager_DispatchStockChannel
at846FB0:
    ecx = wordC;
    edi = word4C;
    esi = word48;
    ebp = word44;
    ebx = word40;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shipyard::launchSlot), "auto_ships", "Shipyard_LaunchSlot", enter_846D90},
};
const bool installed = install(rows);
}  // namespace
}
