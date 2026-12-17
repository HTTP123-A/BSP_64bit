#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "vfs_extension_prefix_tree_insert_equal_types.h"

namespace game::scene_vfs_extension_prefix_tree_insert_equal {

namespace exe {
inline Object_6* VfsExtensionPrefixTree_LinkNewNode(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_6*>(k3_00BE0370, game::exe::fn::files::BSP_VfsExtensionPrefixTree_LinkNewNode, self, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
