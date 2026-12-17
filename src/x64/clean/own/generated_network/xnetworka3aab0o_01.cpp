// xnetworka3aab0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3aab0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3aab0o {
namespace {
// A3AAB0
// to be polished: plain form, because: plain form asked for
void enter_A3AAB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    if (memory<u8>(esi + 0x29) != 0) goto atA3AAF0;
    edx = memory<u32>(esi + 0x48);
    word8 = ebx;
    ebx = 0;
    if (edx == 0) goto atA3AAE8;
    wordC = edi;
    edi = memory<u32>(esi + 0x30);
atA3AAC7:
    eax = memory<u32>(edx + 0x1C);
    if (eax <= edi) goto atA3AAE1;
    eax -= edi;
    if (eax > 0x18u) goto atA3AAE1;
    ecx = eax - 1;
    eax = 1;
    eax = eax << (ecx & 31);
    ebx |= eax;
atA3AAE1:
    edx = memory<u32>(edx);
    if (edx != 0) goto atA3AAC7;
    edi = wordC;
atA3AAE8:
    memory<u32>(esi + 0x40) = ebx;
    memory<u8>(esi + 0x29) = u8(1);
    ebx = word8;
atA3AAF0:
    ecx = memory<u32>(esi + 0x30);
    eax = memory<u32>(esi + 0x40);
    edx = arg1;
    memory<u8>(edx + 4) = u8(u8(ecx));
    ecx = ecx >> 4;
    setLow(ecx, u8(ecx) & 0x30u);
    memory<u8>(edx + 2) = u8(memory<u8>(edx + 2) | u8(ecx));
    eax &= 0xFFFFFFu;
    ecx = eax;
    ecx = ecx >> 16;
    memory<u8>(edx + 7) = u8(u8(ecx));
    ecx = eax;
    ecx = ecx >> 8;
    memory<u8>(edx + 6) = u8(u8(ecx));
    memory<u8>(edx + 5) = u8(u8(eax));
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_NetworkConsoleChannel_WriteAckHeader), "auto_network", "NetworkConsoleChannel_WriteAckHeader", enter_A3AAB0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3AAB0 = &::game::xnetworka3aab0o::enter_A3AAB0; extern "C" void k3_00A3AAB0(x32::Cpu& c) { k3a_00A3AAB0(c); }   // K3 direct target (batch 6: adapter of this module)
