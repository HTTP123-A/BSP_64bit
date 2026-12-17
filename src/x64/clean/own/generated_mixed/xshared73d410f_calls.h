// xshared73d410f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared73d410f_types.h"

namespace game::xshared73d410f {
constexpr u32 kFunction_Application_IgnoreMountFailure = game::exe::fn::app::BSP_Application_IgnoreMountFailure;
constexpr u32 kFunction_Application_IgnoreVfsCallback = game::exe::fn::files::BSP_Application_IgnoreVfsCallback;
constexpr u32 kFunction_InputStartup_DevicesChangedNoop = game::exe::fn::camera::BSP_InputStartup_DevicesChangedNoop;
constexpr u32 kFunction_XLiveApplication_ApplyProfileName = game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName;
constexpr u32 kFunction_XLiveApplication_SetContextFour = game::exe::fn::hud::BSP_XLiveApplication_SetContextFour;
constexpr u32 kFunction_XLiveApplication_SetContextSix = game::exe::fn::hud::BSP_XLiveApplication_SetContextSix;
constexpr u32 kImport_GetCurrentDirectoryA = game::exe::var::import::kernel32_GetCurrentDirectoryA;   // import
constexpr u32 kTable_Application = game::exe::vtable::Application;   // table of functions
constexpr u32 kTable_Application_ = game::exe::var::rdata::rdata_CFEA98;   // table of functions
constexpr u32 kText_After_Archives_and_RenderWindow = game::exe::var::text::After_Archives_and_RenderWindow;   // "After Archives and RenderWindow"
constexpr u32 kText_After_InitGui = game::exe::var::text::After_InitGui;   // "After InitGui"
constexpr u32 kText_Battlestations_Pacific = game::exe::var::text::Battlestations_Pacific_CFF1B8;   // "Battlestations Pacific"
constexpr u32 kText_Pys = game::exe::var::text::Pys;   // "Pys"
constexpr u32 kText_Skel_Init = game::exe::var::text::Skel_Init;   // "Skel_Init"
constexpr u32 kText__0zs = game::exe::var::text::n0zs;   // "0zs"
constexpr u32 kText_devrr = game::exe::var::text::devrr;   // "devrr"
constexpr u32 kText_devshaders = game::exe::var::text::devshaders;   // "devshaders"
constexpr u32 kText_filestore = game::exe::var::text::filestore;   // "filestore"
constexpr u32 kText_genshaders = game::exe::var::text::genshaders;   // "genshaders"
constexpr u32 kText_globals = game::exe::var::text::globals;   // "globals"
constexpr u32 kText_hiresmode = game::exe::var::text::hiresmode;   // "hiresmode"
constexpr u32 kText_interface_textures_common_ats = game::exe::var::text::interface_textures_common_ats;   // "interface/textures/common.ats"
constexpr u32 kText_persistent_data = game::exe::var::text::persistent_data;   // "persistent_data"
constexpr u32 kText_reloadresources = game::exe::var::text::reloadresources;   // "reloadresources"
constexpr u32 kText_scripts_datatables_controllerinputnames = game::exe::var::text::scripts_datatables_controllerinputnames;   // "scripts/datatables/controllerinputnames.lua"
constexpr u32 kText_scripts_datatables_controlpresets_lua = game::exe::var::text::scripts_datatables_controlpresets_lua;   // "scripts/datatables/controlpresets.lua"
constexpr u32 kText_scripts_datatables_inputs_lua = game::exe::var::text::scripts_datatables_inputs_lua;   // "scripts/datatables/inputs.lua"
constexpr u32 kText_scripts_datatables_keyboardsetup_lua = game::exe::var::text::scripts_datatables_keyboardsetup_lua;   // "scripts/datatables/keyboardsetup.lua"
constexpr u32 kText_scripts_datatables_scoring_lua = game::exe::var::text::scripts_datatables_scoring_lua;   // "scripts/datatables/scoring.lua"
inline Ref<String>& g_E0A534 = global<Ref<String>>(game::exe::var::data::data_E0A534);
inline u8& g_E1AE76 = global<u8>(game::exe::var::data::data_E1AE76);
inline u8& g_E1AE77 = global<u8>(game::exe::var::data::data_E1AE77);
inline Ref<String>& g_E1AE78 = global<Ref<String>>(game::exe::var::data::data_E1AE78);
inline s32& g_E1AE7C = global<s32>(game::exe::var::data::data_E1AE7C);
inline u8& g_E1AE81 = global<u8>(game::exe::var::data::data_E1AE81);
inline s32& g_E1AE88 = global<s32>(game::exe::var::data::data_E1AE88);
inline s32& g_E1AE8C = global<s32>(game::exe::var::data::data_E1AE8C);
inline s32& g_F871B4 = global<s32>(game::exe::var::data::data_F871B4);
inline s32& g_F88994 = global<s32>(game::exe::var::menu::cam4ScreenH);
inline s32& g_F88998 = global<s32>(game::exe::var::menu::screenHeight);
inline u8& g_F8899D = global<u8>(game::exe::var::data::data_F8899D);
inline u8& g_F8899E = global<u8>(game::exe::var::menu::fullScreen);
inline u8& g_F889A4 = global<u8>(game::exe::var::data::data_F889A4);
inline float& g_F889A8 = global<float>(game::exe::var::data::data_F889A8);
inline float& g_F889B0 = global<float>(game::exe::var::data::data_F889B0);
inline s32& g_F889D8 = global<s32>(game::exe::var::data::antiAliasing);
inline u8& g_F889E0 = global<u8>(game::exe::var::data::verticalSync);
inline float& g_F889E4 = global<float>(game::exe::var::data::data_F889E4);
inline u8& g_F88A06 = global<u8>(game::exe::var::data::data_F88A06);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline s32& g_F8ABDC = global<s32>(game::exe::var::data::data_F8ABDC);
inline Ref<Object_11>& g_F8ABE8 = global<Ref<Object_11>>(game::exe::var::users);
inline Ref<Object_10>& g_F8BBCC = global<Ref<Object_10>>(game::exe::var::mission::dialogs);
inline Ref<InputDeviceTable>& g_F8BBF4 = global<Ref<InputDeviceTable>>(game::exe::var::inputDevices);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
inline Ref<Object_17>& g_F8C218 = global<Ref<Object_17>>(game::exe::var::data::data_F8C218);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline s32& g_F8D394 = global<s32>(game::exe::var::mission::renderer);
inline u8& g_F8D398 = global<u8>(game::exe::var::ocean::hasHalfFloats);
inline u8& g_108D4BA = global<u8>(game::exe::var::data::data_108D4BA);
inline u8& g_108D4BB = global<u8>(game::exe::var::render::mayRead);
inline u8& g_108D6F0 = global<u8>(game::exe::var::data::data_108D6F0);
inline u8& g_108D6F1 = global<u8>(game::exe::var::data::data_108D6F1);
inline Ref<Object_19>& g_1090AB0 = global<Ref<Object_19>>(game::exe::var::timer);
inline s32& g_109CEE8 = global<s32>(game::exe::var::data::data_109CEE8);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
inline s32& g_109CF00 = global<s32>(game::exe::var::data::data_109CF00);
inline Ref<Object_20>& g_109CF04 = global<Ref<Object_20>>(game::exe::var::application);
namespace exe {
inline s32 NetworkConsoleSend_Construct(Word self) { return callVia<s32>(k3_00A3D060, game::exe::fn::network::BSP_NetworkConsoleSend_Construct, self); }
inline s32 XLiveSystem_Initialize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A40DF0, game::exe::fn::network::BSP_XLiveSystem_Initialize, self, {a1, a2}); }
inline s32 function_A4D356(Word a1, Word a2) { return callVia<s32>(k3_00A4D356, game::exe::fn::menu::fn_A4D356, 0, {a1, a2}); }
inline s32 StreamedDialogManager_Construct(Word self) { return callVia<s32>(k3_00A79230, game::exe::fn::files::BSP_StreamedDialogManager_Construct, self); }
inline s32 SoundSystem_Initialize(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A88770, game::exe::fn::sound::BSP_SoundSystem_Initialize, self, {a1, a2, a3}); }
inline s32 ShadowDepthTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8FE30, game::exe::fn::render::BSP_ShadowDepthTarget_Construct, self, {a1, a2}); }
inline s32 InputDeviceTable_ResetSlots(Word self) { return callVia<s32>(k3_00A900F0, game::exe::fn::camera::BSP_InputDeviceTable_ResetSlots, self); }
inline s32 InputDeviceManager_Construct(Word self) { return callVia<s32>(k3_00A982D0, game::exe::fn::camera::BSP_InputDeviceManager_Construct, self); }
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::localization::reloadTables, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_SetLanguage(Word self, Word a1) { return callVia<s32>(k3_00AA09D0, game::exe::fn::other::BSP_Localization_SetLanguage, self, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, game::exe::fn::localization::registerTableName, self, {a1}); }
inline s32 FoliageSystem_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AD71C0, game::exe::fn::ocean::BSP_FoliageSystem_SetEnabled, self, {a1}); }
inline s32 FoliageSystem_LoadTypes(Word self) { return callVia<s32>(k3_00AD9AC0, game::exe::fn::ocean::BSP_FoliageSystem_LoadTypes, self); }
inline s32 TerrainRenderObject_ConstructSingleton_Provisional(Word self) { return callVia<s32>(k3_00AD9F90, game::exe::fn::render::BSP_TerrainRenderObject_ConstructSingleton_Provi, self); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return callVia<s32>(k3_00AF0060, game::exe::fn::scene::loadAtlas, self, {a1}); }
inline s32 FoliageGroupManager_Ctor(Word self) { return callVia<s32>(k3_00AF0B10, game::exe::fn::ocean::BSP_FoliageGroupManager_Ctor, self); }
inline s32 ParticleSystem_LoadShaders(Word self) { return callVia<s32>(k3_00AF1450, game::exe::fn::render::BSP_ParticleSystem_LoadShaders, self); }
inline s32 RenderResources_Construct(Word self) { return callVia<s32>(k3_00B14A10, game::exe::fn::render::BSP_RenderResources_Construct, self); }
inline s32 D3D9Renderer_Construct(Word self) { return callVia<s32>(k3_00B32410, game::exe::fn::render::BSP_D3D9Renderer_Construct, self); }
inline s32 RenderSingleton0108FED8_Construct_Provisional(Word self) { return callVia<s32>(k3_00B3C4C0, game::exe::fn::render::BSP_RenderSingleton0108FED8_Construct_Provisiona, self); }
inline bool ResourceManager_RegisterTypeParser(Word self, Word a1) { return callVia<bool>(k3_00B80A50, game::exe::fn::scene::registerParser, self, {a1}); }
inline s32 Threading_CreateGlobalLock() { return callVia<s32>(k3_00BB40B0, game::exe::fn::other::BSP_Threading_CreateGlobalLock, 0); }
inline s32 WaterRenderer_RegisterTextureSources() { return callVia<s32>(k3_00BBCB40, game::exe::fn::render::BSP_WaterRenderer_RegisterTextureSources, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 GameAllocator_Allocate(Word a1) { return callVia<s32>(k3_00BD1780, game::exe::fn::other::BSP_GameAllocator_Allocate, 0, {a1}); }
inline s32 GameAllocator_Release(Word a1, Word a2) { return callVia<s32>(k3_00BD17A0, game::exe::fn::other::BSP_GameAllocator_Release, 0, {a1, a2}); }
inline s32 FileManager_SetProviderPolicy(Word self, Word a1) { return callVia<s32>(k3_00BD9230, game::exe::fn::other::BSP_FileManager_SetProviderPolicy, self, {a1}); }
inline s32 FileManager_SetCachedLoad(Word self, Word a1) { return callVia<s32>(k3_00BD9F90, game::exe::fn::other::BSP_FileManager_SetCachedLoad, self, {a1}); }
inline s32 VFS_RegisterProviderFactory(Word self, Word a1) { return callVia<s32>(k3_00BE0660, game::exe::fn::files::BSP_VFS_RegisterProviderFactory, self, {a1}); }
inline AllocationStats* FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<AllocationStats*>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE1890, game::exe::fn::files::BSP_VFS_MountSystemPath, self, {a1, a2, a3, a4, a5}); }
inline s32 AllocationStats_Construct(Word self) { return callVia<s32>(k3_00BE2900, game::exe::fn::other::BSP_AllocationStats_Construct, self); }
inline s32 FileStore_CacheFromVFS(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7AB0, game::exe::fn::files::BSP_FileStore_CacheFromVFS, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, game::exe::fn::menu::fileStore, self); }
inline s32 SaveStorage_Initialize(Word self) { return callVia<s32>(k3_00BEB2C0, game::exe::fn::app::BSP_SaveStorage_Initialize, self); }
inline s32 Win32Platform_Construct(Word self) { return callVia<s32>(k3_00BECDA0, game::exe::fn::other::BSP_Win32Platform_Construct, self); }
inline s32 VFS_ProviderManager_Construct(Word self) { return callVia<s32>(k3_00BEDA60, game::exe::fn::files::BSP_VFS_ProviderManager_Construct, self); }
inline s32 FrameClock_Construct(Word self) { return callVia<s32>(k3_00BEDFB0, game::exe::fn::app::BSP_FrameClock_Construct, self); }
inline FileBlock* operator_new(Word a1) { return call<FileBlock*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 function_BF97CB(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF97CB, game::exe::fn::other::fn_BF97CB, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Duplicate(Word self) { return callVia<String*>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 Application_CaptureModulePath() { return callVia<s32>(k3_00439040, game::exe::fn::app::BSP_Application_CaptureModulePath, 0); }
inline ResourceManager* ResourceManager_GetSingleton(Word self) { return callVia<ResourceManager*>(k3_004C1400, game::exe::fn::effects::resources, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, self); }
inline s32 Trace_MessageStub() { return callVia<s32>(k3_004C9C90, game::exe::fn::other::BSP_Trace_MessageStub, 0); }
inline Game* Game_ConstructActualStorage(Word self, Word a1) { return callVia<Game*>(k3_004DDB90, game::exe::fn::other::BSP_Game_ConstructActualStorage, self, {a1}); }
inline s32 Game_BeginStartupSequence(Word self) { return callVia<s32>(k3_004E5540, game::exe::fn::other::BSP_Game_BeginStartupSequence, self); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, game::exe::fn::menu::files, self); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return callVia<InputSettings*>(k3_005547D0, game::exe::fn::mission::inputSettings, self); }
inline s32 InputSettings_LoadDataTables(Word self) { return callVia<s32>(k3_006A7BE0, game::exe::fn::camera::BSP_InputSettings_LoadDataTables, self); }
inline s32 Application_InstallObjectHandleResolvers() { return callVia<s32>(k3_006AD0D0, game::exe::fn::planes::BSP_Application_InstallObjectHandleResolvers, 0); }
inline s32 Singleton_Register(Word self) { return callVia<s32>(k3_007364A0, game::exe::fn::app::BSP_Singleton_Register_00f8c26c, self); }
inline s32 Singleton_Register_7366B0(Word self) { return callVia<s32>(k3_007366B0, game::exe::fn::app::BSP_Singleton_Register_00f8aefc, self); }
inline s32 Singleton_Register_010909b0(Word self) { return callVia<s32>(k3_007367F0, game::exe::fn::app::BSP_Singleton_Register_010909b0, self); }
inline FileStoreFactory* MpkgProviderFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_00736A90, game::exe::fn::app::BSP_MpkgProviderFactory_GetSingleton, self); }
inline FileStoreFactory* MpakProviderFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_00736B60, game::exe::fn::files::BSP_MpakProviderFactory_GetSingleton, self); }
inline s32 PakArchiveRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00736C30, game::exe::fn::files::BSP_PakArchiveRegistry_GetSingleton, self); }
inline s32 AnimationChannelsParser_GetSingleton(Word self) { return callVia<s32>(k3_00736DD0, game::exe::fn::models::BSP_AnimationChannelsParser_GetSingleton, self); }
inline s32 BoneParser_GetSingleton(Word self) { return callVia<s32>(k3_00736EA0, game::exe::fn::models::BSP_BoneParser_GetSingleton, self); }
inline s32 FrameHook_ConstructAndRegister(Word self) { return callVia<s32>(k3_007372A0, game::exe::fn::app::BSP_FrameHook_ConstructAndRegister, self); }
inline s32 Application_CreateFileAccessLog(Word self, Word a1, Word a2) { return callVia<s32>(k3_00737C40, game::exe::fn::app::BSP_Application_CreateFileAccessLog, self, {a1, a2}); }
inline s32 Application_ConstructLifetimeSingleton(Word self) { return callVia<s32>(k3_00737E20, game::exe::fn::app::BSP_Application_ConstructLifetimeSingleton, self); }
inline s32 Application_RegisterResourceSearchPaths() { return call<s32>(game::exe::fn::files::BSP_Application_RegisterResourceSearchPaths, 0); }
inline s32 FontSystem_LoadDefinitions(Word ebx_) { return callWith<s32>(game::exe::fn::hud::BSP_FontSystem_LoadDefinitions, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 ShaderCache_PreloadFromScript(Word self) { return callVia<s32>(k3_0073BF80, game::exe::fn::render::BSP_ShaderCache_PreloadFromScript, self); }
inline s32 SystemOptions_ProbeHardware() { return callVia<s32>(k3_0073C3B0, game::exe::fn::other::BSP_SystemOptions_ProbeHardware, 0); }
inline s32 LocaleTableManager_Construct(Word self) { return callVia<s32>(k3_0073C960, game::exe::fn::other::BSP_LocaleTableManager_Construct, self); }
inline s32 Application_MountPackages() { return call<s32>(game::exe::fn::app::BSP_Application_MountPackages, 0); }
inline s32 Application_ParseCommandLine(Word self) { return call<s32>(game::exe::fn::app::BSP_Application_ParseCommandLine, self); }
inline s32 DecalSystem_LoadDefinitions(Word self) { return callVia<s32>(k3_00740840, game::exe::fn::effects::BSP_DecalSystem_LoadDefinitions, self); }
inline s32 MetricsSystem_Construct(Word self) { return callVia<s32>(k3_00757FE0, game::exe::fn::other::BSP_MetricsSystem_Construct, self); }
inline s32 NetworkPacketStatistics_Construct(Word self) { return callVia<s32>(k3_0078C400, game::exe::fn::network::BSP_NetworkPacketStatistics_Construct, self); }
inline String* GameSettings_GetLanguageName(Word self) { return callVia<String*>(k3_008D4870, game::exe::fn::other::BSP_GameSettings_GetLanguageName, self); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::menu::applySettings, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 GameSettings_Load(Word self) { return callVia<s32>(k3_008D8190, game::exe::fn::other::BSP_GameSettings_Load, self); }
inline s32 function_8D88E0() { return callVia<s32>(k3_008D88E0, game::exe::fn::shared::fn_8D88E0, 0); }
}
}
