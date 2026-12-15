// xmenu73c960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenu73c960e_types.h"

namespace game::xmenu73c960e {
constexpr u32 kTable_LocaleTableManager = 0xCFF140;   // table of functions
constexpr u32 kText_SETGUINAME_s_s = 0xD03E38;   // "--- SETGUINAME: %s -> %s"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline u8& g_F87152 = global<u8>(0xF87152);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x429790, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 Singleton_Register(Word self) { return call<s32>(0x736540, self); }
inline s32 Singleton_Unregister(Word self) { return call<s32>(0x7365E0, self); }
inline s32 StringMap_Clear(Word self) { return call<s32>(0x73C240, self); }
inline s32 SessionMessage84_Destroy(Word self) { return call<s32>(0x765B70, self); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return call<s32>(0x77C7B0, self, {a1, a2}); }
inline s32 SessionMessage_SETGUINAME_Construct(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77CCC0, self, {a1, a2, a3}); }
inline s32 MovieKeyframe_SetEvent(Word self, Word a1) { return call<s32>(0x78E540, self, {a1}); }
inline s32 MovieCameraKeyframe_Begin(Word self, Word a1, Word a2) { return call<s32>(0x791020, self, {a1, a2}); }
inline s32 MovieCameraKeyframe_EvaluatePosition(Word self) { return call<s32>(0x795650, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline Object_6* EntityAncestor(Word self, Word a1) { return call<Object_6*>(0x923810, self, {a1}); }
}
}
