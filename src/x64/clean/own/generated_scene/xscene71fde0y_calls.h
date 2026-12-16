// xscene71fde0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene71fde0y_types.h"

namespace game::xscene71fde0y {
constexpr u32 kTable_SessionMessage87 = 0xCECCB4;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x98ADD0, self, {a1, a2, a3, a4, a5}); }
inline bool SpatialIndex_NearestUnitOnSegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_0098B130, 0x98B130, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline bool Game_ClipSegmentToWorldBounds(Word self, Word a1, Word a2, Word a3) { return call<bool>(0x4BBDD0, self, {a1, a2, a3}); }
inline s32 STL_CheckedVector12_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4C82B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_59CAC0(Word self) { return call<s32>(0x59CAC0, self); }
inline Vec3* function_59CAE0(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_0059CAE0, 0x59CAE0, self, {a1, a2}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, 0x71C4F0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 Point3Vector_ClipToWorldBounds(Word self) { return callVia<s32>(k3_007B1EC0, 0x7B1EC0, self); }
inline s32 Point3Vector_PruneFromIndex(Word self, Word a1) { return callVia<s32>(k3_007B1FB0, 0x7B1FB0, self, {a1}); }
}
}
