// xmenu5ef4f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5ef4f0_types.h"

namespace game::xmenu5ef4f0 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline Ref<Object_4>& g_E198B8 = global<Ref<Object_4>>(game::exe::var::menus::options);
inline u8& g_E1AE75 = global<u8>(game::exe::var::menu::quitAnswerValue);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 OptionsScreen_ResetToDefaults(Word self) { return callVia<s32>(k3_005EFAB0, game::exe::fn::optionsScreen::resetToDefaults, self); }
inline s32 PlaneChaseCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_00605250, game::exe::fn::planes::BSP_PlaneChaseCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
}
