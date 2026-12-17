// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mission_tree_read_string_vector_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_mission_tree_read_string_vector {
namespace {
// 5C5860
// the names of a group are entries 1, 2, .. of the archive
void MissionTree_ReadStringVector(MissionTree* self, s32 arg1, s32 arg2, NameVector* names) {
    u32 place[2]{};
    exe::STL_CheckedNativeStringVector_EraseRange(names, place, names, names->first, names, names->last);
    callVirtual(self, 1 /* enter the group */, {arg1, arg2});
    for (s32 i = 1; callVirtual<bool>(self, 5 /* has entry i */, {1, i}); ++i) {
        OwnedString name;
        callVirtual(self, 4 /* read */, {1, i, 0, &name});
        exe::STL_CheckedNativeStringVector_Append(names, &name);
    }
    callVirtual(self, 2 /* leave the group */);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionTree_ReadStringVector), "scene_mission_tree_read_string_vector", "MissionTree_ReadStringVector", GAME_MEMBER(MissionTree_ReadStringVector)},
};
extern "C" const x32::Fn k3a_005C5860 = GAME_MEMBER(MissionTree_ReadStringVector); extern "C" void k3_005C5860(x32::Cpu& c) { k3a_005C5860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
