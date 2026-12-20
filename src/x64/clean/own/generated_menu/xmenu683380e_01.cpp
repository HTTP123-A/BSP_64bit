// xmenu683380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu683380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu683380e {
namespace {
// 683380
void GuiScroller_AttachScrollBar(GuiScroller* self, GuiWidget* frame, float length2, Object_4* topArrow, Object_5* bottomArrow) {
    self->guiWidget_28.address = addressOf(frame);
    self->field_30 = length2;
    self->field_2C = length2;
    Object_2 local{};
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(frame, &local);
    self->field_34.field_0 = resolvedPosition->x;
    self->field_34.field_4 = resolvedPosition->y;
    self->field_34.field_8 = resolvedPosition->z;
    auto* size = exe::GuiWidget_GetSize(frame);
    const float x_4 = size->field_4;
    self->field_34.field_10 = x_4;
    at<float>(&self->field_34, 12) = x_4;
    self->field_4.address = addressOf(topArrow);
    self->field_8.address = addressOf(bottomArrow);
}

// 6833F0
void GuiScroller_RecaptureBasePositions(GuiScroller* self) {
    auto* guiWidget_0 = self->guiWidget_0.get();
    Object_2 local{};
    if (guiWidget_0) {
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget_0, &local);
        self->field_10 = resolvedPosition->x;
        self->field_14 = resolvedPosition->y;
        self->field_18 = resolvedPosition->z;
    }
    auto* guiWidget_28 = self->guiWidget_28.get();
    if (guiWidget_28) {
        auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(guiWidget_28, &local);
        self->field_34.field_0 = resolvedPosition2->x;
        self->field_34.field_4 = resolvedPosition2->y;
        self->field_34.field_8 = resolvedPosition2->z;
    }
}

// 6834A0
// to polish: 5 places without a name
void GuiScroller_SetScrollRange(GuiScroller* self, s32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    float local22 = local2;
    auto* guiWidget_28 = self->guiWidget_28.get();
    self->field_C = local22;
    self->field_5A = 0;
    Object_7 local{};
    if (guiWidget_28) {
        float p2{};
        if (0.0f >= local22) {
            self->field_2C = 0.0f;
            p2 = at<float>(&self->field_34, 12) + self->field_30;
        }
        else {
            local.field_0 = self->field_30;
            const float x_0 = local.field_0;
            const float local23 = local2;
            if (local23 >= x_0) {
                local22 = local.field_0;
                p2 = at<float>(&self->field_34, 12);
            }
            else {
                auto* p = as<float>(advance(&self->field_34, 12));
                local2 = x_0 + at<float>(&self->field_34, 12) - local23;
                if (local2 > *p) p = &local2;
                p2 = *p;
            }
            self->field_5A = 1;
            self->field_2C = local22;
        }
        self->field_34.field_10 = p2;
        exe::GuiWidget_SetResolvedPosition(guiWidget_28, &self->field_34);
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_28);
        auto* guiWidget_282 = self->guiWidget_28.get();
        local.field_0 = size->field_0;
        local.field_4 = self->field_34.field_10;
        callVirtual(guiWidget_282, 22 /* SetSize */, {&local});
        if (self->field_5B != 0) {
            const float x = self->field_5A == 0 ? 0.2f : 1.0f;
            auto* guiWidget_283 = self->guiWidget_28.get();
            local2 = x;
            callVirtual(guiWidget_283, 19 /* SetAlpha */, {local2});
            auto* child_4 = self->field_4.get();
            if (child_4) {
                const float x2 = self->field_5A == 0 ? 0.25f : 1.0f;
                local2 = x2;
                callVirtual(child_4, 19, {local2});
            }
            auto* child_8 = self->field_8.get();
            if (child_8) {
                const float x3 = self->field_5A == 0 ? 0.25f : 1.0f;
                local2 = x3;
                callVirtual(child_8, 19, {local2});
            }
        }
    }
}

