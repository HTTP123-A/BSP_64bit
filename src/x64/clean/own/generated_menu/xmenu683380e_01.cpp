// xmenu683380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu683380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu683380e {
namespace {
// 684600
bool FrontEndManager_ApplyInterfaceRequest(LogoSequence* self, s32 arg1, s32 arg2) {
    if (g_E19894 != 0 && arg1 != 44) {
        if (arg1 >= 32) return false;
        g_E19894 = 0;
    }
    InterfaceRequest interfaceRequest{};
    exe::InterfaceRequest_Construct(&interfaceRequest, arg2);
    interfaceRequest.field_0 = kTable_FrontEndManager;
    auto* observer_14 = interfaceRequest.observer_14.get();
    auto* object = &self->field_24;
    self->field_20 = arg1;
    auto* observer_142 = object->observer_14.get();
    if (observer_142 != observer_14) {
        if (observer_142) exe::Observer_UnregisterPair(observer_142, object);
        object->observer_14.address = addressOf(observer_14);
        if (observer_14) exe::Observer_RegisterPair(observer_14, object);
    }
    auto* object2 = &self->delays;
    self->entryCount = self->field_20;
    auto* observer_143 = self->field_24.observer_14.get();
    auto* observer_144 = object2->observer_14.get();
    if (observer_144 != observer_143) {
        if (observer_144) exe::Observer_UnregisterPair(observer_144, object2);
        object2->observer_14.address = addressOf(observer_143);
        if (observer_143) exe::Observer_RegisterPair(observer_143, object2);
    }
    exe::TargetObserver_Destruct(&interfaceRequest);
    return true;
}

// 684E10
FrontEndManager* FrontEndManager_ConstructBase(FrontEndManager* self) {
    self->vtable = kText_Ph;
    self->currentInterface = 0;
    Object_14 local{};
    local.frontEndManager_4.address = addressOf(self);
    self->observerWords = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->currentArgument = 0;
    self->observerEnabled = 1;
    self->firstObserver = kTable_FrontEndManager;
    self->requestedInterface = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->requestedArgument = 0;
    self->field_34 = 1;
    self->secondObserver = kTable_FrontEndManager;
    self->active = 0;
    local.frontEndManager_0.address = addressOf(self);
    u32 local2[3]{};
    exe::function_684C40(game::exe::var::data::managerSet, local2, &local);
    return self;
}

// 685070
void LogoSequence_AdvanceOrFinish(LogoSequence* self, s32 extra) {
    const s32 value_44 = self->field_44;
    const u32 value = value_44 != 0 ? u32(self->field_48 - value_44 >> 3) : 0u;
    const u32 value_60 = self->field_60;
    if (value_60 >= value) {
        callVirtual(self, 0, {1});
        exe::Game_OnInitOnce(g_E188A8, extra, 0);
        return;
    }
    self->field_60 = value_60 + 1;
    exe::MoviePlayer_SetCompletion(g_E18D48, kFunction_LogoSequence_OnMovieComplete);
    checked::checkIterator(self->field_44 != 0 && value_60 < u32(s32(u32(self->field_48) - u32(self->field_44)) >> 3));
    exe::MoviePlayer_Play(g_E18D48, s32(u32(self->field_44) + value_60 * 8), 1, 0, 0);
    auto* moviePlayer = g_E18D48.get();
    moviePlayer->visibility = 1;
    moviePlayer->field_5 = 1;
    exe::FrontEndScreen_CommitVisibility(moviePlayer);
    callVirtual(moviePlayer, 6 /* NoOp */);
    u32 local[4]{};
    auto* result = callVirtual<Object_16*>(g_1090AB0.get(), 8, {local});
    self->field_68 = result->field_0;
    self->field_6C = result->field_4;
    self->field_70 = result->field_8;
    self->field_74 = result->field_C;
    checked::checkIndex<4>(advance(self, 80), value_60);
    self->field_78 = at<float>(self->field_54.get(), s32(value_60 * 4));
}

// 686380
void MainMenu_Init(MainMenu* self, s32 extra) {
    struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    struct { FileBlockScope part; u8 rest[24]; } fileBlockScope_{};
    FileBlockScope& fileBlockScope = fileBlockScope_.part;
    exe::FileBlockScope_Construct(&fileBlockScope, exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&stringBuilder), extra, kText_GVMainMenu), 1);
    exe::StringBuilder_Destroy(&stringBuilder);
    auto* string4 = &self->field_40;
    exe::NativeString_Resize(string4, 27, 0);
    auto* characters = string4->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_sound_music_titlescreen_fsb), u32(string4->length));
    String string{};
    string.construct(pointer<char>(kText_def));
    auto* characters2 = string.characters.get();
    String string2{};
    String string3{};
    auto* concat = exe::NativeString_Concat(exe::NativeString_Substring(string4, &string3, 0, string4->length - 4), &string2, &string);
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), concat, 50);
    string2.destroy();
    string3.destroy();
    if (characters2) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), string4, 2);
    auto* string5 = &self->field_48;
    exe::NativeString_Resize(string5, 28, 0);
    auto* characters3 = string5->characters.get();
    if (characters3) std::memcpy(characters3, pointer<void>(kText_sound_music_creditsfinal_fsb), u32(string5->length));
    string.construct(pointer<char>(kText_def));
    auto* characters4 = string.characters.get();
    auto* concat2 = exe::NativeString_Concat(exe::NativeString_Substring(string5, &string2, 0, string5->length - 4), &string3, &string);
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), concat2, 50);
    string3.destroy();
    string2.destroy();
    if (characters4) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters4, value2, 1);
    }
    exe::FileStore_CacheFromVFS(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), string5, 2);
    string.construct(pointer<char>(kText_globals));
    exe::Localization_RegisterTableName(g_F8BC4C, &string);
    string.destroy();
    exe::MainMenu_RegisterLocalisationTables();
    exe::Localization_ReloadTables(g_F8BC4C, 1, 0);
    g_E198AC.address = addressOf(self);
    if (g_E188A8->field_1EE1 != 0) {
        g_E198B0 = 0;
        g_E08874 = 1;
    }
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.4f)));
    auto* allocate2 = as<MainMenuScreen>(allocate(1400u));
    Object_26* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MainMenuScreen_Construct(allocate2);
    }
    self->field_58.address = addressOf(construct);
    callVirtual(construct, 4);
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.45f)));
    auto* allocate3 = as<MissionTreeScreen>(allocate(52u));
    Object_28* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MissionTreeScreen_Construct(allocate3);
    }
    self->missions.address = addressOf(construct2);
    callVirtual(construct2, 4);
    exe::LoadingScreen_ReportProgress(0.5f);
    auto* allocate4 = as<RewardsScreen>(allocate(608u));
    Object_30* construct3{};
    if (!allocate4) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::RewardsScreen_Construct(allocate4);
    }
    self->field_60.address = addressOf(construct3);
    callVirtual(construct3, 4);
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.55f)));
    auto* allocate5 = as<BriefingScreen>(allocate(312u));
    Object_32* construct4{};
    if (!allocate5) {
        construct4 = nullptr;
    }
    else {
        construct4 = exe::BriefingScreen_Construct(allocate5);
    }
    self->field_64.address = addressOf(construct4);
    callVirtual(construct4, 4);
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.8f)));
    auto* allocate6 = as<CreditsScreen>(allocate(92u));
    Object_34* construct5{};
    if (!allocate6) {
        construct5 = nullptr;
    }
    else {
        construct5 = exe::CreditsScreen_Construct(allocate6);
    }
    self->field_68.address = addressOf(construct5);
    callVirtual(construct5, 4);
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.94f)));
    self->field_6C.address = 0;
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.96f)));
    auto* allocate8 = as<TacticalLibraryScreen>(allocate(1488u));
    Object_38* construct7{};
    if (!allocate8) {
        construct7 = nullptr;
    }
    else {
        construct7 = exe::TacticalLibraryScreen_Construct(allocate8);
    }
    self->field_70.address = addressOf(construct7);
    callVirtual(construct7, 4);
    exe::LoadingScreen_ReportProgress(1.0f);
    const s32 value3 = g_E198B0 != 1 ? 1 : 4;
    exe::FrontEndManager_ApplyInterfaceRequest(self, value3, 0);
    callVirtual(self, 2 /* Activate */);
    exe::GuiManager_SetEnabled(exe::GuiManager_GetOrCreate(0), 1);
    exe::FileBlock_Destroy(&fileBlockScope);
}

