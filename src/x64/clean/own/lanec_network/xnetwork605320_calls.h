// xnetwork605320_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetwork605320_types.h"

namespace game::xnetwork605320 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudScoreRow_Destroy(Word self) { return call<s32>(0x60DE10, self); }
inline s32 HudScoreRow_Assign(Word self, Word a1) { return call<s32>(0x60DFB0, self, {a1}); }
inline HudScoreRow* STL_HudScoreRowVector_CopyForward(Word a1, Word a2, Word a3) { return call<HudScoreRow*>(0x60F0F0, 0, {a1, a2, a3}); }
inline s32 STL_HudScoreRowVector_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x60F6E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Tree_NodeConstruct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x614FF0, self, {a1, a2, a3, a4, a5}); }
inline Object_20* function_616440(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_20*>(0x616440, self, {a1, a2, a3, a4}); }
inline Object_9* Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<Object_9*>(0x6952A0, self, edx_); }
}
}
