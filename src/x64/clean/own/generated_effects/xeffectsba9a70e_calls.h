// xeffectsba9a70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsba9a70e_types.h"

namespace game::xeffectsba9a70e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Node = game::exe::var::rdata::rdata_D63FA0;   // table of functions
constexpr u32 kTable_TracerParameterCurve = game::exe::var::rdata::rdata_D63FFC;   // table of functions
constexpr u32 kText_BoneData0 = game::exe::var::text::BoneData0;   // "BoneData0"
constexpr u32 kText_BoneData1 = game::exe::var::text::BoneData1;   // "BoneData1"
constexpr u32 kText_SkinedWaterTracer = game::exe::var::text::SkinedWaterTracer;   // "SkinedWaterTracer"
constexpr u32 kText_cParams0 = game::exe::var::text::cParams0;   // "cParams0"
constexpr u32 kText_cZScale0 = game::exe::var::text::cZScale0;   // "cZScale0"
constexpr u32 kText_cZScale1 = game::exe::var::text::cZScale1;   // "cZScale1"
constexpr u32 kText_static = game::exe::var::text::static_;   // "static"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 TaggedLeaf_ReadDword0014(Word self) { return callVia<s32>(k3_00B9A4B0, game::exe::fn::other::BSP_TaggedLeaf_ReadDword0014_00b9a4b0, self); }
inline s32 NativeTracerPool_ReturnRawSlot(Word self, Word a1) { return callVia<s32>(k3_00BABF70, game::exe::fn::effects::BSP_NativeTracerPool_ReturnRawSlot, self, {a1}); }
inline s32 NativeTracerPoints_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BAC070, game::exe::fn::effects::BSP_NativeTracerPoints_Reserve, self, {a1}); }
inline s32 NativeTracerPoints_Resize(Word self, Word a1) { return callVia<s32>(k3_00BAC310, game::exe::fn::effects::BSP_NativeTracerPoints_Resize, self, {a1}); }
inline s32 NativeTracerPointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00BAC370, game::exe::fn::effects::BSP_NativeTracerPointers_Resize, self, {a1}); }
inline s32 NativeTracerPool_AllocateRawSlot(Word self) { return callVia<s32>(k3_00BAC4A0, game::exe::fn::effects::BSP_NativeTracerPool_AllocateRawSlot, self); }
inline s32 TracerParameterCurve_ResizeRecords(Word self, Word a1) { return callVia<s32>(k3_00BAC5E0, game::exe::fn::effects::BSP_TracerParameterCurve_ResizeRecords, self, {a1}); }
inline s32 NativeTracer_Destroy(Word self) { return callVia<s32>(k3_00BAC970, game::exe::fn::effects::BSP_NativeTracer_Destroy, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
