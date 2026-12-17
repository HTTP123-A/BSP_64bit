// xmenu52fd80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu52fd80e_types.h"

namespace game::xmenu52fd80e {
constexpr u32 kTable_CreditsScreen = game::exe::var::rdata::rdata_CED200;   // table of functions
constexpr u32 kTable_CreditsScreen_ = game::exe::var::rdata::rdata_CED1E0;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_Accept_Text = game::exe::var::text::Accept_Text;   // "Accept_Text"
constexpr u32 kText_Checkpoint_Text = game::exe::var::text::Checkpoint_Text;   // "Checkpoint_Text"
constexpr u32 kText_Credits = game::exe::var::text::Credits;   // "Credits"
constexpr u32 kText_Credits_Items = game::exe::var::text::Credits_Items;   // "Credits_Items"
constexpr u32 kText_DialogueBox = game::exe::var::text::DialogueBox;   // "_DialogueBox"
constexpr u32 kText_DialogueFarBlackPlane = game::exe::var::text::DialogueFarBlackPlane;   // "_DialogueFarBlackPlane"
constexpr u32 kText_FE_credits = game::exe::var::text::FE_credits;   // "FE_credits"
constexpr u32 kText_Gamertag_Text = game::exe::var::text::Gamertag_Text;   // "Gamertag_Text"
constexpr u32 kText_Message_Text = game::exe::var::text::Message_Text;   // "Message_Text"
constexpr u32 kText_No_Text = game::exe::var::text::No_Text;   // "No_Text"
constexpr u32 kText_Options_Listbox = game::exe::var::text::Options_Listbox;   // "Options_Listbox"
constexpr u32 kText_RowSpace = game::exe::var::text::RowSpace;   // "RowSpace"
constexpr u32 kText_Scripts_datatables_Credits_lua = game::exe::var::text::Scripts_datatables_Credits_lua;   // "Scripts/datatables/Credits.lua"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_StartY = game::exe::var::text::StartY;   // "StartY"
constexpr u32 kText_Yes_Text = game::exe::var::text::Yes_Text;   // "Yes_Text"
constexpr u32 kText_background_Icon = game::exe::var::text::background_Icon;   // "background_Icon"
constexpr u32 kText_category_template_Text = game::exe::var::text::category_template_Text;   // "category_template_Text"
constexpr u32 kText_clipbox_Clipbox = game::exe::var::text::clipbox_Clipbox;   // "clipbox_Clipbox"
constexpr u32 kText_dialog_BG_FrameBox = game::exe::var::text::dialog_BG_FrameBox;   // "dialog_BG_FrameBox"
constexpr u32 kText_moving_Group = game::exe::var::text::moving_Group;   // "moving_Group"
constexpr u32 kText_person_template_Text = game::exe::var::text::person_template_Text;   // "person_template_Text"
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
inline Ref<FrontEndScreen>& g_E1930C = global<Ref<FrontEndScreen>>(game::exe::var::helpBar);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(game::exe::var::menus::main);
inline Ref<Object_13>& g_E198B4 = global<Ref<Object_13>>(game::exe::var::menus::network);
inline Ref<Object_14>& g_E198B8 = global<Ref<Object_14>>(game::exe::var::menus::options);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline Ref<FrontEndScreen>& g_E198C8 = global<Ref<FrontEndScreen>>(game::exe::var::menu::title);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 GuiManager_ResetScreens(Word self) { return callVia<s32>(k3_00AA0F70, game::exe::fn::guiManager::resetScreens, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_0044DA70, game::exe::fn::other::STL_inst_0044da70, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 CreditsScreen_ReadItemStyle(Word self, Word a1) { return callVia<s32>(k3_0052D9C0, game::exe::fn::other::BSP_CreditsScreen_ReadItemStyle, self, {a1}); }
inline s32 function_52EB00(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0052EB00, game::exe::fn::menu::fn_52EB00, self, edx_, {a1, a2}); }
inline s32 function_52FF10(Word self, Word a1) { return callVia<s32>(k3_0052FF10, game::exe::fn::other::fn_52FF10, self, {a1}); }
inline s32 MenuPromptRecord_Destroy(Word self) { return callVia<s32>(k3_00530F90, game::exe::fn::hud::BSP_MenuPromptRecord_Destroy, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, game::exe::fn::hud::BSP_TextContext_SetGlyphReference, self, {a1, a2, a3}); }
inline s32 MenuPromptScreen_Refresh(Word self) { return callVia<s32>(k3_00532360, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh, self); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return callVia<s32>(k3_00532A20, game::exe::fn::menu::dismissPrompt, self, {a1}); }
}
}