// 683610
GuiScroller* GuiScroller_Construct(GuiScroller* self) {
    self->guiWidget_0.address = 0;
    self->field_C = 0.0f;
    self->field_10 = 0.0f;
    self->field_14 = 0.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = 0;
    self->field_24 = 0.0f;
    self->guiWidget_28.address = 0;
    self->field_2C = 0.0f;
    self->field_34.field_0 = 0.0f;
    self->field_34.field_4 = 0.0f;
    self->field_34.field_8 = 0.0f;
    self->dragging = 0;
    self->field_54 = 0.0f;
    self->field_58 = 0;
    at<float>(&self->field_34, 12) = 0.0f;
    self->field_30 = 0.0f;
    self->field_34.field_10 = 0.0f;
    self->field_59 = 1;
    self->field_5A = 0;
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_5B = 1;
    return self;
}

// 683680
void GuiScroller_ScrollTowardStart(GuiScroller* self, float delta) {
    if (!(self->field_C > 0.0f)) return;
    const float x = delta + self->field_1C;
    self->field_1C = x;
    if (x > 0.0f) self->field_1C = 0.0f;
    auto* guiWidget_0 = self->guiWidget_0.get();
    if (guiWidget_0) {
        Object_2 local{};
        local.field_10 = self->field_1C;
        local.field_0 = self->field_10 + 0.0f;
        local.field_4 = self->field_14 + local.field_10;
        local.field_8 = 0.0f + self->field_18;
        exe::GuiWidget_SetResolvedPosition(guiWidget_0, &local);
    }
    exe::GuiScroller_SyncThumbPosition(self);
}

// 683700
void GuiScroller_ScrollTowardEnd(GuiScroller* self, float delta) {
    const float x_C = self->field_C;
    if (!(x_C > 0.0f)) return;
    const float x = self->field_1C - delta;
    self->field_1C = x;
    const float x2 = -x_C;
    if (x2 > x) self->field_1C = x2;
    auto* guiWidget_0 = self->guiWidget_0.get();
    if (guiWidget_0) {
        Object_2 local{};
        local.field_10 = self->field_1C;
        local.field_0 = self->field_10 + 0.0f;
        local.field_4 = self->field_14 + local.field_10;
        local.field_8 = 0.0f + self->field_18;
        exe::GuiWidget_SetResolvedPosition(guiWidget_0, &local);
    }
    exe::GuiScroller_SyncThumbPosition(self);
}

// 683790
void GuiScroller_AttachContent(GuiScroller* self, GuiWidget* guiWidget) {
    Object_2 local{};
    if (guiWidget) {
        self->guiWidget_0.address = addressOf(guiWidget);
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget, &local);
        self->field_10 = resolvedPosition->x;
        self->field_14 = resolvedPosition->y;
        self->field_18 = resolvedPosition->z;
    }
    auto* guiWidget_0 = self->guiWidget_0.get();
    self->field_1C = 0.0f;
    self->field_20 = 0;
    self->field_24 = 0.0f;
    self->dragging = 0;
    self->field_58 = 0;
    self->field_54 = 0.0f;
    if (guiWidget_0) {
        local.field_0 = self->field_10 + 0.0f;
        local.field_4 = self->field_14 + 0.0f;
        local.field_8 = 0.0f + self->field_18;
        exe::GuiWidget_SetResolvedPosition(guiWidget_0, &local);
    }
    exe::GuiScroller_SyncThumbPosition(self);
}

