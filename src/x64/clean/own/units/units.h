// units.h - the fields of units, their classes and the game that this folder uses. The memory is the game's: AT checks the places. "?" = guessed from its use.
#pragma once
#include "../shared/vectors.h"
#include "../shared/containers.h"
#include "unit_calls.h"
#include "../exe/addresses.h"

namespace units { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace units {
using namespace game;

// what a unit or a class can be asked; one thing is of several kinds at once
enum class Kind : s32 {
    Vehicle = 5, Ship = 6, Plane = 0xF, SuicidePlane = 0x17, Fort = 0x1B, Headquarters = 0x1C, Device = 0x1E, Gun = 0x20, BombRack = 0x25, Bomb = 0x2A, Airfield = 0x45, Shipyard = 0x46
};
enum Side : s32 { kAllies = 0, kJapan = 1 };
enum RoleOwner : s32 { kPlayers = 8, kNobody = 8, kEverybody = 9 };       // below 8: this player
enum class Cause : s32 { Destroyed = 1, Removed = 2 };                    // ? why a unit leaves the world

struct Effect { u32 table; s32 users; u8 unknown08, isLeftAlone; };       // smoke, fire; left alone = it deletes itself at its end
struct EffectClass : CountedObject {};
struct Device;
struct DeviceClass;
struct DevicePlace {                                                      // a place on the hull where a gun or rack may stand
    CountedObject object;
    s32 number;
    u8 unknown0C[4];
    List<s32> allowed;                                                    // classes of devices
    u8 unknown1C[0x1C];
    s32 usual;                                                            // the class that stands there if nothing else is said, -1 = none
};
AT(DevicePlace, usual, 0x38);

struct UnitClass : CountedObject {
    u8 unknown008[0x8C];
    Array<Ref<DevicePlace>> places;
    u8 unknown0A0[0x3C];
    float fallDragClosed, fallDragOpen;                                   // paratroopers: before and after the parachute opens
    u8 unknown0E4[0x54];
    Counted<EffectClass> explosion;
    Ref<void> explosionSound;                                             // ? its function 2 is told which unit
    Array<Vec3> smokePlaces;
    Counted<EffectClass> smoke;
    bool is(Kind kind) const { return callVirtual<bool>(this, 6, {kind}); }
    s32 exactKind() const { return callVirtual<s32>(this, 7); }
};
AT(UnitClass, places, 0x94); AT(UnitClass, fallDragClosed, 0xDC); AT(UnitClass, explosion, 0x138); AT(UnitClass, smokePlaces, 0x140); AT(UnitClass, smoke, 0x14C);

struct Entity {
    u32 table;
    u32 key;                                                              // ? sent when a power-up of this building ends
    u8 unknown008[0x3C];
    Ref<Entity> nextPart, firstPart;                                      // what is mounted on it
    u8 unknown04C[4];
    u32 sessionNumber;                                                    // ? 0 = no player can take it
    s32 side, nation;                                                     // ? the second
    u8 inWorld, dead, removed, unknown05F, dying;
    u8 unknown061[0xF];
    Cause cause;
    u8 unknown074[0x4C];
    Ref<struct Scene> scene;
    s32 exactKind;
    u8 poseIsFresh, unknown0C9[3];
    Matrix world;                                                         // use placeOf()
    u8 unknown10C[0x48];
    String name;
    u8 unknown15C[0x18];
    u16 number;
    u8 unknown176[2];
    bool is(Kind kind) const { return callVirtual<bool>(this, 23, {kind}); }
    bool isActive() const { return inWorld && !dead && !removed && !dying; }
};
AT(Entity, nextPart, 0x44); AT(Entity, sessionNumber, 0x50); AT(Entity, side, 0x54); AT(Entity, inWorld, 0x5C); AT(Entity, dying, 0x60); AT(Entity, cause, 0x70);
AT(Entity, scene, 0xC0); AT(Entity, poseIsFresh, 0xC8); AT(Entity, world, 0xCC); AT(Entity, name, 0x154); AT(Entity, number, 0x174);
struct Scene { u32 table; s32 state; Ref<struct Properties> properties; };                                                               // what the mission file says about the unit

struct Unit : Entity {
    u8 unknown178[0x8];
    s32 player;                                                           // ? whose losses it counts among
    u8 unknown184[4];
    s32 roleOwners[9];
    u8 unknown1AC[0x374];
    u8 isFighting;                                                        // ?
    u8 unknown521[0x17];
    Counted<UnitClass> type;
};
AT(Unit, player, 0x180); AT(Unit, roleOwners, 0x188); AT(Unit, isFighting, 0x520); AT(Unit, type, 0x538);

struct Player { u8 unknown00[0x28]; s32 side; };
struct World { u8 unknown000[0x4AC]; u8 isRunning; };                     // ?
struct Game {
    u8 unknown0000[0x18C8];
    s32 localSlot;
    Ref<Player> players[8];
    s32 localPlayer;
    Ref<UnitClass> chosenClasses[8];                                      // ? what each player wants to command
    u8 unknown1910[0xBC];
    Ref<World> world;
    u8 unknown19D0[0x1C];
    Ref<void> effectRoot;
    u8 unknown19F0[0x5F4];
    s32 sessionMode;                                                      // 0 = alone, 1 = host, 2 = guest
    u8 unknown1FE8[0x1B8];
    Ref<void> scoring;
    u8 unknown21A4[0x2C];
    Ref<void> sounds;
};
AT(Game, players, 0x18CC); AT(Game, localPlayer, 0x18EC); AT(Game, chosenClasses, 0x18F0); AT(Game, world, 0x19CC); AT(Game, effectRoot, 0x19EC); AT(Game, sessionMode, 0x1FE4);
AT(Game, scoring, 0x21A0); AT(Game, sounds, 0x21D0);
inline Game* theGame() { return global<Ref<Game>>(exe::var::theGame).get(); }

// ---- things done in many places
inline void refresh(Entity* entity) { if (!entity->poseIsFresh) call(exe::fn::entity::refreshWorld, entity); }
inline Vec3 placeOf(Entity* entity) { refresh(entity); return entity->world.place.v; }
inline void leaveWorld(Entity* entity, Cause cause) { call(exe::fn::entity::remove, entity, {cause}); }
inline UnitClass* classOf(s32 number) { return callRegisters<UnitClass*>(exe::fn::mission::unitClass, number, 1); }          // loads it if it is new
void explode(Entity* unit, UnitClass* type);                                // picture and sound
Counted<Effect> startSmoke(EffectClass* type, const Entity* at, Vec3 local);
void stopEffects(Array<Counted<Effect>>& effects);
template <class T> T* create(u32 bytes, u32 constructor, Word argument) {
    void* memory = call<void*>(exe::fn::memory::takeBytes, 0, {bytes});
    return memory ? call<T*>(constructor, std::memset(memory, 0, bytes), {argument}) : nullptr;
}

// ---- what a mission file says about a thing: named values, some of them are such lists themselves
struct Properties;
struct Property {
    enum Type : s32 { kReal = 1, kList = 6 };
    u32 unknown00;
    Type type;
    u32 unknown08;
    union { s32 number; float real; u8 yesNo; Ref<Properties> list; };
};
AT(Property, number, 0xC);
struct Properties {
    const Property* find(const char* name) const;                         // null: not said
    s32 number(const char* name, s32 otherwise) const { const Property* p = find(name); return p ? p->number : otherwise; }
    bool yesNo(const char* name, bool otherwise) const { const Property* p = find(name); return p ? p->yesNo != 0 : otherwise; }
    const Properties* list(const char* name) const { const Property* p = find(name); return p && p->type == Property::kList ? p->list.get() : nullptr; }
};
}  // namespace units
