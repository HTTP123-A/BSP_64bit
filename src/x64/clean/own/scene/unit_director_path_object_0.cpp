// by hand: fix_network, 15.12.2026; the judge: proven
#include "unit_director_path_object_0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_unit_director_path_object_0 {
namespace {
// 778860
s32 Unit_DirectorPathObject0(Unit* self) {
    auto* result = callVirtual<WeaponDirector*>(self, 69);
    if (!result) return 0;
    return exe::WeaponDirector_SlotPathObject(result, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unit::directorPathObject0), "scene_unit_director_path_object_0", "Unit_DirectorPathObject0", GAME_MEMBER(Unit_DirectorPathObject0)},
};
extern "C" const x32::Fn k3a_00778860 = GAME_MEMBER(Unit_DirectorPathObject0); extern "C" void k3_00778860(x32::Cpu& c) { k3a_00778860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
