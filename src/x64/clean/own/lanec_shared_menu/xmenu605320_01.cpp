// xmenu605320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu605320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout605320 {
namespace {
// 6065B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6065B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Destruct, game::exe::fn::shared::fn_6065B0 + 0x8);  // HudPlaneEffectsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6065C8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_6065B0 + 0x15);  // _free
at6065C8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60CA00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60CA00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScreenSlot40_Destruct, game::exe::fn::shared::fn_60CA00 + 0x8);  // HudScreenSlot40_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60CA18;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_60CA00 + 0x15);  // _free
at60CA18:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60D1A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60D1A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Destroy, game::exe::fn::shared::fn_60D1A0 + 0x8);  // HudPlaneSpawnScreen_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60D1B8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_60D1A0 + 0x15);  // _free
at60D1B8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60FFA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60FFA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScoringScreen_Destroy, game::exe::fn::shared::fn_60FFA0 + 0x8);  // HudScoringScreen_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60FFB8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_60FFA0 + 0x15);  // _free
at60FFB8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6065B0), "lanec_shared_menu", "HudPlaneEffectsScreen_ScalarDelete", enter_6065B0},
    {s32(game::exe::fn::shared::fn_60CA00), "lanec_shared_menu", "HudScreenSlot40_ScalarDelete", enter_60CA00},
    {s32(game::exe::fn::shared::fn_60D1A0), "lanec_shared_menu", "HudPlaneSpawnScreen_ScalarDelete", enter_60D1A0},
    {s32(game::exe::fn::shared::fn_60FFA0), "lanec_shared_menu", "HudScoringScreen_ScalarDelete", enter_60FFA0},
};
const bool installed = install(rows);
}  // namespace
}
