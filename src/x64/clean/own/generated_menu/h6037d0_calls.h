#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6037d0_types.h"

namespace game::h6037d0 {
constexpr u32 kText_felkialtojel_Text = game::exe::var::text::felkialtojel_Text;   // "felkialtojel_Text"
namespace exe {
inline GuiWidget* STL_inst_A9BE00(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Object_8* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GuiWidget* STL_inst(Word self) { return callVia<GuiWidget*>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline HudPauseScreen* AwardTracker_GetSingleton(Word self) { return callVia<HudPauseScreen*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 function_5FCE00(Word self) { return callVia<s32>(k3_005FCE00, game::exe::fn::other::fn_5FCE00, self); }
inline Object_10* function_5FD220(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_005FD220, game::exe::fn::menu::fn_5FD220, self, {a1, a2}); }
inline s32 function_5FD650(Word self) { return callVia<s32>(k3_005FD650, game::exe::fn::menu::fn_5FD650, self); }
inline s32 function_5FF5D0(Word self, Word a1) { return callVia<s32>(k3_005FF5D0, game::exe::fn::menu::fn_5FF5D0, self, {a1}); }
inline s32 STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<s32>(k3_006002B0, game::exe::fn::script::STL_StringMapCI_Subscript_006002B0, self, {a1}); }
inline s32 HudPauseScreen_HintMapPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FB0, game::exe::fn::hud::BSP_HudPauseScreen_HintMapPair_00690fb0, self, {a1, a2}); }
}
}
