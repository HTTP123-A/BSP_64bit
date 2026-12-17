// xmenu734e50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu734e50e_types.h"

namespace game::xmenu734e50e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_MessageBoxW = game::exe::var::import::user32_MessageBoxW;   // import
constexpr u32 kTable_CountdownCallbackHolder = game::exe::var::rdata::rdata_CFE964;   // table of functions
constexpr u32 kTable_NarrativeCallbackHolder = game::exe::var::rdata::rdata_CFE968;   // table of functions
constexpr u32 kTable_NarrativeList = game::exe::var::rdata::rdata_CFE960;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_CPUSpeed = game::exe::var::text::CPUSpeed;   // "CPUSpeed"
constexpr u32 kText_Fonts = game::exe::var::text::Fonts;   // "Fonts\"
constexpr u32 kText_Fonts_Fonts_lua = game::exe::var::text::Fonts_Fonts_lua;   // "Fonts/Fonts.lua"
constexpr u32 kText_GPUDeviceID = game::exe::var::text::GPUDeviceID;   // "GPUDeviceID"
constexpr u32 kText_MemSize = game::exe::var::text::MemSize;   // "MemSize"
constexpr u32 kText_SoundDevice = game::exe::var::text::SoundDevice;   // "SoundDevice"
constexpr u32 kText_Ts = game::exe::var::text::Ts;   // " Ts"
constexpr u32 kText_options_txt = game::exe::var::text::options_txt;   // "options.txt"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2268 = global<s32>(game::exe::var::import::kernel32_MultiByteToWideChar);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_17>& g_F8BBF8 = global<Ref<Object_17>>(game::exe::var::input::manager);
inline Ref<Object_17>& g_F8BC5C = global<Ref<Object_17>>(game::exe::var::data::data_F8BC5C);
inline Ref<Object_17>& g_F8BF44 = global<Ref<Object_17>>(game::exe::var::data::registry);
inline Ref<Object_17>& g_109CF14 = global<Ref<Object_17>>(game::exe::var::data::data_109CF14);
namespace exe {
inline HardwareInfo* HardwareInfo_CpuSpeed(Word self) { return callVia<HardwareInfo*>(k3_0098C7F0, game::exe::fn::other::BSP_HardwareInfo_CpuSpeed, self); }
inline HardwareInfo* HardwareInfo_MemorySize(Word self) { return callVia<HardwareInfo*>(k3_0098C800, game::exe::fn::other::BSP_HardwareInfo_MemorySize, self); }
inline HardwareInfo* HardwareInfo_GpuDeviceId(Word self) { return callVia<HardwareInfo*>(k3_0098C870, game::exe::fn::other::BSP_HardwareInfo_GpuDeviceId, self); }
inline String* HardwareInfo_GpuDeviceName(Word self) { return callVia<String*>(k3_0098C890, game::exe::fn::other::BSP_HardwareInfo_GpuDeviceName, self); }
inline u8* HardwareInfo_SoundDeviceName() { return callVia<u8*>(k3_0098D3D0, game::exe::fn::sound::BSP_HardwareInfo_SoundDeviceName, 0); }
inline s32 HardwareRegistry_WriteDword(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098D570, game::exe::fn::other::BSP_HardwareRegistry_WriteDword, self, edx_); }
inline s32 HardwareRegistry_WriteString(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098D590, game::exe::fn::other::BSP_HardwareRegistry_WriteString, self, edx_); }
inline bool HardwareRegistry_ReadQword(Word self, Word edx_) { return callRegistersVia<bool>(k3_0098D5C0, game::exe::fn::other::BSP_HardwareRegistry_ReadQword, self, edx_); }
inline u8 HardwareRegistry_ReadString(Word self, Word edx_, Word a1) { return callRegistersVia<u8>(k3_0098D5F0, game::exe::fn::other::BSP_HardwareRegistry_ReadString, self, edx_, {a1}); }
inline bool HardwareInfo_WriteDefaultOptionsFile(Word self, Word a1) { return callVia<bool>(k3_0098F430, game::exe::fn::other::BSP_HardwareInfo_WriteDefaultOptionsFile, self, {a1}); }
inline s32 HardwareInfo_Construct(Word self, Word a1) { return callVia<s32>(k3_009927D0, game::exe::fn::other::BSP_HardwareInfo_Construct, self, {a1}); }
inline Localization* SystemOptions_ReadLanguageFromOptions() { return callVia<Localization*>(k3_00992830, game::exe::fn::other::BSP_SystemOptions_ReadLanguageFromOptions, 0); }
inline s32 Localization_AlreadyRunningMessage(Word self, Word edx_) { return callRegistersVia<s32>(k3_00996060, game::exe::fn::other::BSP_Localization_AlreadyRunningMessage, self, edx_); }
inline Object_19* MovieDecoder_Construct(Word self, Word a1) { return callVia<Object_19*>(k3_00A4C660, game::exe::fn::other::BSP_MovieDecoder_Construct, self, {a1}); }
inline s32 GuiManager_LoadResources(Word self) { return callVia<s32>(k3_00AA5E20, game::exe::fn::files::BSP_GuiManager_LoadResources, self); }
inline s32 FontRegistry_LoadLuaDescriptors(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AC3910, game::exe::fn::script::BSP_FontRegistry_LoadLuaDescriptors, self, {a1, a2, a3}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FingerprintPayload_GetData(Word self) { return callVia<s32>(k3_00BE9620, game::exe::fn::weapons::BSP_FingerprintPayload_GetData, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline FingerprintPayload* FingerprintPayload_GetSingleton(Word self) { return callVia<FingerprintPayload*>(k3_0053BC00, game::exe::fn::weapons::BSP_FingerprintPayload_GetSingleton, self); }
inline s32 Narrative_QueryText(Word self, Word a1) { return callVia<s32>(k3_005B5D20, game::exe::fn::menu::textVisibility, self, {a1}); }
inline s32 HudPanel_SetPendingValue(Word self, Word a1, Word a2) { return callVia<s32>(k3_005BCA80, game::exe::fn::menu::setCountdown, self, {a1, a2}); }
inline s32 function_5BCAB0(Word self) { return callVia<s32>(k3_005BCAB0, game::exe::fn::menu::hideCountdown, self); }
inline Object_4* MissionNarrativeList_BuyHeadNode() { return callVia<Object_4*>(k3_00733430, game::exe::fn::script::BSP_MissionNarrativeList_BuyHeadNode, 0); }
inline float MissionNarrative_StartEntry(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_00733BB0, game::exe::fn::menu::startText, self, {a1, a2, a3}); }
inline s32 LuaArgsHolder_Destroy(Word self) { return callVia<s32>(k3_00733D50, game::exe::fn::menu::endArguments, self); }
inline s32 NarrativeEntry_Destruct(Word self) { return callVia<s32>(k3_00733DC0, game::exe::fn::other::BSP_NarrativeEntry_Destruct, self); }
inline s32 CountdownCallbackHolder_Destruct(Word self) { return callVia<s32>(k3_00733E70, game::exe::fn::other::BSP_CountdownCallbackHolder_Destruct, self); }
inline s32 NarrativeCallbackHolder_Destruct(Word self) { return callVia<s32>(k3_00733F00, game::exe::fn::other::BSP_NarrativeCallbackHolder_Destruct, self); }
inline s32 MissionNarrative_EndEntry(Word self) { return callVia<s32>(k3_00734140, game::exe::fn::menu::endText, self); }
inline s32 STL_NarrativeList_Incsize(Word self, Word a1) { return callVia<s32>(k3_007341B0, game::exe::fn::other::STL_NarrativeList_Incsize_007341b0, self, {a1}); }
inline Object_5* NarrativeList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_5*>(k3_007342B0, game::exe::fn::other::BSP_NarrativeList_BuyNode, 0, {a1, a2, a3}); }
inline s32 NarrativeList_Clear(Word self) { return callVia<s32>(k3_00734CE0, game::exe::fn::other::BSP_NarrativeList_Clear, self); }
inline s32 function_734D20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734D20, game::exe::fn::menu::eraseText, self, {a1, a2, a3}); }
inline s32 LocalizedMessage_Format(Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00735450, game::exe::fn::other::BSP_LocalizedMessage_Format, 0, edx_, {a1, a2}); }
inline FontRegistry* FontSystem_GetRegistry(Word self) { return callVia<FontRegistry*>(k3_007371D0, game::exe::fn::menu::fonts, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline u8* GameSettings_GetLanguageFontPath(Word self) { return callVia<u8*>(k3_008D4890, game::exe::fn::hud::BSP_GameSettings_GetLanguageFontPath, self); }
}
}
