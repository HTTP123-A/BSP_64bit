// xships90f170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships90f170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships90f170e {
namespace {
// 90F170
void MissionScoring_SetSlotShipScore(MissionScoring* self, s32 arg1, s32 arg2, s32 arg3) {
    g_E198C4->field_B8->field_14 = 0;
    *exe::STL_CaseInsensitiveStringIntMap_Index(advance(self, arg1 * 644 + 52), arg2) = arg3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::missionScoring::setSlotShipScore), "auto_ships", "MissionScoring_SetSlotShipScore", GAME_MEMBER(MissionScoring_SetSlotShipScore)},
};
extern "C" const x32::Fn k3a_0090F170 = GAME_MEMBER(MissionScoring_SetSlotShipScore); extern "C" void k3_0090F170(x32::Cpu& c) { k3a_0090F170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
