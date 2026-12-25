// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h8d5b50_calls.h"

namespace game::h8d5b50 {
namespace {
// 8D5B50
// to polish: 26 places without a name, long
void Settings_ApplyAll(Settings* self) {
    exe::Settings_ApplyAudio(self);
    exe::Renderer_SetTextureDetailBiasWord(g_F8D394, 2 - self->field_68);
    callVirtual(g_F8D394.get(), 60, {self->gamma});
    const s32 swapsSticks = self->swapsSticks;
    exe::function_4B46E0(g_E188A8, swapsSticks, self->invertsCamera, self->invertsPlane, self->swapsMapSticks);
    exe::Game_ApplyCameraDisplaySettings(g_E188A8);
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    if (!g_F8A304) {
        auto* xenonSystemManager = g_F8ABE8.get();
        if (xenonSystemManager && exe::XenonSystemManager_HasSelectedUser(xenonSystemManager)) {
            auto* allocate2 = as<DownloadManager>(allocate(2116u));
            at<s32>(&string, 8) = addressOf(allocate2);
            if (allocate2) exe::DownloadManager_Construct(allocate2);
        }
    }
    auto* game2 = g_E188A8.get();
    if (game2) {
        if (game2->camera) {
            const s32 value_54 = self->field_54;
            auto* camera = game2->camera.get();
            at<float>(&string, 24) = 0.5f;
            at<float>(&string, 28) = 0.7f;
            at<float>(&string, 32) = 1.0f;
            camera->field_4C = at<float>(&string, value_54 * 4 + 24);
            game2 = g_E188A8.get();
        }
        if (game2->sea) {
            const s32 value_6C = self->field_6C;
            game2->sea->field_A8->field_F8 = u8(value_6C);
        }
    }
    auto* result = exe::function_4C1710(0);
    result->field_14 = self->hasSubtitles;
    const s32 groups = self->groups;
    auto* object_10 = g_F88974.get();
    s32 value{};
    if (at<s32>(object_10, groups * 32 + 24) == 0) {
        value = game::exe::var::strings::empty;
    }
    else {
        value = at<s32>(object_10, groups * 32 + 28);
        if (value == 0) value = game::exe::var::mission::emptyLanguageText;
    }
    exe::NativeString_Assign(&string, value);
    advance(&string, 8)->construct(pointer<char>(kText_Fonts));
    exe::FontRegistry_ReloadPaths(exe::FontSystem_GetRegistry(advance(&string, 8)), advance(&string, 8), &string);
    advance(&string, 8)->destroy();
    string.destroy();
    s32 value2 = at<s32>(g_F88974, self->groups * 32 + 4);
    if (value2 == 0) value2 = game::exe::var::mission::emptyLanguageText;
    exe::NativeString_Assign(advance(&string, 8), value2);
    exe::Localization_SetLanguage(g_F8BC4C, advance(&string, 8));
    advance(&string, 8)->destroy();
    const bool yes = g_E188A8->field_634 == 0 && self->hasNoRumble == 0;
    exe::GamepadForce_SetEnabled(yes);
    auto* downloadManager = g_F8A304.get();
    if (downloadManager) {
        if (downloadManager->field_1C != 0) {
            callVirtual(downloadManager, 9 /* RefreshLicenses */);
            void* p = &self->downloadedContent;
            exe::DownloadManager_FilterKnownNames(g_F8A304, p);
            callVirtual(g_F8A304.get(), 5 /* DisableOnly */, {p});
            callVirtual(g_F8A304.get(), 8 /* ScanContentFolder */);
        }
        exe::NativeString_Assign(advance(&string, 8), kText_globals);
        exe::Localization_RegisterTableName(g_F8BC4C, advance(&string, 8));
        advance(&string, 8)->destroy();
        exe::Localization_ReloadTables(g_F8BC4C, 1, 1);
    }
    u32 global_F88A48 = g_F88A48;
    if (!(global_F88A48 & 1)) {
        const s32 hasMotionBlur = self->hasMotionBlur;
        global_F88A48 |= 1;
        g_F88A48 = global_F88A48;
        g_F88A44 = u8(hasMotionBlur);
    }
    part<u8>(string.length, 0) = 0;
    if (!(global_F88A48 & 2)) {
        const s32 value_70 = self->field_70;
        global_F88A48 |= 2;
        g_F88A48 = global_F88A48;
        g_F88A40 = value_70;
    }
    if (!(global_F88A48 & 4)) {
        const s32 hasReflection = self->hasReflection;
        g_F88A48 = global_F88A48 | 4;
        g_F88A3D = u8(hasReflection);
    }
    if (g_E188A8->effects) {
        exe::NativeString_Assign(advance(&string, 16), kText_FoliageGroup);
        auto* nodeByName = exe::Scene_FindNodeByName(g_E188A8->effects, advance(&string, 16), 0);
        advance(&string, 16)->destroy();
        if (nodeByName) {
            const float x = self->field_86 == 0 ? 0.0f : 1.0f;
            at<float>(&string, 8) = x;
            exe::SceneNode_SetVisibilityFactor(nodeByName, at<s32>(&string, 8), 1);
        }
        auto* game3 = g_E188A8.get();
        if (game3->atmosphere_19E8) {
            const s32 value_74 = self->field_74;
            exe::CloudManager_SetEnabled(exe::Atmosphere_GetCloudManager(game3->atmosphere_19E8), value_74);
            game3 = g_E188A8.get();
        }
        if (game3->sea) {
            game3->sea->field_A8->field_F8 = self->field_6C;
            const s32 value_702 = self->field_70;
            if (g_F88A40 != value_702) {
                callVirtual(g_E188A8->sea->field_A8.get(), 4, {value_702});
                const s32 value_703 = self->field_70;
                part<u8>(string.length, 0) = 1;
                g_F88A40 = value_703;
            }
        }
        const s32 hasReflection2 = self->hasReflection;
        if (g_F88A3D != u8(hasReflection2)) {
            callVirtual(g_F8BBF0.get(), 2, {hasReflection2});
            const s32 hasReflection3 = self->hasReflection;
            part<u8>(string.length, 0) = 1;
            g_F88A3D = u8(hasReflection3);
        }
        const s32 hasMotionBlur2 = self->hasMotionBlur;
        if (g_F88A44 != u8(hasMotionBlur2)) {
            part<u8>(string.length, 0) = 1;
            g_F88A44 = u8(hasMotionBlur2);
        }
    }
    exe::RenderService_SetMotionBlurAndSamples(g_F8D39C, self->hasMotionBlur, self->field_58);
    auto* result2 = callVirtual<Object_14*>(g_F8D394.get(), 32, {advance(&string, 24)});
    if (result2->field_0 != self->fastSpecial || result2->field_4 != self->field_18) exe::RenderResources_ReleaseMembers(g_F8D39C);
    const s32 value_1E = self->field_1E;
    const s32 value_18 = self->field_18;
    const s32 fastSpecial = self->fastSpecial;
    exe::D3D9Renderer_ChangePresentationMode(g_F8D394, fastSpecial, value_18, value_1E, self->field_58, self->field_60, string.length);
    callVirtual(g_109CF04.get(), 3, {self->field_1E, self->fastSpecial, self->field_18});
    if (g_E198C4 == 0) exe::function_A4D46A(&g_F8D394->field_1A28);
    exe::RenderResources_InitializeMembers_PartialEntry(g_F8D39C, self->field_8C, self->hasMotionBlur, self->field_58);
    if (g_E198C4 == 0) exe::GuiManager_RelayoutAllPagesWideScreen(exe::GuiManager_GetOrCreate(0));
    exe::RenderService_SetFilmEffect(g_F8D39C, self->oldFilmEffect);
    const s32 userGeographyRegion = exe::Win32_GetUserGeographyRegion();
    s32 value3{};
    if (userGeographyRegion == 0) {
        value3 = 0;
    }
    else {
        value3 = s32(std::strlen(as<char>(pointer<void>(userGeographyRegion))));
    }
    exe::NativeString_Resize(&g_108FF24, value3, 0);
    auto* characters = g_108FF24.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(userGeographyRegion), u32(g_108FF24.length));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::applySettings), "auto_mixed", "Settings_ApplyAll", GAME_MEMBER(Settings_ApplyAll)},
};
const bool installed = install(rows);
}  // namespace
}
