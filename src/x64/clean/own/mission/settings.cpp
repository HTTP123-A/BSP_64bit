// settings.cpp - the options of a player as a file. Names, order and defaults are those of the installed game.
#include "../shared/owners.h"
#include "profile.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "settings.h"
#include "settings_choices.h"
#include "storage.h"
#include "own/menu/binding_guard.h"
#include <cstddef>
#include <cstring>

namespace mission {
namespace {
// what equals the default is left out of the file; the defaults must be the ones that read() uses
void writeUnless(const Archive& archive, const char* name, u8 value, bool usual) { if (value != static_cast<u8>(usual)) archive.writeByte(name, value); }
void writeUnless(const Archive& archive, const char* name, s32 value, s32 usual) { if (value != usual) archive.write(name, value); }
u32 keyboard() { return call<u32>(exe::fn::mission::inputSettings, 0); }      // InputSettings, as the game's word

// B20.51 keys: the keyboard settings of the game (InputSettings, 6A7BE0 / 6ABA50 in camera_input ci_round4_iset.h) are VC8 maps whose
// leaves point at the head node. The layouts below name every place this file reads; one view per object (x32::gp), no field by number.
struct KeyNode { u32 left, parent, right; s32 nameLength; u32 nameText; };            // a map node; +0Ch its name {length, text}
struct KeyTree { u32 allocator, head; s32 size; };                                   // a map: head.parent = the root
struct KeySlider : KeyNode { float value; };                                         // +14h
struct KeyRow : KeyNode { u8 unknown14[4]; u32 slots; };                             // +18h: two binding descriptors of 20 bytes
struct KeySection : KeyNode { u8 unknown14[0xC]; KeyTree rows; u8 unknown2C[0xC]; KeyTree sliders; };   // +20h rows, +38h sliders
struct KeySettings { u8 unknown00[8]; KeyTree sections; u8 unknown14[0x3C]; u8 devInputs; };            // +8 sections, +50h DEVINPUTS
struct KeySlot { s32 type, device, unknown08; u32 key; s32 unknown10; };              // type -1 = none; keyboard: type 0, device 0
static_assert(offsetof(KeyNode, nameText) == 0x10 && offsetof(KeySlider, value) == 0x14 && offsetof(KeyRow, slots) == 0x18);
static_assert(offsetof(KeySection, rows) == 0x20 && offsetof(KeySection, sliders) == 0x38 && offsetof(KeySettings, sections) == 0x8);
static_assert(offsetof(KeySettings, devInputs) == 0x50 && sizeof(KeySlot) == 20);
template <class Visit> void eachNode(u32 node, u32 head, Visit& visit) {             // in order: left, the node, right
    while (node != head) {
        const KeyNode& n = *x32::gp<KeyNode>(node);
        eachNode(n.left, head, visit);
        visit(node);
        node = n.right;
    }
}
template <class Visit> void eachChild(const KeyTree& tree, Visit visit) { eachNode(x32::gp<KeyNode>(tree.head)->parent, tree.head, visit); }
template <class T> T& nodeAt(u32 node) { return *x32::gp<T>(node); }
const char* nameOf(u32 node) { const u32 text = nodeAt<KeyNode>(node).nameText; return text ? x32::gp<char>(text) : ""; }
bool named(u32 node, const char* name) { return _stricmp(nameOf(node), name) == 0; }
// the "No duplicate keys" slider of the ship section (the menu row of own/menu/binding_guard)
bool noDuplicates(const KeySettings& keys) {
    float value = 1.0f;                                                   // missing: as the menu starts it
    eachChild(keys.sections, [&](u32 section) {
        if (named(section, game::binding::section))
            eachChild(nodeAt<KeySection>(section).sliders, [&](u32 slider) { if (named(slider, game::binding::option)) value = nodeAt<KeySlider>(slider).value; });
    });
    return game::binding::enabled(value);
}
// A row that the saved controls do not name took the default preset's key (a row added after the save: our mod keys). When that key is
// one the player gave another row that is live with it, and "No duplicate keys" is on, the player's key stays and the new row takes the
// first key of its fallback list (binding_guard.h) that no live row uses, written as the player's binding (Controls shows it, the
// profile saves it); only when every fallback is taken too is it left without a key. Rows the save names are the player's: never touched.
const game::binding::Fallback* fallbackOf(const char* section, const char* row) {
    if (_stricmp(section, game::binding::section) != 0) return nullptr;
    for (const auto& f : game::binding::fallbacks) if (_stricmp(f.row, row) == 0) return &f;
    return nullptr;
}
void yieldTakenDefaults(u32 keys, const Archive& archive) {
    const KeySettings& settings = *x32::gp<KeySettings>(keys);
    if (settings.devInputs) return;                                       // DEVINPUTS: no conflicts at all (6AAC50)
    if (!noDuplicates(settings)) return;
    bool changed = false;
    const auto taken = [&](u32 section, u32 row, u32 slot) {
        return (call<u32>(exe::fn::camera::BSP_InputSettings_FindBindingConflict, keys, {section + 0xC, row + 0xC, slot, 0}) & 0xFF) != 0;
    };
    eachChild(settings.sections, [&](u32 section) {
        const u32 sectionName = nodeAt<KeyNode>(section).nameText;
        const bool savedSection = archive.has(Archive::Key(Archive::kName, sectionName));
        if (savedSection) { archive.open(Archive::Key(Archive::kName, sectionName)); archive.open("inputSettings"); }
        eachChild(nodeAt<KeySection>(section).rows, [&](u32 row) {
            const KeyRow& r = nodeAt<KeyRow>(row);
            if (savedSection && archive.has(Archive::Key(Archive::kName, r.nameText))) return;
            KeySlot* const slots = x32::gp<KeySlot>(r.slots);
            for (u32 slot = 0; slot < 2; ++slot) {
                KeySlot& d = slots[slot];
                if (u32(d.type) == ~0u || !taken(section, row, slot)) continue;
                const u32 was = d.key;
                bool moved = false;
                if (const auto* f = fallbackOf(nameOf(section), nameOf(row)); f && d.type == 0)
                    for (const unsigned char key : f->keys) {
                        d.key = key;                                          // keyboard (type 0, device 0): the key alone changes
                        if (!taken(section, row, slot)) { moved = true; break; }
                    }
                if (moved) {
                    x32::glog("keys: %s / %s: its default key %u is a key the saved controls give another row, \"No duplicate keys\" is on: "
                              "key %u instead (shown in Controls, saved with the profile)", nameOf(section), nameOf(row), was, d.key);
                } else {
                    x32::glog("keys: %s / %s: its default key %u and its fallback keys are keys the saved controls give other rows, \"No "
                              "duplicate keys\" is on: left without a key (pick one in Controls)", nameOf(section), nameOf(row), was);
                    d = KeySlot{-1, 0, 0, ~0u, 0};
                }
                changed = true;
            }
        });
        if (savedSection) { archive.close(); archive.close(); }
    });
    if (changed) call(exe::fn::camera::BSP_InputSettings_ApplyKeyboardBindings, keys);
}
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
        const u32 keys = keyboard();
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
            const u32 keys = keyboard();
            // B20.51 keys: the default preset first, then the profile's keyboard archive on top of it. ReadKeyboardArchive (6ABA50) skips a
            // menu row that the archive does not name, so such a row kept whatever was there; with a saved profile the game had never read
            // the preset (only the title screen without a signed-in user and a new profile do, 6AC030), so a row added after the save (our
            // mod keys 5 / 6 / G / T / B, keys_patch.py) stayed unbound, and ApplyKeyboardBindings (6AA640) writes a menu row's two slots
            // over the action's built-in key of Inputs.lua: the key did nothing. Rows the archive names (rebound ones) still win.
            const bool keyboardOnly = game::global<u8>(exe::var::data::gamepadPresent) == 0;
            if (keyboardOnly) call(exe::fn::camera::BSP_InputSettings_LoadForCurrentProfile, keys);
            const ArchivePart setup(archive, "keyboardSetup");
            call(exe::fn::mission::readKeyboard, keys, {&archive});
            if (keyboardOnly) yieldTakenDefaults(keys, archive);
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
    keepChoices(x32::u32(game::addressOf(this)));
    static_assert(offsetof(Settings, hints) == kChoices[0] && offsetof(Settings, objectDetail) == kChoices[1] && offsetof(Settings, textureDetail) == kChoices[2] && offsetof(Settings, oldFilmEffect) == kChoices[3]);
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
