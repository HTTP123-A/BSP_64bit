// xnetworka3ebd0t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3ebd0t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3ebd0t {
namespace {
// A3EBD0
// to be polished: plain form, because: plain form asked for
void enter_A3EBD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4);
    word90 = ebx;
    word94 = ebp;
    word98 = esi;
    ebx = 0;
    word9C = ebx;
    ebp = ecx;
    enter(c, entry - 0x9C, game::exe::fn::network::fn_A4D572, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio + 0x13);
    esi = eax;
    word9C = 0x80u;
    eax = entry - 0x80;
    wordA0 = eax;
    wordA4 = ebx;
    word8C = ebx;
    enter(c, entry - 0xA4, game::exe::fn::network::fn_A4D566, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio + 0x29);
    if (eax == 0) goto atA3EC01;
    part<u8>(word80, 0) = u8(u8(ebx));
atA3EC01:
    ecx = entry - 0x88;
    word9C = ecx;
    wordA0 = ebx;
    enter(c, entry - 0xA0, game::exe::fn::network::fn_A4D56C, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio + 0x3C);
    if (eax == 0) goto atA3EC18;
    word88 = ebx;
    word84 = ebx;
atA3EC18:
    if (part<u8>(arg1, 0) != u8(ebx)) goto atA3EC29;
    if (esi == ebx) goto atA3ECFB;
atA3EC29:
    if (esi != 2) goto atA3EC5B;
    edx = entry - 0x8C;
    word9C = edx;
    wordA0 = 0xFEu;
    wordA4 = ebx;
    enter(c, entry - 0xA4, game::exe::fn::network::fn_A4D482, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio + 0x6E);
    if (eax == 0) goto atA3EC46;
    word8C = ebx;
atA3EC46:
    eax = memory<u32>(ebp + 0x3B8);
    if (eax == ebx) goto atA3EC55;
    if (eax != 1) goto atA3EC5B;
atA3EC55:
    memory<u8>(ebp + 0x128) = u8(u8(ebx));
atA3EC5B:
    if (memory<u32>(ebp + 0x3B8) != ebx) goto atA3ECB2;
    setLow(eax, (memory<u32>(ebp + 0x8C) != ebx) ? 1 : 0);
    setLow(ecx, (esi != ebx) ? 1 : 0);
    if (u8(ecx) != u8(eax)) goto atA3ECA9;
    ecx = ebp + 0x90;
    eax = entry - 0x80;
atA3EC80:
    setLow(edx, memory<u8>(eax));
    { const u8 left = u8(edx), right = memory<u8>(ecx), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA3ECA0;
    if (u8(edx) == u8(ebx)) goto atA3EC9C;
    setLow(edx, memory<u8>(eax + 1));
    { const u8 left = u8(edx), right = memory<u8>(ecx + 1), result = u8(left - right); carry = left < right; zero = result == 0; }
    if (!zero) goto atA3ECA0;
    eax += 2;
    ecx += 2;
    if (u8(edx) != u8(ebx)) goto atA3EC80;
atA3EC9C:
    eax = 0;
    goto atA3ECA5;
atA3ECA0:
    { const u64 left = eax, right = u64(eax) + u32(carry); const u32 result = u32(left - right); const int64_t exact = int64_t(s32(left)) - s32(eax) - int(carry); eax = result; carry = left < right; }
    eax = eax - 0xFFFFFFFFu - u32(carry);
atA3ECA5:
    if (eax == ebx) goto atA3ECC1;
atA3ECA9:
    ecx = ebp;
    enter(c, entry - 0x98, game::exe::fn::network::BSP_XLiveManager_RestartSignin_Provisional, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio + 0xE0);  // XLiveManager_RestartSignin_Provisional
    goto atA3ECC1;
atA3ECB2:
    eax = memory<u32>(ebp + 0x20);
    if (eax == ebx) goto atA3ECC1;
    if (esi == ebx) goto atA3ECC1;
    ecx = 0;
    enter(c, entry - 0x98, eax, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio + 0xF1);
atA3ECC1:
    { const u32 left = word8C, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = word88;
    eax = word84;
    memory<u32>(ebp + 0x8C) = esi;
    word9C = edi;
    edi = ebp + 0x90;
    ecx = 0x20u;
    esi = entry - 0x80;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    setLow(ecx, (!zero) ? 1 : 0);
    memory<u32>(ebp + 0x110) = edx;
    memory<u32>(ebp + 0x114) = eax;
    memory<u8>(ebp + 0x118) = u8(u8(ecx));
    edi = word9C;
atA3ECFB:
    esi = word98;
    ebp = word94;
    ebx = word90;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio), "auto_network", "XLiveManager_RefreshCachedLocalUser_Provisional", enter_A3EBD0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A3EBD0 = &::game::xnetworka3ebd0t::enter_A3EBD0; extern "C" void k3_00A3EBD0(x32::Cpu& c) { k3a_00A3EBD0(c); }   // K3 direct target (batch 6: adapter of this module)
