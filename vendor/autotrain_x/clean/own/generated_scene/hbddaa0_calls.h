#pragma once
#include "hbddaa0_types.h"

namespace game::hbddaa0 {

namespace exe {
inline void PhysicalDirectory_AdvanceIndexIterator(Word self) { call(0xBD9860, self); }
inline IndexNode* PhysicalDirectory_LowerBoundIndexedName(Word self, Word a1) { return call<IndexNode*>(0xBDA260, self, {a1}); }
inline IndexNode* VFS_ExtensionPrefixUpperBound(Word self, Word a1) { return call<IndexNode*>(0xBDA2C0, self, {a1}); }
inline bool VFS_TryConstructedCandidate(Word self, Word a1, Word a2, Word a3) { return call<bool>(0xBDC680, self, {a1, a2, a3}); }
}
}
