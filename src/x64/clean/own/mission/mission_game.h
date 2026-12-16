// mission_game.h - the parts of the game's own objects that mission rules, scores and saves read or write.
// The memory is the game's, so places are fixed: unknownXXX fills the gap that starts at XXX, AT() checks a place when compiling.
#pragma once
#include "../shared/containers.h"
#include "../exe/addresses.h"
#include "maps.h"

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
using game::Counted; using game::List; using game::OwnedString; using game::Ref; using game::String; using game::Tree; using game::Vector; using game::Vec3;
using game::addressOf; using game::call; using game::callVirtual; using game::setRef; using game::Cpu; using game::u8; using game::u16; using game::u32; using game::u64; using game::s16; using game::s32;
inline bool samePlace(const Vec3& a, const Vec3& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

enum UnitKind : u32 { kScoredUnit = 5, kShip = 6, kKind07 = 7, kKind09 = 9, kKind0A = 10, kPlane = 13, kKind0F = 15, kKind10 = 16, kKind12 = 18, kKind17 = 23, kSquadron = 24, kGroup = 26, kPart = 27 };

struct Unit {
    u32 table;
    u8 unknown004[0x50];
    s32 side;
    u8 unknown058[4];
    u8 exists;
    u8 dead, removed;                                                     // ? two ways of being gone
    u8 unknown05F, unknown60;
    u8 unknown61[0xC8 - 0x61];
    u8 isPlaceFresh, unknown0C9[0xFC - 0xC9];
    Vec3 place;
    u8 unknown108[0x170 - 0x108];
    u32 categoryTable;                                                    // an object of its own that knows the category
    u16 number;                                                           // of the unit in this mission, also for other PCs
    u8 unknown176[0x180 - 0x176];
    u32 player;                                                           // who steers or commands it; above 7 = nobody
    u32 unknown184, unknown188;
    u8 unknown18C[0x1AC - 0x18C];
    u32 commander, lastPlayer;                                            // ? the first two of a list: players by kind of weapon
    u8 unknown1B4[0x2C4 - 0x1B4];
    struct LastHit {                                                      // who hit this unit last
        Ref<Unit> attacker;
        u32 unknown04;
        s32 attackerCategory, attackerSide, weapon;
        u32 player, owner;                                                // ? the player that gets the score, and the one whose unit it was
        u16 attackerNumber, unknown1E;
        u32 unknown20, isCredited;
    } lastHit;
    u8 unknown2EC[0x370 - 0x2EC];
    float health;
    u8 unknown374[0x538 - 0x374];
    struct Class { u8 unknown00[0x48]; float health; };
    Ref<Class> unitClass;
    u8 unknown53C[0xA4C - 0x53C];
    float fire, flood, fireFactor, floodFactor;                           // ? ships only: two kinds of lasting damage and what they cost
    bool isA(UnitKind kind) const { return callVirtual<bool>(this, 23, {kind}); }
    bool isSeen() const { return exists && !dead && !removed && !unknown60; }
    Unit* whole() { return callVirtual<Unit*>(this, 80); }                 // of a part; else the unit itself
    const char* className() const { return callVirtual<const char*>(this, 10); }
    s32 category() const { return callVirtual<s32>(&categoryTable, 0); }  // 0 .. 18
};
AT(Unit, side, 0x54); AT(Unit, dead, 0x5D); AT(Unit, removed, 0x5E); AT(Unit, categoryTable, 0x170); AT(Unit, number, 0x174); AT(Unit, player, 0x180); AT(Unit, commander, 0x1AC); AT(Unit, lastPlayer, 0x1B0); AT(Unit, isPlaceFresh, 0xC8); AT(Unit, place, 0xFC);
AT(Unit, lastHit, 0x2C4); AT(Unit, lastHit.attackerNumber, 0x2E0); AT(Unit, lastHit.isCredited, 0x2E8); AT(Unit, health, 0x370); AT(Unit, unitClass, 0x538); AT(Unit, fire, 0xA4C);

struct UnitNumbers {                                                     // number -> unit or another thing of the mission
    struct Entry { u32 unknown0[3]; Ref<Unit> unit; };
    u32 unknown00;
    s32 first, end;
    u8 unknown0C[0x4C - 0xC];
    Ref<Entry> entries;
    Unit* at(s32 number) const { return entries.get()[number - first].unit.get(); }
};
AT(UnitNumbers, entries, 0x4C);
inline Unit* unitOf(u16 number) {
    const auto& numbers = game::global<UnitNumbers>(exe::var::mission::entityIds);
    return (number < numbers.end ? numbers : game::global<UnitNumbers>(exe::var::mission::otherEntityIds)).at(number);
}

struct UnitLink { u32 unknown0; Ref<UnitLink> next; Ref<Unit> unit; };
struct World { u8 unknown00[0x28]; Ref<UnitLink> units; };

struct Squadron {                                                         // also a Unit
    u8 unknown000[0x3CC];
    s32 planeCount;
    Ref<Unit> planes[5];                                                  // the first one leads
};
AT(Squadron, planes, 0x3D0);

struct Player { u8 unknown00[0x20]; s32 place; u32 unknown24; s32 side; u8 unknown2C[0x24]; u32 peer; };   // peer: 0 = sits at this PC
AT(Player, side, 0x28); AT(Player, peer, 0x50);

enum SessionMode : s32 { kAlone, kHost, kClient };
struct MarkerManager { u32 unknown00; };
struct Narrative { u32 unknown00; };
struct ObjectiveSet;
struct Scoring;
struct Game {
    u8 unknown0000[0x6AC];
    s32 difficulty;
    u8 unknown06B0[0x738 - 0x6B0];
    s32 saveVersion;                                                      // field of the profile, see profile.h
    u8 unknown073C[0x18CC - 0x73C];
    Ref<Player> players[8];
    s32 localPlayer;                                                      // 0 .. 7, else nobody
    u8 unknown18F0[0x19CC - 0x18F0];
    Ref<World> world;
    u8 unknown19D0[0x1EF0 - 0x19D0];
    u8 session[0x1FE4 - 0x1EF0];
    s32 sessionMode;
    u8 unknown1FE8[8];
    char onlineName[32];
    u8 unknown2010[0x2198 - 0x2010];
    String mission;                                                       // its name, the key of checkpoints and scores
    Ref<Scoring> scoring;
    Ref<ObjectiveSet> objectiveSets[12];                                  // ? by player
    Ref<MarkerManager> markers;
    u32 unknown21D8;
    Ref<void> voiceNames;                                                 // name of a text -> its voice
    u8 unknown21E0[8];
    Ref<Narrative> narrative;
    bool hasLocalPlayer() const { return localPlayer >= 0 && localPlayer < 8; }
};
AT(Game, saveVersion, 0x738); AT(Game, onlineName, 0x1FF0); AT(Game, mission, 0x2198); AT(Game, scoring, 0x21A0); AT(Game, players, 0x18CC); AT(Game, localPlayer, 0x18EC); AT(Game, session, 0x1EF0); AT(Game, sessionMode, 0x1FE4); AT(Game, objectiveSets, 0x21A4); AT(Game, markers, 0x21D4); AT(Game, narrative, 0x21E8);
inline Game& theGame() { return *game::global<Ref<Game>>(exe::var::theGame).get(); }

struct HudPanel { u8 unknown00[0x14]; u8 isFresh; u8 unknown15[0x50]; u8 objectivesFresh; };   // 0 = fill it again
AT(HudPanel, objectivesFresh, 0x65);
struct Selection { u32 unknown00[2]; Ref<Unit> unit; };
struct PowerupMenu { u8 unknown00[5]; u8 isOpen; };                       // ?
struct Hud { u8 unknown00[0x60]; Ref<HudPanel> objectives; u8 unknown64[0x40]; Ref<void> voices; u8 unknownA8[0xC]; Ref<Selection> selection; Ref<HudPanel> scores; u32 unknownBC; Ref<PowerupMenu> powerups; };
AT(Hud, objectives, 0x60); AT(Hud, selection, 0xB4); AT(Hud, scores, 0xB8); AT(Hud, powerups, 0xC0);
inline Hud& hud() { return *game::global<Ref<Hud>>(exe::var::view).get(); }

// what the local player reads on the screen
inline void showNarrative(const String& text, const String& speaker) { call(exe::fn::mission::appendNarrative, theGame().narrative.get(), {&text, &speaker, 0}); }

// ---- who is told when an object dies
namespace observers {
inline bool isPair(const void* watched, const void* watcher) { return game::callRegisters<bool>(exe::fn::entity::isWatching, watched, watcher); }
inline void add(const void* watched, const void* watcher) { if (!isPair(watched, watcher)) game::callRegisters(exe::fn::entity::watch, watched, watcher); }
inline void remove(const void* watched, const void* watcher) { if (isPair(watched, watcher)) game::callRegisters(exe::fn::entity::watchEnds, watched, watcher); }
}  // namespace observers

// ---- a network message of the game, made by one of its constructors and gone at the end of the block
class Message {
public:
    Message(u32 constructor, u32 destructor, std::initializer_list<game::Word> arguments) : destructor_(destructor) { call(constructor, bytes_, arguments); }
    ~Message() { call(destructor_, bytes_); }
    Message(const Message&) = delete;
    Message& operator=(const Message&) = delete;
    void sendToAll() const { call(exe::fn::mission::sendToAll, theGame().session, {&bytes_[0], 0}); }
    void sendTo(u32 peer) const { call(exe::fn::mission::sendToPeer, theGame().session, {peer, &bytes_[0]}); }
private:
    u32 destructor_;
    alignas(8) u8 bytes_[0x80];                                           // the longest kind used here has 0x34
};
}  // namespace mission
