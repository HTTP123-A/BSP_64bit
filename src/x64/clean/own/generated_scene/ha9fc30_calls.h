#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha9fc30_types.h"

namespace game::ha9fc30 {

namespace exe {
inline String* StringMapNodePool_Allocate(Word self) { return callVia<String*>(k3_00A9F0B0, 0xA9F0B0, self); }
inline Object_3* NativeString_CopyConstruct(Word self, Word a1) { return callVia<Object_3*>(k3_00A9F460, 0xA9F460, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
