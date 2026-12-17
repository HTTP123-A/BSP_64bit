#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h977820_types.h"

namespace game::h977820 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline Ref<Object_6>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_6>*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline Object_2* function_975D00(Word self, Word a1) { return callVia<Object_2*>(k3_00975D00, game::exe::fn::mission::raidSoundOf, self, {a1}); }
}
}
