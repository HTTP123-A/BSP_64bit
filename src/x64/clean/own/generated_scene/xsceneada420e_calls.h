// xsceneada420e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneada420e_types.h"

namespace game::xsceneada420e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_Singleton0109DBB4 = 0xD5D2D8;   // table of functions
constexpr u32 kTable_TerrainBlockU16 = 0xD5D2DC;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<s32>& g_109DBB4 = global<Ref<s32>>(0x109DBB4);
namespace exe {
inline s32 TerrainRenderObject_SetField3C_Provisional(Word self, Word a1) { return call<s32>(0xAD56C0, self, {a1}); }
inline s32 FoliageSystem_RemoveLandscape(Word self, Word a1) { return call<s32>(0xAD7B90, self, {a1}); }
inline bool Node_AccumulateModelBox(Word self, Word a1, Word a2) { return callVia<bool>(k3_00ADA420, 0xADA420, self, {a1, a2}); }
inline s32 TerrainGridU16_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ADAF50, 0xADAF50, self, {a1, a2}); }
inline s32 TerrainBlock_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AED9A0, 0xAED9A0, self, {a1, a2}); }
inline s32 TerrainBlock_DestructGrid(Word self) { return callVia<s32>(k3_00AEDA80, 0xAEDA80, self); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 Aabb3_IncludePoint(Word self, Word a1) { return call<s32>(0x427D10, self, {a1}); }
}
}
