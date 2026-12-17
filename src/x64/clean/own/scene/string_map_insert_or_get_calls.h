#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "string_map_insert_or_get_types.h"

namespace game::scene_string_map_insert_or_get {

namespace exe {
inline String* StringMapNodePool_Allocate(Word self) { return callVia<String*>(k3_00A9F0B0, game::exe::fn::other::BSP_StringMapNodePool_Allocate, self); }
inline Object_3* NativeString_CopyConstruct(Word self, Word a1) { return callVia<Object_3*>(k3_00A9F460, game::exe::fn::other::BSP_NativeString_CopyConstruct_00a9f460, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
