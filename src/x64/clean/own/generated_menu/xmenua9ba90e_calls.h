// xmenua9ba90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua9ba90e_types.h"

namespace game::xmenua9ba90e {

namespace exe {
inline s32 GuiListbox_ApplyWidgetState(Word a1, Word a2) { return callVia<s32>(k3_00A9B340, game::exe::fn::hud::BSP_GuiListbox_ApplyWidgetState, 0, {a1, a2}); }
inline Object_11* GuiWidget_ListAllocateNode(Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_00A9B790, game::exe::fn::planes::BSP_GuiWidget_ListAllocateNode, 0, {a1, a2, a3}); }
inline s32 GuiWidget_ListRemoveMatchingValues(Word self, Word a1) { return callVia<s32>(k3_00A9BD50, game::exe::fn::hud::BSP_GuiWidget_ListRemoveMatchingValues, self, {a1}); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return callVia<s32>(k3_00A9C740, game::exe::fn::hud::BSP_GuiListbox_SelectRow, self, {a1}); }
inline s32 GuiListbox_ScrollBy(Word self, Word a1) { return callVia<s32>(k3_00A9CC50, game::exe::fn::hud::BSP_GuiListbox_ScrollBy, self, {a1}); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CEB0, game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_00A9D480, game::exe::fn::other::STL_xlen_throw_00a9d480, self, {a1}); }
inline s32 STL_List_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A9D560, game::exe::fn::other::STL_List_InsertRange_00a9d560, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_14* function_A9D6C0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00A9D6C0, game::exe::fn::menu::fn_A9D6C0, self, {a1, a2, a3, a4}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_SelectHighlightWidget(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AA0F50, game::exe::fn::guiManager::selectHighlightWidget, self, {a1}); }
inline Object_9* GuiWidget_GetSize(Word self) { return callVia<Object_9*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Object_13* GuiWidget_GetLocalPosition(Word self) { return callVia<Object_13*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return callVia<s32>(k3_00AA78F0, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, self, {a1}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline s32 GuiWidget_AttachChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAA5A0, game::exe::fn::menu::attach, self, {a1, a2}); }
inline s32 GuiWidget_FitRelativeToSource(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AC0820, game::exe::fn::menu::fitHighlight, self, edx_, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
