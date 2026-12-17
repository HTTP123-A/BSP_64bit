// xnetworka3c3c0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3c3c0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3c3c0o {
namespace {
// A3C3C0
// to be polished: plain form, because: plain form asked for
void enter_A3C3C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC);
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    wordC = ebx;
    word10 = ebp;
    word14 = esi;
    esi = ecx;
    word18 = edi;
    edi = memory<u32>(esi + 0x148);
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = edi;
    if (zero) goto atA3C3E2;
    word1C = edi;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0x1E);
    memory<u32>(edi + 0x18) += 1;
atA3C3E2:
    eax = 0;
    if (memory<u32>(esi + 0x15C) <= eax) goto atA3C40A;
    ecx = esi + 0x160;
atA3C3F2:
    edx = arg1;
    if (memory<u32>(ecx) == edx) goto atA3C40E;
    eax += 1;
    ecx += 4;
    if (eax < memory<u32>(esi + 0x15C)) goto atA3C3F2;
    goto atA3C40E;
atA3C40A:
    edx = arg1;
atA3C40E:
    if (part<u8>(arg6, 0) == 0) goto atA3C521;
    ebx = memory<u32>(esi + 0x4B64);
    if (ebx == 0) goto atA3C457;
    ecx = 0;
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    if (carry || zero) goto atA3C457;
    eax = esi + 0x5338;
atA3C430:
    edi = memory<u16>(eax);
    edi = edi * 0x820u;
    edi = edi + esi + 0x2046EC;
    if (edi == 0) goto atA3C449;
    if (memory<u32>(edi + 4) == edx) goto atA3C474;
atA3C449:
    ecx += 1;
    eax += 2;
    if (ecx < ebx) goto atA3C430;
    edi = word4;
atA3C457:
    ebp |= 0xFFFFFFFFu;
    if (edi == 0) goto atA3C468;
    memory<u32>(edi + 0x18) += ebp;
    word1C = edi;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0xA8);
atA3C468:
    edi = word18;
    esi = word14;
    eax = ebp;
    ebp = word10;
    ebx = wordC;
    c.esp = entry + 0x1C; return;
atA3C474:
    ecx += 1;
    if (ecx >= ebx) goto atA3C497;
    eax = esi + ecx * 2 + 0x5336;
atA3C482:
    setWord(edx, memory<u16>(eax + 2));
    memory<u16>(eax) = u16(u16(edx));
    ecx += 1;
    eax += 2;
    if (ecx < memory<u32>(esi + 0x4B64)) goto atA3C482;
atA3C497:
    eax = arg3;
    ebp |= 0xFFFFFFFFu;
    memory<u32>(esi + 0x4B64) += ebp;
    if (eax == 0) goto atA3C4BF;
    ecx = memory<u32>(edi + 8);
    memory<u32>(eax) = ecx;
    edx = memory<u32>(edi + 0xC);
    memory<u32>(eax + 4) = edx;
    ecx = memory<u32>(edi + 0x10);
    memory<u32>(eax + 8) = ecx;
    edx = memory<u32>(edi + 0x14);
    memory<u32>(eax + 0xC) = edx;
atA3C4BF:
    eax = arg2;
    if (eax == 0) goto atA3C4D0;
    ecx = memory<u8>(edi + 0x22);
    ecx &= 0xFu;
    memory<u32>(eax) = ecx;
atA3C4D0:
    ebx = memory<u32>(edi + 0x18);
    eax = arg5;
    ebx -= 3;
    if (ebx > eax) ebx = eax;
    eax = arg4;
    if (eax == 0) goto atA3C4F5;
    word1C = ebx;
    edx = edi + 0x23;
    word20 = edx;
    word24 = eax;
    enter(c, entry - 0x24, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0x132);  // _memcpy
atA3C4F5:
    eax = memory<u32>(esi + 0x4003EC);
    memory<u32>(edi) = eax;
    eax = word4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x4003EC) = edi;
    if (zero) goto atA3C515;
    memory<u32>(eax + 0x18) += ebp;
    word1C = eax;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0x155);
atA3C515:
    edi = word18;
    esi = word14;
    ebp = word10;
    eax = ebx;
    ebx = wordC;
    c.esp = entry + 0x1C; return;
atA3C521:
    ebp = 0;
    ebx = esi + 0x19C;
atA3C530:
    if (memory<u8>(ebx) != 0) goto atA3C54B;
    word1C = edx;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::network::BSP_NetworkConsoleChannel_TakeQueuedPacket, game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0x17D);  // NetworkConsoleChannel_TakeQueuedPacket
    edi = eax;
    if (edi != 0) goto atA3C55E;
    edi = word4;
    edx = arg1;
atA3C54B:
    ebp += 1;
    ebx += 0x49Cu;
    if (ebp < 0x10u) goto atA3C530;
    goto atA3C457;
atA3C55E:
    eax = arg3;
    if (eax == 0) goto atA3C57D;
    ecx = memory<u32>(edi + 8);
    memory<u32>(eax) = ecx;
    edx = memory<u32>(edi + 0xC);
    memory<u32>(eax + 4) = edx;
    ecx = memory<u32>(edi + 0x10);
    memory<u32>(eax + 8) = ecx;
    edx = memory<u32>(edi + 0x14);
    memory<u32>(eax + 0xC) = edx;
atA3C57D:
    eax = arg2;
    if (eax == 0) goto atA3C58E;
    ecx = memory<u8>(edi + 0x22);
    ecx &= 0xFu;
    memory<u32>(eax) = ecx;
atA3C58E:
    ebx = memory<u32>(edi + 0x18);
    eax = arg5;
    ebx -= 8;
    if (ebx > eax) ebx = eax;
    eax = arg4;
    if (eax == 0) goto atA3C5B3;
    word1C = ebx;
    edx = edi + 0x28;
    word20 = edx;
    word24 = eax;
    enter(c, entry - 0x24, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0x1F0);  // _memcpy
atA3C5B3:
    eax = memory<u32>(esi + 0x4003EC);
    memory<u32>(edi) = eax;
    eax = word4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x4003EC) = edi;
    if (zero) goto atA3C5D4;
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    word1C = eax;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket + 0x214);
atA3C5D4:
    edi = word18;
    esi = word14;
    ebp = word10;
    eax = ebx;
    ebx = wordC;
    c.esp = entry + 0x1C; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket), "auto_network", "NetworkConsoleSend_ReceivePacket", enter_A3C3C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3C3C0 = &::game::xnetworka3c3c0o::enter_A3C3C0; extern "C" void k3_00A3C3C0(x32::Cpu& c) { k3a_00A3C3C0(c); }   // K3 direct target (batch 6: adapter of this module)
