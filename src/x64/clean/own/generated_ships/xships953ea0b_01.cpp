// xships953ea0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships953ea0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships953ea0b {
namespace {
// 9540D0
// to be polished: plain form, because: plain form asked for
void enter_9540D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    wordC = esi;
    word10 = edi;
    eax = entry - 8;
    word14 = eax;
    word18 = game::exe::var::categories::torpedoes;
    edi = ecx;
    enter(c, entry - 0x18, game::exe::fn::gunGroups::first, game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA + 0x16);  // device_list_first_00952080
    esi = word4;
    if (esi == 0) goto at954160;
    word14 = ebx;
    ebx = arg1;
at9540F3:
    if (memory<u32>(ebx + 0x2C) != 1) goto at954116;
    if (esi == 0) goto at954102;
    ecx = memory<u32>(esi + 8);
    goto at954104;
at954102:
    ecx = 0;
at954104:
    eax = memory<u32>(ebx + 0x28);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x154);
    word18 = eax;
    word1C = 0;
    enter(c, entry - 0x1C, edx, game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA + 0x44);
    goto at954146;
at954116:
    if (esi == 0) goto at95411F;
    ecx = memory<u32>(esi + 8);
    goto at954121;
at95411F:
    ecx = 0;
at954121:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x154);
    word18 = 8;
    word1C = 0;
    enter(c, entry - 0x1C, edx, game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA + 0x5F);
    if (esi == 0) goto at954138;
    ecx = memory<u32>(esi + 8);
    goto at95413A;
at954138:
    ecx = 0;
at95413A:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x1E8);
    word18 = 0;
    enter(c, entry - 0x18, edx, game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA + 0x76);
at954146:
    eax = entry - 8;
    word18 = eax;
    word1C = game::exe::var::categories::torpedoes;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::gunGroups::next, game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA + 0x87);  // device_list_next_009520e0
    esi = word4;
    if (esi != 0) goto at9540F3;
    ebx = word14;
at954160:
    edi = word10;
    esi = wordC;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Unit_AssignRoleOwnerCollectionA), "auto_ships", "Unit_AssignRoleOwnerCollectionA", enter_9540D0},
};
const bool installed = install(rows);
}  // namespace
}
