// xsharedae7a80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedae7a80_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedae7a80 {
namespace {
// AE7A80
// to be polished: plain form, because: argument nobody takes at AE7AA8
void enter_AE7A80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::shared::fn_AE78B0, game::exe::fn::shared::fn_AE7A80 + 0x33);
    esi -= ebx;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    eax += eax;
    ecx = eax;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// AECF10
void function_AECF10(u32, u32, u32) {

}

// AECF20
void function_AECF20(u32) {

}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_AE7A80), "lanec_shared", "sub_AE7A80", enter_AE7A80},
    {EXE_ROW(fn::shared::function_AECF10), "lanec_shared", "function_AECF10", GAME_STDCALL(function_AECF10)},
    {EXE_ROW(fn::shared::function_AECF20), "lanec_shared", "function_AECF20", GAME_STDCALL(function_AECF20)},
};
const bool installed = install(rows);
}  // namespace
}