// ---- functions whose arguments come in registers
void enter_685070(Cpu& c) { enterPrivate(c, 0, [&] { return LogoSequence_AdvanceOrFinish(incoming<LogoSequence*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_686380(Cpu& c) { enterPrivate(c, 0, [&] { return MainMenu_Init(incoming<MainMenu*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FrontEndManager_ApplyInterfaceRequest), "auto_menu", "FrontEndManager_ApplyInterfaceRequest", GAME_MEMBER(FrontEndManager_ApplyInterfaceRequest)},
    {EXE_ROW(fn::menu::managerBase), "auto_menu", "FrontEndManager_ConstructBase", GAME_MEMBER(FrontEndManager_ConstructBase)},
    {s32(game::exe::fn::logoSequence::advanceOrFinish), "auto_menu", "LogoSequence_AdvanceOrFinish", enter_685070},
    {s32(game::exe::fn::hud::BSP_MainMenu_Init), "auto_menu", "MainMenu_Init", enter_686380},
};
extern "C" const x32::Fn k3a_00684600 = GAME_MEMBER(FrontEndManager_ApplyInterfaceRequest); extern "C" void k3_00684600(x32::Cpu& c) { k3a_00684600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00684E10 = GAME_MEMBER(FrontEndManager_ConstructBase); extern "C" void k3_00684E10(x32::Cpu& c) { k3a_00684E10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00685070 = &::game::xmenu683380e::enter_685070; extern "C" void k3_00685070(x32::Cpu& c) { k3a_00685070(c); }   // K3 direct target (batch 6: adapter of this module)
