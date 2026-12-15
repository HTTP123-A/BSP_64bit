// xai9be150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9be150e_types.h"

namespace game::xai9be150e {
constexpr u32 kTable_BotApproachMoveTo = 0xD209CC;   // table of functions
constexpr u32 kTable_BotStateMoveToCircle = 0xD20A9C;   // table of functions
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kText_altOffset = 0xD20894;   // "altOffset"
constexpr u32 kText_closingComplete = 0xD20A54;   // "closingComplete"
constexpr u32 kText_closingTime = 0xD20A34;   // "closingTime"
constexpr u32 kText_diffAlt = 0xD209F4;   // "diffAlt"
constexpr u32 kText_follow_2f_2f = 0xD209D8;   // "follow: %.2f  %.2f"
constexpr u32 kText_minAlt = 0xD209FC;   // "minAlt"
constexpr u32 kText_refDist = 0xD209EC;   // "refDist"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_targetentity = 0xD04F30;   // "targetentity"
constexpr u32 kText_targetpos = 0xD20A28;   // "targetpos"
constexpr u32 kText_updateTrgPosTimer = 0xD20A40;   // "_updateTrgPosTimer"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline float& g_F8A544 = global<float>(0xF8A544);
inline float& g_F8A548 = global<float>(0xF8A548);
inline float& g_F8A54C = global<float>(0xF8A54C);
inline float& g_F8A550 = global<float>(0xF8A550);
inline u8& g_F8A554 = global<u8>(0xF8A554);
inline float& g_F8A558 = global<float>(0xF8A558);
inline float& g_F8A55C = global<float>(0xF8A55C);
inline float& g_F8A560 = global<float>(0xF8A560);
inline float& g_F8A564 = global<float>(0xF8A564);
inline u32& g_F8A568 = global<u32>(0xF8A568);
inline float& g_F8A56C = global<float>(0xF8A56C);
inline float& g_F8A570 = global<float>(0xF8A570);
inline float& g_F8A574 = global<float>(0xF8A574);
inline float& g_F8A578 = global<float>(0xF8A578);
inline u8& g_F8A57C = global<u8>(0xF8A57C);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloat(0x99B630, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloat(0x9A1A20, self); }
inline BotPathLegManager* BotPathLegManager_Get(Word self) { return call<BotPathLegManager*>(0x9BD400, self); }
inline BotFollowParameters* BotFollowParameters_Copy(Word self, Word a1) { return call<BotFollowParameters*>(0x9BE150, self, {a1}); }
inline s32 BotApproach_RefreshTarget(Word self) { return call<s32>(0x9BEBA0, self); }
inline float BotState_BlendDesiredSpeed(Word self, Word a1, Word a2, Word a3) { return callFloat(0x9BECD0, self, {a1, a2, a3}); }
inline float BotApproachMoveTo_TargetSpeed(Word self) { return callFloat(0x9C23B0, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return call<s32>(0x9F9CE0, self, {a1, a2}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return call<s32>(0x9F9E40, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return call<s32>(0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return call<s32>(0x9FB800, self, {a1, a2}); }
inline float BotPathLegManager_Altitude(Word self, Word a1, Word a2, Word a3) { return callFloat(0x9FC260, self, {a1, a2, a3}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return call<s32>(0x9FD050, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return call<s32>(0x4107B0, self); }
inline s32 TimeFreqPair_Read(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x410D80, self, {a1, a2, a3}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline PlaneSquadron* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<PlaneSquadron*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 TargetObserver_Destruct(Word self) { return call<s32>(0x42BCA0, self); }
inline Object_22* GameTuning_GetSingleton(Word self) { return call<Object_22*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return call<s32>(0x4BEF00, self, {a1}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline float Vector3_CompassHeading(Word self) { return callFloat(0x7B4E90, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return call<bool>(0x7B8AD0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloat(0x7C47F0, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return call<s32>(0x7ED260, self, {Word(a)...}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegisters<s32>(0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x860710, self, edx_, {a1}); }
inline PlaneSquadron* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<PlaneSquadron*>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
