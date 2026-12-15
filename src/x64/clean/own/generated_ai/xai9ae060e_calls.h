// xai9ae060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9ae060e_types.h"

namespace game::xai9ae060e {
constexpr u32 kTable_BotTaskDropKamikaze = 0xD1FC68;   // table of functions
constexpr u32 kTable_BotTaskDropKamikaze_ = 0xD1FC64;   // table of functions
constexpr u32 kText_attackDist = 0xD1FB44;   // "attackDist"
constexpr u32 kText_currentAvoidFlag = 0xD1FB04;   // "currentAvoidFlag"
constexpr u32 kText_insideAttackRange = 0xD1FB24;   // "insideAttackRange"
constexpr u32 kText_startDist = 0xD1FB50;   // "startDist"
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
constexpr u32 kText_targetDist = 0xD1FB38;   // "targetDist"
constexpr u32 kText_targetHdg = 0xD1FB18;   // "targetHdg"
constexpr u32 kText_targetLock = 0xD1FB5C;   // "targetLock"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
namespace exe {
inline bool BotTask_BreakOffAllowedForUnit(Word self) { return call<bool>(0x99C230, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return call<s32>(0x99D060, self, {a1}); }
inline s32 BotApproachDropKamikaze_ConstructFromBag(Word self, Word a1, Word a2) { return call<s32>(0x9AD920, self, {a1, a2}); }
inline s32 BotTaskDropKamikaze_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9ADBF0, self, {a1, a2}); }
inline bool BotStateDropKamikazeFollow_ReleasePending(Word self) { return call<bool>(0x9ADCC0, self); }
inline bool BotTaskDropKamikaze_IsAttackState(Word self, Word a1) { return call<bool>(0x9ADD40, self, {a1}); }
inline s32 BotStateDropKamikazeFollow_ArmRelease(Word self) { return call<s32>(0x9AE060, self); }
inline s32 BotTaskDropKamikaze_SetState(Word self, Word a1) { return call<s32>(0x9AE290, self, {a1}); }
inline s32 BotApproachDropKamikaze_Save(Word self, Word a1) { return call<s32>(0x9AE2D0, self, {a1}); }
inline s32 BotTaskDropKamikaze_EnterEngagedState(Word self) { return call<s32>(0x9AE530, self); }
inline float BotStateFollow_WaitValue(Word self) { return callFloat(0x9BE3E0, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9BEAA0, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return call<s32>(0x9F9980, self, {a1}); }
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9FACC0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return call<s32>(0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return call<s32>(0x411450, self, {a1, a2}); }
inline Object_9* CommandTarget_ResolveObject(Word self) { return call<Object_9*>(0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return call<s32>(0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return call<CommandTarget*>(0x71EB60, self); }
inline bool PilotControl_AltLoadoutActive(Word self) { return call<bool>(0x7B58D0, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return call<bool>(0x7B8AD0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloat(0x7C47F0, self); }
}
}
