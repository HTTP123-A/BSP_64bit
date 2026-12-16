// xmission8db950_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission8db950_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xmission8db950_lc5 {
namespace {
// 8DB950
// to be polished: plain form, because: plain form asked for
void enter_8DB950(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    ebx = arg4;
    word8 = esi;
    esi = arg5;
    wordC = edi;
    edi = arg3;
at8DB960:
    eax = arg1;
    if (eax == 0) goto at8DB96C;
    if (eax == edi) goto at8DB971;
at8DB96C:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::fn_8DB950 + 0x21);  // LIBCRT_unmatched_00bf6713
at8DB971:
    if (arg2 == ebx) goto at8DB985;
    memory<u32>(esi) += 1;
    ecx = entry + 4;
    enter(c, entry - 0xC, game::exe::fn::other::fn_8DA530, game::exe::fn::mission::fn_8DB950 + 0x33);
    goto at8DB960;
at8DB985:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::mission::fn_8DB950), "lanec_mission", "sub_8DB950", enter_8DB950},
};
const bool installed = install(rows);
}  // namespace
}
