// settings.h - the options of a player: controls, sound, picture.
#pragma once
#include "archive.h"

namespace mission {
struct ScreenSize { s32 width, height; };
struct Settings {
    u32 unknown00;
    s32 language;                                                         // number in the list of language files
    u8 hasImperialUnits, hasSubtitles, unknown0A[2];
    s32 hints;
    u8 shakesCamera, unknown11[3];
    ScreenSize screen;
    u8 keepsNearModels, hasSharpShadows, isFullscreen, unknown1F;         // the first: distant units are drawn like near ones
    float masterVolume;
    u8 hasSound, unknown25[3];
    float musicVolume, effectsVolume, speechVolume;
    u8 unknown34[0xC];
    u8 hasNoRumble, swapsSticks, invertsCamera, invertsPlane, swapsMapSticks, unknown45[5];
    u8 showsTargetIndicator, unknown4B[9];
    s32 objectDetail, antialias, antialiasPlace;                          // samples; place in the list of what the card can
    u8 waitsForScreen, unknown61[3];
    float gamma;
    s32 textureDetail;
    u8 hasReflection, unknown6D[7], hasClouds, unknown75[3];
    s32 screenPlace;                                                      // in the list of screen sizes
    u8 hasWaterDrops, unknown7D[3];
    float markerAlpha;
    u8 hasShadows, hasUnitShadows, hasFoliage, unknown87;                 // ? the second
    s32 shaderModel;
    u8 hasFloatColors, hasMotionBlur, unknown8E[2];                       // ? the first
    s32 oldFilmEffect;
    u8 isBehindFirewall, hasReportedHardware, unknown96[2];
    game::Array<String> downloadedContent;
    u8 unknownA4[0xB0 - 0xA4];
    u8 isXboxCompatible, showsSafeArea, hasCockpit, unknownB3;
    String clanText;

    void write(const Archive& archive);
    void read(const Archive& archive);
    void readForProfile(u32 whenDone);                                    // whenDone = function of the game, or 0
    void load();                                                          // options.txt, when the game starts
private:
    void loadFile(std::string_view text);
    void choose(std::string_view language);
    void leaveOutWhatTheCardCannot();
};
AT(Settings, language, 4); AT(Settings, hints, 0xC); AT(Settings, screen, 0x14); AT(Settings, isFullscreen, 0x1E); AT(Settings, objectDetail, 0x54); AT(Settings, textureDetail, 0x68); AT(Settings, hasClouds, 0x74);
AT(Settings, screenPlace, 0x78); AT(Settings, hasShadows, 0x84); AT(Settings, shaderModel, 0x88); AT(Settings, masterVolume, 0x20); AT(Settings, musicVolume, 0x28); AT(Settings, hasNoRumble, 0x40); AT(Settings, showsTargetIndicator, 0x4A); AT(Settings, gamma, 0x64);
AT(Settings, hasWaterDrops, 0x7C); AT(Settings, markerAlpha, 0x80); AT(Settings, hasMotionBlur, 0x8D); AT(Settings, oldFilmEffect, 0x90); AT(Settings, hasReportedHardware, 0x95);
AT(Settings, downloadedContent, 0x98); AT(Settings, isXboxCompatible, 0xB0); AT(Settings, clanText, 0xB4);
}  // namespace mission
