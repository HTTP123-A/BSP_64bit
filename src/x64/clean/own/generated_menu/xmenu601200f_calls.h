// xmenu601200f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu601200f_types.h"

namespace game::xmenu601200f {
constexpr u32 kText_AAAAAA = game::exe::var::text::AAAAAA;   // "AAAAAA"
constexpr u32 kText_button_Icon = game::exe::var::text::button_Icon;   // "button_Icon"
constexpr u32 kText_felkialtojel_Text = game::exe::var::text::felkialtojel_Text;   // "felkialtojel_Text"
constexpr u32 kText_hint_Text = game::exe::var::text::hint_Text;   // "hint_Text"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiListbox_ClearItems(Word self) { return callVia<s32>(k3_00A9BF90, game::exe::fn::hud::BSP_GuiListbox_ClearItems, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiListbox_EnablePaging(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_GuiListbox_EnablePaging, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_18* GuiWidget_GetSize(Word self) { return callVia<Object_18*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 function_4B7DE0(Word self) { return callVia<s32>(k3_004B7DE0, game::exe::fn::other::fn_4B7DE0, self); }
inline Object_19* PooledStringList_AllocateSentinel() { return callVia<Object_19*>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004D26A0, game::exe::fn::render::BSP_RenderAliasList_InsertRange, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline Object_12* AwardTracker_GetSingleton(Word self) { return callVia<Object_12*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline AwardTracker* function_5FD120(Word self, Word a1) { return callVia<AwardTracker*>(k3_005FD120, game::exe::fn::other::fn_5FD120, self, {a1}); }
inline Object_21* function_5FD4B0(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_005FD4B0, game::exe::fn::menu::fn_5FD4B0, self, {a1, a2}); }
inline s32 HintDefinition_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005FE010, game::exe::fn::app::BSP_HintDefinition_CopyConstruct_005fe010, self, {a1}); }
inline s32 function_5FE9E0(Word self, Word a1) { return callVia<s32>(k3_005FE9E0, game::exe::fn::other::fn_5FE9E0, self, {a1}); }
inline String* function_5FF5D0(Word self, Word a1) { return callVia<String*>(k3_005FF5D0, game::exe::fn::menu::fn_5FF5D0, self, {a1}); }
inline s32 function_5FFB20(Word self, Word a1) { return callVia<s32>(k3_005FFB20, game::exe::fn::menu::fn_5FFB20, self, {a1}); }
inline Object_20* STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<Object_20*>(k3_006002B0, game::exe::fn::script::STL_StringMapCI_Subscript_006002B0, self, {a1}); }
}
}
