// xshared67e4b6m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared67e4b6m_types.h"

namespace game::xshared67e4b6m {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<Object_5>& g_E198E4 = global<Ref<Object_5>>(game::exe::var::shared::telling);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_3* ObserverLockOwner_Get(Word self) { return callVia<Object_3*>(k3_00694280, game::exe::fn::shared::lockOfLinks, self); }
inline s32 ObserverEdgeArray_ExchangeContents(Word self, Word edx_) { return callRegistersVia<s32>(k3_006944C0, game::exe::fn::other::BSP_ObserverEdgeArray_ExchangeContents, self, edx_); }
inline s32 ObserverEdgeArray_Erase(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694F60, game::exe::fn::other::BSP_ObserverEdgeArray_Erase, self, edx_); }
}
}
