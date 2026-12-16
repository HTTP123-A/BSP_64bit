// xshareda65530_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda65530_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xshareda65530_lc5 {
namespace {
// A697F0
// to be polished: plain form, because: plain form asked for
void enter_A697F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word1C = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x74);
    word18 = edx;
    edx = memory<u32>(esi + 8);
    edx -= memory<u32>(esi + 0x20);
    word20 = edi;
    word24 = ecx;
    word8 = eax;
    word28 = edx;
    eax = entry - 0x18;
    word2C = eax;
    edx = game::exe::fn::other::f_parser;
    ecx = esi;
    word14 = 0;
    wordC = 0;
    enter(c, entry - 0x2C, game::exe::fn::script::luaD_pcall, game::exe::fn::script::luaD_protectedparser + 0x3C);  // luaD_pcall
    ecx = wordC;
    edx = word14;
    word24 = 0;
    word28 = ecx;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x28, game::exe::fn::script::luaM_realloc, game::exe::fn::script::luaD_protectedparser + 0x4E);  // luaM_realloc_
    eax = edi;
    edi = word20;
    esi = word1C;
    ebp = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::luaD_protectedparser), "lanec_script", "luaD_protectedparser", enter_A697F0},
};
const bool installed = install(rows);
}  // namespace
}
