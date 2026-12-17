// xmenu6003a0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu6003a0f_types.h"

namespace game::xmenu6003a0f {
constexpr u32 kText_AAAAAA = game::exe::var::text::AAAAAA;   // "AAAAAA"
constexpr u32 kText_Nincs_description_a_hintben = game::exe::var::text::Nincs_description_a_hintben;   // "Nincs description a hintben."
constexpr u32 kText_pc = game::exe::var::text::pc;   // "_pc"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
namespace exe {
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9FAD0, game::exe::fn::mission::translate, self, {a1, a2}); }
inline Object_14* GuiWidget_GetSize(Word self) { return callVia<Object_14*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Object_12* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_12*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<String*>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline s32 AwardTracker_GetSingleton(Word self) { return callVia<s32>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 function_5FCE00(Word self) { return callVia<s32>(k3_005FCE00, game::exe::fn::other::fn_5FCE00, self); }
inline Object_7* function_5FD220(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_005FD220, game::exe::fn::menu::fn_5FD220, self, {a1, a2}); }
inline s32 HudPauseScreen_RunLuaCommand(Word a1, Word a2) { return callVia<s32>(k3_005FD360, game::exe::fn::script::BSP_HudPauseScreen_RunLuaCommand, 0, {a1, a2}); }
inline s32 function_5FD650(Word self) { return callVia<s32>(k3_005FD650, game::exe::fn::menu::fn_5FD650, self); }
inline s32 HintDefinition_AssignFull(Word self, Word a1) { return callVia<s32>(k3_005FDD90, game::exe::fn::app::BSP_HintDefinition_AssignFull, self, {a1}); }
inline s32 function_5FF5D0(Word self, Word a1) { return callVia<s32>(k3_005FF5D0, game::exe::fn::menu::fn_5FF5D0, self, {a1}); }
inline s32 function_5FFB20(Word self, Word a1) { return callVia<s32>(k3_005FFB20, game::exe::fn::menu::fn_5FFB20, self, {a1}); }
inline s32 STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<s32>(k3_006002B0, game::exe::fn::script::STL_StringMapCI_Subscript_006002B0, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
