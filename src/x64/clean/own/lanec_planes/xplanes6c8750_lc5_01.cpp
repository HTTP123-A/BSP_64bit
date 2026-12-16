// xplanes6c8750_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes6c8750_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xplanes6c8750_lc5 {
namespace {
// 6C8750
// to be polished: plain form, because: plain form asked for
void enter_6C8750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = ecx;
    word8 = ebx;
    wordC = ebp;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg1;
    ebp = edx;
    word4 = ebp;
    ebx = ecx;
    arg2 = esi;
    eax = edi;
    goto at6C8770;
at6C8770:
    if (esi == arg4) goto at6C8782;
    ecx = memory<u32>(esi + 8);
    if (ecx == memory<u32>(ebp)) goto at6C8782;
    esi = memory<u32>(esi);
    goto at6C8770;
at6C8782:
    if (edi == eax) goto at6C878B;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::other::STL_ListIter_Remove_006c8750 + 0x3B);  // LIBCRT_unmatched_00bf6713
at6C878B:
    if (edi == 0) goto at6C8795;
    if (edi == arg3) goto at6C879A;
at6C8795:
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::other::STL_ListIter_Remove_006c8750 + 0x4A);  // LIBCRT_unmatched_00bf6713
at6C879A:
    if (esi != arg4) goto at6C87AF;
    memory<u32>(ebx) = edi;
    edi = word14;
    memory<u32>(ebx + 4) = esi;
    esi = word10;
    ebp = wordC;
    eax = ebx;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
at6C87AF:
    { const u32 result = u32(edi); zero = result == 0; }
    arg2 = esi;
    if (!zero) goto at6C87BC;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::other::STL_ListIter_Remove_006c8750 + 0x6C);  // LIBCRT_unmatched_00bf6713
at6C87BC:
    if (esi != memory<u32>(edi + 4)) goto at6C87CA;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::other::STL_ListIter_Remove_006c8750 + 0x76);  // LIBCRT_unmatched_00bf6713
    ebp = word4;
at6C87CA:
    ecx = arg4;
    eax = memory<u32>(esi);
    part<u8>(arg1, 0) = u8(0);
    edx = arg1;
    word18 = edx;
    edx = arg3;
    word1C = esi;
    word20 = edi;
    word24 = ecx;
    word28 = edx;
    word2C = eax;
    word30 = edi;
    edx = ebp;
    ecx = ebx;
    enter(c, entry - 0x30, game::exe::fn::other::STL_ListIter_RemoveCopy_006c6f90, game::exe::fn::other::STL_ListIter_Remove_006c8750 + 0x9D);  // STL_ListIter_RemoveCopy_006c6f90
    edi = word14;
    esi = word10;
    ebp = wordC;
    eax = ebx;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
}

// 6D0050
// to be polished: plain form, because: plain form asked for
void enter_6D0050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    wordC = edi;
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = ecx;
    if (zero) goto at6D009A;
    if (u8(ebx) == 0) goto at6D008D;
    eax = memory<u32>(esi + 0xB8);
    if (eax == 0) goto at6D0076;
    eax += 0x1188u;
    goto at6D0078;
at6D0076:
    eax = 0;
at6D0078:
    word10 = eax;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::planes::placeOnDeck, game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage + 0x30);  // Plane_PlaceOnLaunchSpotLocked
    esi += 0x44u;
    word10 = edi;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::planes::BSP_ElevatorPlatform_GoUpWithPlane, game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage + 0x3B);  // ElevatorPlatform_GoUpWithPlane
    goto at6D00AF;
at6D008D:
    esi += 0x44u;
    word10 = edi;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::planes::BSP_ElevatorPlatform_TakePlaneDown, game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage + 0x48);  // ElevatorPlatform_TakePlaneDown
    goto at6D00AF;
at6D009A:
    esi += 0x44u;
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at6D00AA;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_ElevatorPlatform_SendEmptyUp, game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage + 0x58);  // ElevatorPlatform_SendEmptyUp
    goto at6D00AF;
at6D00AA:
    enter(c, entry - 0xC, game::exe::fn::other::BSP_ElevatorPlatform_SendEmptyDown, game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage + 0x5F);  // ElevatorPlatform_SendEmptyDown
at6D00AF:
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) != 2) goto at6D00CD;
    fpu.push(part<float>(arg3, 0));
    word10 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    word14 = ebx;
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_ElevatorPlatform_StartTravel, game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage + 0x7D);  // ElevatorPlatform_StartTravel
at6D00CD:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::STL_ListIter_Remove_006c8750), "lanec_planes", "STL_ListIter_Remove", enter_6C8750},
    {s32(game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage), "lanec_planes", "MotherShipSite_HandleElevatorMessage", enter_6D0050},
};
const bool installed = install(rows);
}  // namespace
}
