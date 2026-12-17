// xnetwork5e1bf0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5e1bf0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork5e1bf0b {
namespace {
// 5E1BF0
// to be polished: plain form, because: plain form asked for
void enter_5E1BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20);
    wordC = ebx;
    ebx = arg1;
    word10 = ebp;
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_F1AF2C);
    ebp = 0;
    { const u32 result = u32(ecx); zero = result == 0; less = s32(result) < 0; }
    word14 = edi;
    edi = memory<u32>(game::exe::var::data::data_E19594);
    if (less || zero) goto at5E1CD5;
    word18 = esi;
at5E1C15:
    eax = ecx + edi;
    eax += ebx;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(game::exe::var::menus::main);
    esi = memory<u32>(eax + 0x5C);
    eax = memory<u32>(esi + 0x28);
    esi += 0x24u;
    { const u32 result = u32(eax); zero = result == 0; }
    edi = edx;
    if (zero) goto at5E1C4B;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x79D06A97u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 9);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at5E1C50;
at5E1C4B:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_MultiGameLobby_StepMapIndex + 0x60);  // LIBCRT_unmatched_00bf6713
at5E1C50:
    eax = edi;
    eax = eax * 0x434u;
    eax += memory<u32>(esi + 4);
    word8 = 2;
    if (memory<u8>(eax + 0x424) == 0) goto at5E1C88;
    ecx = memory<u32>(game::exe::var::menu::setModeValue);
    arg1 = ecx;
    edx = entry + 4;
    ecx = entry - 8;
    word1C = edx;
    word20 = ecx;
    ecx = eax + 0x428;
    goto at5E1CA4;
at5E1C88:
    edx = memory<u32>(game::exe::var::menu::setModeValue);
    arg1 = edx;
    enter(c, entry - 0x18, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_StepMapIndex + 0xA7);  // MultiLobbyOptionRegistry_GetSingleton
    ecx = entry + 4;
    word1C = ecx;
    edx = entry - 8;
    word20 = edx;
    ecx = eax + 0x28;
at5E1CA4:
    enter(c, entry - 0x20, game::exe::fn::network::fn_5C6850, game::exe::fn::network::BSP_MultiGameLobby_StepMapIndex + 0xB9);
    ecx = eax;
    enter(c, entry - 0x1C, game::exe::fn::network::fn_5C49C0, game::exe::fn::network::BSP_MultiGameLobby_StepMapIndex + 0xC0);
    if (memory<u8>(eax) == 1) goto at5E1CC6;
    ecx = memory<u32>(game::exe::var::data::data_F1AF2C);
    ebp += 1;
    if (s32(ebp) < s32(ecx)) goto at5E1C15;
at5E1CC6:
    { const u32 left = edi, right = memory<u32>(game::exe::var::data::data_E19594), result = u32(left - right); zero = result == 0; }
    esi = word18;
    if (zero) goto at5E1CD5;
    memory<u32>(game::exe::var::data::data_E19594) = edi;
at5E1CD5:
    edi = word14;
    ebp = word10;
    { const u32 result = u32(ebx); zero = result == 0; }
    ebx = wordC;
    if (zero) goto at5E1CEA;
    eax = word4;
    memory<u32>(eax + 0x27C) = 0;
at5E1CEA:
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiGameLobby_StepMapIndex), "auto_network", "MultiGameLobby_StepMapIndex", enter_5E1BF0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005E1BF0 = &::game::xnetwork5e1bf0b::enter_5E1BF0; extern "C" void k3_005E1BF0(x32::Cpu& c) { k3a_005E1BF0(c); }   // K3 direct target (batch 6: adapter of this module)
