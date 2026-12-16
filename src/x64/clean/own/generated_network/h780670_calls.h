#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h780670_types.h"

namespace game::h780670 {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
inline Ref<Object_3>& g_F871A4 = global<Ref<Object_3>>(0xF871A4);
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline Session* EntityHandleTable_Resolve(Word self) { return call<Session*>(0x521E30, self); }
inline Object_4* SessionDeferred_AllocateMessageNode(Word a1, Word a2, Word a3) { return call<Object_4*>(0x77BAC0, 0, {a1, a2, a3}); }
inline s32 Session_DeliverEntitySyncMessage(Word self, Word a1) { return callVia<s32>(k3_0077C710, 0x77C710, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0x77DDA0, self, {a1}); }
inline s32 Session_DispatchEntityMessage(Word self, Word a1, Word a2) { return call<s32>(0x780120, self, {a1, a2}); }
inline s32 ReconDetection_SetLevelAndDetector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00805C60, 0x805C60, self, {a1, a2}); }
}
}
