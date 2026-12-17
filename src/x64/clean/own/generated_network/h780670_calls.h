#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h780670_types.h"

namespace game::h780670 {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
inline Ref<Object_3>& g_F871A4 = global<Ref<Object_3>>(game::exe::var::data::data_F871A4);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline Session* EntityHandleTable_Resolve(Word self) { return callVia<Session*>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline Object_4* SessionDeferred_AllocateMessageNode(Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_0077BAC0, game::exe::fn::network::BSP_SessionDeferred_AllocateMessageNode, 0, {a1, a2, a3}); }
inline s32 Session_DeliverEntitySyncMessage(Word self, Word a1) { return callVia<s32>(k3_0077C710, game::exe::fn::network::BSP_Session_DeliverEntitySyncMessage, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_0077DDA0, game::exe::fn::other::STL_xlen_throw_0077dda0, self, {a1}); }
inline s32 Session_DispatchEntityMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00780120, game::exe::fn::network::BSP_Session_DispatchEntityMessage, self, {a1, a2}); }
inline s32 ReconDetection_SetLevelAndDetector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00805C60, game::exe::fn::other::BSP_ReconDetection_SetLevelAndDetector, self, {a1, a2}); }
}
}
