// xscript6e6360e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6e6360e_calls.h"
#include "own/shared/limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6e6360e {
namespace {
// 6E6360
void SkillLevel_Read(SkillLevel* self, Object_2* object) {
    s32 local{};
    callVirtual(object, 4, {0, kText_skilllevel, 1, &local});
    callVirtual(self, 0, {std::clamp(local, 0, limits::kSkillLevels - 1)});   // memreview: a damaged or foreign save: the tables of the gunners have six rows
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SkillLevel_Read), "auto_script", "SkillLevel_Read", GAME_MEMBER(SkillLevel_Read)},
};
extern "C" const x32::Fn k3a_006E6360 = GAME_MEMBER(SkillLevel_Read); extern "C" void k3_006E6360(x32::Cpu& c) { k3a_006E6360(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
