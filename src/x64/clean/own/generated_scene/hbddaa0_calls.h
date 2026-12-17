#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbddaa0_types.h"

namespace game::hbddaa0 {

namespace exe {
inline void PhysicalDirectory_AdvanceIndexIterator(Word self) { callVia<u32>(k3_00BD9860, game::exe::fn::other::BSP_PhysicalDirectory_AdvanceIndexIterator, self); }
inline IndexNode* PhysicalDirectory_LowerBoundIndexedName(Word self, Word a1) { return callVia<IndexNode*>(k3_00BDA260, game::exe::fn::other::BSP_PhysicalDirectory_LowerBoundIndexedName, self, {a1}); }
inline IndexNode* VFS_ExtensionPrefixUpperBound(Word self, Word a1) { return callVia<IndexNode*>(k3_00BDA2C0, game::exe::fn::files::BSP_VFS_ExtensionPrefixUpperBound, self, {a1}); }
inline bool VFS_TryConstructedCandidate(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00BDC680, game::exe::fn::files::BSP_VFS_TryConstructedCandidate, self, {a1, a2, a3}); }
}
}
