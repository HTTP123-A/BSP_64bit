#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb8b0b0_types.h"

namespace game::hb8b0b0 {
constexpr u32 kText_TargetName = game::exe::var::text::TargetName;   // "TargetName"
namespace exe {
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, game::exe::fn::scene::fileReadFloat, self); }
inline void StructuredNode_SkipAndDetach(Word self) { callVia<u32>(k3_00BE9C40, game::exe::fn::scene::fileSkip, self); }
inline void StructuredNodeHandle_Release(Word self) { callVia<u32>(k3_00BE9ED0, game::exe::fn::scene::fileClosePart, self); }
inline String* StructuredNodeHandle_ReadString(Word self, Word a1) { return callVia<String*>(k3_00BEA010, game::exe::fn::scene::fileReadText, self, {a1}); }
inline void StructuredNode_CreateChild(Word self, Word a1) { callVia<u32>(k3_00BEA680, game::exe::fn::scene::fileOpenPart, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline bool StructuredNode_HasRemaining(Word self) { return callVia<bool>(k3_00715BF0, game::exe::fn::scene::fileHasMore, self); }
}
}
