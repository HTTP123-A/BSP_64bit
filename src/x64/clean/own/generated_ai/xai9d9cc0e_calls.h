// xai9d9cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d9cc0e_types.h"

namespace game::xai9d9cc0e {
constexpr u32 kTable_ShipAiPathPlan = game::exe::var::rdata::rdata_D2152C;   // table of functions
inline float& g_F8A6C8 = global<float>(game::exe::var::data::data_F8A6C8);
inline float& g_F8A6CC = global<float>(game::exe::var::data::data_F8A6CC);
inline float& g_F8A6D0 = global<float>(game::exe::var::data::data_F8A6D0);
inline float& g_F8A6D4 = global<float>(game::exe::var::data::data_F8A6D4);
inline u8& g_F8A6D8 = global<u8>(game::exe::var::data::data_F8A6D8);
inline float& g_F8A6F0 = global<float>(game::exe::var::data::data_F8A6F0);
inline float& g_F8A6F4 = global<float>(game::exe::var::data::data_F8A6F4);
inline float& g_F8A6F8 = global<float>(game::exe::var::data::data_F8A6F8);
inline float& g_F8A6FC = global<float>(game::exe::var::data::data_F8A6FC);
inline u8& g_F8A700 = global<u8>(game::exe::var::data::data_F8A700);
namespace exe {
inline s32 ShipAiPathNode_ObserverDestructBody(Word self) { return callVia<s32>(k3_009D5EB0, game::exe::fn::ships::BSP_ShipAiPathNode_ObserverDestructBody, self); }
inline s32 ShipAiAvoidZoneSearcher_RefreshCachedQuery(Word self, Word a1) { return callVia<s32>(k3_009D7050, game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_RefreshCachedQuery, self, {a1}); }
inline bool ShipAi_GoalReachedTest(Word self, Word a1) { return callVia<bool>(k3_009DA590, game::exe::fn::ships::BSP_ShipAi_GoalReachedTest, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_Clear, self); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, game::exe::fn::other::BSP_ObservedOwnerBase_Destroy, self); }
inline Object_13* WeaponDirector_CommandPathCursor(Word self, Word a1) { return callVia<Object_13*>(k3_0071BFF0, game::exe::fn::planes::pathOfOrder, self, {a1}); }
inline Object_6* UnitInstance_WeaponDirectorDirect(Word self) { return callVia<Object_6*>(k3_0080E160, game::exe::fn::unitInstance::weaponDirectorDirect, self); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_ArrowRgbaFloatsOneColour(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0085FFF0, game::exe::fn::render::BSP_DebugDraw_ArrowRgbaFloatsOneColour, self, edx_, {a1, a2, a3, a4}); }
}
}
