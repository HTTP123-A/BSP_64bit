// xmenu5fdb50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5fdb50e_types.h"

namespace game::xmenu5fdb50e {
constexpr u32 kFunction_HintDefinitionRecord_Destruct = game::exe::fn::menu::endPart;
constexpr u32 kFunction_HintDefinition_CopyConstruct = game::exe::fn::app::BSP_HintDefinition_CopyConstruct;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_HudPauseScreen = game::exe::var::rdata::hudPauseScreenVtable;   // table of functions
constexpr u32 kTable_HudPauseScreen_ = game::exe::var::rdata::pauseWidgetListenerVtable;   // table of functions
constexpr u32 kTable_HudPauseScreen__ = game::exe::var::rdata::pauseListListenerVtable;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_map_set_T_too_long = game::exe::var::text::map_set_T_too_long;   // "map/set<T> too long"
inline s32& g_E19660 = global<s32>(game::exe::var::data::data_E19660);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_BF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline bool function_4B7930(Word self, Word a1) { return callVia<bool>(k3_004B7930, game::exe::fn::other::fn_4B7930, self, {a1}); }
inline s32 function_4B7A20(Word self, Word a1) { return callVia<s32>(k3_004B7A20, game::exe::fn::other::fn_4B7A20, self, {a1}); }
inline s32 function_4B7AC0(Word self, Word a1) { return callVia<s32>(k3_004B7AC0, game::exe::fn::other::fn_4B7AC0, self, {a1}); }
inline s32 function_4B7D60(Word self) { return callVia<s32>(k3_004B7D60, game::exe::fn::menu::fn_4B7D60, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 LocalisedEntryVector_Destruct(Word self) { return callVia<s32>(k3_004CC650, game::exe::fn::other::BSP_LocalisedEntryVector_Destruct, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline Object_14* RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_004D0990, game::exe::fn::render::BSP_RenderAliasList_EraseNode, self, {a1, a2, a3}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_5822A0(Word self) { return callVia<s32>(k3_005822A0, game::exe::fn::other::fn_5822A0, self); }
inline s32 function_5FCF50(Word self) { return callVia<s32>(k3_005FCF50, game::exe::fn::menu::fn_5FCF50, self); }
inline Object_18* function_5FD0C0(Word self, Word a1) { return callVia<Object_18*>(k3_005FD0C0, game::exe::fn::other::fn_5FD0C0, self, {a1}); }
inline u8* HudPauseScreen_Resume(Word self) { return callVia<u8*>(k3_005FD440, game::exe::fn::mission::closePauseMenu, self); }
inline String* function_5FD650(Word self) { return callVia<String*>(k3_005FD650, game::exe::fn::menu::fn_5FD650, self); }
inline IdNamePair* IdNamePair_Construct(Word self, Word a1, Word a2) { return callVia<IdNamePair*>(k3_005FDCA0, game::exe::fn::other::BSP_IdNamePair_Construct, self, {a1, a2}); }
inline HintDefinition* HintDefinition_CopyConstruct(Word self, Word a1) { return callVia<HintDefinition*>(k3_005FE010, game::exe::fn::app::BSP_HintDefinition_CopyConstruct_005fe010, self, {a1}); }
inline NamedValue* NamedValue_ConstructFromString(Word self, Word a1, Word a2) { return callVia<NamedValue*>(k3_005FE370, game::exe::fn::other::BSP_NamedValue_ConstructFromString_005fe370, self, {a1, a2}); }
inline Object_18* function_5FEC30(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_18*>(k3_005FEC30, game::exe::fn::other::fn_5FEC30, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_5FEDC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005FEDC0, game::exe::fn::other::fn_5FEDC0, self, {a1, a2, a3, a4, a5}); }
inline Object_17* function_5FEE90(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_005FEE90, game::exe::fn::menu::fn_5FEE90, self, {a1, a2, a3, a4}); }
inline Object_24* function_5FF130(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_005FF130, game::exe::fn::other::fn_5FF130, self, {a1, a2, a3, a4}); }
inline Object_21* function_5FF3B0(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_005FF3B0, game::exe::fn::menu::fn_5FF3B0, self, {a1, a2}); }
inline Object_17* function_5FF6F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_005FF6F0, game::exe::fn::menu::fn_5FF6F0, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
}
}
