// xmenu61c7f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu61c7f0_types.h"

namespace game::xmenu61c7f0 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 STL_PushHeap_RewardsScoreRow_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0x61F920, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 STL_AdjustHeap_RewardsScoreRow_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0x622C60, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return call<s32>(0x4BF370, self, {a1}); }
inline s32 function_61E650(Word self, Word a1) { return call<s32>(0x61E650, self, {a1}); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return call<s32>(0x61F2C0, self); }
inline s32 ProfileBonusRecord_Assign(Word self, Word a1) { return call<s32>(0x61F4A0, self, {a1}); }
inline s32 RewardsScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F540, 0x61F540, self, {a1}); }
inline s32 function_6226F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6226F0, self, {a1, a2, a3, a4, a5}); }
inline s32 RewardsScoreRow_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00622790, 0x622790, self, {a1}); }
inline s32 STL_CopyBackward_RewardsScoreRow(Word a1, Word a2, Word a3) { return call<s32>(0x622AA0, 0, {a1, a2, a3}); }
}
}
