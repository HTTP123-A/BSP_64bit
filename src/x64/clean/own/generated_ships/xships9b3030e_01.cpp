// xships9b3030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9b3030e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships9b3030e {
namespace {
// 9B3030
s32 LandingApproach_RegistryScalarAdjustor(BotApproachLand* self, s32 arg1) {
    return exe::CG_scalar_deleting_dtor(advance(self, -184), arg1);
}

// 9DFBE0
Object_4* Recon_FindTargetInUnionList(Recon* self, s32 arg1) {
    auto* child_E0C = self->field_E0C.get();
    while (child_E0C) {
        auto* child_8 = child_E0C->field_8.get();
        if (child_8->field_4 == arg1) return child_8;
        child_E0C = child_E0C->field_4.get();
    }
    return nullptr;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LandingApproach_RegistryScalarAdjustor), "auto_ships", "LandingApproach_RegistryScalarAdjustor", GAME_MEMBER(LandingApproach_RegistryScalarAdjustor)},
    {EXE_ROW(fn::ai::BSP_Recon_FindTargetInUnionList), "auto_ships", "Recon_FindTargetInUnionList", GAME_MEMBER(Recon_FindTargetInUnionList)},
};
extern "C" const x32::Fn k3a_009DFBE0 = GAME_MEMBER(Recon_FindTargetInUnionList); extern "C" void k3_009DFBE0(x32::Cpu& c) { k3a_009DFBE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
