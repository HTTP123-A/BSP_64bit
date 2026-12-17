// xsceneada420e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneada420e_types.h"

namespace game::xsceneada420e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_Singleton0109DBB4 = game::exe::var::rdata::rdata_D5D2D8;   // table of functions
constexpr u32 kTable_TerrainBlockU16 = game::exe::var::rdata::rdata_D5D2DC;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<s32>& g_109DBB4 = global<Ref<s32>>(game::exe::var::deleteSingleton::at3);
namespace exe {
inline s32 TerrainRenderObject_SetField3C_Provisional(Word self, Word a1) { return callVia<s32>(k3_00AD56C0, game::exe::fn::render::BSP_TerrainRenderObject_SetField3C_Provisional, self, {a1}); }
inline s32 FoliageSystem_RemoveLandscape(Word self, Word a1) { return callVia<s32>(k3_00AD7B90, game::exe::fn::ocean::BSP_FoliageSystem_RemoveLandscape, self, {a1}); }
inline bool Node_AccumulateModelBox(Word self, Word a1, Word a2) { return callVia<bool>(k3_00ADA420, game::exe::fn::models::BSP_Node_AccumulateModelBox, self, {a1, a2}); }
inline s32 TerrainGridU16_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ADAF50, game::exe::fn::ocean::BSP_TerrainGridU16_Resize, self, {a1, a2}); }
inline s32 TerrainBlock_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AED9A0, game::exe::fn::ocean::BSP_TerrainBlock_ConstructBase, self, {a1, a2}); }
inline s32 TerrainBlock_DestructGrid(Word self) { return callVia<s32>(k3_00AEDA80, game::exe::fn::ocean::BSP_TerrainBlock_DestructGrid, self); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 Aabb3_IncludePoint(Word self, Word a1) { return callVia<s32>(k3_00427D10, game::exe::fn::other::BSP_Aabb3_IncludePoint, self, {a1}); }
}
}
