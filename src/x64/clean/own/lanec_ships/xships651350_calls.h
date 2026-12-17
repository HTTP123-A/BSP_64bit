// xships651350_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships651350_types.h"

namespace game::xships651350 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<Object_27>& g_E188A8 = global<Ref<Object_27>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline Object_19* function_659C30(Word a1, Word a2, Word a3) { return callVia<Object_19*>(k3_00659C30, game::exe::fn::menu::fn_659C30, 0, {a1, a2, a3}); }
inline Object_17* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_00659D40, game::exe::fn::other::STL_List_BuyNode_00659D40, 0, {a1, a2, a3}); }
inline s32 function_663050(Word self, Word a1) { return callVia<s32>(k3_00663050, game::exe::fn::other::fn_663050, self, {a1}); }
inline s32 function_6632D0(Word self, Word a1) { return callVia<s32>(k3_006632D0, game::exe::fn::other::slotListGrow, self, {a1}); }
inline s32 function_665040(Word self, Word a1) { return callVia<s32>(k3_00665040, game::exe::fn::other::fn_665040, self, {a1}); }
inline s32 STL_allocator_construct(Word a1, Word a2) { return callVia<s32>(k3_00669FF0, game::exe::fn::other::STL_allocator_construct_00669FF0, 0, {a1, a2}); }
inline s32 HudTacticalSheetScreen_Close(Word self) { return callVia<s32>(k3_0067AFD0, game::exe::fn::tacticalSheet::turnPage, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
}
