// xmenu686900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu686900e_types.h"

namespace game::xmenu686900e {
constexpr u32 kTable_AttractScreen = 0xCF78E8;   // table of functions
constexpr u32 kTable_MainMenu = 0xCF774C;   // table of functions
constexpr u32 kTable_OptionsMenu = 0xCF78C4;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_attract = 0xCF78FC;   // "FE_attract"
constexpr u32 kText_def = 0xCF779C;   // ".def"
constexpr u32 kText_interface_textures_menu_ats = 0xCEF30C;   // "interface/textures/menu.ats"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(0xE188A8);
inline Ref<Object_28>& g_E188D8 = global<Ref<Object_28>>(0xE188D8);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(0xE18D48);
inline Ref<FrontEndScreen>& g_E1930C = global<Ref<FrontEndScreen>>(0xE1930C);
inline s32& g_E198AC = global<s32>(0xE198AC);
inline s32& g_E198B8 = global<s32>(0xE198B8);
inline Ref<AttractScreen>& g_E198BC = global<Ref<AttractScreen>>(0xE198BC);
inline Ref<Object_19>& g_E198C8 = global<Ref<Object_19>>(0xE198C8);
inline Ref<Object_29>& g_F8BBD8 = global<Ref<Object_29>>(0xF8BBD8);
inline Ref<InputDeviceTable>& g_F8BBF4 = global<Ref<InputDeviceTable>>(0xF8BBF4);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
namespace exe {
inline u8 InputDeviceTable_AnyJoystickButtonDown(Word self) { return call<u8>(0xA90180, self); }
inline bool InputDeviceTable_AnyDynamicDeviceButtonDown(Word self) { return callVia<bool>(k3_00A91020, 0xA91020, self); }
inline Object_20* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_20*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 TextureAtlas_Unload(Word self, Word a1) { return call<s32>(0xAEFA30, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, 0xBE7130, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline Object_17* MenuPromptScreen_GetSingleton(Word self) { return call<Object_17*>(0x425D10, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 MoviePlayer_Stop(Word self) { return call<s32>(0x4F8AC0, self); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline s32 MovCam_SpectateUnit(Word self, Word a1) { return callVia<s32>(k3_005CD0F0, 0x5CD0F0, self, {a1}); }
inline s32 MovCam_EnsureTarget(Word self) { return callVia<s32>(k3_005CD160, 0x5CD160, self); }
inline s32 HudMovieScreen_EngageMovieInterface(Word self, Word a1) { return callVia<s32>(k3_005CD1A0, 0x5CD1A0, self, {a1}); }
inline s32 HudMovieScreen_GetCamera(Word self) { return call<s32>(0x5CD240, self); }
inline bool Unit_IsSelectableForCurrentPlayer(Word self, Word edx_) { return callRegistersVia<bool>(k3_00645160, 0x645160, self, edx_); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, 0x647300, self, {a1}); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(0x6485A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 FrontEndManager_Deactivate(Word self) { return call<s32>(0x683AA0, self); }
inline s32 FrontEndManager_ConstructBase(Word self) { return callVia<s32>(k3_00684E10, 0x684E10, self); }
inline s32 FrontEndManager_DestroyBase(Word self) { return call<s32>(0x684FA0, self); }
inline s32 function_686C20(Word self, Word a1) { return call<s32>(0x686C20, self, {a1}); }
inline Unit* function_78E470(Word self) { return callVia<Unit*>(k3_0078E470, 0x78E470, self); }
inline Unit* function_798C40(Word self) { return callVia<Unit*>(k3_00798C40, 0x798C40, self); }
}
}
