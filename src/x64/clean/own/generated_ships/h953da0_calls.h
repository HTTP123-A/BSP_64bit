#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h953da0_types.h"

namespace game::h953da0 {
constexpr u32 kTable_SessionScalar98Message7D = 0xD1A57C;   // table of functions
constexpr u32 kText_InferiorFailure = 0xCF0B74;   // "InferiorFailure"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
}
}
