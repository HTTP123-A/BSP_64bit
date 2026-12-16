// xweapons6eb600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6eb600e_types.h"

namespace game::xweapons6eb600e {
constexpr u32 kText_barrel = 0xCF70C4;   // "barrel"
constexpr u32 kText_base = 0xCFACD8;   // "base"
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline Node* NativeNode_AllocateRawSlot() { return call<Node*>(0xB6ED70, 0); }
inline Node* Node_Construct(Word self, Word a1) { return call<Node*>(0xB6F5A0, self, {a1}); }
inline float* operator_new(Word a1) { return call<float*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 DeviceEntity_InitHealthAndParts(Word self) { return call<s32>(0x43F7B0, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, 0x653390, self); }
inline s32 MCatapult_DestructBody(Word self) { return callVia<s32>(k3_006EC7F0, 0x6EC7F0, self); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return call<Node*>(0x71AD50, self, {a1}); }
inline s32 Gun_ApplyDescriptorNodeFlag(Word self) { return callVia<s32>(k3_00729700, 0x729700, self); }
inline s32 Gun_CreateAiBots(Word self) { return callVia<s32>(k3_0072C6A0, 0x72C6A0, self); }
inline s32 Gun_SetBarrelReloadTimer(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x72CF00, self, {a1, a2, a3}); }
inline s32 GunBase_InitDevice(Word self) { return call<s32>(0x72D7E0, self); }
inline s32 Gun_Destruct(Word self) { return call<s32>(0x72D950, self); }
inline s32 Gun_PlatformMountFrame(Word self, Word a1) { return call<s32>(0x72DD20, self, {a1}); }
}
}
