// xsave8d64a0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave8d64a0y_calls.h"
#include "own/mission/stored_size.h"
#include "own/mission/settings_choices.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave8d64a0y {
namespace {
// 8D64A0
void Settings_WriteToStore(Settings* self, Object_2* object) {
    exe::Settings_WriteOptionsText(self, self);
    callVirtual(object, 1, {0, kText_Options});
    TaggedValue taggedValue{};
    part<u8>(taggedValue.value, 0) = self->field_8;
    Object_5 local2{};
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_imperial, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->hasSubtitles;
    local2.field_0 = 3;
    local2.field_4 = 0;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_subtitle, taggedValue.tag, taggedValue.value});
    }
    taggedValue.value = self->hints;
    local2.field_0 = 1;
    taggedValue.tag = 1;
    at<s32>(&local2, 4) = 2;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) callVirtual(object, 3, {0, kText_hints, taggedValue.tag, taggedValue.value});
    part<u8>(taggedValue.value, 0) = self->field_10;
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_cameraShake, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->showsTargetIndicator;
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_TargetIndicator, taggedValue.tag, taggedValue.value});
    }
    callVirtual(object, 3, {0, kText_masterVolume, 2, self->masterVolume});
    callVirtual(object, 3, {0, kText_musicVol, 2, self->musicVolume});
    callVirtual(object, 3, {0, kText_sfxVol, 2, self->effectsVolume});
    callVirtual(object, 3, {0, kText_speechVol, 2, self->speechVolume});
    callVirtual(object, 3, {0, kText_rumbleOff, 3, self->hasNoRumble});
    part<u8>(taggedValue.value, 0) = self->swapsSticks;
    local2.field_0 = 3;
    local2.field_4 = 0;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_swapSticks, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->invertsCamera;
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_invertCameraY, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->invertsPlane;
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_invertPlaneY, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->swapsMapSticks;
    local2.field_4 = 0;
    local2.field_0 = 3;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_swapMapSticks, taggedValue.tag, taggedValue.value});
    }
    auto* singleton = exe::InputSettings_GetSingleton(0);
    callVirtual(object, 1, {0, kText_keyboardSetup});
    exe::InputSettings_WriteKeyboardArchive(singleton, object);
    callVirtual(object, 2);
    const s32 hasReportedHardware = self->hasReportedHardware;
    local2.field_0 = 3;
    local2.field_4 = 0;
    taggedValue.tag = 3;
    part<u8>(taggedValue.value, 0) = u8(hasReportedHardware);
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_HardwareReported, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->hasWaterDrops;
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_waterDrops, taggedValue.tag, taggedValue.value});
    }
    taggedValue.value = self->oldFilmEffect;
    local2.field_0 = 1;
    at<s32>(&local2, 4) = 1;
    taggedValue.tag = 1;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_oldFilmEffect, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->hasMotionBlur;
    local2.field_0 = 3;
    local2.field_4 = 1;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_MotionBlur, taggedValue.tag, taggedValue.value});
    }
    callVirtual(object, 3, {0, kText_gamma, 2, self->gamma});
    callVirtual(object, 3, {0, kText_markerAlpha, 2, self->markerAlpha});
    callVirtual(object, 3, {0, kText_XboxCompatibilityMode, 3, self->isXboxCompatible});
    callVirtual(object, 3, {0, kText_ShowSafeArea, 3, self->showsSafeArea});
    callVirtual(object, 3, {0, kText_CockpitMode, 3, self->hasCockpit});
    Object_3 local{};
    local.field_0 = 0;
    s32 value_B8 = self->field_B8;
    if (value_B8 == 0) value_B8 = game::exe::var::mission::emptyLanguageText;
    local.field_4 = value_B8;
    callVirtual(object, 3, {0, kText_ClanText, local.field_0, local.field_4});
    callVirtual(object, 1, {0, kText_DownloadedContent});
    for (s32 i = 0; i < self->field_9C; ++i) {
        Object_7* object2 = pointer<Object_7>(self->downloadedContent + i * 8);
        local.field_0 = 0;
        s32 value_4 = object2->field_4;
        if (value_4 == 0) value_4 = game::exe::var::mission::emptyLanguageText;
        local.field_4 = value_4;
        callVirtual(object, 3, {1, i, local.field_0, local.field_4});
    }
    callVirtual(object, 2);
    callVirtual(object, 2);
}

