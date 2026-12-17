// xshared8890b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared8890b0e_types.h"

namespace game::xshared8890b0e {
constexpr u32 kTable_MemoryBacking = game::exe::var::rdata::rdata_D15AD8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_FoliageGroup = game::exe::var::text::FoliageGroup;   // "FoliageGroup"
constexpr u32 kText_Fonts = game::exe::var::text::Fonts;   // "Fonts\"
constexpr u32 kText_VC = game::exe::vtable::FileWriter;   // "@VC"
constexpr u32 kText_X360COMP_false = game::exe::var::text::X360COMP_false;   // "X360COMP=false"
constexpr u32 kText_X360COMP_true = game::exe::var::text::X360COMP_true;   // "X360COMP=true"
constexpr u32 kText__0gN = game::exe::var::text::n0gN;   // "0gN"
constexpr u32 kText_globals = game::exe::var::text::globals;   // "globals"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline s32& g_F87908 = global<s32>(game::exe::var::data::data_F87908);
inline Ref<StorageOperation>& g_F88958 = global<Ref<StorageOperation>>(game::exe::var::mission::whenSettingsRead);
inline Ref<Object_7>& g_F88974 = global<Ref<Object_7>>(game::exe::var::mission::languages);
inline Settings& g_F88980 = global<Settings>(game::exe::var::settingsObject);
inline u8& g_F88A3D = global<u8>(game::exe::var::data::data_F88A3D);
inline s32& g_F88A40 = global<s32>(game::exe::var::data::data_F88A40);
inline u8& g_F88A44 = global<u8>(game::exe::var::data::data_F88A44);
inline u32& g_F88A48 = global<u32>(game::exe::var::data::data_F88A48);
inline Ref<DownloadManager>& g_F8A304 = global<Ref<DownloadManager>>(game::exe::var::data::onlineEntry);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_33>& g_F8BBF0 = global<Ref<Object_33>>(game::exe::var::data::waterRenderer);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(game::exe::var::mission::renderer);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
inline u8& g_108FF20 = global<u8>(game::exe::var::data::data_108FF20);
inline String& g_108FF24 = global<String>(game::exe::var::data::data_108FF24);
inline Ref<Object_24>& g_109CECC = global<Ref<Object_24>>(game::exe::var::mission::storage);
inline Ref<Object_36>& g_109CF04 = global<Ref<Object_36>>(game::exe::var::application);
inline s32& g_109DB98 = global<s32>(game::exe::var::data::data_109DB98);
inline s32& g_109DB9C = global<s32>(game::exe::var::data::data_109DB9C);
namespace exe {
inline s32 DownloadManager_Construct(Word self) { return callVia<s32>(k3_009955F0, game::exe::fn::other::BSP_DownloadManager_Construct, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 function_A4D46A(Word a1) { return callVia<s32>(k3_00A4D46A, game::exe::fn::menu::revertVideoCall, 0, {a1}); }
inline s32 GamepadForce_SetEnabled(Word self) { return callVia<s32>(k3_00A94C50, game::exe::fn::input::setPadShaking, self); }
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::localization::reloadTables, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_SetLanguage(Word self, Word a1) { return callVia<s32>(k3_00AA09D0, game::exe::fn::other::BSP_Localization_SetLanguage, self, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, game::exe::fn::localization::registerTableName, self, {a1}); }
inline s32 GuiManager_RelayoutAllPagesWideScreen(Word self) { return callVia<s32>(k3_00AA4EF0, game::exe::fn::hud::BSP_GuiManager_RelayoutAllPagesWideScreen, self); }
inline s32 FontRegistry_ReloadPaths(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AC3610, game::exe::fn::hud::BSP_FontRegistry_ReloadPaths, self, {a1, a2}); }
inline s32 RenderService_SetFilmEffect(Word self, Word a1) { return callVia<s32>(k3_00B0D080, game::exe::fn::render::BSP_RenderService_SetFilmEffect, self, {a1}); }
inline s32 RenderService_SetMotionBlurAndSamples(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B0D580, game::exe::fn::render::BSP_RenderService_SetMotionBlurAndSamples, self, {a1, a2}); }
inline s32 RenderResources_ReleaseMembers(Word self) { return callVia<s32>(k3_00B0FC00, game::exe::fn::render::BSP_RenderResources_ReleaseMembers_00b0fc00, self); }
inline s32 RenderResources_InitializeMembers_PartialEntry(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B107F0, game::exe::fn::render::BSP_RenderResources_InitializeMembers_PartialEnt, self, {a1, a2, a3}); }
inline s32 Renderer_SetTextureDetailBiasWord(Word self, Word a1) { return callVia<s32>(k3_00B1FFB0, game::exe::fn::render::BSP_Renderer_SetTextureDetailBiasWord, self, {a1}); }
inline bool D3D9Renderer_ChangePresentationMode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_00B29E60, game::exe::fn::render::BSP_D3D9Renderer_ChangePresentationMode, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline SceneNode* Scene_FindNodeByName(Word self, Word a1, Word a2) { return callVia<SceneNode*>(k3_00B72270, game::exe::fn::scene::findNodeByName, self, {a1, a2}); }
inline s32 CloudManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00BBCFE0, game::exe::fn::ocean::BSP_CloudManager_SetEnabled, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Win32_GetUserGeographyRegion() { return callVia<s32>(k3_00439100, game::exe::fn::win32::getUserGeographyRegion, 0); }
inline s32 DownloadManager_FilterKnownNames(Word self, Word a1) { return callVia<s32>(k3_0043EA80, game::exe::fn::other::BSP_DownloadManager_FilterKnownNames, self, {a1}); }
inline s32 function_4B46E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004B46E0, game::exe::fn::shared::fn_4B46E0, self, {a1, a2, a3, a4}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline Object_16* function_4C1710(Word self) { return callVia<Object_16*>(k3_004C1710, game::exe::fn::menu::soundAnswerCall2, self); }
inline s32 Game_ApplyCameraDisplaySettings(Word self) { return callVia<s32>(k3_004DCDF0, game::exe::fn::camera::BSP_Game_ApplyCameraDisplaySettings, self); }
inline StorageOperation* StorageOperation_RunContinuation(Word self) { return callVia<StorageOperation*>(k3_006ADB50, game::exe::fn::mission::afterStorage, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline FontRegistry* FontSystem_GetRegistry(Word self) { return callVia<FontRegistry*>(k3_007371D0, game::exe::fn::menu::fonts, self); }
inline s32 LanguageEntry_Destruct(Word self) { return callVia<s32>(k3_008D4F50, game::exe::fn::other::BSP_LanguageEntry_Destruct, self); }
inline s32 Settings_ApplyAudio(Word self) { return callVia<s32>(k3_008D5430, game::exe::fn::sound::BSP_Settings_ApplyAudio, self); }
inline s32 LanguageEntryVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_008D59C0, game::exe::fn::other::BSP_LanguageEntryVector_Reserve, self, {a1}); }
inline s32 Settings_WriteToStore(Word self, Word a1) { return callVia<s32>(k3_008D64A0, game::exe::fn::mission::writeSettings, self, {a1}); }
inline s32 STL_Receive28Range_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_008DE660, game::exe::fn::other::STL_Receive28Range_Destroy_008de660, self, edx_, {a1, a2}); }
inline s32 function_8E7DA0(Word self) { return callVia<s32>(k3_008E7DA0, game::exe::fn::mission::fn_8E7DA0, self); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_008E7EB0, game::exe::fn::other::STL_List_Clear_008E7EB0, self); }
inline s32 SceneProperty_ReleaseValue(Word self) { return callVia<s32>(k3_008F0640, game::exe::fn::other::BSP_SceneProperty_ReleaseValue, self); }
}
}
