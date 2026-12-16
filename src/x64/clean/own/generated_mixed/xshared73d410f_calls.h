// xshared73d410f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared73d410f_types.h"

namespace game::xshared73d410f {
constexpr u32 kFunction_Application_IgnoreMountFailure = 0x530620;
constexpr u32 kFunction_Application_IgnoreVfsCallback = 0x735B30;
constexpr u32 kFunction_InputStartup_DevicesChangedNoop = 0x4B4630;
constexpr u32 kFunction_XLiveApplication_ApplyProfileName = 0x737D60;
constexpr u32 kFunction_XLiveApplication_SetContextFour = 0x735520;
constexpr u32 kFunction_XLiveApplication_SetContextSix = 0x735510;
constexpr u32 kImport_GetCurrentDirectoryA = 0xCE2264;   // import
constexpr u32 kTable_Application = 0xCFEAE8;   // table of functions
constexpr u32 kTable_Application_ = 0xCFEA98;   // table of functions
constexpr u32 kText_After_Archives_and_RenderWindow = 0xCFF1D0;   // "After Archives and RenderWindow"
constexpr u32 kText_After_InitGui = 0xCFF1A8;   // "After InitGui"
constexpr u32 kText_Battlestations_Pacific = 0xCFF1B8;   // "Battlestations Pacific"
constexpr u32 kText_Pys = 0xCFEA78;   // "Pys"
constexpr u32 kText_Skel_Init = 0xCFF1F0;   // "Skel_Init"
constexpr u32 kText__0zs = 0xCFEAC8;   // "0zs"
constexpr u32 kText_devrr = 0xCE7F68;   // "devrr"
constexpr u32 kText_devshaders = 0xCE7F70;   // "devshaders"
constexpr u32 kText_filestore = 0xCFF1FC;   // "filestore"
constexpr u32 kText_genshaders = 0xCE7F7C;   // "genshaders"
constexpr u32 kText_globals = 0xCF7774;   // "globals"
constexpr u32 kText_hiresmode = 0xCE7F98;   // "hiresmode"
constexpr u32 kText_interface_textures_common_ats = 0xCE81C4;   // "interface/textures/common.ats"
constexpr u32 kText_persistent_data = 0xCFF208;   // "persistent_data"
constexpr u32 kText_reloadresources = 0xCE7F88;   // "reloadresources"
constexpr u32 kText_scripts_datatables_controllerinputnames = 0xCFEB2C;   // "scripts/datatables/controllerinputnames.lua"
constexpr u32 kText_scripts_datatables_controlpresets_lua = 0xCFEB04;   // "scripts/datatables/controlpresets.lua"
constexpr u32 kText_scripts_datatables_inputs_lua = 0xCFEB80;   // "scripts/datatables/inputs.lua"
constexpr u32 kText_scripts_datatables_keyboardsetup_lua = 0xCFEB58;   // "scripts/datatables/keyboardsetup.lua"
constexpr u32 kText_scripts_datatables_scoring_lua = 0xCFF188;   // "scripts/datatables/scoring.lua"
inline Ref<String>& g_E0A534 = global<Ref<String>>(0xE0A534);
inline u8& g_E1AE76 = global<u8>(0xE1AE76);
inline u8& g_E1AE77 = global<u8>(0xE1AE77);
inline Ref<String>& g_E1AE78 = global<Ref<String>>(0xE1AE78);
inline s32& g_E1AE7C = global<s32>(0xE1AE7C);
inline u8& g_E1AE81 = global<u8>(0xE1AE81);
inline s32& g_E1AE88 = global<s32>(0xE1AE88);
inline s32& g_E1AE8C = global<s32>(0xE1AE8C);
inline s32& g_F871B4 = global<s32>(0xF871B4);
inline s32& g_F88994 = global<s32>(0xF88994);
inline s32& g_F88998 = global<s32>(0xF88998);
inline u8& g_F8899D = global<u8>(0xF8899D);
inline u8& g_F8899E = global<u8>(0xF8899E);
inline u8& g_F889A4 = global<u8>(0xF889A4);
inline float& g_F889A8 = global<float>(0xF889A8);
inline float& g_F889B0 = global<float>(0xF889B0);
inline s32& g_F889D8 = global<s32>(0xF889D8);
inline u8& g_F889E0 = global<u8>(0xF889E0);
inline float& g_F889E4 = global<float>(0xF889E4);
inline u8& g_F88A06 = global<u8>(0xF88A06);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline s32& g_F8ABDC = global<s32>(0xF8ABDC);
inline Ref<Object_11>& g_F8ABE8 = global<Ref<Object_11>>(0xF8ABE8);
inline Ref<Object_10>& g_F8BBCC = global<Ref<Object_10>>(0xF8BBCC);
inline Ref<InputDeviceTable>& g_F8BBF4 = global<Ref<InputDeviceTable>>(0xF8BBF4);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
inline Ref<Object_17>& g_F8C218 = global<Ref<Object_17>>(0xF8C218);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline s32& g_F8D394 = global<s32>(0xF8D394);
inline u8& g_F8D398 = global<u8>(0xF8D398);
inline u8& g_108D4BA = global<u8>(0x108D4BA);
inline u8& g_108D4BB = global<u8>(0x108D4BB);
inline u8& g_108D6F0 = global<u8>(0x108D6F0);
inline u8& g_108D6F1 = global<u8>(0x108D6F1);
inline Ref<Object_19>& g_1090AB0 = global<Ref<Object_19>>(0x1090AB0);
inline s32& g_109CEE8 = global<s32>(0x109CEE8);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
inline s32& g_109CF00 = global<s32>(0x109CF00);
inline Ref<Object_20>& g_109CF04 = global<Ref<Object_20>>(0x109CF04);
namespace exe {
inline s32 NetworkConsoleSend_Construct(Word self) { return callVia<s32>(k3_00A3D060, 0xA3D060, self); }
inline s32 XLiveSystem_Initialize(Word self, Word a1, Word a2) { return call<s32>(0xA40DF0, self, {a1, a2}); }
inline s32 function_A4D356(Word a1, Word a2) { return call<s32>(0xA4D356, 0, {a1, a2}); }
inline s32 StreamedDialogManager_Construct(Word self) { return call<s32>(0xA79230, self); }
inline s32 SoundSystem_Initialize(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A88770, 0xA88770, self, {a1, a2, a3}); }
inline s32 ShadowDepthTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8FE30, 0xA8FE30, self, {a1, a2}); }
inline s32 InputDeviceTable_ResetSlots(Word self) { return callVia<s32>(k3_00A900F0, 0xA900F0, self); }
inline s32 InputDeviceManager_Construct(Word self) { return call<s32>(0xA982D0, self); }
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA06D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_SetLanguage(Word self, Word a1) { return callVia<s32>(k3_00AA09D0, 0xAA09D0, self, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, 0xAA0D30, self, {a1}); }
inline s32 FoliageSystem_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AD71C0, 0xAD71C0, self, {a1}); }
inline s32 FoliageSystem_LoadTypes(Word self) { return callVia<s32>(k3_00AD9AC0, 0xAD9AC0, self); }
inline s32 TerrainRenderObject_ConstructSingleton_Provisional(Word self) { return callVia<s32>(k3_00AD9F90, 0xAD9F90, self); }
inline s32 TextureAtlas_Load(Word self, Word a1) { return call<s32>(0xAF0060, self, {a1}); }
inline s32 FoliageGroupManager_Ctor(Word self) { return callVia<s32>(k3_00AF0B10, 0xAF0B10, self); }
inline s32 ParticleSystem_LoadShaders(Word self) { return callVia<s32>(k3_00AF1450, 0xAF1450, self); }
inline s32 RenderResources_Construct(Word self) { return call<s32>(0xB14A10, self); }
inline s32 D3D9Renderer_Construct(Word self) { return call<s32>(0xB32410, self); }
inline s32 RenderSingleton0108FED8_Construct_Provisional(Word self) { return callVia<s32>(k3_00B3C4C0, 0xB3C4C0, self); }
inline bool ResourceManager_RegisterTypeParser(Word self, Word a1) { return callVia<bool>(k3_00B80A50, 0xB80A50, self, {a1}); }
inline s32 Threading_CreateGlobalLock() { return callVia<s32>(k3_00BB40B0, 0xBB40B0, 0); }
inline s32 WaterRenderer_RegisterTextureSources() { return callVia<s32>(k3_00BBCB40, 0xBBCB40, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 GameAllocator_Allocate(Word a1) { return call<s32>(0xBD1780, 0, {a1}); }
inline s32 GameAllocator_Release(Word a1, Word a2) { return callVia<s32>(k3_00BD17A0, 0xBD17A0, 0, {a1, a2}); }
inline s32 FileManager_SetProviderPolicy(Word self, Word a1) { return callVia<s32>(k3_00BD9230, 0xBD9230, self, {a1}); }
inline s32 FileManager_SetCachedLoad(Word self, Word a1) { return call<s32>(0xBD9F90, self, {a1}); }
inline s32 VFS_RegisterProviderFactory(Word self, Word a1) { return callVia<s32>(k3_00BE0660, 0xBE0660, self, {a1}); }
inline AllocationStats* FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<AllocationStats*>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE1890, 0xBE1890, self, {a1, a2, a3, a4, a5}); }
inline s32 AllocationStats_Construct(Word self) { return callVia<s32>(k3_00BE2900, 0xBE2900, self); }
inline s32 FileStore_CacheFromVFS(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE7AB0, 0xBE7AB0, self, {a1, a2}); }
inline FileStore* FileStoreFactory_GetOrCreate(Word self) { return callVia<FileStore*>(k3_00BE80B0, 0xBE80B0, self); }
inline s32 SaveStorage_Initialize(Word self) { return call<s32>(0xBEB2C0, self); }
inline s32 Win32Platform_Construct(Word self) { return callVia<s32>(k3_00BECDA0, 0xBECDA0, self); }
inline s32 VFS_ProviderManager_Construct(Word self) { return callVia<s32>(k3_00BEDA60, 0xBEDA60, self); }
inline s32 FrameClock_Construct(Word self) { return call<s32>(0xBEDFB0, self); }
inline FileBlock* operator_new(Word a1) { return call<FileBlock*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 function_BF97CB(Word a1, Word a2, Word a3) { return call<s32>(0xBF97CB, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Duplicate(Word self) { return callVia<String*>(k3_00438E40, 0x438E40, self); }
inline s32 Application_CaptureModulePath() { return callVia<s32>(k3_00439040, 0x439040, 0); }
inline ResourceManager* ResourceManager_GetSingleton(Word self) { return call<ResourceManager*>(0x4C1400, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, 0x4C14C0, self); }
inline s32 Trace_MessageStub() { return call<s32>(0x4C9C90, 0); }
inline Game* Game_ConstructActualStorage(Word self, Word a1) { return call<Game*>(0x4DDB90, self, {a1}); }
inline s32 Game_BeginStartupSequence(Word self) { return call<s32>(0x4E5540, self); }
inline FileStoreFactory* FileStoreFactory_GetSingleton(Word self) { return callVia<FileStoreFactory*>(k3_004FC150, 0x4FC150, self); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return call<InputSettings*>(0x5547D0, self); }
inline s32 InputSettings_LoadDataTables(Word self) { return call<s32>(0x6A7BE0, self); }
inline s32 Application_InstallObjectHandleResolvers() { return callVia<s32>(k3_006AD0D0, 0x6AD0D0, 0); }
inline s32 Singleton_Register(Word self) { return call<s32>(0x7364A0, self); }
inline s32 Singleton_Register_7366B0(Word self) { return call<s32>(0x7366B0, self); }
inline s32 Singleton_Register_010909b0(Word self) { return call<s32>(0x7367F0, self); }
inline FileStoreFactory* MpkgProviderFactory_GetSingleton(Word self) { return call<FileStoreFactory*>(0x736A90, self); }
inline FileStoreFactory* MpakProviderFactory_GetSingleton(Word self) { return call<FileStoreFactory*>(0x736B60, self); }
inline s32 PakArchiveRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00736C30, 0x736C30, self); }
inline s32 AnimationChannelsParser_GetSingleton(Word self) { return call<s32>(0x736DD0, self); }
inline s32 BoneParser_GetSingleton(Word self) { return call<s32>(0x736EA0, self); }
inline s32 FrameHook_ConstructAndRegister(Word self) { return call<s32>(0x7372A0, self); }
inline s32 Application_CreateFileAccessLog(Word self, Word a1, Word a2) { return call<s32>(0x737C40, self, {a1, a2}); }
inline s32 Application_ConstructLifetimeSingleton(Word self) { return callVia<s32>(k3_00737E20, 0x737E20, self); }
inline s32 Application_RegisterResourceSearchPaths() { return call<s32>(0x738360, 0); }
inline s32 FontSystem_LoadDefinitions(Word ebx_) { return callWith<s32>(0x73BAE0, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 ShaderCache_PreloadFromScript(Word self) { return call<s32>(0x73BF80, self); }
inline s32 SystemOptions_ProbeHardware() { return call<s32>(0x73C3B0, 0); }
inline s32 LocaleTableManager_Construct(Word self) { return callVia<s32>(k3_0073C960, 0x73C960, self); }
inline s32 Application_MountPackages() { return call<s32>(0x73CB10, 0); }
inline s32 Application_ParseCommandLine(Word self) { return call<s32>(0x73CE20, self); }
inline s32 DecalSystem_LoadDefinitions(Word self) { return call<s32>(0x740840, self); }
inline s32 MetricsSystem_Construct(Word self) { return call<s32>(0x757FE0, self); }
inline s32 NetworkPacketStatistics_Construct(Word self) { return call<s32>(0x78C400, self); }
inline String* GameSettings_GetLanguageName(Word self) { return callVia<String*>(k3_008D4870, 0x8D4870, self); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(0x8D5B50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 GameSettings_Load(Word self) { return call<s32>(0x8D8190, self); }
inline s32 function_8D88E0() { return call<s32>(0x8D88E0, 0); }
}
}
