// xshared73d410f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared73d410f_calls.h"

namespace game::xshared73d410f {
namespace {
// 73D410
// to polish: 67 places without a name, block left with break, long
void Application_Initialize(Application* self, s32 arg1, String* string) {
    struct { String part; u8 rest[292]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 28) = addressOf(self);
    at<s32>(&string3, 16) = 0;
    exe::GameAllocator_Release(exe::GameAllocator_Allocate(16), 16);
    self->field_18 = 1;
    self->field_19 = 0;
    exe::Application_CaptureModulePath();
    auto* allocate2 = as<AllocationStats>(allocate(12u));
    at<s32>(&string3, 8) = addressOf(allocate2);
    if (allocate2) exe::AllocationStats_Construct(allocate2);
    if (!g_1090AB0) {
        auto* allocate3 = as<AllocationStats>(allocate(128u));
        at<s32>(&string3, 8) = addressOf(allocate3);
        if (allocate3) exe::FrameClock_Construct(allocate3);
    }
    SizedStoragePool* sizedStoragePool{};
    s32 value{};
    do {
        exe::Application_InstallObjectHandleResolvers();
        exe::NativeString_Assign(advance(&string3, 20), string);
        sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string3, 24));
        if (sizedStoragePool) {
            const s32 strstr = exe::strstr(sizedStoragePool, kText_genshaders);
            if (strstr != 0) {
                value = strstr - s32(addressOf(sizedStoragePool));
                break;
            }
        }
        value = -1;
    } while (false);
    s32 value2{};
    do {
        g_108D6F0 = value >= 0;
        if (sizedStoragePool) {
            const s32 strstr2 = exe::strstr(sizedStoragePool, kText_devshaders);
            if (strstr2 != 0) {
                value2 = strstr2 - s32(addressOf(sizedStoragePool));
                break;
            }
        }
        value2 = -1;
    } while (false);
    const bool yes = value2 >= 0;
    g_108D6F1 = yes;
    if (sizedStoragePool) {
        const s32 value3 = at<s32>(&string3, 20) + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(yes);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
    }
    SizedStoragePool* sizedStoragePool2{};
    s32 value4{};
    do {
        exe::NativeString_Assign(advance(&string3, 20), string);
        sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string3, 24));
        if (sizedStoragePool2) {
            const s32 strstr3 = exe::strstr(sizedStoragePool2, kText_hiresmode);
            if (strstr3 != 0) {
                value4 = strstr3 - s32(addressOf(sizedStoragePool2));
                break;
            }
        }
        value4 = -1;
    } while (false);
    s32 value5{};
    do {
        g_108D4BA = value4 >= 0;
        if (sizedStoragePool2) {
            const s32 strstr4 = exe::strstr(sizedStoragePool2, kText_reloadresources);
            if (strstr4 != 0) {
                value5 = strstr4 - s32(addressOf(sizedStoragePool2));
                break;
            }
        }
        value5 = -1;
    } while (false);
    g_108D4BB = value5 >= 0;
    if (sizedStoragePool2) {
        const s32 value6 = at<s32>(&string3, 20) + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool2, value6, 1);
    }
    exe::NativeString_Assign(advance(&string3, 20), string);
    SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string3, 24));
    if (sizedStoragePool3) {
        const s32 strstr5 = exe::strstr(sizedStoragePool3, kText_devrr);
        if (strstr5 != 0 && strstr5 - s32(addressOf(sizedStoragePool3)) >= 0) {
            g_108D6F1 = 1;
            g_108D4BB = 1;
        }
        const s32 value7 = at<s32>(&string3, 20) + 1;
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool3, value7, 1);
    }
    if (!g_109CEEC) {
        exe::SystemOptions_ProbeHardware();
        auto* allocate4 = as<AllocationStats>(allocate(160u));
        at<s32>(&string3, 8) = addressOf(allocate4);
        if (allocate4) exe::VFS_ProviderManager_Construct(allocate4);
        auto* vfs = g_109CEEC.get();
        vfs->field_90 = kFunction_Application_IgnoreMountFailure;
        g_109CEEC->field_8C = kFunction_Application_IgnoreVfsCallback;
        auto* vfs2 = g_109CEEC.get();
        exe::VFS_RegisterProviderFactory(vfs2, exe::FileStoreFactory_GetSingleton(vfs));
        auto* vfs3 = g_109CEEC.get();
        exe::VFS_RegisterProviderFactory(vfs3, exe::MpkgProviderFactory_GetSingleton(0));
        call(imported(kImport_GetCurrentDirectoryA), 0, {250, advance(&string3, 44)});
        exe::function_BF97CB(advance(&string3, 44), 256, s32(game::exe::var::rdata::rdata_CE7894));
        exe::NativeString_Assign(advance(&string3, 8), s32(game::exe::var::strings::dot));
        exe::NativeString_Assign(&string3, advance(&string3, 44));
        exe::VFS_MountSystemPath(g_109CEEC, &string3, advance(&string3, 8), 0, 1, -1);
        string3.destroy();
        advance(&string3, 8)->destroy();
        exe::NativeString_Assign(advance(&string3, 8), kText_persistent_data);
        exe::NativeString_Assign(&string3, advance(&string3, 44));
        exe::VFS_MountSystemPath(g_109CEEC, &string3, advance(&string3, 8), 99, 1, -1);
        string3.destroy();
        advance(&string3, 8)->destroy();
        exe::NativeString_Assign(advance(&string3, 8), s32(game::exe::var::strings::dot));
        exe::NativeString_Assign(&string3, kText_filestore);
        exe::VFS_MountSystemPath(g_109CEEC, &string3, advance(&string3, 8), 300, 0, -1);
        string3.destroy();
        advance(&string3, 8)->destroy();
        exe::Application_MountPackages();
        exe::Application_MountPackages();
    }
    exe::Application_RegisterResourceSearchPaths();
    if (g_109CF00 == 0) {
        auto* allocate5 = as<AllocationStats>(allocate(4u));
        at<s32>(&string3, 8) = addressOf(allocate5);
        if (allocate5) exe::Application_ConstructLifetimeSingleton(allocate5);
    }
    exe::WaterRenderer_RegisterTextureSources();
    auto* allocate6 = as<AllocationStats>(allocate(388u));
    at<s32>(&string3, 8) = addressOf(allocate6);
    if (allocate6) exe::Win32Platform_Construct(allocate6);
    auto* allocate7 = as<AllocationStats>(allocate(1344u));
    at<s32>(&string3, 8) = addressOf(allocate7);
    if (allocate7) exe::SaveStorage_Initialize(allocate7);
    g_E1AE7C = arg1;
    g_E1AE78.address = addressOf(exe::NativeString_Duplicate(string));
    exe::Application_ParseCommandLine(at<s32>(&string3, 28));
    auto* vfs4 = g_109CEEC.get();
    exe::VFS_RegisterProviderFactory(vfs4, exe::MpakProviderFactory_GetSingleton(0));
    auto* vfs5 = g_109CEEC.get();
    exe::FileManager_SetProviderPolicy(vfs5, exe::PakArchiveRegistry_GetSingleton(0));
    exe::FileManager_SetCachedLoad(g_109CEEC, g_E1AE76);
    exe::Threading_CreateGlobalLock();
    String string2{};
    if (g_E1AE77 != 0 && g_109CEE8 == 0) {
        auto* allocate8 = as<AllocationStats>(allocate(4u));
        at<s32>(&string3, 8) = addressOf(allocate8);
        if (allocate8) {
            exe::NativeString_Assign(&string2, g_E0A534);
            exe::Application_CreateFileAccessLog(allocate8, string2.length, string2.characters);
        }
    }
    auto* allocate9 = as<FileBlock>(allocate(28u));
    string3.length = addressOf(allocate9);
    if (!allocate9) {
        at<s32>(&string3, 8) = 0;
    }
    else {
        exe::NativeString_Assign(advance(&string3, 20), kText_Skel_Init);
        at<s32>(&string3, 16) = 1;
        at<s32>(&string3, 8) = addressOf(exe::FileBlock_Construct(allocate9, advance(&string3, 20), 1));
    }
    if (at<u8>(&string3, 16) & 1) {
        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(&string3, 24));
        at<s32>(&string3, 16) &= 0xFFFFFFFEu;
        if (sizedStoragePool4) {
            const s32 value8 = at<s32>(&string3, 20) + 1;
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool4);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool4, value8, 1);
        }
    }
    auto* allocate10 = as<FileBlock>(allocate(7572u));
    string3.length = addressOf(allocate10);
    if (allocate10) exe::D3D9Renderer_Construct(allocate10);
    exe::InputSettings_LoadDataTables(exe::InputSettings_GetSingleton(0));
    exe::GameSettings_Load(game::exe::var::settingsObject);
    if (g_E1AE81 != 0) callVirtual(g_1090AB0.get(), 9, {50});
    g_F8D398 = g_F88A0C;
    auto* allocate11 = as<FileBlock>(allocate(376u));
    string3.length = addressOf(allocate11);
    if (allocate11) exe::SoundSystem_Initialize(allocate11, g_F889A4 == 0, 0, 0);
    auto* allocate12 = as<FileBlock>(allocate(564u));
    string3.length = addressOf(allocate12);
    if (allocate12) exe::StreamedDialogManager_Construct(allocate12);
    exe::Trace_MessageStub();
    auto* singleton5 = exe::ResourceManager_GetSingleton(kText_After_Archives_and_RenderWindow);
    exe::ResourceManager_RegisterTypeParser(singleton5, exe::AnimationChannelsParser_GetSingleton(0));
    auto* singleton6 = exe::ResourceManager_GetSingleton(0);
    exe::ResourceManager_RegisterTypeParser(singleton6, exe::BoneParser_GetSingleton(0));
    const float global_F889B0 = g_F889B0;
    g_F8BBCC->field_218 = g_F889A8;
    g_F8BBCC->field_21C = global_F889B0;
    string3.construct(pointer<char>(kText_Battlestations_Pacific));
    Application* application = pointer<Application>(at<s32>(&string3, 28));
    string2.characters.address = g_E1AE7C;
    string2.length = addressOf(application);
    const bool yes2 = g_F889E0 != 0;
    callInterface(g_109CF04.get(), 1, {&string3, g_F8899E, yes2, g_E1AE88, g_E1AE8C, g_F88994, g_F88998, g_F889D8});
    string3.destroy();
    auto* allocate13 = as<FileBlock>(allocate(1008u));
    string3.length = addressOf(allocate13);
    if (allocate13) {
        exe::XLiveSystem_Initialize(allocate13, kFunction_XLiveApplication_SetContextSix, kFunction_XLiveApplication_SetContextFour);
    }
    g_F8ABE8->field_18 = kFunction_XLiveApplication_ApplyProfileName;
    if (g_F8ABDC == 0) {
        auto* allocate14 = as<FileBlock>(allocate(0x4003F0u));
        string3.length = addressOf(allocate14);
        if (allocate14) exe::NetworkConsoleSend_Construct(allocate14);
    }
    const s32 value9 = (g_F8899D != 0 ? 2048 : 0) + 2048;
    auto* allocate15 = as<FileBlock>(allocate(44u));
    string3.length = addressOf(allocate15);
    if (allocate15) exe::ShadowDepthTarget_Construct(allocate15, value9, value9);
    exe::ShaderCache_PreloadFromScript(application);
    const s32 global_F8D394 = g_F8D394;
    string2.characters.address = global_F8D394;
    string2.characters.address = bitsOf(g_F889E4);
    callVirtual(pointer<void>(global_F8D394), 60, {string2.characters});
    if (g_F871B4 == 0) {
        auto* allocate16 = as<FileBlock>(allocate(0x7649B4u));
        string3.length = addressOf(allocate16);
        if (allocate16) exe::NetworkPacketStatistics_Construct(allocate16);
    }
    exe::function_8D88E0();
    auto* allocate17 = as<FileBlock>(allocate(248u));
    string3.length = addressOf(allocate17);
    if (allocate17) exe::InputDeviceManager_Construct(allocate17);
    g_F8BBF4->field_D8 = kFunction_InputStartup_DevicesChangedNoop;
    exe::InputDeviceTable_ResetSlots(g_F8BBF4);
    auto* allocate18 = as<FileBlock>(allocate(28u));
    string3.length = addressOf(allocate18);
    if (allocate18) {
        exe::Singleton_Register(allocate18);
        allocate18->words = kTable_Application;
        allocate18->field_4 = 0;
        allocate18->field_8 = 0.0f;
        allocate18->field_C = 0;
        allocate18->field_10 = 0;
        allocate18->field_14 = 0;
        allocate18->field_18 = 0;
    }
    string3.construct(pointer<char>(kText_interface_textures_common_ats));
    exe::TextureAtlas_Load(g_F8C26C, &string3);
    string3.destroy();
    auto* allocate19 = as<FileBlock>(allocate(28u));
    string3.length = addressOf(allocate19);
    if (allocate19) exe::DecalSystem_LoadDefinitions(allocate19);
    auto* allocate20 = as<FileBlock>(allocate(168u));
    string3.length = addressOf(allocate20);
    if (allocate20) exe::FoliageSystem_LoadTypes(allocate20);
    auto* foliageSystem = g_F8C210.get();
    if (g_F88A06 == 0) {
        string2.characters.address = 0;
    }
    else {
        string2.characters.address = addressOf(pointer<char>(0x1));
    }
    exe::FoliageSystem_SetEnabled(foliageSystem, string2.characters);
    auto* allocate21 = as<FileBlock>(allocate(1708u));
    string3.length = addressOf(allocate21);
    if (allocate21) exe::RenderResources_Construct(allocate21);
    auto* allocate22 = as<FileBlock>(allocate(4u));
    string3.length = addressOf(allocate22);
    if (allocate22) exe::RenderSingleton0108FED8_Construct_Provisional(allocate22);
    auto* allocate23 = as<FileBlock>(allocate(20u));
    string3.length = addressOf(allocate23);
    if (allocate23) exe::TerrainRenderObject_ConstructSingleton_Provisional(allocate23);
    auto* allocate24 = as<FileBlock>(allocate(48u));
    string3.length = addressOf(allocate24);
    if (allocate24) exe::ParticleSystem_LoadShaders(allocate24);
    callVirtual(g_F8C218.get(), 3);
    auto* allocate25 = as<FileBlock>(allocate(4u));
    string3.length = addressOf(allocate25);
    if (allocate25) {
        exe::Singleton_Register_7366B0(allocate25);
        allocate25->words = kText_Pys;
        exe::function_A4D356(0xa4d35c, 0);
    }
    auto* allocate26 = as<FileBlock>(allocate(4u));
    string3.length = addressOf(allocate26);
    if (allocate26) {
        exe::Singleton_Register_010909b0(allocate26);
        allocate26->words = kText__0zs;
    }
    auto* allocate27 = as<FileBlock>(allocate(52u));
    string3.length = addressOf(allocate27);
    if (allocate27) exe::FoliageGroupManager_Ctor(allocate27);
    auto* allocate28 = as<FileBlock>(allocate(16448u));
    string3.length = addressOf(allocate28);
    if (allocate28) exe::LocaleTableManager_Construct(allocate28);
    exe::NativeString_Assign(&string3, exe::GameSettings_GetLanguageName(game::exe::var::settingsObject));
    exe::Localization_SetLanguage(g_F8BC4C, &string3);
    string3.destroy();
    string3.construct(pointer<char>(kText_globals));
    exe::Localization_RegisterTableName(g_F8BC4C, &string3);
    string3.destroy();
    exe::Localization_ReloadTables(g_F8BC4C, -1, 0);
    exe::FontSystem_LoadDefinitions(-1);
    exe::Trace_MessageStub();
    exe::DiagnosticSink_GetOrCreate(kText_After_InitGui);
    auto* new_ = exe::operator_new(29088);
    std::memset(new_, 0, 29088u);
    string3.length = addressOf(new_);
    Game* constructActualStorage{};
    if (!new_) {
        constructActualStorage = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string3, 28), g_E1AE78);
        at<s32>(&string3, 16) |= 2;
        constructActualStorage = exe::Game_ConstructActualStorage(new_, advance(&string3, 28));
    }
    const s32 value10 = at<u8>(&string3, 16) & 2;
    application->game_14.address = addressOf(constructActualStorage);
    if (value10 != 0) advance(&string3, 28)->destroy();
    application->game_14->field_719D = application->field_1A;
    string3.construct(pointer<char>(kText_scripts_datatables_inputs_lua));
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string3, 50);
    string3.destroy();
    string3.construct(pointer<char>(kText_scripts_datatables_keyboardsetup_lua));
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string3, 50);
    string3.destroy();
    string3.construct(pointer<char>(kText_scripts_datatables_controllerinputnames));
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string3, 50);
    string3.destroy();
    string3.construct(pointer<char>(kText_scripts_datatables_controlpresets_lua));
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &string3, 50);
    string3.destroy();
    advance(&string3, 36)->construct(pointer<char>(kText_scripts_datatables_scoring_lua));
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), advance(&string3, 36), 50);
    advance(&string3, 36)->destroy();
    auto* string4 = g_E1AE78.get();
    if (string4) {
        exe::free(string4);
        g_E1AE78.address = 0;
    }
    exe::Game_BeginStartupSequence(application->game_14);
    application->loaded = 1;
    exe::Settings_ApplyAll(game::exe::var::settingsObject, -1);
    auto* allocate29 = as<FileBlock>(allocate(572u));
    string3.length = addressOf(allocate29);
    if (allocate29) exe::MetricsSystem_Construct(allocate29);
    AllocationStats* allocationStats = pointer<AllocationStats>(at<s32>(&string3, 8));
    if (allocationStats) callVirtual(allocationStats, 1, {1});
    auto* allocate30 = as<FileBlock>(allocate(12u));
    string3.length = addressOf(allocate30);
    if (allocate30) {
        exe::FrameHook_ConstructAndRegister(allocate30);
        allocate30->words = kTable_Application_;
        part<u8>(allocate30->field_4, 0) = 0;
        allocate30->field_8 = 0.0f;
    }
    exe::Trace_MessageStub();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_Application_Initialize), "auto_mixed", "Application_Initialize", GAME_MEMBER(Application_Initialize)},
};
const bool installed = install(rows);
}  // namespace
}
