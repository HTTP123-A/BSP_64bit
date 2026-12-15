// xscript6ee0d0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6ee0d0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript6ee0d0o {
namespace {
// 6EE0D0
// to be polished: plain form, because: plain form asked for
void enter_6EE0D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC83008u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    eax = arg1;
    word14 = esi;
    esi = ecx;
    word18 = eax;
    word10 = esi;
    enter(c, entry - 0x18, 0x884EF0u, 0x6EE0F7u);  // lua_key_copy_00884ef0
    ecx = arg2;
    word18 = ecx;
    ecx = esi + 0x10;
    word4 = 0;
    enter(c, entry - 0x18, 0x886DA0u, 0x6EE10Cu);  // variant_copy_construct_00886da0
    ecx = wordC;
    eax = esi;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x6EE0D0, "auto_script", "LuaVariantPair_Construct", enter_6EE0D0},
};
const bool installed = install(rows);
}  // namespace
}
