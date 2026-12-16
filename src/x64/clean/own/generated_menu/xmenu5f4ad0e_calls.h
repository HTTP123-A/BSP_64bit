// xmenu5f4ad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f4ad0e_types.h"

namespace game::xmenu5f4ad0e {
constexpr u32 kFunction_OptionsScreen_ShowRestartNotice = 0x5F0090;
constexpr u32 kFunction_PromptResult_ApplyOptions = 0x5F5B90;
constexpr u32 kFunction_StorageOperation_EmptyContinuation = 0xBD53C0;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_OptionsScreen = 0xCF3974;   // table of functions
constexpr u32 kTable_OptionsScreen_ = 0xCF3960;   // table of functions
constexpr u32 kTable_OptionsScreen__ = 0xCF3940;   // table of functions
constexpr u32 kText_CPU = 0xCF3AB4;   // "CPU"
constexpr u32 kText_CPUSpeed = 0xCF3AA8;   // "CPUSpeed"
constexpr u32 kText_D3D = 0xCF3ACC;   // "D3D"
constexpr u32 kText_D3DID = 0xCF3AC4;   // "D3DID"
constexpr u32 kText_Elem = 0xCF3A28;   // "Elem_"
constexpr u32 kText_FE_opt_discardchanges = 0xCF3A60;   // "FE.opt_discardchanges"
constexpr u32 kText_FE_opt_title_game = 0xCF3A38;   // "FE.opt_title_game"
constexpr u32 kText_FE_opt_title_main = 0xCEE884;   // "FE.opt_title_main"
constexpr u32 kText_GameId = 0xCF3AEC;   // "GameId"
constexpr u32 kText_Ingame_Main_Listbox = 0xCEE830;   // "Ingame_Main_Listbox"
constexpr u32 kText_LandID = 0xCF3AD0;   // "LandID"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_Memory = 0xCE3A94;   // "Memory"
constexpr u32 kText_OSVerzion = 0xCF3AB8;   // "OSVerzion"
constexpr u32 kText_PlayerID = 0xCF3AD8;   // "PlayerID"
constexpr u32 kText_Resolution = 0xCF3A78;   // "Resolution"
constexpr u32 kText_Sound = 0xCEA3FC;   // "Sound"
constexpr u32 kText_Text = 0xCF3A30;   // "_Text"
constexpr u32 kText_VGADriverVersion = 0xCF3A88;   // "VGADriverVersion"
constexpr u32 kText_VideoCard = 0xCF3A9C;   // "VideoCard"
constexpr u32 kText_bp = 0xCF3AF4;   // "bp"
constexpr u32 kText_llx = 0xCF3AE4;   // "%llx"
constexpr u32 kText_none = 0xCE43EC;   // "none"
constexpr u32 kText_x = 0xCF3A84;   // " x "
inline Ref<char>* const table_E089F4 = &global<Ref<char>>(0xE089F4);
inline Ref<char>* const table_E08A38 = &global<Ref<char>>(0xE08A38);
inline s32* const table_E08A48 = &global<s32>(0xE08A48);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(0xE1930C);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(0xE198AC);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(0xE198B8);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(0xE1AED4);
inline s32& g_F88994 = global<s32>(0xF88994);
inline s32& g_F88998 = global<s32>(0xF88998);
inline s32& g_F889F8 = global<s32>(0xF889F8);
inline u8& g_F88A15 = global<u8>(0xF88A15);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<Object_13>& g_F8A304 = global<Ref<Object_13>>(0xF8A304);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_32>& g_F8BBF4 = global<Ref<Object_32>>(0xF8BBF4);
namespace exe {
inline s32 HardwareInfo_CpuSpeed(Word self) { return callVia<s32>(k3_0098C7F0, 0x98C7F0, self); }
inline s32 HardwareInfo_MemorySize(Word self) { return callVia<s32>(k3_0098C800, 0x98C800, self); }
inline char* function_98C810(Word self) { return callVia<char*>(k3_0098C810, 0x98C810, self); }
inline char* HardwareInfo_GpuModelName(Word self) { return call<char*>(0x98C820, self); }
inline s32 HardwareInfo_GpuDeviceId(Word self) { return callVia<s32>(k3_0098C870, 0x98C870, self); }
inline char* HardwareInfo_SoundDeviceName() { return callVia<char*>(k3_0098D3D0, 0x98D3D0, 0); }
inline s32 HardwareInfo_Construct(Word self, Word a1) { return callVia<s32>(k3_009927D0, 0x9927D0, self, {a1}); }
inline s32 SystemOptions_ReadLanguageFromOptions() { return callVia<s32>(k3_00992830, 0x992830, 0); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 function_A4C2D0(Word a1) { return call<s32>(0xA4C2D0, 0, {a1}); }
inline bool InputManager_ActionsShareBinding(Word self, Word a1, Word a2) { return callVia<bool>(k3_00A92910, 0xA92910, self, {a1, a2}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline ControlBindingScreen* STL_inst(Word self, Word a1) { return call<ControlBindingScreen*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_ClearOtherTwo(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA9CDF0, self, edx_, {a1}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiManager_ResetScreens(Word self) { return call<s32>(0xAA0F70, self); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 malloc(Word a1) { return call<s32>(0xBF9F1A, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 function_49E150(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049E150, 0x49E150, self, {a1, a2, a3, a4, a5}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4C1710(Word self) { return call<s32>(0x4C1710, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 Game_RequestReturnToTitle(Word self) { return call<s32>(0x4D7F90, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(0x5189B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 ControlLayout_GetButtonFlags(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x527CB0, self, {a1, a2, a3, a4}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return call<s32>(0x549620, self, {a1}); }
inline s32 OptionRow_Destruct(Word self) { return call<s32>(0x5EFDC0, self); }
inline s32 function_5EFF10(Word a1, Word a2, Word a3) { return call<s32>(0x5EFF10, 0, {a1, a2, a3}); }
inline s32 OptionRow_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5EFFA0, self, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_SetRowValueText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005F0800, 0x5F0800, self, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_RefreshHelpLine() { return call<s32>(0x5F0CD0, 0); }
inline s32 NativeString_FromUnsigned(Word self, Word a1) { return callVia<s32>(k3_005F1750, 0x5F1750, self, {a1}); }
inline String* NativeString_ConstructSignedDecimal(Word self, Word a1) { return callVia<String*>(k3_005F1840, 0x5F1840, self, {a1}); }
inline s32 OptionsScreen_BuildSettingsPage(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x5F24D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 ControlBindingScreen_SetSliderRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F3750, 0x5F3750, self, edx_); }
inline s32 OptionsScreen_BuildControlPage(Word self, Word ebx_) { return callWith<s32>(0x5F40F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_5F4B20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x5F4B20, self, edx_, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_RefreshGameRows(Word self, Word ebx_) { return callWith<s32>(0x5F4C90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsSettings_CopyAssign(Word self, Word a1) { return call<s32>(0x5F52C0, self, {a1}); }
inline s32 OptionsScreen_BuildMainList(Word self, Word ebx_, Word edi_) { return callWith<s32>(0x5F54F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 OptionsScreen_BuildGamePage(Word self, Word ebx_) { return callWith<s32>(0x5F58F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_5F5F80(Word self) { return callVia<s32>(k3_005F5F80, 0x5F5F80, self); }
inline s32 STL_BitVector_Clear(Word self) { return call<s32>(0x5F6190, self); }
inline s32 function_5F6530(Word self, Word a1) { return call<s32>(0x5F6530, self, {a1}); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(0x698A10, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MetricsSystem_SendHardware(Word self, Word a1) { return call<s32>(0x753570, self, {a1}); }
inline u8 Settings_VideoModeDiffers(Word self, Word a1) { return callVia<u8>(k3_008D4210, 0x8D4210, self, {a1}); }
inline s32 Settings_SetXboxCompatibilityMode(Word self, Word a1) { return callVia<s32>(k3_008D44C0, 0x8D44C0, self, {a1}); }
inline s32 function_8D45C0() { return callVia<s32>(k3_008D45C0, 0x8D45C0, 0); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(0x8D5B50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Settings_SaveToProfile(Word a1) { return call<s32>(0x8D6C00, 0, {a1}); }
inline s32 GameSettings_Construct(Word self) { return callVia<s32>(k3_008D7710, 0x8D7710, self); }
}
}