// 8D8190
// to polish: 9 places without a name, long
void GameSettings_Load(GameSettings* self, MemoryStream* antialiasIndex) {
    exe::GameSettings_BuildLanguageTable();
    exe::NativeIntPairVector_Assign(game::exe::var::mission::screenSizes, exe::D3D9Renderer_GetResolutionVector(g_F8D394));
    self->settings_88.address = addressOf(exe::D3D9Renderer_GetSettingsShaderCeiling(g_F8D394));
    struct { Object_10 part; u8 rest[44]; } local_{};   // 44: the exe's SceneTokenizer at field_2C is 0x838 bytes (8D9F20 writes +0x830, +0x834; allocate(2104) of 8F5670), memguard ASan 24.12
    Object_10& local = local_.part;
    exe::Settings_BuildOptionsPath(&local.field_14);
    s32 value_18 = local.field_18;
    if (value_18 == 0) value_18 = game::exe::var::mission::emptyLanguageText;
    auto* fopen = exe::fopen(value_18, kText_rt);
    s32 local2[256]{};
    if (!fopen) {
        self->field_1E = 1;
        const s32 result = call<s32>(imported(kImport_GetDesktopWindow), 0);
        call(imported(kImport_GetWindowRect), 0, {result, &local.field_1C});
        MemoryStream* memoryStream = pointer<MemoryStream>(local.field_28 - local.field_20);
        Settings* settings = pointer<Settings>(local.field_24 - local.field_1C);
        self->antialias.address = addressOf(settings);
        self->antialiasIndex.address = addressOf(memoryStream);
        exe::function_4254B0(settings, kText_Destop_size_d_d, settings, memoryStream);
        const s32 global_F88960 = g_F88960;
        if (global_F88960 > 0) {
            fopen = self->antialias.get();
            auto* object_13 = g_F8895C.get();
            s32 value = 0;
            bool leave = false;
            for (;;) {
                if (addressOf(fopen) == u32(at<s32>(object_13, value * 8))) {
                    antialiasIndex = self->antialiasIndex.get();
                    if (addressOf(antialiasIndex) == u32(at<s32>(object_13, value * 8 + 4))) break;
                }
                ++value;
                if (value >= global_F88960) {
                    leave = true;
                    break;
                }
            }
            if (!leave) self->field_78 = value;
        }
        if (call<s32>(imported(kImport_RegOpenKeyExA), 0, {-0x7FFFFFFE, kText_SOFTWARE_Eidos_Battlestations_Pacific, 0, 0x20019, &local.field_8}) == 0) {
            local.field_C.address = addressOf(pointer<Settings>(0x400));
            if (call<s32>(imported(kImport_RegQueryValueExA), 0, {local.field_8, kText_language, 0, advance(&local.field_3, 1), local2, &local.field_C}) == 0 && at<s32>(&local.field_3, 1) == 4) {
                const s32 value2 = *local2 - 1031;
                s32 value3{};
                switch (value2) {
                case 0: {
                    value3 = kText_german;
                    break;
                }
                case 3: {
                    value3 = kText_spanish;
                    break;
                }
                case 5: {
                    value3 = kText_french;
                    break;
                }
                case 9: {
                    value3 = kText_italian;
                    break;
                }
                default: {
                    value3 = kText_english;
                    break;
                }
                }
                exe::GameSettings_SelectLanguageByName(self, antialiasIndex, value3);
            }
            call(imported(kImport_RegCloseKey), 0, {local.field_8});
        }
        exe::Settings_WriteOptionsText(self, fopen);
    }
    else {
        exe::function_BFB72B(fopen, 0, 2);
        const s32 result2 = exe::function_BFB636(fopen);
        exe::function_BFB72B(fopen, 0, 0);
        auto* allocate2 = as<MemoryBacking>(allocate(16u));
        at<s32>(&local.field_3, 1) = addressOf(allocate2);
        if (!allocate2) {
            antialiasIndex = nullptr;
        }
        else {
            antialiasIndex = exe::MemoryBacking_Construct(allocate2, result2);
        }
        const s32 unmatched = exe::unmatched(antialiasIndex->imports, 1, result2, fopen);
        if (antialiasIndex) antialiasIndex->field_C = unmatched;
        exe::function_BF8081(fopen);
        auto* fromBacking = exe::MemoryStream_CreateFromBacking(antialiasIndex);
        exe::SceneTokenizer_ConstructFromStream(&local.field_2C, fromBacking, 0);
        Object_12* object{};
        ::mission::FitSize storedSize{};                                    // menu 25.12: the Resolution as it stands in options.txt
        for (;;) {
            exe::SceneTokenizer_PeekToken(&local.field_2C);
            if (local.field_836 != 0) break;
            auto* object2 = &local.field_31;
            for (;;) {
                object = advance(object2, 1);
                if (object2->field_0 == 0) break;
                object2 = object;
            }
            const s32 value4 = u8(s32(std::strlen(as<char>(&local.field_31))));
            if (object == &local.field_32 && local.field_30 == u8(value4)) break;
            if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&local.field_2C), kText_Language) == 0) {
                exe::SceneTokenizer_ConsumeToken(&local.field_2C);
                exe::GameSettings_SelectLanguageByName(self, antialiasIndex, exe::SceneTokenizer_ReadNonemptyString(&local.field_2C, &local.field_3));
            }
            else if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&local.field_2C), kText_Fullscreen) == 0) {
                exe::SceneTokenizer_ConsumeToken(&local.field_2C);
                self->field_1E = exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3) != nullptr;
            }
            else if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&local.field_2C), kText_HiResShadow) == 0) {
                exe::SceneTokenizer_ConsumeToken(&local.field_2C);
                self->field_1D = exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3) != nullptr;
            }
            else if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&local.field_2C), kText_NoLOD) == 0) {
                exe::SceneTokenizer_ConsumeToken(&local.field_2C);
                self->textureDetail = exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3) != nullptr;
            }
            else if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&local.field_2C), kText_Resolution) == 0) {
                exe::SceneTokenizer_ConsumeToken(&local.field_2C);
                self->antialias.address = addressOf(exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3));
                auto* int_ = exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3);
                local.field_C.address = self->antialias.address;
                self->antialiasIndex.address = addressOf(int_);
                local.settings_10.address = addressOf(int_);
                storedSize = {s32(local.field_C.address), s32(addressOf(int_))};
                if (exe::IntPairVector_FindFirst(game::exe::var::mission::screenSizes, &local.field_C) == -1) {
                    self->antialias.address = addressOf(pointer<Settings>(0x280));
                    self->antialiasIndex.address = addressOf(pointer<MemoryStream>(0x1E0));
                }
                if (g_F88960 > 0) {
                    auto* object_132 = g_F8895C.get();
                    s32 value5 = 0;
                    do {
                        if (addressOf(self->antialias.get()) == u32(at<s32>(object_132, value5 * 8)) && addressOf(self->antialiasIndex.get()) == u32(at<s32>(object_132, value5 * 8 + 4))) {
                            self->field_78 = value5;
                            object_132 = g_F8895C.get();
                        }
                        ++value5;
                    } while (value5 < g_F88960);
                }
            }
            else if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_VSync)) {
                if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_ShaderModel)) {
                    if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_Antialias)) {
                        if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_Clouds)) {
                            if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_Foliage)) {
                                if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_Shadow)) {
                                    if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_Reflection)) {
                                        if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_TextureDetail)) {
                                            if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_ObjectDetail)) {
                                                if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_SoundEnabled)) {
                                                    if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_Firewall)) {
                                                        if (!exe::SceneTokenizer_MatchAndConsumeKeyword(&local.field_2C, kText_HardwareReported)) {
                                                            auto* peekToken = exe::SceneTokenizer_PeekToken(&local.field_2C);
                                                            exe::function_4254B0_2(peekToken, kText_Options_unknown_token_s, peekToken);
                                                            exe::SceneTokenizer_ConsumeToken(&local.field_2C);
                                                        }
                                                        else {
                                                            exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3);
                                                        }
                                                    }
                                                    else {
                                                        self->field_94 = exe::SceneTokenizer_ReadBool(&local.field_2C, &local.field_3);
                                                    }
                                                }
                                                else {
                                                    exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3);
                                                }
                                            }
                                            else {
                                                self->settings_54.address = addressOf(exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3));
                                            }
                                        }
                                        else {
                                            self->settings_68.address = addressOf(exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3));
                                        }
                                    }
                                    else {
                                        self->field_6C = exe::SceneTokenizer_ReadBool(&local.field_2C, &local.field_3);
                                    }
                                }
                                else {
                                    const bool bool_ = exe::SceneTokenizer_ReadBool(&local.field_2C, &local.field_3);
                                    self->field_84 = bool_;
                                    self->field_85 = bool_;
                                }
                            }
                            else {
                                self->field_86 = exe::SceneTokenizer_ReadBool(&local.field_2C, &local.field_3);
                            }
                        }
                        else {
                            self->field_74 = exe::SceneTokenizer_ReadBool(&local.field_2C, &local.field_3);
                        }
                    }
                    else {
                        self->field_5C = 0;
                        self->settings_58.address = addressOf(exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3));
                    }
                }
                else {
                    self->settings_88.address = addressOf(exe::SceneTokenizer_ReadInt(&local.field_2C, &local.field_3));
                }
            }
            else {
                self->field_60 = exe::SceneTokenizer_ReadBool(&local.field_2C, &local.field_3);
            }
        }
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {&antialiasIndex->retainedMemory}) == 0) {
            callVirtual(antialiasIndex, 0 /* InvokeDeletingDestructor */);
        }
        if (fromBacking && call<s32>(u32(global_CE2220), 0, {advance(fromBacking, 4)}) == 0) callVirtual(fromBacking, 0);
        exe::SceneTokenizer_Destroy(&local.field_2C);
        ::mission::fitScreen(addressOf(self), g_F8895C.address, g_F88960, storedSize, [&] {   // menu 25.12: a size the monitor does not have was 640 x 480
            s32 desktop[4]{};
            call(imported(kImport_GetWindowRect), 0, {call<s32>(imported(kImport_GetDesktopWindow), 0), &desktop});
            return ::mission::FitSize{desktop[2] - desktop[0], desktop[3] - desktop[1]};
        });
    }
    ::mission::keepChoices(addressOf(self));                                // memreview: ObjectDetail and TextureDetail of options.txt
    if (s32(self->settings_88.address) < 1) {
        self->settings_88.address = addressOf(exe::D3D9Renderer_GetSettingsShaderCeiling(g_F8D394));
    }
    auto* settingsShaderCeiling = exe::D3D9Renderer_GetSettingsShaderCeiling(g_F8D394);
    auto* settings_88 = self->settings_88.get();
    if (s32(addressOf(settings_88)) >= s32(addressOf(settingsShaderCeiling))) settings_88 = settingsShaderCeiling;
    self->settings_88.address = addressOf(settings_88);
    exe::D3D9Renderer_SelectShaderModelNoOp(settings_88);
    auto* result3 = callVirtual<Object_17*>(g_F8D394.get(), 65 /* GetCapabilityRecord */);
    if (result3->field_28 < 512u) {
        self->field_84 = 0;
        self->field_85 = 0;
        self->field_90 = 0;
    }
    auto* d3D9Renderer = g_F8D394.get();
    const s32 value6 = self->field_8C == 0 ? 21 : 113;
    exe::D3D9Renderer_RebuildAntialiasSamples(d3D9Renderer, value6);
    exe::NativeIntVector_Assign(game::exe::var::mission::antialiasList, antialiasIndex, exe::D3D9Renderer_GetAntialiasVector(g_F8D394));
    s32 global_F8896C = g_F8896C;
    if (global_F8896C != 0) {
        auto* settings_58 = self->settings_58.get();
        s32 value7 = 0;
        do {
            if (settings_58 == g_F88968.get()[value7].get()) {
                self->field_5C = value7;
                global_F8896C = g_F8896C;
            }
            ++value7;
        } while (u32(value7) < u32(global_F8896C));
    }
    if (self->field_5C >= global_F8896C) self->field_5C = global_F8896C - 1;
    const s32 value_182 = local.field_18;
    self->settings_58.address = g_F88968.get()[self->field_5C].address;
    if (value_182 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_14 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_182, sizedStoragePool, 1);
    }
}

// ---- functions whose arguments come in registers
void enter_8D8190(Cpu& c) { enterPrivate(c, 0, [&] { return GameSettings_Load(incoming<GameSettings*>(c.ecx), incoming<MemoryStream*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::writeSettings), "auto_save", "Settings_WriteToStore", GAME_MEMBER(Settings_WriteToStore)},
    {s32(game::exe::fn::other::BSP_GameSettings_Load), "auto_save", "GameSettings_Load", enter_8D8190},
};
extern "C" const x32::Fn k3a_008D64A0 = GAME_MEMBER(Settings_WriteToStore); extern "C" void k3_008D64A0(x32::Cpu& c) { k3a_008D64A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008D8190 = &::game::xsave8d64a0y::enter_8D8190; extern "C" void k3_008D8190(x32::Cpu& c) { k3a_008D8190(c); }   // K3 direct target (batch 6: adapter of this module)
