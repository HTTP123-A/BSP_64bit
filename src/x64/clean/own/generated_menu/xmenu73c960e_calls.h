// xmenu73c960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu73c960e_types.h"

namespace game::xmenu73c960e {
constexpr u32 kTable_LocaleTableManager = game::exe::var::rdata::rdata_CFF140;   // table of functions
constexpr u32 kText_SETGUINAME_s_s = game::exe::var::text::SETGUINAME_s_s;   // "--- SETGUINAME: %s -> %s"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline u8& g_F87152 = global<u8>(game::exe::var::showsAll);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 Singleton_Register(Word self) { return callVia<s32>(k3_00736540, game::exe::fn::app::BSP_Singleton_Register_00f8bc4c, self); }
inline s32 Singleton_Unregister(Word self) { return callVia<s32>(k3_007365E0, game::exe::fn::app::BSP_Singleton_Unregister_00f8bc4c, self); }
inline s32 StringMap_Clear(Word self) { return callVia<s32>(k3_0073C240, game::exe::fn::other::BSP_StringMap_Clear, self); }
inline s32 SessionMessage84_Destroy(Word self) { return callVia<s32>(k3_00765B70, game::exe::fn::network::BSP_SessionMessage84_Destroy, self); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 SessionMessage_SETGUINAME_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077CCC0, game::exe::fn::hud::BSP_SessionMessage_SETGUINAME_Construct, self, {a1, a2, a3}); }
inline s32 MovieKeyframe_SetEvent(Word self, Word a1) { return callVia<s32>(k3_0078E540, game::exe::fn::app::BSP_MovieKeyframe_SetEvent, self, {a1}); }
inline s32 MovieCameraKeyframe_Begin(Word self, Word a1, Word a2) { return callVia<s32>(k3_00791020, game::exe::fn::menu::beginKey, self, {a1, a2}); }
inline s32 MovieCameraKeyframe_EvaluatePosition(Word self) { return callVia<s32>(k3_00795650, game::exe::fn::menu::moveKey, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline Object_6* EntityAncestor(Word self, Word a1) { return callVia<Object_6*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
}
}
