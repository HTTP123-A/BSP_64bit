// xmenu52fd80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu52fd80e_types.h"

namespace game::xmenu52fd80e {
constexpr u32 kTable_CreditsScreen = 0xCED200;   // table of functions
constexpr u32 kTable_CreditsScreen_ = 0xCED1E0;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_Accept_Text = 0xCED33C;   // "Accept_Text"
constexpr u32 kText_Checkpoint_Text = 0xCED32C;   // "Checkpoint_Text"
constexpr u32 kText_Credits = 0xCED24C;   // "Credits"
constexpr u32 kText_Credits_Items = 0xCED228;   // "Credits_Items"
constexpr u32 kText_DialogueBox = 0xCED308;   // "_DialogueBox"
constexpr u32 kText_DialogueFarBlackPlane = 0xCED2DC;   // "_DialogueFarBlackPlane"
constexpr u32 kText_FE_credits = 0xCED2C4;   // "FE_credits"
constexpr u32 kText_Gamertag_Text = 0xCED37C;   // "Gamertag_Text"
constexpr u32 kText_Message_Text = 0xCED36C;   // "Message_Text"
constexpr u32 kText_No_Text = 0xCED348;   // "No_Text"
constexpr u32 kText_Options_Listbox = 0xCED35C;   // "Options_Listbox"
constexpr u32 kText_RowSpace = 0xCED238;   // "RowSpace"
constexpr u32 kText_Scripts_datatables_Credits_lua = 0xCED254;   // "Scripts/datatables/Credits.lua"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
constexpr u32 kText_StartY = 0xCED244;   // "StartY"
constexpr u32 kText_Yes_Text = 0xCED350;   // "Yes_Text"
constexpr u32 kText_background_Icon = 0xCED31C;   // "background_Icon"
constexpr u32 kText_category_template_Text = 0xCED2AC;   // "category_template_Text"
constexpr u32 kText_clipbox_Clipbox = 0xCED284;   // "clipbox_Clipbox"
constexpr u32 kText_dialog_BG_FrameBox = 0xCED2F4;   // "dialog_BG_FrameBox"
constexpr u32 kText_moving_Group = 0xCED274;   // "moving_Group"
constexpr u32 kText_person_template_Text = 0xCED294;   // "person_template_Text"
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
inline Ref<FrontEndScreen>& g_E1930C = global<Ref<FrontEndScreen>>(0xE1930C);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(0xE198AC);
inline Ref<Object_13>& g_E198B4 = global<Ref<Object_13>>(0xE198B4);
inline Ref<Object_14>& g_E198B8 = global<Ref<Object_14>>(0xE198B8);
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline Ref<FrontEndScreen>& g_E198C8 = global<Ref<FrontEndScreen>>(0xE198C8);
inline u8& g_F88A30 = global<u8>(0xF88A30);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 GuiManager_ResetScreens(Word self) { return call<s32>(0xAA0F70, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0x44DA70, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 CreditsScreen_ReadItemStyle(Word self, Word a1) { return call<s32>(0x52D9C0, self, {a1}); }
inline s32 function_52EB00(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0052EB00, 0x52EB00, self, edx_, {a1, a2}); }
inline s32 function_52FF10(Word self, Word a1) { return call<s32>(0x52FF10, self, {a1}); }
inline s32 MenuPromptRecord_Destroy(Word self) { return call<s32>(0x530F90, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, 0x531030, self, {a1}); }
inline s32 TextContext_SetGlyphReference(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00531130, 0x531130, self, {a1, a2, a3}); }
inline s32 MenuPromptScreen_Refresh(Word self) { return call<s32>(0x532360, self); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return call<s32>(0x532A20, self, {a1}); }
}
}
