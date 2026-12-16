// xeffects6ebc10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects6ebc10e_types.h"

namespace game::xeffects6ebc10e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_GameGrid = 0xCFD484;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<Object_7>& g_F8C274 = global<Ref<Object_7>>(0xF8C274);
namespace exe {
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB748E0, self, {a1, a2, a3, a4}); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_CE1C00(Word self, Word a1, Word a2) { return call<s32>(0xCE1C00, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 FogCloudModelPool_ReturnSlot(Word self, Word a1) { return call<s32>(0x6F03A0, self, {a1}); }
inline s32 GameGrid_ReleaseCpuArrays(Word self) { return callVia<s32>(k3_00709760, 0x709760, self); }
inline s32 GameGrid_InitializeBuffers(Word self, Word a1) { return call<s32>(0x70B330, self, {a1}); }
inline s32 UnitPartEffectPointers_Reserve(Word self, Word a1) { return call<s32>(0x7102A0, self, {a1}); }
inline s32 UnitPartEffect_AttachAtPart(Word self, Word a1) { return callVia<s32>(k3_00710E10, 0x710E10, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
}
}
