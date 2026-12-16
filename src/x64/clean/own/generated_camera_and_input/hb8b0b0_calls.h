#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb8b0b0_types.h"

namespace game::hb8b0b0 {
constexpr u32 kText_TargetName = 0xD633C8;   // "TargetName"
namespace exe {
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, 0xBE99D0, self); }
inline void StructuredNode_SkipAndDetach(Word self) { callVia<u32>(k3_00BE9C40, 0xBE9C40, self); }
inline void StructuredNodeHandle_Release(Word self) { call(0xBE9ED0, self); }
inline String* StructuredNodeHandle_ReadString(Word self, Word a1) { return callVia<String*>(k3_00BEA010, 0xBEA010, self, {a1}); }
inline void StructuredNode_CreateChild(Word self, Word a1) { call(0xBEA680, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline bool StructuredNode_HasRemaining(Word self) { return call<bool>(0x715BF0, self); }
}
}
