// xcamera_and_inputa943d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa943d0_types.h"

namespace game::xcamera_and_inputa943d0 {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D5B638;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 STL_rotate_ptr(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA1E60, game::exe::fn::other::STL_rotate_ptr_00aa1e60, self, edx_, {a1, a2, a3}); }
inline bool GuiWidget_NameLess(Word a1, Word a2) { return callVia<bool>(k3_00AA2420, game::exe::fn::hud::BSP_GuiWidget_NameLess, 0, {a1, a2}); }
inline s32 STL_Med3_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA2A30, game::exe::fn::hud::STL_Med3_WidgetByName_00aa2a30, self, edx_, {a1, a2}); }
inline s32 STL_PushHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA2A90, game::exe::fn::hud::STL_PushHeap_WidgetByName_00aa2a90, self, edx_, {a1, a2, a3}); }
inline s32 STL_Median_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA2D90, game::exe::fn::hud::STL_Median_WidgetByName_00aa2d90, self, edx_, {a1, a2}); }
inline s32 STL_AdjustHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA2E30, game::exe::fn::hud::STL_AdjustHeap_WidgetByName_00aa2e30, self, edx_, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
