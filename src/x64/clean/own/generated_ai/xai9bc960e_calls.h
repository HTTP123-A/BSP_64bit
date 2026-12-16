// xai9bc960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bc960e_types.h"

namespace game::xai9bc960e {
constexpr u32 kTable_BotApproachMoveOnPath = 0xD208F8;   // table of functions
constexpr u32 kTable_BotApproachMoveOnPath_ = 0xD208F4;   // table of functions
constexpr u32 kTable_BotApproachMoveOnPath__ = 0xD208BC;   // table of functions
constexpr u32 kTable_BotStateMoveOnPathCircle = 0xD208D8;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath = 0xD20904;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath_ = 0xD20900;   // table of functions
constexpr u32 kText_circle_path = 0xD20840;   // "circle (path)"
constexpr u32 kText_follow_path = 0xD20850;   // "follow (path)"
constexpr u32 kText_path_path = 0xD20860;   // "path (path)"
inline float& g_F8A508 = global<float>(0xF8A508);
inline float& g_F8A50C = global<float>(0xF8A50C);
inline float& g_F8A510 = global<float>(0xF8A510);
inline float& g_F8A514 = global<float>(0xF8A514);
inline u8& g_F8A518 = global<u8>(0xF8A518);
inline float& g_F8A51C = global<float>(0xF8A51C);
inline float& g_F8A520 = global<float>(0xF8A520);
inline float& g_F8A524 = global<float>(0xF8A524);
inline float& g_F8A528 = global<float>(0xF8A528);
inline u8& g_F8A52C = global<u8>(0xF8A52C);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 BotApproachMoveOnPath_Construct(Word self, Word a1) { return callVia<s32>(k3_009BC780, 0x9BC780, self, {a1}); }
inline s32 BotApproachMoveOnPath_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BC7E0, 0x9BC7E0, self, {a1, a2}); }
inline BotStateMoveOnPathCircle* BotStateMoveOnPathCircle_Construct(Word self, Word a1) { return callVia<BotStateMoveOnPathCircle*>(k3_009BC960, 0x9BC960, self, {a1}); }
inline BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructWithStates(Word self, Word a1) { return callVia<BotApproachMoveOnPath*>(k3_009BCC60, 0x9BCC60, self, {a1}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline float BotApproach_CircleSteer(Word self, Word a1, Word a2, Word a3, Word a4) { return callFloatVia(k3_009FBB20, 0x9FBB20, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, 0x9FD050, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return call<Object_12*>(0x42E740, self); }
inline Object_20* WeaponDirector_CommandPathCursor(Word self, Word a1) { return call<Object_20*>(0x71BFF0, self, {a1}); }
inline s32 WeaponDirector_EndCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071E430, 0x71E430, self, {a1, a2}); }
inline s32 PathObject_GetEntity(Word self) { return call<s32>(0x7ACA30, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x860710, self, edx_, {a1}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
