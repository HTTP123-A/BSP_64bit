// xeffectsbbd770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbbd770e_types.h"

namespace game::xeffectsbbd770e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_CloudInstance = game::exe::var::rdata::rdata_D64528;   // table of functions
constexpr u32 kTable_CloudManager = game::exe::var::rdata::rdata_D644F8;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_cloud_group = game::exe::var::text::cloud_group;   // "cloud group"
inline Object_11& g_1090920 = global<Object_11>(game::exe::var::data::data_1090920);
inline Ref<Object_13>& g_10909B0 = global<Ref<Object_13>>(game::exe::var::effects::puffFactory);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline Group* GroupPool_AllocateStaticRawSlot() { return callVia<Group*>(k3_00B8F450, game::exe::fn::other::BSP_GroupPool_AllocateStaticRawSlot, 0); }
inline Node* Group_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B8F5E0, game::exe::fn::other::BSP_Group_Construct, self, {a1}); }
inline s32 CloudInstanceVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BBD110, game::exe::fn::ocean::BSP_CloudInstanceVector_Reserve, self, {a1}); }
inline s32 CloudClassVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00BBD170, game::exe::fn::ocean::BSP_CloudClassVector_Resize, self, {a1}); }
inline s32 CloudInstanceVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00BBD1D0, game::exe::fn::ocean::BSP_CloudInstanceVector_Resize, self, {a1}); }
inline s32 CloudManager_UpdateFrameAndInstances(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BBD310, game::exe::fn::ocean::BSP_CloudManager_UpdateFrameAndInstances, self, {a1, a2}); }
inline s32 TMPL_PointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00BBD640, game::exe::fn::other::TMPL_PointerArray_Resize_00bbd640, self, {a1}); }
inline bool PointerVector_RemoveSwapLast(Word self, Word a1) { return callVia<bool>(k3_00BBD880, game::exe::fn::other::BSP_PointerVector_RemoveSwapLast, self, {a1}); }
inline s32 Atmosphere_GetSource(Word self) { return callVia<s32>(k3_00BBDDC0, game::exe::fn::other::BSP_Atmosphere_GetSource, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
