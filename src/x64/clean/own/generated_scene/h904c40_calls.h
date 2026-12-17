#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h904c40_types.h"

namespace game::h904c40 {
constexpr u32 kFunction_ParentList_DestroyRawHeaderCallback = game::exe::fn::other::BSP_ParentList_DestroyRawHeaderCallback;
constexpr u32 kTable_World = game::exe::var::rdata::rdata_CE7784;   // table of functions
inline u8& g_E0AF20 = global<u8>(game::exe::var::unitLife::deathsAreSent);
namespace exe {
inline void free(Word a1) { call(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline void function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { call(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline void ParentList_ClearRawHeaderStorage(Word self) { callVia<u32>(k3_004BF8E0, game::exe::fn::mission::clearUnitLinks, self); }
inline void Game_RunExtraFixedStep(Word self) { callVia<u32>(k3_00874D00, game::exe::fn::game::runExtraFixedStep, self); }
inline void World_UpdateMatrixInterpolators(Word self, Word a1) { callVia<u32>(k3_00904600, game::exe::fn::other::BSP_World_UpdateMatrixInterpolators, self, {a1}); }
inline void SceneNode_Kill(Word self) { callVia<u32>(k3_00922FD0, game::exe::fn::other::BSP_SceneNode_Kill, self); }
inline void MissionEntity_Kill(Word self, Word a1) { callVia<u32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
