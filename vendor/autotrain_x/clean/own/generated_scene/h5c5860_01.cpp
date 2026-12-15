// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h5c5860_calls.h"

namespace game::h5c5860 {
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
    {0x5C5860, "auto_scene", "MissionTree_ReadStringVector", GAME_MEMBER(MissionTree_ReadStringVector)},
};
const bool installed = install(rows);
}  // namespace
}