// 683A40
void GuiScroller_BeginThumbDrag(GuiScroller* self) {
    self->field_20 = 0;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    const float x_60 = orCreate->field_60;
    self->field_4C = orCreate->pointer;
    self->field_50 = x_60;
    Object_2 local{};
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_28, &local);
    const float x = resolvedPosition->y - self->field_34.field_4;
    self->dragging = 1;
    self->field_54 = x;
}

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
    auto* allocate7 = as<LeaderboardsScreen>(allocate(364u));
    Object_36* construct6{};
    if (!allocate7) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::LeaderboardsScreen_Construct(allocate7);
    }
    self->field_6C.address = addressOf(construct6);
    callVirtual(construct6, 4);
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
    {EXE_ROW(fn::hud::BSP_GuiScroller_AttachScrollBar), "auto_menu", "GuiScroller_AttachScrollBar", GAME_MEMBER(GuiScroller_AttachScrollBar)},
    {EXE_ROW(fn::screen::recaptureScroller), "auto_menu", "GuiScroller_RecaptureBasePositions", GAME_MEMBER(GuiScroller_RecaptureBasePositions)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_SetScrollRange), "auto_menu", "GuiScroller_SetScrollRange", GAME_MEMBER(GuiScroller_SetScrollRange)},
    {EXE_ROW(fn::menu::constructScroller), "auto_menu", "GuiScroller_Construct", GAME_MEMBER(GuiScroller_Construct)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_ScrollTowardStart), "auto_menu", "GuiScroller_ScrollTowardStart", GAME_MEMBER(GuiScroller_ScrollTowardStart)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_ScrollTowardEnd), "auto_menu", "GuiScroller_ScrollTowardEnd", GAME_MEMBER(GuiScroller_ScrollTowardEnd)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_AttachContent), "auto_menu", "GuiScroller_AttachContent", GAME_MEMBER(GuiScroller_AttachContent)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_BeginThumbDrag), "auto_menu", "GuiScroller_BeginThumbDrag", GAME_MEMBER(GuiScroller_BeginThumbDrag)},
    {EXE_ROW(fn::other::BSP_FrontEndManager_ApplyInterfaceRequest), "auto_menu", "FrontEndManager_ApplyInterfaceRequest", GAME_MEMBER(FrontEndManager_ApplyInterfaceRequest)},
    {EXE_ROW(fn::menu::managerBase), "auto_menu", "FrontEndManager_ConstructBase", GAME_MEMBER(FrontEndManager_ConstructBase)},
    {s32(game::exe::fn::logoSequence::advanceOrFinish), "auto_menu", "LogoSequence_AdvanceOrFinish", enter_685070},
    {s32(game::exe::fn::hud::BSP_MainMenu_Init), "auto_menu", "MainMenu_Init", enter_686380},
};
extern "C" const x32::Fn k3a_00683380 = GAME_MEMBER(GuiScroller_AttachScrollBar); extern "C" void k3_00683380(x32::Cpu& c) { k3a_00683380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006833F0 = GAME_MEMBER(GuiScroller_RecaptureBasePositions); extern "C" void k3_006833F0(x32::Cpu& c) { k3a_006833F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006834A0 = GAME_MEMBER(GuiScroller_SetScrollRange); extern "C" void k3_006834A0(x32::Cpu& c) { k3a_006834A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683680 = GAME_MEMBER(GuiScroller_ScrollTowardStart); extern "C" void k3_00683680(x32::Cpu& c) { k3a_00683680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683700 = GAME_MEMBER(GuiScroller_ScrollTowardEnd); extern "C" void k3_00683700(x32::Cpu& c) { k3a_00683700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683790 = GAME_MEMBER(GuiScroller_AttachContent); extern "C" void k3_00683790(x32::Cpu& c) { k3a_00683790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683A40 = GAME_MEMBER(GuiScroller_BeginThumbDrag); extern "C" void k3_00683A40(x32::Cpu& c) { k3a_00683A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00684600 = GAME_MEMBER(FrontEndManager_ApplyInterfaceRequest); extern "C" void k3_00684600(x32::Cpu& c) { k3a_00684600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00684E10 = GAME_MEMBER(FrontEndManager_ConstructBase); extern "C" void k3_00684E10(x32::Cpu& c) { k3a_00684E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683610 = GAME_MEMBER(GuiScroller_Construct); extern "C" void k3_00683610(x32::Cpu& c) { k3a_00683610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00685070 = &::game::xmenu683380e::enter_685070; extern "C" void k3_00685070(x32::Cpu& c) { k3a_00685070(c); }   // K3 direct target (batch 6: adapter of this module)
