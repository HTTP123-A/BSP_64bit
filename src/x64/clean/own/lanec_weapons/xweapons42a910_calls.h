// xweapons42a910_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons42a910_types.h"

namespace game::xweapons42a910 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_BotTaskDiveBomb = 0xD20E08;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_ = 0xD20E04;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb__ = 0xD20D28;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb___ = 0xD20CA0;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb____ = 0xD20CE8;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_____ = 0xD20CC8;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb______ = 0xD20D04;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_______ = 0xD20C84;   // table of functions
constexpr u32 kTable_WeaponDirector = 0xCFD9C4;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_DiveBomb_aimdive = 0xD20DA8;   // "DiveBomb/aimdive"
constexpr u32 kText_DiveBomb_aimglide = 0xD20D94;   // "DiveBomb/aimglide"
constexpr u32 kText_DiveBomb_attackrun = 0xD20D44;   // "DiveBomb/attackrun"
constexpr u32 kText_DiveBomb_done = 0xD20DCC;   // "DiveBomb/done"
constexpr u32 kText_DiveBomb_flyabove = 0xD20D80;   // "DiveBomb/flyabove"
constexpr u32 kText_DiveBomb_goaway = 0xD20DBC;   // "DiveBomb/goaway"
constexpr u32 kText_DiveBomb_prepare = 0xD20D6C;   // "DiveBomb/prepare"
constexpr u32 kText_DiveBomb_turndown = 0xD20D58;   // "DiveBomb/turndown"
constexpr u32 kText_MultiBomb_GenerateRealAmmo_d = 0xCF9C54;   // "  MultiBomb  GenerateRealAmmo: %d"
constexpr u32 kText_TorpedoStock = 0xD09484;   // "TorpedoStock"
constexpr u32 kText_ZigZag = 0xD09458;   // "ZigZag"
constexpr u32 kText_artillery = 0xCFB3F4;   // "artillery"
constexpr u32 kText_attackmove = 0xCECCA8;   // "attackmove"
constexpr u32 kText_clearorders = 0xCF8AF4;   // "clearorders"
constexpr u32 kText_cleartarget = 0xCF8B00;   // "cleartarget"
constexpr u32 kText_follow_DiveBomb = 0xD20DDC;   // "follow (DiveBomb)"
constexpr u32 kText_moveto = 0xCFB54C;   // "moveto"
constexpr u32 kText_moveto_DiveBomb = 0xD20DF0;   // "moveto (DiveBomb)"
constexpr u32 kText_pUF = 0xCE5538;   // "pUF"
constexpr u32 kText_repair = 0xCFD994;   // "repair"
constexpr u32 kText_retreat = 0xCFB5D4;   // "retreat"
constexpr u32 kText_settarget = 0xCF8B0C;   // "settarget"
constexpr u32 kText_stop = 0xCFB5B8;   // "stop"
constexpr u32 kText_torpedo = 0xCFB414;   // "torpedo"
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(0xE188A8);
namespace exe {
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline float DiveBombApproach_Construct(Word self, Word a1, Word a2) { return callFloat(0x9C3EA0, self, {a1, a2}); }
inline s32 BotStateDiveBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009C4140, 0x9C4140, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return call<s32>(0xB664B0, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 MovieAction_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00465B60, 0x465B60, self, {a1}); }
inline s32 Matrix_MultiplyInto(Word self, Word a1) { return callVia<s32>(k3_0047C210, 0x47C210, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, 0x5459B0, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 Object_SetVec3Pair60(Word self, Word a1) { return call<s32>(0x6E05F0, self, {a1}); }
inline s32 MultipleBombPlatform_KillRackRound(Word self, Word a1) { return callVia<s32>(k3_006E3790, 0x6E3790, self, {a1}); }
inline s32 Entity_ChildLocalFrame(Word self, Word ebx_, Word a1) { return callWith<s32>(0x6E5A80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Projectile_BindOwner(Word self, Word a1) { return call<s32>(0x6E6BB0, self, {a1}); }
inline bool Gun_IsOperational(Word self) { return call<bool>(0x729F10, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Unit_GetPropertyReconLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779BB0, 0x779BB0, self, {a1, a2}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline s32 Ship_CountLoadedTorpedoTubes(Word self) { return call<s32>(0x810E90, self); }
inline s32 function_8DA530(Word self) { return call<s32>(0x8DA530, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, 0x923840, self); }
}
}
