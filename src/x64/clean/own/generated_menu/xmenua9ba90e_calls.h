// xmenua9ba90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua9ba90e_types.h"

namespace game::xmenua9ba90e {

namespace exe {
inline s32 GuiListbox_ApplyWidgetState(Word a1, Word a2) { return call<s32>(0xA9B340, 0, {a1, a2}); }
inline Object_11* GuiWidget_ListAllocateNode(Word a1, Word a2, Word a3) { return call<Object_11*>(0xA9B790, 0, {a1, a2, a3}); }
inline s32 GuiWidget_ListRemoveMatchingValues(Word self, Word a1) { return call<s32>(0xA9BD50, self, {a1}); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return call<s32>(0xA9C740, self, {a1}); }
inline s32 GuiListbox_ScrollBy(Word self, Word a1) { return call<s32>(0xA9CC50, self, {a1}); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(0xA9CEB0, self, {a1, a2}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0xA9D480, self, {a1}); }
inline s32 STL_List_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA9D560, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_14* function_A9D6C0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00A9D6C0, 0xA9D6C0, self, {a1, a2, a3, a4}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_SelectHighlightWidget(Word self, Word a1) { return call<GuiWidget*>(0xAA0F50, self, {a1}); }
inline Object_9* GuiWidget_GetSize(Word self) { return call<Object_9*>(0xAA6740, self); }
inline Object_13* GuiWidget_GetLocalPosition(Word self) { return call<Object_13*>(0xAA67F0, self); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(0xAA78F0, self, {a1}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline s32 GuiWidget_AttachChild(Word self, Word a1, Word a2) { return call<s32>(0xAAA5A0, self, {a1, a2}); }
inline s32 GuiWidget_FitRelativeToSource(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xAC0820, self, edx_, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
}
}
