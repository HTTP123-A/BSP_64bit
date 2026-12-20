// settings.cpp - the options of a player as a file. Names, order and defaults are those of the installed game.
#include "../shared/owners.h"
#include "profile.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "settings.h"
#include "storage.h"

namespace mission {
namespace {
// what equals the default is left out of the file; the defaults must be the ones that read() uses
void writeUnless(const Archive& archive, const char* name, u8 value, bool usual) { if (value != static_cast<u8>(usual)) archive.writeByte(name, value); }
void writeUnless(const Archive& archive, const char* name, s32 value, s32 usual) { if (value != usual) archive.write(name, value); }
void* keyboard() { return call<void*>(exe::fn::mission::inputSettings, 0); }
}  // namespace

void Settings::write(const Archive& archive) {
    call(exe::fn::mission::writeOptionsText, this);
    const ArchivePart part(archive, "Options");
    writeUnless(archive, "imperial", hasImperialUnits, true);
    writeUnless(archive, "subtitle", hasSubtitles, false);
    writeUnless(archive, "hints", hints, 2);
    writeUnless(archive, "cameraShake", shakesCamera, true);
    writeUnless(archive, "TargetIndicator", showsTargetIndicator, true);
    archive.write("masterVolume", masterVolume);
    archive.write("musicVol", musicVolume);
    archive.write("sfxVol", effectsVolume);
    archive.write("speechVol", speechVolume);
    archive.writeByte("rumbleOff", hasNoRumble);
    writeUnless(archive, "swapSticks", swapsSticks, false);
    writeUnless(archive, "invertCameraY", invertsCamera, true);
    writeUnless(archive, "invertPlaneY", invertsPlane, true);
    writeUnless(archive, "swapMapSticks", swapsMapSticks, false);
    {
        void* keys = keyboard();
        const ArchivePart setup(archive, "keyboardSetup");
        call(exe::fn::mission::writeKeyboard, keys, {&archive});
    }
    writeUnless(archive, "HardwareReported", hasReportedHardware, false);
    writeUnless(archive, "waterDrops", hasWaterDrops, true);
    writeUnless(archive, "oldFilmEffect", oldFilmEffect, 1);
    writeUnless(archive, "MotionBlur", hasMotionBlur, true);
    archive.write("gamma", gamma);
    archive.write("markerAlpha", markerAlpha);
    archive.writeByte("XboxCompatibilityMode", isXboxCompatible);
    archive.writeByte("ShowSafeArea", showsSafeArea);
    archive.writeByte("CockpitMode", hasCockpit);
    archive.write("ClanText", clanText);
    const ArchivePart content(archive, "DownloadedContent");
    for (s32 i = 0; i < downloadedContent.count; ++i) archive.write(i, downloadedContent[i]);
}

void Settings::read(const Archive& archive) {
    {
        const ArchivePart part(archive, "Options");
        archive.readOr("imperial", hasImperialUnits, true);
        archive.readOr("subtitle", hasSubtitles, false);
        archive.readOr("hints", hints, 2);
        archive.readOr("cameraShake", shakesCamera, true);
        archive.readOr("TargetIndicator", showsTargetIndicator, true);
        archive.readOr("masterVolume", masterVolume, 1.0f);
        archive.readOr("musicVol", musicVolume, 1.0f);
        archive.readOr("sfxVol", effectsVolume, 1.0f);
        archive.readOr("speechVol", speechVolume, 1.0f);
        archive.readOr("rumbleOff", hasNoRumble, false);
        archive.readOr("swapSticks", swapsSticks, false);
        archive.readOr("invertCameraY", invertsCamera, true);
        archive.readOr("invertPlaneY", invertsPlane, true);
        archive.readOr("swapMapSticks", swapsMapSticks, false);
        archive.readOr("XboxCompatibilityMode", isXboxCompatible, false);
        call(exe::fn::mission::setXboxCompatible, this, {isXboxCompatible});        // the scripts are told, too
        {
            void* keys = keyboard();
            const ArchivePart setup(archive, "keyboardSetup");
            call(exe::fn::mission::readKeyboard, keys, {&archive});
        }
        archive.readOr("HardwareReported", hasReportedHardware, false);
        archive.readOr("waterDrops", hasWaterDrops, true);
        archive.readOr("oldFilmEffect", oldFilmEffect, 1);
        archive.readOr("MotionBlur", hasMotionBlur, true);
        archive.readOr("gamma", gamma, 0.0f);
        archive.readOr("markerAlpha", markerAlpha, 0.0f);
        archive.readOr("ShowSafeArea", showsSafeArea, false);
        archive.readOr("CockpitMode", hasCockpit, true);
        archive.readIfThere("ClanText", clanText);
        downloadedContent.resize(0);
        if (archive.has("DownloadedContent")) {
            const ArchivePart content(archive, "DownloadedContent");
            for (s32 i = 0; archive.has(i); ++i) {
                OwnedString name;
                archive.read(i, name);
                downloadedContent.append(name);
            }
        }
    }
    leaveOutWhatTheCardCannot();
}
void Settings::readForProfile(u32 whenDone) {
    Storage& files = (*owners::storage<Ref<Storage>>().get());
    files.checkAgain();
    if (files.canWrite && owners::game<u32>() && profile().hasSaveName() && files.hasFile(profile().saveName, Storage::kSettings)) {
        game::global<u32>(exe::var::mission::whenSettingsRead) = whenDone;
        const OwnedString name(profile().saveName.view());                // the request must not change when the profile does
        return files.read(name, Storage::kSettings, exe::fn::mission::settingsRead);
    }
    if (whenDone) call(whenDone, 0);
}

namespace {
x32::Rep rows[] = {
    {0x8D64A0, "mission_settings", "Settings::write", GAME_METHOD(&Settings::write)},
    {0x8D6DC0, "mission_settings", "Settings::read", GAME_METHOD(&Settings::read)},
    {0x8D7A50, "mission_settings", "Settings::readForProfile", GAME_METHOD(&Settings::readForProfile)},
};
extern "C" const x32::Fn k3a_008D6DC0 = GAME_METHOD(&Settings::read); extern "C" void k3_008D6DC0(x32::Cpu& c) { k3a_008D6DC0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
