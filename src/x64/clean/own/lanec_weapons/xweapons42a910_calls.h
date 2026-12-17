// xweapons42a910_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons42a910_types.h"

namespace game::xweapons42a910 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_BotTaskDiveBomb = game::exe::var::rdata::rdata_D20E08;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_ = game::exe::var::rdata::rdata_D20E04;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb__ = game::exe::var::rdata::rdata_D20D28;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb___ = game::exe::var::rdata::rdata_D20CA0;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb____ = game::exe::var::rdata::rdata_D20CE8;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_____ = game::exe::var::rdata::rdata_D20CC8;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb______ = game::exe::var::rdata::rdata_D20D04;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_______ = game::exe::var::rdata::rdata_D20C84;   // table of functions
constexpr u32 kTable_WeaponDirector = game::exe::vtable::DirectorSettingMessage;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_DiveBomb_aimdive = game::exe::var::text::DiveBomb_aimdive;   // "DiveBomb/aimdive"
constexpr u32 kText_DiveBomb_aimglide = game::exe::var::text::DiveBomb_aimglide;   // "DiveBomb/aimglide"
constexpr u32 kText_DiveBomb_attackrun = game::exe::var::text::DiveBomb_attackrun;   // "DiveBomb/attackrun"
constexpr u32 kText_DiveBomb_done = game::exe::var::text::DiveBomb_done;   // "DiveBomb/done"
constexpr u32 kText_DiveBomb_flyabove = game::exe::var::text::DiveBomb_flyabove;   // "DiveBomb/flyabove"
constexpr u32 kText_DiveBomb_goaway = game::exe::var::text::DiveBomb_goaway;   // "DiveBomb/goaway"
constexpr u32 kText_DiveBomb_prepare = game::exe::var::text::DiveBomb_prepare;   // "DiveBomb/prepare"
constexpr u32 kText_DiveBomb_turndown = game::exe::var::text::DiveBomb_turndown;   // "DiveBomb/turndown"
constexpr u32 kText_MultiBomb_GenerateRealAmmo_d = game::exe::var::text::MultiBomb_GenerateRealAmmo_d;   // "  MultiBomb  GenerateRealAmmo: %d"
constexpr u32 kText_TorpedoStock = game::exe::var::text::TorpedoStock;   // "TorpedoStock"
constexpr u32 kText_ZigZag = game::exe::var::text::ZigZag;   // "ZigZag"
constexpr u32 kText_artillery = game::exe::var::text::artillery;   // "artillery"
constexpr u32 kText_attackmove = game::exe::var::strings::attackMove;   // "attackmove"
constexpr u32 kText_clearorders = game::exe::var::text::clearorders;   // "clearorders"
constexpr u32 kText_cleartarget = game::exe::var::text::cleartarget;   // "cleartarget"
constexpr u32 kText_follow_DiveBomb = game::exe::var::text::follow_DiveBomb;   // "follow (DiveBomb)"
constexpr u32 kText_moveto = game::exe::var::text::moveto;   // "moveto"
constexpr u32 kText_moveto_DiveBomb = game::exe::var::text::moveto_DiveBomb;   // "moveto (DiveBomb)"
constexpr u32 kText_pUF = game::exe::var::text::pUF;   // "pUF"
constexpr u32 kText_repair = game::exe::var::text::repair;   // "repair"
constexpr u32 kText_retreat = game::exe::var::text::retreat;   // "retreat"
constexpr u32 kText_settarget = game::exe::var::text::settarget;   // "settarget"
constexpr u32 kText_stop = game::exe::var::text::stop;   // "stop"
constexpr u32 kText_torpedo = game::exe::var::text::torpedo;   // "torpedo"
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(game::exe::var::theGame);
namespace exe {
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline float DiveBombApproach_Construct(Word self, Word a1, Word a2) { return callFloatVia(k3_009C3EA0, game::exe::fn::weapons::BSP_DiveBombApproach_Construct, self, {a1, a2}); }
inline s32 BotStateDiveBombAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009C4140, game::exe::fn::weapons::BSP_BotStateDiveBombAttackRun_Construct, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return callVia<s32>(k3_00B664B0, game::exe::fn::planes::pushNumber, self, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 MovieAction_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_00465B60, game::exe::fn::movie::newAction, self, {a1}); }
inline s32 Matrix_MultiplyInto(Word self, Word a1) { return callVia<s32>(k3_0047C210, game::exe::fn::other::BSP_Matrix_MultiplyInto, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, game::exe::fn::gun::isArtillery, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 Object_SetVec3Pair60(Word self, Word a1) { return callVia<s32>(k3_006E05F0, game::exe::fn::other::BSP_Object_SetVec3Pair60, self, {a1}); }
inline s32 MultipleBombPlatform_KillRackRound(Word self, Word a1) { return callVia<s32>(k3_006E3790, game::exe::fn::weapons::BSP_MultipleBombPlatform_KillRackRound, self, {a1}); }
inline s32 Entity_ChildLocalFrame(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::app::BSP_Entity_ChildLocalFrame_006e5a80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Projectile_BindOwner(Word self, Word a1) { return callVia<s32>(k3_006E6BB0, game::exe::fn::shot::setOwner, self, {a1}); }
inline bool Gun_IsOperational(Word self) { return callVia<bool>(k3_00729F10, game::exe::fn::gun::isOperational, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Unit_GetPropertyReconLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779BB0, game::exe::fn::entity::property, self, {a1, a2}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline s32 Ship_CountLoadedTorpedoTubes(Word self) { return callVia<s32>(k3_00810E90, game::exe::fn::unit::loadedTubes, self); }
inline s32 function_8DA530(Word self) { return callVia<s32>(k3_008DA530, game::exe::fn::other::fn_8DA530, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
}
}
