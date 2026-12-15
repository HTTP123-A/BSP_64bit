// xsharedcc9d50_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc9d50_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc9d50_lc4 {
namespace {
// CC9D50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9D50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0xCD9DD0u;
    enter(c, entry - 4, 0xBF6FF5u, 0xCC9D5Au);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CC9D60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC9D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC67A9Eu;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ebx;
    word14 = 5;
    word18 = 0xCE8324u;  // "North"
    ecx = 0xE08278u;
    enter(c, entry - 0x18, 0x408720u, 0xCC9D87u);  // CharacterString_AssignCounted
    ebx = 0;
    word14 = 4;
    word18 = 0xCE831Cu;  // "East"
    ecx = 0xE08294u;
    word4 = ebx;
    memory<u32>(0xE082ACu) = 0xFu;
    memory<u32>(0xE082A8u) = ebx;
    memory<u8>(0xE08298u) = u8(u8(ebx));
    enter(c, entry - 0x18, 0x408720u, 0xCC9DB4u);  // CharacterString_AssignCounted
    word14 = 5;
    word18 = 0xCE8314u;  // "South"
    ecx = 0xE082B0u;
    part<u8>(word4, 0) = u8(1);
    memory<u32>(0xE082C8u) = 0xFu;
    memory<u32>(0xE082C4u) = ebx;
    memory<u8>(0xE082B4u) = u8(u8(ebx));
    enter(c, entry - 0x18, 0x408720u, 0xCC9DE0u);  // CharacterString_AssignCounted
    word14 = 4;
    word18 = 0xCE830Cu;  // "West"
    ecx = 0xE082CCu;
    part<u8>(word4, 0) = u8(2);
    memory<u32>(0xE082E4u) = 0xFu;
    memory<u32>(0xE082E0u) = ebx;
    memory<u8>(0xE082D0u) = u8(u8(ebx));
    enter(c, entry - 0x18, 0x408720u, 0xCC9E0Cu);  // CharacterString_AssignCounted
    word14 = 0xCD9E60u;
    enter(c, entry - 0x14, 0xBF6FF5u, 0xCC9E16u);
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word10;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xCC9D50, "lanec_shared", "sub_CC9D50", enter_CC9D50},
    {0xCC9D60, "lanec_shared", "sub_CC9D60", enter_CC9D60},
};
const bool installed = install(rows);
}  // namespace
}
