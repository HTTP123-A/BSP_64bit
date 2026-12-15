// xai9a1c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9a1c70e_types.h"

namespace game::xai9a1c70e {
constexpr u32 kTable_BotApproachCloseToShip = 0xD1F470;   // table of functions
constexpr u32 kTable_BotStateCloseToShipStayClose = 0xD1F4A0;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip = 0xD1F4D0;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip_ = 0xD1F4CC;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip__ = 0xD1F4DC;   // table of functions
constexpr u32 kTable_BotTaskCloseToShip___ = 0xD1F4D8;   // table of functions
constexpr u32 kTable_LandStateObserverVector = 0xCF5C94;   // table of functions
constexpr u32 kTable_ObservedOwnerBase = 0xCF5C20;   // table of functions
constexpr u32 kText_follow_CloseToShip = 0xD1F440;   // "follow (CloseToShip)"
constexpr u32 kText_moveto_CloseToShip = 0xD1F458;   // "moveto (CloseToShip)"
constexpr u32 kText_stayclose_CloseToShip = 0xD1F428;   // "stayclose (CloseToShip)"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return call<s32>(0x99C6F0, self, {a1, a2}); }
inline PointObserverElement* PointObserverElement_Construct(Word self, Word a1) { return call<PointObserverElement*>(0x9A1CA0, self, {a1}); }
inline BotApproachCloseToShip* BotApproachCloseToShip_Construct(Word self, Word a1, Word a2) { return call<BotApproachCloseToShip*>(0x9A1D60, self, {a1, a2}); }
inline s32 BotApproachCloseToShip_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9A1DC0, self, {a1, a2}); }
inline BotStateCloseToShipStayClose* BotStateCloseToShipStayClose_Construct(Word self, Word a1) { return call<BotStateCloseToShipStayClose*>(0x9A1F00, self, {a1}); }
inline bool BotStateCloseToShipStayClose_TryDropOrdnance(Word self, Word a1, Word a2) { return call<bool>(0x9A1FC0, self, {a1, a2}); }
inline BotTaskCloseToShip* BotTaskCloseToShip_ConstructApproachBlock(Word self, Word a1, Word a2) { return call<BotTaskCloseToShip*>(0x9A2500, self, {a1, a2}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return call<s32>(0x9F9980, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return call<s32>(0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproach_SteerToPoint(Word self, Word a1) { return call<s32>(0x9F9D90, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return call<s32>(0x9FB800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return call<s32>(0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return call<s32>(0x411E70, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline BotTaskCloseToShip* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<BotTaskCloseToShip*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloat(0x414EB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_18* Vector2f_Normalize(Word self, Word edx_) { return callRegisters<Object_18*>(0x4192E0, self, edx_); }
inline Object_5* GameTuning_GetSingleton(Word self) { return call<Object_5*>(0x42E740, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return call<s32>(0x64A610, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return call<bool>(0x7B8AD0, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return call<bool>(0x7B9140, self, {a1}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return call<s32>(0x7BBBA0, self); }
inline s32 Plane_ReloadBombPlatforms(Word self) { return call<s32>(0x7C1D80, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloat(0x7C47F0, self); }
inline s32 PilotControl_SetAttackMode(Word self, Word a1) { return call<s32>(0x7ED3F0, self, {a1}); }
}
}
