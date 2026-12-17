// xeffects6ebc10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects6ebc10e_types.h"

namespace game::xeffects6ebc10e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_GameGrid = game::exe::var::rdata::rdata_CFD484;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<Object_7>& g_F8C274 = global<Ref<Object_7>>(game::exe::var::effects::particleWorld);
namespace exe {
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B748E0, game::exe::fn::hotScene::drawMeshNode, self, {a1, a2, a3, a4}); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_CE1C00(Word self, Word a1, Word a2) { return call<s32>(game::exe::var::rdata::rdata_CE1C00, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 FogCloudModelPool_ReturnSlot(Word self, Word a1) { return callVia<s32>(k3_006F03A0, game::exe::fn::render::BSP_FogCloudModelPool_ReturnSlot, self, {a1}); }
inline s32 GameGrid_ReleaseCpuArrays(Word self) { return callVia<s32>(k3_00709760, game::exe::fn::other::BSP_GameGrid_ReleaseCpuArrays, self); }
inline s32 GameGrid_InitializeBuffers(Word self, Word a1) { return callVia<s32>(k3_0070B330, game::exe::fn::app::BSP_GameGrid_InitializeBuffers, self, {a1}); }
inline s32 UnitPartEffectPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_007102A0, game::exe::fn::other::BSP_UnitPartEffectPointers_Reserve, self, {a1}); }
inline s32 UnitPartEffect_AttachAtPart(Word self, Word a1) { return callVia<s32>(k3_00710E10, game::exe::fn::other::BSP_UnitPartEffect_AttachAtPart, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
}
}
