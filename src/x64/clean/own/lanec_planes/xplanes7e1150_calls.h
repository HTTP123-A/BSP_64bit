// xplanes7e1150_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7e1150_types.h"

namespace game::xplanes7e1150 {
constexpr u32 kFunction_CDDE70 = game::exe::fn::shared::fn_CDDE70;
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_PilotBotSettings = game::exe::var::text::PilotBotSettings;   // "PilotBotSettings"
constexpr u32 kText_d = game::exe::var::text::formatOfInteger;   // "%d"
constexpr u32 kText_dist_2f = game::exe::var::text::dist_2f;   // "dist %.2f"
constexpr u32 kText_enablealtrnd = game::exe::var::text::enablealtrnd;   // "enablealtrnd"
constexpr u32 kText_from = game::exe::var::text::from;   // " from "
constexpr u32 kText_maxattackalt = game::exe::var::text::maxattackalt;   // "maxattackalt"
constexpr u32 kText_maxreleasealt = game::exe::var::text::maxreleasealt;   // "maxreleasealt"
constexpr u32 kText_maxtravelalt = game::exe::var::text::maxtravelalt;   // "maxtravelalt"
constexpr u32 kText_newattackalt = game::exe::var::text::newattackalt;   // "newattackalt"
constexpr u32 kText_newreleasealt = game::exe::var::text::newreleasealt;   // "newreleasealt"
constexpr u32 kText_newtravelalt = game::exe::var::text::newtravelalt;   // "newtravelalt"
constexpr u32 kText_newtravelspd = game::exe::var::text::newtravelspd;   // "newtravelspd"
constexpr u32 kText_pos_x_0f_y_0f_z_0f = game::exe::var::text::pos_x_0f_y_0f_z_0f;   // " pos x%.0f y%.0f z%.0f"
constexpr u32 kText_travelspeed = game::exe::var::text::travelspeed;   // "travelspeed"
constexpr u32 kText_unit = game::exe::var::text::unit;   // " unit "
constexpr u32 kText_x = game::exe::var::rdata::rdata_D08B40;   // "x|"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D08B7C;   // " #"
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D08B78;   // " ("
constexpr u32 kText_x___ = game::exe::var::rdata::rdata_CF3A84;   // " x "
inline String& g_F87448 = global<String>(game::exe::var::data::data_F87448);
inline u8& g_F87450 = global<u8>(game::exe::var::data::data_F87450);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, game::exe::fn::other::BSP_FormatToBuffer32, 0, {Word(a)...}); }
inline s32 STL_String_AppendSubstr(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C90D0, game::exe::fn::other::STL_String_AppendSubstr_004c90d0, self, {a1, a2, a3}); }
inline s32 std__operator(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0860, game::exe::fn::shared::std_operator, 0, {a1, a2, a3}); }
template <class... A> s32 FormatString64(A... a) { return callVia<s32>(k3_004E60E0, game::exe::fn::other::BSP_FormatString64, 0, {Word(a)...}); }
inline Object_32* CommandTarget_ResolveObject(Word self) { return callVia<Object_32*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline Vec3* TargetDescriptor_ResolvePosition(Word self, Word a1) { return callVia<Vec3*>(k3_006F7DD0, game::exe::fn::orderTarget::position, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B7CC0, game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, self, {a1, a2}); }
inline LegacySboString* BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<LegacySboString*>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline s32 WeaponController_FirstSlotOrdnance(Word self) { return callVia<s32>(k3_007C3F60, game::exe::fn::weapons::BSP_WeaponController_FirstSlotOrdnance, self); }
inline Object_2* function_7E1D30(Word self, Word edx_, Word a1) { return callRegistersVia<Object_2*>(k3_007E1D30, game::exe::fn::planes::fn_7E1D30, self, edx_, {a1}); }
inline Object_2* ObserverSet_Remove(Word self, Word a1) { return callVia<Object_2*>(k3_007E29A0, game::exe::fn::other::BSP_ObserverSet_Remove_007e29a0, self, {a1}); }
inline LegacySboString* DebugString_AppendLabel(Word a1, Word a2, Word a3) { return callVia<LegacySboString*>(k3_007F3D40, game::exe::fn::other::BSP_DebugString_AppendLabel, 0, {a1, a2, a3}); }
inline DebugString* DebugString_FromInt(Word self, Word edx_) { return callRegistersVia<DebugString*>(k3_007F3DF0, game::exe::fn::other::BSP_DebugString_FromInt, self, edx_); }
inline s32 GameEntity_PlaceInWorld(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00928860, game::exe::fn::other::BSP_GameEntity_PlaceInWorld_00928860, self, {a1, a2, a3}); }
}
}
