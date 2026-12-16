#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h561eb0_types.h"

namespace game::h561eb0 {
constexpr u32 kText_name_Text = game::exe::var::text::name_Text;   // "name_Text"
constexpr u32 kText_rank_Text = game::exe::var::text::rank_Text;   // "rank_Text"
constexpr u32 kText_value_Text = game::exe::var::text::value_Text;   // "value_Text"
inline s32& g_E19430 = global<s32>(game::exe::var::data::filter);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_Clear(Word self) { return call<s32>(game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline Object_8* GuiWidget_GetSize(Word self) { return call<Object_8*>(game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetHitClipRectFromWidget(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::hud::BSP_GuiWidget_SetHitClipRectFromWidget, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<String*>(game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline s32 LeaderboardsScreen_MoveSelection(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00561860, game::exe::fn::other::BSP_LeaderboardsScreen_MoveSelection, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_SetWidgetAlphas(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683330, game::exe::fn::hud::BSP_GuiScroller_SetWidgetAlphas, self, {a1, a2, a3}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
