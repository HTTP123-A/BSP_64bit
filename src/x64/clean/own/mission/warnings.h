// warnings.h - the reports that crews speak: "enemy planes", "unit lost", a new support, texts of the mission scripts.
#pragma once
#include "mission_game.h"

namespace mission {
struct UnitWatch { u32 table; u32 unknown04[3]; u8 unknown10, unknown11[3]; Ref<Unit> unit; };                                  // becomes empty when the unit ends
static_assert(sizeof(UnitWatch) == 0x18);

struct Warning {
    enum State : s32 { kWaits = 1, kSpeaks = 2 };
    enum Kind : s32 { kOfKill = 3, kOfUnit = 4 };                         // ? of 16
    struct Clip { u32 table; u32 voice; s32 unknown08; };
    u32 table;
    String type;                                                          // which texts fit, names of WarningMessages.lua
    s32 state;
    float since;
    Vector<Clip> clips;
    UnitWatch speaker, place, reporter;                                   // place: the voice is heard from this unit

    Warning* construct();
    void destruct();
    void wait();
    Kind kind() const { return callVirtual<Kind>(this, 4); }
    bool repeats(const Warning* other) const;
    void addAnyClip();                                                    // one of those that fit to the type
    void deleteThis() { callVirtual(this, 0, {1}); }
};
AT(Warning, clips, 0x14); AT(Warning, speaker, 0x24); AT(Warning, place, 0x3C); AT(Warning, reporter, 0x54);
static_assert(sizeof(Warning) == 0x6C);

struct UnitWarning : Warning {
    UnitWatch about;
    bool repeatsKill(const Warning* other) const;
    UnitWarning* constructExit(Unit* unit, u32 isInside);
};
static_assert(sizeof(UnitWarning) == 0x84);
struct HitWarning : UnitWarning {
    u8 isNearby, unknown85[3];                                            // ? hits on units that are close to each other count as one
    bool repeatsHit(const Warning* other) const;
    void start();
};
struct TextWarning : Warning {                                            // several texts one after the other
    Vector<String> names;
    TextWarning* construct(const Vector<String>* names, Unit* speaker, Unit* place);
    void destruct();
    void start();
};
static_assert(sizeof(TextWarning) == 0x7C);

struct EventText { u32 table; String text; };                             // one word of an event, for the listeners of the scripts
struct Listener { u32 table; String name; };
struct NamedListener { String name; Ref<Listener> listener; };

struct NamedTexts { String type; Vector<String> texts; };

struct Warnings {
    struct RaidSound { u32 unknown00; float until; Ref<game::CountedObject> effect; };
    u8 unknown00[0x24];
    Ref<u8> lock;
    u8 unknown28[0xD0 - 0x28];
    u8 isOff, unknownD1[3];
    u8 mutedUnits[0xC];                                                   // a map
    List<Ref<Warning>> waiting, speaking;
    u8 channels[0xC];                                                     // a map: name -> Tree<NamedListener>
    u8 hasScriptText, unknown105[3];
    Tree<NamedTexts> texts;                                               // WarningMessages.lua: what can be said for a type
    u8 unknown114[0x15C - 0x114];
    u8 quietUnits[0x184 - 0x15C];                                         // a map
    u8 raidSounds[0xC];                                                   // a map

    bool isOpen() const;                                                  // reports may come
    void report(Warning* warning) { call(exe::fn::mission::reportWarning, this, {warning}); }
    bool knows(const String* type);
    void withdraw(Warning* warning);
    void speak(Warning* warning);
    void cancelAbout(Unit* unit);
    void playRaidSounds();
    void reportText(const Vector<String>* names);
    void reportTexts(const Vector<String>* names, Unit* speaker, Unit* place);
    void reportOrder(Unit* unit, s32 kind);
    void reportPowerup(s32 player, const String* name);
    void removeListener(const String* channel, const String* name);
};
AT(Warnings, isOff, 0xD0); AT(Warnings, waiting, 0xE0); AT(Warnings, speaking, 0xEC); AT(Warnings, channels, 0xF8); AT(Warnings, hasScriptText, 0x104); AT(Warnings, texts, 0x108); AT(Warnings, quietUnits, 0x15C); AT(Warnings, raidSounds, 0x184);
inline Warnings* warnings() { return game::global<Ref<Warnings>>(exe::var::missionEvents).get(); }
}  // namespace mission
