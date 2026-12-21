// xmission5c6850b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission5c6850b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission5c6850b {
namespace {
// 5C6850
// to be polished: plain form, because: plain form asked for
void enter_5C6850(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::fn_5C6850;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    ebp = arg1;
    word44 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 4);
    ebx = 0;
    { const u8 left = memory<u8>(eax + 0x1D), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word48 = edi;
    if (!zero) goto at5C6895;
    edx = memory<u32>(ebp);
at5C6882:
    if (s32(memory<u32>(eax + 0xC)) >= s32(edx)) goto at5C688C;
    eax = memory<u32>(eax + 8);
    goto at5C6890;
at5C688C:
    ecx = eax;
    eax = memory<u32>(eax);
at5C6890:
    if (memory<u8>(eax + 0x1D) == u8(ebx)) goto at5C6882;
at5C6895:
    { const u32 left = ecx, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    edi = ecx;
    if (zero) goto at5C68A8;
    eax = memory<u32>(ebp);
    if (s32(eax) >= s32(memory<u32>(ecx + 0xC))) goto at5C6974;
at5C68A8:
    ecx = entry - 0x28;
    enter(c, entry - 0x48, game::exe::fn::other::fn_4E7AE0, game::exe::fn::network::fn_5C6850 + 0x61);
    word24 = eax;
    memory<u8>(eax + 0x15) = u8(1);
    eax = word24;
    memory<u32>(eax + 4) = eax;
    eax = word24;
    memory<u32>(eax) = eax;
    eax = word24;
    memory<u32>(eax + 8) = eax;
    word20 = ebx;
    ecx = arg1;
    edx = memory<u32>(ecx);
    eax = entry - 0x28;
    word4C = eax;
    ecx = entry - 0x18;
    word4 = ebx;
    word1C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::fn_5C4A40, game::exe::fn::network::fn_5C6850 + 0x9D);
    ecx = entry - 0x1C;
    word4C = ecx;
    word50 = edi;
    word54 = esi;
    edx = entry - 0x38;
    word58 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x58, game::exe::fn::other::fn_5C65D0, game::exe::fn::network::fn_5C6850 + 0xB5);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    eax = word14;
    edx = memory<u32>(eax);
    word4C = eax;
    ecx = entry - 0x18;
    word50 = ecx;
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    eax = entry - 0x30;
    word5C = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::other::fn_4F02E0, game::exe::fn::network::fn_5C6850 + 0xD8);
    ecx = word14;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::network::fn_5C6850 + 0xE2);  // _free
    eax = word24;
    word4C = eax;
    ecx = entry - 0x28;
    word50 = ecx;
    word14 = ebx;
    word10 = ebx;
    edx = memory<u32>(eax);
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    edx = entry - 0x30;
    word5C = edx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5C, game::exe::fn::other::fn_4F02E0, game::exe::fn::network::fn_5C6850 + 0x10F);
    eax = word24;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::network::fn_5C6850 + 0x119);  // _free
    word24 = ebx;
    word20 = ebx;
at5C6974:
    if (esi != ebx) goto at5C697D;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::network::fn_5C6850 + 0x12D);  // LIBCRT_unmatched_00bf6713
at5C697D:
    if (edi != memory<u32>(esi + 4)) goto at5C6987;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::network::fn_5C6850 + 0x137);  // LIBCRT_unmatched_00bf6713
at5C6987:
    ecx = wordC;
    eax = edi + 0x10;
    edi = word48;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {s32(game::exe::fn::network::fn_5C6850), "auto_shared_mission", "MissionTree_FindOrInsert", enter_5C6850},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005C6850 = &::game::xmission5c6850b::enter_5C6850; extern "C" void k3_005C6850(x32::Cpu& c) { k3a_005C6850(c); }   // K3 direct target (batch 6: adapter of this module)
