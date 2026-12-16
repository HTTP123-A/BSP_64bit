// xshared9b33d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9b33d0_types.h"

namespace game::xshared9b33d0 {
constexpr u32 kTable_BotApproachLevelBomb = 0xD200A8;   // table of functions
constexpr u32 kText_attackDist = 0xD1FB44;   // "attackDist"
constexpr u32 kText_bayDoorState = 0xD200B8;   // "bayDoorState"
constexpr u32 kText_calcHitPos = 0xD200AC;   // "calcHitPos"
constexpr u32 kText_currentAvoidFlag = 0xD1FB04;   // "currentAvoidFlag"
constexpr u32 kText_insideAttackRange = 0xD1FB24;   // "insideAttackRange"
constexpr u32 kText_releaseError = 0xD200C8;   // "releaseError"
constexpr u32 kText_releaseTime = 0xD200D8;   // "releaseTime"
constexpr u32 kText_startDist = 0xD1FB50;   // "startDist"
constexpr u32 kText_stop = 0xCFB5B8;   // "stop"
constexpr u32 kText_targetDist = 0xD1FB38;   // "targetDist"
constexpr u32 kText_targetHdg = 0xD1FB18;   // "targetHdg"
constexpr u32 kText_targetLock = 0xD1FB5C;   // "targetLock"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
namespace exe {
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, 0x9BDE40, self); }
inline s32 BotStateMoveTo_Tick(Word self, Word a1) { return call<s32>(0x9C18C0, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, 0x9FACC0, self, {a1, a2, a3}); }
inline s32 BotApproachTargetRef_ConstructFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FB3E0, 0x9FB3E0, self, {a1, a2, a3}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, 0x9FBA50, self, {a1, a2, a3, a4}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline Object_13* operator_new(Word a1) { return call<Object_13*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_9* GameTuning_GetSingleton(Word self) { return call<Object_9*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 TargetDescriptor_ResolvePosition(Word self, Word a1) { return call<s32>(0x6F7DD0, self, {a1}); }
inline TargetDescriptor* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<TargetDescriptor*>(k3_0071EB60, 0x71EB60, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, 0x7BBBA0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline bool PlaneSquadron_AnyCanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007ED790, 0x7ED790, self, {a1}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
}
}
