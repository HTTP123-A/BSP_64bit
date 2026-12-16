// xai9c26d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c26d0e_types.h"

namespace game::xai9c26d0e {
constexpr u32 kTable_BotStateDogfightMoveTo = 0xD20B24;   // table of functions
constexpr u32 kTable_BotStateDogfightMoveTo_ = 0xD20B0C;   // table of functions
constexpr u32 kTable_BotStateFollow = 0xD20AB8;   // table of functions
constexpr u32 kTable_BotStateMoveTo = 0xD20AEC;   // table of functions
constexpr u32 kTable_BotStateMoveTo_ = 0xD20AD4;   // table of functions
constexpr u32 kTable_BotTaskMoveTo = 0xD20B48;   // table of functions
constexpr u32 kTable_BotTaskMoveTo_ = 0xD20B44;   // table of functions
constexpr u32 kTable_BotTaskMoveTo__ = 0xD20A80;   // table of functions
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_MotherShipSite = 0xCF89B4;   // table of functions
constexpr u32 kText_circle_moveto = 0xD20978;   // "circle (moveto)"
constexpr u32 kText_diffAlt = 0xD209F4;   // "diffAlt"
constexpr u32 kText_follow_moveto = 0xD20988;   // "follow (moveto)"
constexpr u32 kText_minAlt = 0xD209FC;   // "minAlt"
constexpr u32 kText_moveto_moveto = 0xD20998;   // "moveto (moveto)"
constexpr u32 kText_refDist = 0xD209EC;   // "refDist"
constexpr u32 kText_target = 0xCFD964;   // "target"
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline float BotState_BlendDesiredSpeed(Word self, Word a1, Word a2, Word a3) { return callFloat(0x9BECD0, self, {a1, a2, a3}); }
inline s32 BotApproachMoveTo_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9C1C30, self, {a1, a2}); }
inline s32 BotApproachMoveTo_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9C1DC0, self, {a1, a2}); }
inline float BotApproachMoveTo_TargetSpeed(Word self) { return callFloatVia(k3_009C23B0, 0x9C23B0, self); }
inline s32 BotStateMoveToCircle_Construct(Word self, Word a1) { return callVia<s32>(k3_009C25D0, 0x9C25D0, self, {a1}); }
inline s32 BotTaskMoveTo_DestructApproachBlock(Word self) { return callVia<s32>(k3_009C2880, 0x9C2880, self); }
inline s32 BotTaskMoveTo_DestructBody(Word self) { return callVia<s32>(k3_009C2920, 0x9C2920, self); }
inline BotStateFollow* BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<BotStateFollow*>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline BotStateMoveTo* BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<BotStateMoveTo*>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline float BotApproach_CircleSteer(Word self, Word a1, Word a2, Word a3, Word a4) { return callFloatVia(k3_009FBB20, 0x9FBB20, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, 0x410630, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
}
}
