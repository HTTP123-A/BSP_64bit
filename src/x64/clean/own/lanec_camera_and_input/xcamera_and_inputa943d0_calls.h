// xcamera_and_inputa943d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa943d0_types.h"

namespace game::xcamera_and_inputa943d0 {
constexpr u32 kTable_CG = 0xD5B638;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 STL_rotate_ptr(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA1E60, self, edx_, {a1, a2, a3}); }
inline bool GuiWidget_NameLess(Word a1, Word a2) { return call<bool>(0xAA2420, 0, {a1, a2}); }
inline s32 STL_Med3_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA2A30, self, edx_, {a1, a2}); }
inline s32 STL_PushHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA2A90, self, edx_, {a1, a2, a3}); }
inline s32 STL_Median_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA2D90, self, edx_, {a1, a2}); }
inline s32 STL_AdjustHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA2E30, self, edx_, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
