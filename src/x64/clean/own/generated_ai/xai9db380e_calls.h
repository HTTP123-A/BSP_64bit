// xai9db380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9db380e_types.h"

namespace game::xai9db380e {
constexpr u32 kFunction_ShipAiPathPlan_DestructBody = 0x9DBDB0;
constexpr u32 kFunction_ShipAiPathPlan_Init = 0x9D9CC0;
constexpr u32 kTable_ShipAiPathPlan = 0xD2152C;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
constexpr u32 kText_x = 0xD05704;   // "@>{"
inline s32& g_E0E300 = global<s32>(0xE0E300);
inline float& g_F8A6C8 = global<float>(0xF8A6C8);
inline float& g_F8A6CC = global<float>(0xF8A6CC);
inline float& g_F8A6D0 = global<float>(0xF8A6D0);
inline float& g_F8A6D4 = global<float>(0xF8A6D4);
inline u32& g_F8A6D8 = global<u32>(0xF8A6D8);
inline float& g_F8A6F0 = global<float>(0xF8A6F0);
inline float& g_F8A6F4 = global<float>(0xF8A6F4);
inline float& g_F8A6F8 = global<float>(0xF8A6F8);
inline float& g_F8A6FC = global<float>(0xF8A6FC);
inline u32& g_F8A700 = global<u32>(0xF8A700);
namespace exe {
inline s32 ShipAiObserverMember_DestructBody(Word self) { return callVia<s32>(k3_009D60F0, 0x9D60F0, self); }
inline s32 ShipAiAvoidZoneSearcher_RefreshCachedQuery(Word self, Word a1) { return call<s32>(0x9D7050, self, {a1}); }
inline u8 ShipAi_ObstacleNodeEdgeRayClip(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u8>(k3_009D8210, 0x9D8210, self, {a1, a2, a3, a4, a5}); }
inline Object_30* ShipAi_ObstacleNodeSupportPoint(Word self, Word a1, Word a2) { return callVia<Object_30*>(k3_009D8860, 0x9D8860, self, {a1, a2}); }
inline s32 ShipAiDebug_DrawPathTree(Word self) { return callVia<s32>(k3_009D98C0, 0x9D98C0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline s32 AvoidZoneSegmentList_NearestHit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4158E0, self, {a1, a2, a3}); }
inline u8 AvoidZoneOutline_WalkToCircle(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<u8>(k3_00416270, 0x416270, 0, {a1, a2, a3, a4, a5, a6}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline Object_17* Geometry_HeadingToDirection(Word self, Word a1) { return call<Object_17*>(0x6BC0C0, self, {a1}); }
inline float UnitInstance_GetCurrentCommandYawRate(Word self) { return callFloatVia(k3_00811940, 0x811940, self); }
inline s32 DebugDraw_CircleAroundAxis(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BB0, 0x860BB0, self, edx_, {a1, a2, a3}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
