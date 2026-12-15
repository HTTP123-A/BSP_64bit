// settings.h - the options of a player: controls, sound, picture.
#pragma once
#include "archive.h"

namespace mission {
struct Settings {
    u32 unknown00[2];
    u8 hasImperialUnits, hasSubtitles, unknown0A[2];
    s32 hints;
    u8 shakesCamera, unknown11[0x20 - 0x11];
    float masterVolume;
    u32 unknown24;
    float musicVolume, effectsVolume, speechVolume;
    u8 unknown34[0xC];
    u8 hasNoRumble, swapsSticks, invertsCamera, invertsPlane, swapsMapSticks, unknown45[5];
    u8 showsTargetIndicator, unknown4B[0x64 - 0x4B];
    float gamma;
    u8 unknown68[0x7C - 0x68];
    u8 hasWaterDrops, unknown7D[3];
    float markerAlpha;
    u8 hasReflection, unknown85, unknown86[7];
    u8 hasMotionBlur, unknown8E[2];
    s32 oldFilmEffect;
    u8 unknown94, hasReportedHardware, unknown96[2];
    game::Array<String> downloadedContent;
    u8 unknownA4[0xB0 - 0xA4];
    u8 isXboxCompatible, showsSafeArea, hasCockpit, unknownB3;
    String clanText;

    void write(const Archive& archive);
    void read(const Archive& archive);
    void readForProfile(u32 whenDone);                                    // whenDone = function of the game, or 0
private:
    void leaveOutWhatTheCardCannot();
};
AT(Settings, hints, 0xC); AT(Settings, masterVolume, 0x20); AT(Settings, musicVolume, 0x28); AT(Settings, hasNoRumble, 0x40); AT(Settings, showsTargetIndicator, 0x4A); AT(Settings, gamma, 0x64);
AT(Settings, hasWaterDrops, 0x7C); AT(Settings, markerAlpha, 0x80); AT(Settings, hasMotionBlur, 0x8D); AT(Settings, oldFilmEffect, 0x90); AT(Settings, hasReportedHardware, 0x95);
AT(Settings, downloadedContent, 0x98); AT(Settings, isXboxCompatible, 0xB0); AT(Settings, clanText, 0xB4);
}  // namespace mission
