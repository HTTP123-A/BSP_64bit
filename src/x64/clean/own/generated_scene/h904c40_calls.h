#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h904c40_types.h"

namespace game::h904c40 {
constexpr u32 kFunction_ParentList_DestroyRawHeaderCallback = 0x4C2D30;
constexpr u32 kTable_World = 0xCE7784;   // table of functions
inline u8& g_E0AF20 = global<u8>(0xE0AF20);
namespace exe {
inline void free(Word a1) { call(0xBF65AC, 0, {a1}); }
inline void function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { call(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline void ParentList_ClearRawHeaderStorage(Word self) { call(0x4BF8E0, self); }
inline void Game_RunExtraFixedStep(Word self) { callVia<u32>(k3_00874D00, 0x874D00, self); }
inline void World_UpdateMatrixInterpolators(Word self, Word a1) { call(0x904600, self, {a1}); }
inline void SceneNode_Kill(Word self) { call(0x922FD0, self); }
inline void MissionEntity_Kill(Word self, Word a1) { callVia<u32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
