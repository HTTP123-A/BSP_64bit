// game_types.h - the game's objects that scripts and mission rules touch: units, weapons, the game itself, the Lua wrapper objects.
// The memory is the game's, so places are fixed: unknownXXX fills the gap that starts at XXX, AT() checks a place when compiling.
// Found a new field? Name it here and split the gap. "?" behind a name = guessed from its use.
#pragma once
#include "../gui/gui_types.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer

#define AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)

namespace lua_cpp {
using namespace gui;                                                         // Ptr32 (a 32-bit pointer in every build), Vec2, Vec3, NativeString, Vector
using Edx = int;                                                             // second register of the game's member functions, never used

// ---- Lua
struct LuaState;                                                             // the library's lua_State
enum LuaType : int32_t { kNone = -1, kNil = 0, kBoolean = 1, kTable = 5 };
enum LuaPlace : int32_t { kGlobals = -10002, kMultipleResults = -1 };
constexpr int32_t upvalue(int32_t i) { return kGlobals - i; }

struct LuaObject;
struct TrackedPlace { Ptr32<LuaObject> objects[5]; int32_t count; };         // the LuaObjects that stand for one place of the Lua stack
struct LuaStateOwner {
    uint8_t ownsState;                                                       // closes the lua_State at the end
    uint8_t unknown001[3];
    Ptr32<LuaState> state;
    int32_t stackTop;                                                        // height of the Lua stack when opened
    int32_t placeShift;                                                      // stack index + this = row in places
    int32_t value010;
    TrackedPlace places[50];                                                 // the patch LUASLOT_C moves a full list to a bigger block
    int32_t placesUsed;
};
AT(LuaStateOwner, places, 0x14); AT(LuaStateOwner, placesUsed, 0x4C4);

enum ObjectKind : int32_t { kEmpty = 0, kOnStack = 2, kGlobalTable = 3 };
struct LuaObject {                                                           // one Lua value
    Ptr32<LuaStateOwner> owner;
    int32_t kind;
    int32_t index;                                                           // place on the Lua stack
    int32_t value0C;
    uint8_t tracked;                                                         // it is in owner->places
    uint8_t unknown11[3];
    LuaState* state() const { return owner->state; }
};
static_assert(sizeof(LuaObject) == 0x14);

// ---- std::map / std::set of the game's library
struct MapNode { Ptr32<MapNode> left, parent, right; };                      // then key, value, colour and the "is the end node" byte
struct Map {
    uint32_t unknown00;
    Ptr32<MapNode> head;                                                     // end node: left = first entry, parent = root, right = last entry
    int32_t size;
};
struct MapPlace { Ptr32<Map> map; Ptr32<MapNode> node; };                    // an iterator
struct MapInserted { MapPlace place; uint8_t isNew; };

// ---- units
enum UnitKind : int32_t { kShipOrWeaponUnit = 2, kScoredUnit = 5, kShip = 6, kPlane = 0xF, kSquadron = 0x18, kGroup = 0x1A, kSubmarine = 8, kWeaponPart = 0x20, kTorpedo = 0x2A };      // ? words from use

struct ReconDetection {                                                      // what one side knows about a unit
    uint32_t unknown00;
    int32_t level, forcedLevel;                                              // 0 = unknown, 2 or more = seen
    uint32_t unknown0C;
    uint8_t isForced;                                                        // by a script
    uint8_t unknown11[0x23];
    int32_t now() const { return isForced != 0 ? forcedLevel : level; }
};
static_assert(sizeof(ReconDetection) == 0x34);

struct FormationGroup { uint8_t unknown00[0x14]; Ptr32<void> leader; };       // ?
AT(FormationGroup, leader, 0x14);

struct Unit {                                                                // everything a script can hold a handle of
    uint32_t vtable;
    uint8_t unknown004[0x44];
    Ptr32<struct Part> parts;                                                // guns and other things on it
    uint8_t unknown04C[8];
    int32_t side, nation;
    uint8_t inWorld, dead, removed, unknown05F, dying;                       // ? the three ways of being gone
    uint8_t unknown061[0x67];
    uint8_t poseIsFresh;
    uint8_t unknown0C9[3];
    float axisX[4], axisY[4];                                                // the pose: a 4 x 4 matrix, these are its rows
    Vec3 nose;                                                               // where it points
    float unknown0F8;
    Vec3 worldPosition;                                                      // metres, y = height; use position()
    uint8_t unknown108[0x70];
    NativeString scriptName;                                                 // key of the unit in the script table thisTable
    uint8_t unknown180[0x2C];
    uint32_t controllingPlayer;                                              // 0 .. 7, more = nobody ?
    uint8_t unknown1B0[0x20];
    float scoredUntil;                                                       // game time up to which its seconds are counted
    uint32_t unknown1D4;
    Ptr32<const char> thinkFunction;                                         // script function called again and again
    uint8_t unknown1DC[0xC];
    ReconDetection detectedBy[3];                                            // per side
    uint8_t movedGroup[4];                                                   // +284: the unit group lives in units::RoleState::group (own/ships/role_state.h): formationOf()
    bool isActive() const { return inWorld != 0 && dead == 0 && dying == 0 && removed == 0; }
};
AT(Unit, parts, 0x48); AT(Unit, side, 0x54); AT(Unit, inWorld, 0x5C); AT(Unit, poseIsFresh, 0xC8); AT(Unit, axisX, 0xCC); AT(Unit, nose, 0xEC); AT(Unit, worldPosition, 0xFC); AT(Unit, scriptName, 0x178); AT(Unit, controllingPlayer, 0x1AC);
AT(Unit, scoredUntil, 0x1D0); AT(Unit, thinkFunction, 0x1D8); AT(Unit, detectedBy, 0x1E8); AT(Unit, movedGroup, 0x284);
inline FormationGroup* formationOf(const Unit* unit) { return reinterpret_cast<FormationGroup*>(static_cast<uintptr_t>(::units::roleOf(unit).group)); }   // its unit group, 0 = none

struct Ship : Unit { uint8_t unknown288[0x738]; float maxSpeed; };
AT(Ship, maxSpeed, 0x9C0);
struct Plane;
struct Squadron : Unit {
    uint8_t unknown288[0xF8];
    float travelValue380;                                                    // ? 0.5 when a script sets the height
    uint8_t unknown384[9], travelFlag;
    uint8_t unknown38E[6];
    float travelHeight;
    uint8_t unknown398[0x11], hasTravelHeight, unknown3AA[3], travelHeightReached;      // ?
    uint8_t unknown3AE[0x1E];
    int32_t planeCount;
    Ptr32<Plane> planes[5];                                                  // the first one leads
    uint32_t unknown3E4;
    float followValue3E8;                                                    // ? a following plane writes it
};
AT(Squadron, travelValue380, 0x380); AT(Squadron, travelFlag, 0x38D); AT(Squadron, travelHeight, 0x394); AT(Squadron, hasTravelHeight, 0x3A9);
AT(Squadron, travelHeightReached, 0x3AD); AT(Squadron, planeCount, 0x3CC); AT(Squadron, followValue3E8, 0x3E8);
struct NearUnits { uint8_t unknown00[0x30]; Ptr32<Ptr32<Unit>> units; int32_t count; };
AT(NearUnits, units, 0x30);
struct Plane : Unit {
    uint8_t unknown288[0x298], copiesLeader;                                 // does this step what its leader does
    uint8_t unknown521[0x31F];
    float lagRoom;                                                           // how much it may lag behind its place, 0 .. 1
    uint8_t hasLagRoom;
    uint8_t unknown845[0xCF];
    float blockedFor;                                                        // ? 1 when a friend is in front of the guns
    uint8_t unknown918[0xAA];
    uint8_t shoots, unknown9C3[7], shootsToo;                                // ? in even and in odd frames
    uint8_t unknown9CB[5];
    int32_t rank;                                                            // number in the squadron
    Ptr32<Squadron> squadron;
    int32_t wingman;                                                         // ? 0 = it leads
    uint8_t unknown9DC[0x174];
    float bankStick, pitchStick, yawStick;                                   // where the controls stand
    uint8_t unknownB5C[0xC4];
    int32_t climbsAway;                                                      // ? above 0 after take-off
    uint8_t unknownC24, isCrippled;                                          // ?
    uint8_t unknownC26[0x1A], looksAhead;                                    // ?
    uint8_t unknownC41[0xF];
    Ptr32<NearUnits> nearUnits;
    uint8_t unknownC54[0x10];
    float pitch, bank;
    uint32_t unknownC6C;
    float slip;
};
AT(Plane, copiesLeader, 0x520); AT(Plane, lagRoom, 0x840); AT(Plane, blockedFor, 0x914); AT(Plane, shoots, 0x9C2); AT(Plane, shootsToo, 0x9CA); AT(Plane, rank, 0x9D0); AT(Plane, squadron, 0x9D4);
AT(Plane, bankStick, 0xB50); AT(Plane, climbsAway, 0xC20); AT(Plane, isCrippled, 0xC25); AT(Plane, looksAhead, 0xC40); AT(Plane, nearUnits, 0xC50); AT(Plane, pitch, 0xC64); AT(Plane, slip, 0xC70);
struct Group : Unit { uint8_t unknown288[0x110]; Ptr32<Ptr32<Unit>> first, end; };       // a group of units placed in the mission editor
AT(Group, first, 0x398);
struct Torpedo : Unit { uint8_t unknown288[0x134]; Ptr32<Unit> launcher; uint8_t unknown3C0[0xBC]; float swimDepth; };
AT(Torpedo, launcher, 0x3BC); AT(Torpedo, swimDepth, 0x47C);
struct SubmarineBody { uint8_t unknown000[0x510]; float depthA, depthB; };    // ? none above 0 = at the surface
struct Submarine : Unit {
    uint8_t unknown288[0x2B0];
    Ptr32<SubmarineBody> body;
    uint8_t unknown53C[0xCC4];
    float surfaceDepthB, surfaceDepthA;                                      // ? higher than a third of their sum = surfaced
    uint8_t unknown1208[0x60];
    int32_t depthLevel;
    uint8_t unknown126C[0x15], blowingTanks;                                 // ?
};
AT(Submarine, body, 0x538); AT(Submarine, surfaceDepthB, 0x1200); AT(Submarine, depthLevel, 0x1268); AT(Submarine, blowingTanks, 0x1281);

struct WeaponClass { uint8_t unknown000[0x80]; uint32_t type; };             // ? 8, 9 = reaches a submerged submarine
AT(WeaponClass, type, 0x80);
struct Part { uint32_t vtable; uint8_t unknown004[0x40]; Ptr32<Part> next; uint8_t unknown048[0x3AC]; Ptr32<WeaponClass> weapon; };
AT(Part, next, 0x44); AT(Part, weapon, 0x3F4);
struct WeaponDirector {                                                      // fires the weapons of a unit
    uint8_t unknown000[0x30];
    uint32_t targetMode;                                                     // ? 2 = it has settled on a target
    uint8_t unknown034[8], stanceA, stanceB;
    uint8_t unknown03E[0x192];
    float lastShot[1];                                                       // game time, one per weapon group
};
AT(WeaponDirector, targetMode, 0x30); AT(WeaponDirector, stanceA, 0x3C); AT(WeaponDirector, lastShot, 0x1D0);
struct TargetInfo { uint8_t unknown000[0x1D4], untouchable; };
AT(TargetInfo, untouchable, 0x1D4);

struct CommandTarget {                                                       // what an order is about: a unit or a place
    uint8_t isUnit, isPlace;
    uint16_t unitId;
    Ptr32<Unit> unit;
    Vec3 place;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct RunwayClass { uint8_t unknown000[0x138]; float width, length; };
AT(RunwayClass, width, 0x138);

// ---- effects (smoke, fire, sound)
struct Shared { uint32_t vtable; int32_t users; };                           // deleted when the last user lets go of it
struct EffectDescription : Shared {};
struct Effect : Shared { uint8_t unknown08, keptByScript; };                 // ?
AT(Effect, keptByScript, 9);

// ---- the game
struct UnitNode { Ptr32<UnitNode> next, previous; Ptr32<Unit> unit; };
struct UnitList { int32_t count; Ptr32<UnitNode> last, first; };
struct World {
    uint32_t vtable;
    uint8_t unknown004[0x14];
    UnitList lists[0x61];                                                    // one per class of objects
};
AT(World, lists, 0x18);
constexpr int32_t kTorpedoList = 43;

struct Player { uint8_t unknown000[0x28]; int32_t side; };
AT(Player, side, 0x28);
struct Camera { uint8_t unknown000[0x5C]; uint32_t flags; uint8_t unknown060[0xB0]; Vec3 direction; float unknown11C; Vec3 position; };      // flags: 2 = matrix is fresh
AT(Camera, direction, 0x110); AT(Camera, position, 0x120);
struct MissionRules { uint8_t unknown000[0x74]; float reconFactor, sonarFactor; };
AT(MissionRules, reconFactor, 0x74);

struct ScoreRecord { uint8_t unknown000[0x60]; Map actionMedals; uint8_t unknown06C[0x218]; };       // one player
static_assert(sizeof(ScoreRecord) == 0x284);
struct Scoring {
    uint32_t vtable;
    ScoreRecord players[8];
    uint8_t unknown1424[0x64];
    Map ignoredKills;                                                        // units whose loss scores nothing
};
AT(Scoring, ignoredKills, 0x1488);

// values that scripts pass on
struct VariantVector { Ptr32<void> first; uint32_t count, capacity; };
struct DeferredCall {                                                        // a script call that waits for the next step
    NativeString table, function;
    VariantVector arguments;
    int32_t value1C, value20;
};
struct CallNode { Ptr32<CallNode> next, previous; DeferredCall call; };
static_assert(sizeof(CallNode) == 0x2C);
struct ScriptHost {                                                          // calls script functions by name
    uint32_t unknown00[3];
    Ptr32<CallNode> queue;                                                   // end node of the waiting calls
    int32_t queued;
};
struct Game {
    uint8_t unknown0000[0x30];
    Ptr32<void> dynamics;
    uint8_t unknown0034[0x1898];
    Ptr32<Player> players[8];
    int32_t localPlayer;
    uint8_t unknown18F0[0x4C], controlsUnit;                                 // ? 0 when the player's unit is lost
    uint8_t unknown193D[0x8F];
    Ptr32<World> world;
    uint8_t unknown19D0[0x1C];
    Ptr32<void> effects;                                                     // ? parent of the effects in the world
    uint8_t unknown19F0[0xC];
    Ptr32<Camera> camera;
    uint8_t unknown1A00[8];
    Ptr32<ScriptHost> scriptHost;
    LuaStateOwner missionLua;
    uint8_t unknown1ED4[0x1C];
    uint8_t session[0xF4];                                                   // the network game
    int32_t sessionMode;                                                     // 0 = single player, 1 = this machine is the host
    uint8_t unknown1FE8[0x1B8];
    Ptr32<Scoring> scoring;
    uint8_t unknown21A4[0x20];
    Ptr32<MissionRules> rules;
    uint8_t unknown21C8[0x28];
    float frameSeconds;
    Player* player() const { return players[localPlayer]; }
};
AT(Game, dynamics, 0x30); AT(Game, players, 0x18CC); AT(Game, localPlayer, 0x18EC); AT(Game, controlsUnit, 0x193C); AT(Game, world, 0x19CC); AT(Game, effects, 0x19EC);
AT(Game, camera, 0x19FC); AT(Game, scriptHost, 0x1A08); AT(Game, missionLua, 0x1A0C); AT(Game, session, 0x1EF0); AT(Game, sessionMode, 0x1FE4); AT(Game, scoring, 0x21A0);
AT(Game, rules, 0x21C4); AT(Game, frameSeconds, 0x21F0);

struct Hud { uint8_t unknown00[0x58]; Ptr32<void> countdown; uint8_t unknown5C[0x48]; Ptr32<void> narrative; };      // the in-game screens
AT(Hud, countdown, 0x58); AT(Hud, narrative, 0xA4);
}  // namespace lua_cpp
