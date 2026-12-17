// xmenu61c7f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu61c7f0_types.h"

namespace game::xmenu61c7f0 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 STL_PushHeap_RewardsScoreRow_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::other::STL_PushHeap_RewardsScoreRow_0061F920, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 STL_AdjustHeap_RewardsScoreRow_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::other::STL_AdjustHeap_RewardsScoreRow_00622C60, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_004BF370, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, self, {a1}); }
inline s32 function_61E650(Word self, Word a1) { return callVia<s32>(k3_0061E650, game::exe::fn::other::fn_61E650, self, {a1}); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return callVia<s32>(k3_0061F2C0, game::exe::fn::other::BSP_RewardsScoreRow_DestroyStrings, self); }
inline s32 ProfileBonusRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F4A0, game::exe::fn::other::BSP_ProfileBonusRecord_Assign, self, {a1}); }
inline s32 RewardsScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F540, game::exe::fn::other::BSP_RewardsScoreRow_Assign, self, {a1}); }
inline s32 function_6226F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006226F0, game::exe::fn::mission::fn_6226F0, self, {a1, a2, a3, a4, a5}); }
inline s32 RewardsScoreRow_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00622790, game::exe::fn::other::BSP_RewardsScoreRow_CopyConstruct, self, {a1}); }
inline s32 STL_CopyBackward_RewardsScoreRow(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00622AA0, game::exe::fn::other::STL_CopyBackward_RewardsScoreRow_00622AA0, 0, {a1, a2, a3}); }
}
}
