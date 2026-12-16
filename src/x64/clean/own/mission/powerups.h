// powerups.h - supports that a player gets in a mission and uses when he wants: air strikes, better guns for a while, ...
#pragma once
#include "scoring.h"

namespace mission {
struct UnitClass;
struct PowerupClass {
    enum Kind : s32 { kAirSupport = 1, kTimed = 2, kWhileUnitsLive = 3 };                                                    // ? the last one
    enum Target : s32 { kOwnUnit = 1, kEnemyUnit = 2, kUnitOfItem = 3, kPlayer = 4, kSide = 5 };                              // whom it changes
    struct Party {                                                        // what the Allies (0) and Japan (1) get
        String text0, text8;
        u32 unknown10, unknown14;
        Ref<UnitClass> classId;                                           // a number, see loadUnits
        u32 unknown1C;
        Ref<UnitClass> unitClass;
        Ref<game::CountedObject> picture;
        float color[4];                                                   // ?
        void construct();
        void destroy();
        void copyFrom(const Party& from);                                 // this = raw memory. Like the game it does not count the new user of the picture: copies are made before there is one
    };
    String name;
    s32 kind;
    Party parties[2];
    float duration, cooldown;                                             // seconds
    s32 target;
    u32 unitKinds;                                                        // bits: ships, planes, squadrons, fortresses
    u32 unknown8C[16];                                                    // ? places in the menu
    u8 unknownCC, unknownCD[3];
    Ref<game::CountedObject> picture;
    float color[4];                                                       // ?

    PowerupClass* construct();
    void destruct();
    PowerupClass* copyFrom(const PowerupClass& from);
    void loadUnits();
    bool acceptsUnit(Unit* unit) const;
    Unit* targetNow() const;                                              // what the local player would use it on
};
AT(PowerupClass, parties, 0xC); AT(PowerupClass, duration, 0x7C); AT(PowerupClass, unknown8C, 0x8C); AT(PowerupClass, picture, 0xD0);
static_assert(sizeof(PowerupClass) == 0xE4);

struct PowerupItem;
// a change of numbers that works now
struct Modifier {
    enum { kNoKind = 16, kNoSide = 3, kNobody = -1 };
    Ref<PowerupItem> item;
    s32 kind;
    s32 side;                                                             // whom it changes: one of the next four
    u16 unit, groupLeader;                                                // numbers; units of the same side near the leader
    s32 player;
    float factor, until;
    s32 owner;                                                            // the player that used it
    String name;                                                          // of the class
    Modifier* construct();
    Modifier* copyFrom(const Modifier& from);
    bool appliesTo(Unit* target) const;
};
static_assert(sizeof(Modifier) == 0x28);

// a support that a player has
struct PowerupItem {
    struct Watch { u32 unknown00; Ref<Unit> unit; };
    s32 changes;                                                          // how many modifiers it made
    Ref<PowerupClass> kind;
    Ref<Watch> group;                                                     // the units that bring it
    s32 count;
    List<Ref<Modifier>> modifiers;
    PowerupItem* construct();
    void releaseModifiers();
};
static_assert(sizeof(PowerupItem) == 0x1C);

// when a player may use a class again
struct PowerupSlot {
    u8 isAnnounced, unknown01[3];                                         // the player was told that it is ready
    u32 unknown04;
    Ref<PowerupClass> kind;
    float worksUntil, readyAt;
    u8 isInstant, unknown15[3];
    void start(PowerupClass* used);
    float waiting() const;                                                // 1 = just used .. 0 = ready
};
static_assert(sizeof(PowerupSlot) == 0x18);

struct Powerups {
    enum { kPlayers = 8, kModifierKinds = 16 };
    struct NamedClass { String name; PowerupClass kind; };
    struct SlotOfClass { Ref<PowerupClass> kind; PowerupSlot slot; };
    struct NamedList { String name; Vector<String> names; };
    u32 table;
    game::Array<u32> unknown04;
    u8 unknown10, unknown11[3];
    Tree<NamedClass> classes;
    List<PowerupItem> items[kPlayers];
    List<Modifier> modifiers[kModifierKinds];
    game::Array<u32> unknown140;
    Tree<SlotOfClass> slots[kPlayers];
    Tree<NamedList> unknown1AC, unknown1B8;
    Powerups* construct();
    void removeItem(PowerupItem* item);
    void listReady(s32 player, Vector<Ref<PowerupItem>>& ready);
    void addModifier(s32 kind, float factor, const PowerupClass* from, PowerupItem* item, s32 player, const Unit* unit);
};
AT(Powerups, items, 0x20); AT(Powerups, modifiers, 0x80); AT(Powerups, unknown140, 0x140); AT(Powerups, slots, 0x14C); AT(Powerups, unknown1B8, 0x1B8);
inline Powerups* powerups() { return game::global<Ref<Powerups>>(exe::var::modifiers).get(); }
}  // namespace mission

namespace game {
template <> struct Element<mission::Modifier> {
    static void copy(mission::Modifier& to, const mission::Modifier& from) { to.copyFrom(from); }
    static void end(mission::Modifier& item) { item.name.destroy(); }
};
}  // namespace game
