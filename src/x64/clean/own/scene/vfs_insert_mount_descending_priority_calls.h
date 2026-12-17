#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "vfs_insert_mount_descending_priority_types.h"

namespace game::scene_vfs_insert_mount_descending_priority {

namespace exe {
inline Object_5* VfsMountTree_LinkAndRebalance(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_00BE0DD0, game::exe::fn::files::BSP_VfsMountTree_LinkAndRebalance, self, {a1, a2, a3, a4}); }
}
}
