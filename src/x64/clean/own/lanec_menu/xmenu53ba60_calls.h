// xmenu53ba60_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu53ba60_types.h"

namespace game::xmenu53ba60 {

namespace exe {
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 function_541370(Word self) { return callVia<s32>(k3_00541370, game::exe::fn::other::fn_541370, self); }
inline Object_10* function_541790(Word self) { return callVia<Object_10*>(k3_00541790, game::exe::fn::other::fn_541790, self); }
inline s32 DebugTextList_DeleteRows(Word self) { return callVia<s32>(k3_00542620, game::exe::fn::hud::BSP_DebugTextList_DeleteRows, self); }
inline s32 function_543BB0() { return callVia<s32>(k3_00543BB0, game::exe::fn::menu::fn_543BB0, 0); }
inline s32 TMPL_ByteSboPair_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00543C20, game::exe::fn::other::TMPL_ByteSboPair_DestroyRange_00543c20, self, edx_, {a1, a2}); }
inline s32 TMPL_ByteSboPair_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00543CA0, game::exe::fn::other::TMPL_ByteSboPair_Copy_00543ca0, 0, {a1, a2, a3}); }
inline Object_8* TMPL_ByteSboPair_CopyBackward(Word a1, Word a2, Word a3) { return callVia<Object_8*>(k3_00543CF0, game::exe::fn::other::TMPL_ByteSboPair_CopyBackward_00543cf0, 0, {a1, a2, a3}); }
inline Object_10* TMPL_ByteSboPair_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_10*>(k3_00543D40, game::exe::fn::app::TMPL_ByteSboPair_UninitCopy_00543d40, self, edx_, {a1, a2, a3, a4}); }
inline s32 TMPL_ByteSboPair_Fill(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::TMPL_ByteSboPair_Fill_005443b0, 0, {a1, a2, a3}); }
inline s32 TMPL_ByteSboPair_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005443F0, game::exe::fn::app::TMPL_ByteSboPair_UninitFillN_005443f0, self, edx_, {a1, a2, a3, a4}); }
inline Object_10* function_5446F0(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_005446F0, game::exe::fn::menu::fn_5446F0, 0, {a1, a2, a3}); }
inline Object_10* function_544820(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_10*>(k3_00544820, game::exe::fn::menu::fn_544820, self, {a1, a2, a3, a4, a5}); }
inline Object_10* function_544880(Word self, Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_00544880, game::exe::fn::menu::fn_544880, self, {a1, a2, a3}); }
inline s32 function_5448C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005448C0, game::exe::fn::other::fn_5448C0, 0, {a1, a2, a3}); }
inline Object_10* function_544A40(Word self, Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_00544A40, game::exe::fn::other::fn_544A40, self, {a1, a2, a3}); }
inline s32 TMPL_ByteSboPairVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00544B60, game::exe::fn::other::TMPL_ByteSboPairVector_InsertN_00544b60, self, {a1, a2, a3, a4}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
