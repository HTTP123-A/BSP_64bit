// xscene481430b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene481430b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene481430b {
namespace {
// 481430
// to be polished: plain form, because: plain form asked for
void enter_481430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    eax = arg1;
    eax = eax << 4;
    word4 = esi;
    esi = eax + ecx + 0x18C;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = edi;
    edi = arg2;
    if (zero) goto at481457;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at48145C;
at481457:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_SceneEntityLayer_ResetChild + 0x2C);  // LIBCRT_unmatched_00bf6713
at48145C:
    ecx = memory<u32>(esi + 4);
    wordC = ebx;
    ebx = memory<u32>(ecx + edi * 4);
    if (ebx == 0) goto at48147E;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x114);
    word10 = 0;
    ecx = ebx;
    enter(c, entry - 0x10, eax, game::exe::fn::other::BSP_SceneEntityLayer_ResetChild + 0x45);
    word10 = 2;
    ecx = ebx;
    enter(c, entry - 0x10, game::exe::fn::entity::remove, game::exe::fn::other::BSP_SceneEntityLayer_ResetChild + 0x4E);  // MissionEntity_Kill
at48147E:
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = wordC;
    if (zero) goto at481492;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at4814A6;
at481492:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_SceneEntityLayer_ResetChild + 0x67);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + edi * 4) = 0;
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
at4814A6:
    edx = ecx;
    memory<u32>(edx + edi * 4) = 0;
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_SceneEntityLayer_ResetChild), "auto_scene", "SceneEntityLayer_ResetChild", enter_481430},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00481430 = &::game::xscene481430b::enter_481430; extern "C" void k3_00481430(x32::Cpu& c) { k3a_00481430(c); }   // K3 direct target (batch 6: adapter of this module)
