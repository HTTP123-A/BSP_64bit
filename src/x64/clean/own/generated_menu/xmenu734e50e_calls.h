// xmenu734e50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu734e50e_types.h"

namespace game::xmenu734e50e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_MessageBoxW = 0xCE2358;   // import
constexpr u32 kTable_CountdownCallbackHolder = 0xCFE964;   // table of functions
constexpr u32 kTable_NarrativeCallbackHolder = 0xCFE968;   // table of functions
constexpr u32 kTable_NarrativeList = 0xCFE960;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_CPUSpeed = 0xCF3AA8;   // "CPUSpeed"
constexpr u32 kText_Fonts = 0xCFEFA8;   // "Fonts\"
constexpr u32 kText_Fonts_Fonts_lua = 0xCFF088;   // "Fonts/Fonts.lua"
constexpr u32 kText_GPUDeviceID = 0xCFE9DC;   // "GPUDeviceID"
constexpr u32 kText_MemSize = 0xCFE9D4;   // "MemSize"
constexpr u32 kText_SoundDevice = 0xCFE9E8;   // "SoundDevice"
constexpr u32 kText_Ts = 0xCFE9C0;   // " Ts"
constexpr u32 kText_options_txt = 0xCFF11C;   // "options.txt"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2268 = global<s32>(0xCE2268);
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_17>& g_F8BBF8 = global<Ref<Object_17>>(0xF8BBF8);
inline Ref<Object_17>& g_F8BC5C = global<Ref<Object_17>>(0xF8BC5C);
inline Ref<Object_17>& g_F8BF44 = global<Ref<Object_17>>(0xF8BF44);
inline Ref<Object_17>& g_109CF14 = global<Ref<Object_17>>(0x109CF14);
namespace exe {
inline HardwareInfo* HardwareInfo_CpuSpeed(Word self) { return callVia<HardwareInfo*>(k3_0098C7F0, 0x98C7F0, self); }
inline HardwareInfo* HardwareInfo_MemorySize(Word self) { return callVia<HardwareInfo*>(k3_0098C800, 0x98C800, self); }
inline HardwareInfo* HardwareInfo_GpuDeviceId(Word self) { return callVia<HardwareInfo*>(k3_0098C870, 0x98C870, self); }
inline String* HardwareInfo_GpuDeviceName(Word self) { return callVia<String*>(k3_0098C890, 0x98C890, self); }
inline u8* HardwareInfo_SoundDeviceName() { return callVia<u8*>(k3_0098D3D0, 0x98D3D0, 0); }
inline s32 HardwareRegistry_WriteDword(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098D570, 0x98D570, self, edx_); }
inline s32 HardwareRegistry_WriteString(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098D590, 0x98D590, self, edx_); }
inline bool HardwareRegistry_ReadQword(Word self, Word edx_) { return callRegisters<bool>(0x98D5C0, self, edx_); }
inline u8 HardwareRegistry_ReadString(Word self, Word edx_, Word a1) { return callRegisters<u8>(0x98D5F0, self, edx_, {a1}); }
inline bool HardwareInfo_WriteDefaultOptionsFile(Word self, Word a1) { return call<bool>(0x98F430, self, {a1}); }
inline s32 HardwareInfo_Construct(Word self, Word a1) { return callVia<s32>(k3_009927D0, 0x9927D0, self, {a1}); }
inline Localization* SystemOptions_ReadLanguageFromOptions() { return callVia<Localization*>(k3_00992830, 0x992830, 0); }
inline s32 Localization_AlreadyRunningMessage(Word self, Word edx_) { return callRegisters<s32>(0x996060, self, edx_); }
inline Object_19* MovieDecoder_Construct(Word self, Word a1) { return callVia<Object_19*>(k3_00A4C660, 0xA4C660, self, {a1}); }
inline s32 GuiManager_LoadResources(Word self) { return call<s32>(0xAA5E20, self); }
inline s32 FontRegistry_LoadLuaDescriptors(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AC3910, 0xAC3910, self, {a1, a2, a3}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FingerprintPayload_GetData(Word self) { return call<s32>(0xBE9620, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline FingerprintPayload* FingerprintPayload_GetSingleton(Word self) { return call<FingerprintPayload*>(0x53BC00, self); }
inline s32 Narrative_QueryText(Word self, Word a1) { return callVia<s32>(k3_005B5D20, 0x5B5D20, self, {a1}); }
inline s32 HudPanel_SetPendingValue(Word self, Word a1, Word a2) { return call<s32>(0x5BCA80, self, {a1, a2}); }
inline s32 function_5BCAB0(Word self) { return callVia<s32>(k3_005BCAB0, 0x5BCAB0, self); }
inline Object_4* MissionNarrativeList_BuyHeadNode() { return call<Object_4*>(0x733430, 0); }
inline float MissionNarrative_StartEntry(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_00733BB0, 0x733BB0, self, {a1, a2, a3}); }
inline s32 LuaArgsHolder_Destroy(Word self) { return callVia<s32>(k3_00733D50, 0x733D50, self); }
inline s32 NarrativeEntry_Destruct(Word self) { return call<s32>(0x733DC0, self); }
inline s32 CountdownCallbackHolder_Destruct(Word self) { return callVia<s32>(k3_00733E70, 0x733E70, self); }
inline s32 NarrativeCallbackHolder_Destruct(Word self) { return callVia<s32>(k3_00733F00, 0x733F00, self); }
inline s32 MissionNarrative_EndEntry(Word self) { return callVia<s32>(k3_00734140, 0x734140, self); }
inline s32 STL_NarrativeList_Incsize(Word self, Word a1) { return call<s32>(0x7341B0, self, {a1}); }
inline Object_5* NarrativeList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_5*>(k3_007342B0, 0x7342B0, 0, {a1, a2, a3}); }
inline s32 NarrativeList_Clear(Word self) { return callVia<s32>(k3_00734CE0, 0x734CE0, self); }
inline s32 function_734D20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734D20, 0x734D20, self, {a1, a2, a3}); }
inline s32 LocalizedMessage_Format(Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x735450, 0, edx_, {a1, a2}); }
inline FontRegistry* FontSystem_GetRegistry(Word self) { return call<FontRegistry*>(0x7371D0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline u8* GameSettings_GetLanguageFontPath(Word self) { return callVia<u8*>(k3_008D4890, 0x8D4890, self); }
}
}
