// xai9e8450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9e8450e_types.h"

namespace game::xai9e8450e {
constexpr u32 kTable_ShipAi = 0xD219D0;   // table of functions
constexpr u32 kTable_ShipAi_ = 0xD2174C;   // table of functions
constexpr u32 kTable_ShipAi__ = 0xD2177C;   // table of functions
constexpr u32 kTable_ShipAi___ = 0xD217AC;   // table of functions
constexpr u32 kTable_ShipAi____ = 0xD2171C;   // table of functions
constexpr u32 kTable_ShipAi_____ = 0xD21A40;   // table of functions
constexpr u32 kTable_ShipAi______ = 0xD21A3C;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_kamikaze = 0xD21A28;   // " kamikaze"
constexpr u32 kText_move = 0xD21A34;   // " move"
constexpr u32 kText_s = 0xCEB484;   // "%s"
constexpr u32 kText_s_d_d = 0xD21A44;   // "%s %d/%d"
constexpr u32 kText_s_d_d_fwdt_d_close_d_Yturn_d = 0xD21A50;   // "%s %d/%d, fwdt:%d, close:%d, Yturn:%d"
constexpr u32 kText_submerged = 0xD21A1C;   // " submerged"
constexpr u32 kText_target_lost = 0xD21A00;   // " (target lost)"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_wandering = 0xD21A10;   // " wandering"
constexpr u32 kText_x = 0xD05704;   // "@>{"
inline s32& g_E0E304 = global<s32>(0xE0E304);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline float& g_F8A704 = global<float>(0xF8A704);
inline float& g_F8A708 = global<float>(0xF8A708);
inline float& g_F8A70C = global<float>(0xF8A70C);
inline float& g_F8A710 = global<float>(0xF8A710);
inline u8& g_F8A714 = global<u8>(0xF8A714);
namespace exe {
inline s32 CollisionNode_CopyCachedWorldBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A8E0, 0x98A8E0, self, {a1, a2}); }
inline bool ShipAiPathNode_RouteResolved(Word self) { return callVia<bool>(k3_009D5A20, 0x9D5A20, self); }
inline bool ShipAi_ObstacleNodePointInNearBox(Word self, Word a1) { return call<bool>(0x9D80C0, self, {a1}); }
inline bool ShipAi_ObstacleNodePointInAvoidBox(Word self, Word a1) { return callVia<bool>(k3_009D8160, 0x9D8160, self, {a1}); }
inline Object_29* ShipAi_ObstacleNodeChoosePassingSide(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_29*>(0x9D84E0, self, {a1, a2, a3, a4, a5}); }
inline s32 ShipAiPathSearch_PruneToChain(Word self) { return callVia<s32>(k3_009D9550, 0x9D9550, self); }
inline bool ShipAiPathSearch_SmoothOnce(Word self) { return callVia<bool>(k3_009D96A0, 0x9D96A0, self); }
inline s32 ShipAiBrain_DestructMembers(Word self) { return callVia<s32>(k3_009DB470, 0x9DB470, self); }
inline bool ShipAi_RefreshContactTrack_Provisional(Word self) { return call<bool>(0x9DC060, self); }
inline bool ShipAiAvoidZoneSearcher_FreeBearing(Word self, Word a1) { return call<bool>(0x9DC2E0, self, {a1}); }
inline bool ShipAi_ObstacleNodeClipArc(Word self, Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x9DD010, self, {a1, a2, a3, a4}); }
inline bool ShipAi_ObstacleNodeClipRay(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_009DD540, 0x9DD540, self, {a1, a2, a3}); }
inline s32 ShipAiPathSearch_ExpandEdge(Word self, Word a1, Word a2) { return callVia<s32>(k3_009E3330, 0x9E3330, self, {a1, a2}); }
inline s32 ShipAiPlanner_Destruct(Word self) { return callVia<s32>(k3_009E5130, 0x9E5130, self); }
inline s32 ShipAi_DestructBase(Word self) { return callVia<s32>(k3_009E5460, 0x9E5460, self); }
inline s32 ShipAi_AttackMoveApproachConstruct(Word self, Word a1) { return callVia<s32>(k3_009E5CA0, 0x9E5CA0, self, {a1}); }
inline s32 ShipAiBrain_Destruct(Word self) { return callVia<s32>(k3_009E8C10, 0x9E8C10, self); }
inline s32 ShipAiSubAttack_CountReadyForeTubes(Word self, Word a1) { return callVia<s32>(k3_009E9910, 0x9E9910, self, {a1}); }
inline s32 ShipAiSubAttack_CountReadyAftTubes(Word self, Word a1) { return callVia<s32>(k3_009E9A50, 0x9E9A50, self, {a1}); }
inline float ShipAiPathSearch_CostGraph(Word self, Word a1) { return callFloat(0x9EC280, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline s32 AvoidZoneSegmentList_NearestHit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4158E0, self, {a1, a2, a3}); }
inline s32 AvoidZone_ClipSelectedArc(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x415970, self, {a1, a2, a3, a4}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 GameSettings_GetSingleton(Word self) { return call<s32>(0x424C40, self); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Object_22* Geometry_HeadingToDirection(Word self, Word a1) { return call<Object_22*>(0x6BC0C0, self, {a1}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline float UnitInstance_GetCurrentCommandYawRate(Word self) { return callFloatVia(k3_00811940, 0x811940, self); }
inline s32 DebugDraw_ArrowRgbaFloatsOneColour(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x85FFF0, self, edx_, {a1, a2, a3, a4}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
