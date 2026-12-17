// xweapons6eb600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6eb600e_types.h"

namespace game::xweapons6eb600e {
constexpr u32 kText_barrel = game::exe::var::text::barrel;   // "barrel"
constexpr u32 kText_base = game::exe::var::text::base;   // "base"
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline Node* NativeNode_AllocateRawSlot() { return callVia<Node*>(k3_00B6ED70, game::exe::fn::node::memory, 0); }
inline Node* Node_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B6F5A0, game::exe::fn::node::construct, self, {a1}); }
inline float* operator_new(Word a1) { return call<float*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 DeviceEntity_InitHealthAndParts(Word self) { return callVia<s32>(k3_0043F7B0, game::exe::fn::device::setUp, self); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, game::exe::fn::other::BSP_ObserverMember_Cleanup, self); }
inline s32 MCatapult_DestructBody(Word self) { return callVia<s32>(k3_006EC7F0, game::exe::fn::other::BSP_MCatapult_DestructBody, self); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return callVia<Node*>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 Gun_ApplyDescriptorNodeFlag(Word self) { return callVia<s32>(k3_00729700, game::exe::fn::gun::applyNodeFlags, self); }
inline s32 Gun_CreateAiBots(Word self) { return callVia<s32>(k3_0072C6A0, game::exe::fn::gun::createBots, self); }
inline s32 Gun_SetBarrelReloadTimer(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0072CF00, game::exe::fn::gun::setReload, self, {a1, a2, a3}); }
inline s32 GunBase_InitDevice(Word self) { return callVia<s32>(k3_0072D7E0, game::exe::fn::gun::init, self); }
inline s32 Gun_Destruct(Word self) { return callVia<s32>(k3_0072D950, game::exe::fn::weapons::BSP_Gun_Destruct, self); }
inline s32 Gun_PlatformMountFrame(Word self, Word a1) { return callVia<s32>(k3_0072DD20, game::exe::fn::gun::mountFrame, self, {a1}); }
}
}
