// xmenu686900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu686900e_types.h"

namespace game::xmenu686900e {
constexpr u32 kTable_AttractScreen = game::exe::vtable::AttractScreen;   // table of functions
constexpr u32 kTable_MainMenu = game::exe::vtable::MainMenu;   // table of functions
constexpr u32 kTable_OptionsMenu = game::exe::var::rdata::rdata_CF78C4;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_attract = game::exe::var::text::FE_attract;   // "FE_attract"
constexpr u32 kText_def = game::exe::var::text::def;   // ".def"
constexpr u32 kText_interface_textures_menu_ats = game::exe::var::text::interface_textures_menu_ats;   // "interface/textures/menu.ats"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(game::exe::var::theGame);
inline Ref<Object_28>& g_E188D8 = global<Ref<Object_28>>(game::exe::var::playerObject);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(game::exe::var::moviePlayer);
inline Ref<FrontEndScreen>& g_E1930C = global<Ref<FrontEndScreen>>(game::exe::var::helpBar);
inline s32& g_E198AC = global<s32>(game::exe::var::menus::main);
inline s32& g_E198B8 = global<s32>(game::exe::var::menus::options);
inline Ref<AttractScreen>& g_E198BC = global<Ref<AttractScreen>>(game::exe::var::menu::destroyAttractValue);
inline Ref<Object_19>& g_E198C8 = global<Ref<Object_19>>(game::exe::var::menu::title);
inline Ref<Object_29>& g_F8BBD8 = global<Ref<Object_29>>(game::exe::var::mission::sounds);
inline Ref<InputDeviceTable>& g_F8BBF4 = global<Ref<InputDeviceTable>>(game::exe::var::inputDevices);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
namespace exe {
inline u8 InputDeviceTable_AnyJoystickButtonDown(Word self) { return callVia<u8>(k3_00A90180, game::exe::fn::camera::BSP_InputDeviceTable_AnyJoystickButtonDown, self); }
inline bool InputDeviceTable_AnyDynamicDeviceButtonDown(Word self) { return callVia<bool>(k3_00A91020, game::exe::fn::inputDeviceTable::anyDynamicDeviceButtonDown, self); }
inline Object_20* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_20*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 TextureAtlas_Unload(Word self, Word a1) { return callVia<s32>(k3_00AEFA30, game::exe::fn::scene::unloadAtlas, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileStore_RemoveFile(Word self, Word a1) { return callVia<s32>(k3_00BE7130, game::exe::fn::menu::removeFile, self, {a1}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline Object_17* MenuPromptScreen_GetSingleton(Word self) { return callVia<Object_17*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 MoviePlayer_Stop(Word self) { return callVia<s32>(k3_004F8AC0, game::exe::fn::other::BSP_MoviePlayer_Stop, self); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline s32 MovCam_SpectateUnit(Word self, Word a1) { return callVia<s32>(k3_005CD0F0, game::exe::fn::other::BSP_MovCam_SpectateUnit, self, {a1}); }
inline s32 MovCam_EnsureTarget(Word self) { return callVia<s32>(k3_005CD160, game::exe::fn::movCam::ensureTarget, self); }
inline s32 HudMovieScreen_EngageMovieInterface(Word self, Word a1) { return callVia<s32>(k3_005CD1A0, game::exe::fn::movieCamera::follow, self, {a1}); }
inline s32 HudMovieScreen_GetCamera(Word self) { return callVia<s32>(k3_005CD240, game::exe::fn::hudMovieScreen::getCamera, self); }
inline bool Unit_IsSelectableForCurrentPlayer(Word self, Word edx_) { return callRegistersVia<bool>(k3_00645160, game::exe::fn::unit::isSelectableForCurrentPlayer, self, edx_); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, game::exe::fn::unit::show, self, {a1}); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(game::exe::fn::inGameHudRoot::forceSelectUnit, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 FrontEndManager_Deactivate(Word self) { return callVia<s32>(k3_00683AA0, game::exe::fn::other::BSP_FrontEndManager_Deactivate, self); }
inline s32 FrontEndManager_ConstructBase(Word self) { return callVia<s32>(k3_00684E10, game::exe::fn::menu::managerBase, self); }
inline s32 FrontEndManager_DestroyBase(Word self) { return callVia<s32>(k3_00684FA0, game::exe::fn::menu::endManager, self); }
inline s32 function_686C20(Word self, Word a1) { return callVia<s32>(k3_00686C20, game::exe::fn::other::fn_686C20, self, {a1}); }
inline Unit* function_78E470(Word self) { return callVia<Unit*>(k3_0078E470, game::exe::fn::menu::fn_78E470, self); }
inline Unit* function_798C40(Word self) { return callVia<Unit*>(k3_00798C40, game::exe::fn::menu::fn_798C40, self); }
}
}
