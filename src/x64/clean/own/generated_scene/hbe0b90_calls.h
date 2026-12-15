#pragma once
#include "hbe0b90_types.h"

namespace game::hbe0b90 {

namespace exe {
inline Object_6* VfsExtensionPrefixTree_LinkNewNode(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_6*>(0xBE0370, self, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
