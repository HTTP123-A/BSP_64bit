// xnetworka39500o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka39500o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka39500o {
namespace {
// A39500
// to be polished: plain form, because: plain form asked for
void enter_A39500(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x858);
    if (eax == 0xFFFFFFFFu) goto atA39532;
    ecx = memory<u32>(game::exe::var::data::data_F8ABDC);
    word8 = 0;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::network::BSP_NetworkConsoleSend_ResetForSocket, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets + 0x1C);  // NetworkConsoleSend_ResetForSocket
    eax = memory<u32>(esi + 0x858);
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::net::close_socketsCall, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets + 0x28);  // XSocketClose
    memory<u32>(esi + 0x858) = 0xFFFFFFFFu;
atA39532:
    eax = memory<u32>(esi + 0x85C);
    if (eax == 0xFFFFFFFFu) goto atA3954D;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::net::close_socketsCall, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets + 0x43);  // XSocketClose
    memory<u32>(esi + 0x85C) = 0xFFFFFFFFu;
atA3954D:
    esi = word4;
    c.esp = entry + 4; return;
}

// A3A8F0
// to be polished: plain form, because: plain form asked for
void enter_A3A8F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = ecx;
    eax = arg1;
    fpu.push(part<float>(arg4, 0));
    fpu.push(part<float>(arg3, 0));
    word8 = ebx;
    wordC = ebp;
    word10 = esi;
    esi = ecx;
    ecx = arg2;
    word14 = edi;
    memory<u8>(eax) = u8(0);
    word4 = esi;
    memory<u8>(ecx) = u8(0);
    ebp = 0;
    edi = esi + 0x74;
atA3A916:
    edx = memory<u32>(edi);
    setLow(ecx, (ebp == 2) ? 1 : 0);
    setLow(ecx, u8(ecx) | memory<u8>(esi + 0x18));
    if (edx != memory<u32>(edi + 0xC)) goto atA3A9B1;
    if (edx == 0) goto atA3AA08;
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    setLow(ebx, 1);
    if (!zero) goto atA3A956;
    edx = memory<u32>(edx + 0x828);
    eax = memory<u32>(edi - 0x18);
    if (edx >= eax) goto atA3A94D;
    edx = arg2;
    memory<u8>(edx) = u8(u8(ebx));
    goto atA3A956;
atA3A94D:
    eax += 0x18u;
    if (edx <= eax) goto atA3A956;
    setLow(ebx, 0);
atA3A956:
    eax = memory<u32>(edi);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x24));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    if (carry) goto atA3A965;
    if (u8(ebx) != 0) goto atA3A975;
atA3A965:
    if (u8(ecx) != 0) goto atA3A975;
    edx = arg2;
    if (memory<u8>(edx) == u8(ecx)) goto atA3AA08;
atA3A975:
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    fpu[1] = fpu[0]; fpu.drop();
    eax = memory<u32>(esi + ebp * 4 + 0x74);
     fpu.drop();
    if (!zero) goto atA3A98A;
    ecx = arg2;
    if (memory<u8>(ecx) == 0) goto atA3A99E;
atA3A98A:
    edx = arg1;
    ecx = 0;
    memory<u32>(esi + ebp * 4 + 0x74) = ecx;
    memory<u32>(esi + ebp * 4 + 0x80) = ecx;
    memory<u8>(edx) = u8(1);
atA3A99E:
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    edi = word14;
    esi = word10;
    ebp = wordC;
    memory<u32>(eax + 0x24) = x0.u[0];
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
atA3A9B1:
    { const u32 result = u32(edx); zero = result == 0; }
    arg4 = 0;
    if (zero) goto atA3AA08;
atA3A9BD:
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    setLow(ebx, 1);
    if (!zero) goto atA3A9E5;
    eax = memory<u32>(edx + 0x828);
    esi = memory<u32>(edi - 0x18);
    if (eax >= esi) goto atA3A9D8;
    eax = arg2;
    memory<u8>(eax) = u8(u8(ebx));
    goto atA3A9E1;
atA3A9D8:
    esi += 0x18u;
    if (eax <= esi) goto atA3A9E1;
    setLow(ebx, 0);
atA3A9E1:
    esi = word4;
atA3A9E5:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 0x24));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); } fpu.drop();
    if (carry) goto atA3A9F2;
    if (u8(ebx) != 0) goto atA3AA25;
atA3A9F2:
    if (u8(ecx) != 0) goto atA3AA25;
    eax = arg2;
    if (memory<u8>(eax) != u8(ecx)) goto atA3AA25;
    arg4 = edx;
    edx = memory<u32>(edx);
    if (edx != 0) goto atA3A9BD;
atA3AA08:
    ebp += 1;
    edi += 4;
    if (s32(ebp) < 3) goto atA3A916;
    edi = word14;
    fpu[1] = fpu[0]; fpu.drop();
    esi = word10;
     fpu.drop();
    ebp = wordC;
    eax = 0;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
atA3AA25:
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
    memory<u32>(edx + 0x24) = x0.u[0];
     fpu.drop();
    if (edx != memory<u32>(esi + ebp * 4 + 0x74)) goto atA3AA42;
    eax = memory<u32>(edx);
    memory<u32>(esi + ebp * 4 + 0x74) = eax;
    goto atA3AA56;
atA3AA42:
    if (edx != memory<u32>(esi + ebp * 4 + 0x80)) goto atA3AA56;
    eax = arg4;
    memory<u32>(esi + ebp * 4 + 0x80) = eax;
atA3AA56:
    eax = arg4;
    if (eax == 0) goto atA3AA62;
    edi = memory<u32>(edx);
    memory<u32>(eax) = edi;
atA3AA62:
    eax = arg2;
    if (memory<u8>(eax) != 0) goto atA3AA9B;
    if (u8(ecx) != 0) goto atA3AA9B;
    if (memory<u32>(esi + ebp * 4 + 0x74) != edx) goto atA3AA7B;
    ecx = memory<u32>(edx);
    memory<u32>(esi + ebp * 4 + 0x74) = ecx;
atA3AA7B:
    eax = memory<u32>(esi + ebp * 4 + 0x80);
    memory<u32>(eax) = edx;
    edi = word14;
    memory<u32>(esi + ebp * 4 + 0x80) = edx;
    esi = word10;
    ebp = wordC;
    memory<u32>(edx) = 0;
    eax = edx;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
atA3AA9B:
    ecx = arg1;
    edi = word14;
    esi = word10;
    ebp = wordC;
    memory<u8>(ecx) = u8(1);
    eax = edx;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_cNetworkConsole_CloseSockets), "auto_network", "cNetworkConsole_CloseSockets", enter_A39500},
    {s32(game::exe::fn::network::BSP_NetworkConsoleChannel_SelectSendPacket), "auto_network", "NetworkConsoleChannel_SelectSendPacket", enter_A3A8F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3A8F0 = &::game::xnetworka39500o::enter_A3A8F0; extern "C" void k3_00A3A8F0(x32::Cpu& c) { k3a_00A3A8F0(c); }   // K3 direct target (batch 6: adapter of this module)
