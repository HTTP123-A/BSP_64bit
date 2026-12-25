// exe_fields.h - named places of fields in objects of the game, for own code that holds an object only as an address (fx/, menu/, crew and shot helpers).
// Use: constexpr u32 kClass = offsetof(exe_fields::Unit, unitClass);  then at<u32>(unit + kClass). The types are those of the 32-bit game, so the
// offsets are the same for cl and g++. A module that already includes the typed structs of its subsystem (ships/ship_types.h, units/units.h,
// weapons/game_types.h, planes/planes_types.h, script/types.h) uses those; the offsets here are the same as there where both name a field.
// One line per field, any order: EXE_FIELD(offset in the disassembly, type, name). An array gets an alias type (FourFloats): "name[4]" would make the
// bytes before it an array of four too. "?" = guessed from its use.
#pragma once
#include <cstddef>
#include <cstdint>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)                                              // structs without a name inside a union: the layout trick below
#endif
namespace exe_fields {
#define EXE_FIELD(offset, type, name) struct { uint8_t before_##name[offset]; type name; }
struct Text { int32_t length; uint32_t characters; };                        // String
using FourFloats = float[4];
struct Vector3 { float x, y, z; };
struct Axes { float right[4], up[4], forward[4]; Vector3 place; float one; };   // a 4 x 4 matrix of the game: rows, then the place in metres
struct Items { uint32_t unknown0, first, end; };                             // a vector of the game
struct Chain { uint32_t first, last, count; };                               // ? the order; one per kind in the world
struct ChainNode { uint32_t next, previous, unit; };

struct Game { union {                                                        // owners::game (script/types.h Game, ai/units.h Game)
    EXE_FIELD(0x5FC, uint32_t, mission);
    EXE_FIELD(0x18CC, uint32_t, players);                                    // one address per slot: a PlayerRecord
    EXE_FIELD(0x1974, uint32_t, unitsPicked);                                // the two lists the unit pick of the HUD walks (526A40): UnitNode
    EXE_FIELD(0x19BC, uint32_t, unitsPickedToo);
    EXE_FIELD(0x19CC, uint32_t, world);
    EXE_FIELD(0x19F0, uint32_t, sea);
    EXE_FIELD(0x19FC, uint32_t, sceneCamera);                                // the node of the scene
    EXE_FIELD(0x1ED4, uint32_t, camera);                                     // its pose
    EXE_FIELD(0x21C4, uint32_t, weather);                                    // and the time of the day
    EXE_FIELD(0x21D0, uint32_t, unitTraffic);                                // UnitTraffic: the men and paths of every ship
}; };
struct Sea { union { EXE_FIELD(0xA8, uint32_t, waves); }; };                  // the wave field (ocean/field.cpp WaterOfWorld)
struct PlayerRecord { union { EXE_FIELD(0x28, uint32_t, side); }; };
struct UnitNode { uint32_t before, next, unit; };
struct Optics { union { EXE_FIELD(0x38, float, zoom); }; };
struct Mission { union { EXE_FIELD(0x90C, Text, sceneFile); }; };
struct World { union { EXE_FIELD(0x18, Chain, firstChain); EXE_FIELD(0x30, Chain, everything); }; };   // chain 6 = the ships
struct SightTable { union { EXE_FIELD(0xDE4, int32_t, enemyReports); }; };   // of one side: how many, then the first node
struct DayClock { union {                                                    // WeatherConfig (WeatherConfig_LoadGlobals 444D20; weapons/realism.h DayClock)
    EXE_FIELD(0x04, float, hour);
    EXE_FIELD(0x08, float, morningStart);
    EXE_FIELD(0x0C, float, morningEnd);
    EXE_FIELD(0x10, float, eveningStart);
    EXE_FIELD(0x14, float, eveningEnd);
    EXE_FIELD(0x18, float, nightVisibility);
    EXE_FIELD(0x34, float, weatherModifier);
}; };
struct SettingsOfLua { union {                                               // GameSettings_LoadFromLuaGlobals (424C40)
    EXE_FIELD(0x3AC, float, fireTickDamage);                                 // hull points a second
    EXE_FIELD(0x3B0, float, waterTickDamage);
    EXE_FIELD(0x4BC, float, submarineAirNeeded);                             // below: it must surface
    EXE_FIELD(0x4C0, float, submarineAirEnough);
}; };
struct ScoreSettings { union { EXE_FIELD(0x20, uint32_t, damageFactors); }; };   // by difficulty, then network games

struct Node { union {                                                        // of the scene (effects, models, cameras)
    EXE_FIELD(0x5C, uint32_t, flags);                                        // 2 = world is fresh
    EXE_FIELD(0xAC, float, visibility);                                      // B6DA70 SceneNode_SetVisibilityFactor; 0 = hidden with all below it
    EXE_FIELD(0xF0, Axes, world);
}; };
struct FlagModel { union { EXE_FIELD(0x18C, Text, name); EXE_FIELD(0x194, uint32_t, cloth); }; };        // a Node
struct FlagCloth { union {
    EXE_FIELD(0x08, uint32_t, points);
    EXE_FIELD(0x3C, int32_t, columns);
    EXE_FIELD(0x40, int32_t, rows);
    EXE_FIELD(0x5C, float, columnGap);
    EXE_FIELD(0x64, FourFloats, textureCorners);
}; };
struct FoamPart { union { EXE_FIELD(0x10, uint32_t, effect); EXE_FIELD(0x34, uint32_t, trail); }; };     // FoamInstance
struct PointEffect { union { EXE_FIELD(0x3C, Vector3, place); EXE_FIELD(0x84, uint32_t, templateRow); }; };
struct EffectTemplate { union { EXE_FIELD(0x18, int32_t, number); EXE_FIELD(0x1C, Text, name); }; };           // a row of effects.lua

struct Entity { union {                                                      // everything in the world (units/units.h Entity)
    EXE_FIELD(0x30, uint32_t, inWhichWorld);                                 // World
    EXE_FIELD(0x3C, uint32_t, parent);
    EXE_FIELD(0x44, uint32_t, nextPart);
    EXE_FIELD(0x48, uint32_t, firstPart);
    EXE_FIELD(0x54, int32_t, side);
    EXE_FIELD(0x58, int32_t, nation);
    EXE_FIELD(0x5C, uint8_t, inWorld);
    EXE_FIELD(0x5D, uint8_t, dead);
    EXE_FIELD(0x5E, uint8_t, removed);
    EXE_FIELD(0x60, uint8_t, hidden);
    EXE_FIELD(0x74, Axes, local);
    EXE_FIELD(0xC4, int32_t, exactKind);
    EXE_FIELD(0xC8, uint8_t, poseIsFresh);
    EXE_FIELD(0xCC, Axes, world);
}; };
struct KnownToSide { uint32_t unknown0, before, now, unknownC; uint8_t useNow; uint8_t unknown11[35]; };   // how well a side knows it, 2 = identified (right click 523130)
static_assert(sizeof(KnownToSide) == 52);
struct Squadron { union { EXE_FIELD(0x3CC, uint32_t, planeCount); EXE_FIELD(0x3D0, uint32_t, planes); }; };
struct Unit { union {                                                        // an Entity: ships, planes, buildings (ships/ship_types.h)
    EXE_FIELD(0x180, int32_t, player);
    EXE_FIELD(0x1E8, KnownToSide, known);                                    // one per side
    EXE_FIELD(0x2B0, uint32_t, attackerWatcher);                             // the exe's TargetWatcher on the last attacker (role_attacker.cpp)
    EXE_FIELD(0x310, uint8_t, vehiclePart);                                  // the second base class starts here
    EXE_FIELD(0x348, uint32_t, sections);                                    // the damage sections of its class: a list of DamageSection addresses
    EXE_FIELD(0x34C, uint32_t, sectionsEnd);
    EXE_FIELD(0x538, uint32_t, unitClass);
}; };
struct Repair { uint32_t shell[30]; };                                       // the exe's place only: its numbers live in ships/repair_orders.h (RepairOrders), the old words stay 0. Read the fire through fn_939F70
struct DamageSection { union { EXE_FIELD(0x04, int32_t, part); EXE_FIELD(0x24, uint32_t, fireEffect); }; };  // FireEfx of the class table: an EffectTemplate
struct Ship { union {                                                        // a Unit
    EXE_FIELD(0x4A4, uint32_t, modelNode);
    EXE_FIELD(0x828, float, sinkingSeconds);
    EXE_FIELD(0xA20, Repair, repair);
    EXE_FIELD(0x1018, uint32_t, body);                                       // BodyControl
    EXE_FIELD(0x104C, int32_t, spareTorpedoes);                              // the stock its tubes load from
    EXE_FIELD(0x1200, FourFloats, depths);                                   // of a submarine: the heights of its levels
    EXE_FIELD(0x1268, int32_t, depthWanted);
    EXE_FIELD(0x127C, float, air);                                           // 1 = full
    EXE_FIELD(0x1280, uint8_t, airIsUnlimited);
}; };
struct BodyControl { union { EXE_FIELD(0x1C, uint32_t, unit); EXE_FIELD(0x2C, uint32_t, body); }; };
struct PhysicsBody { union { EXE_FIELD(0x18, Vector3, forward); }; };        // the third row of its pose
struct Shot { union { EXE_FIELD(0x174, uint32_t, bulletClass); }; };         // of a gun
struct BulletClass { union {                                                 // a row of Bullets[] (BulletClass_ReadLuaFields 6E8770)
    EXE_FIELD(0xAC, float, damageMin);
    EXE_FIELD(0xB0, float, damageMax);
    EXE_FIELD(0xBC, float, waterSeconds);                                    // WaterDamage
    EXE_FIELD(0xC0, float, fireSeconds);                                     // FireDamage
    EXE_FIELD(0xC4, float, fireChance);                                      // FireChance / 100
    EXE_FIELD(0xC8, uint8_t, lookIsReady);                                   // its model and effects are resolved (slot 5 has run)
}; };
struct ShotOrigin { union { EXE_FIELD(0xAC, uint32_t, shooter); }; };        // what fired: the unit

struct VehicleClass { union {                                                // a row of VehicleClass[] (ships/ship_types.h BuildingClass)
    EXE_FIELD(0x4C, float, armour);
    EXE_FIELD(0x50, uint32_t, model);
    EXE_FIELD(0x54, uint32_t, nameKey);
    EXE_FIELD(0x70, int32_t, number);                                        // the row (964F5C writes it)
    EXE_FIELD(0xA0, float, length);                                          // metres
    EXE_FIELD(0xA4, float, width);
    EXE_FIELD(0xB0, float, mass);
    EXE_FIELD(0xAC, float, damageMin);
    EXE_FIELD(0xB0, float, damageMax);
    EXE_FIELD(0xBC, float, waterSeconds);                                    // WaterDamage
    EXE_FIELD(0xC0, float, fireSeconds);                                     // FireDamage
    EXE_FIELD(0xC4, float, fireChance);                                      // FireChance / 100
}; };
struct HullModel { union { EXE_FIELD(0x28, Vector3, boxLow); EXE_FIELD(0x34, Vector3, boxHigh); }; };
struct ShipClass { union {                                                   // a VehicleClass
    EXE_FIELD(0x6DC, Items, paths);                                          // the walking paths of its table ("Traffic"), 80 bytes each
    EXE_FIELD(0x6EC, Items, places);                                         // of the men and things on deck, 64 bytes each
    EXE_FIELD(0x6FC, Items, records);
    EXE_FIELD(0x838, float, airRunOutTime);                                  // of a submarine class, seconds
    EXE_FIELD(0x83C, float, airReloadTime);
}; };
struct PlaneClass { union { EXE_FIELD(0x184, float, stallSpeed); EXE_FIELD(0x1FC, float, restHeight); }; };      // the origin over the ground on its wheels
struct CollisionBody { union { EXE_FIELD(0x0C, float, radius); }; };         // what function 18 of a collision shape answers
struct PostRecord { union { EXE_FIELD(0x0C, Items, animations); EXE_FIELD(0x18, uint32_t, post); }; };      // a man's: animation name -> weight, a map (? its words)

struct Soldier { union { EXE_FIELD(0x188, uint32_t, soldierClass); }; };     // an Entity
struct SoldierClass { union { EXE_FIELD(0x04, Text, name); }; };
struct IdleActors { union {                                                  // ShipIdleActors: the men on deck of one ship
    EXE_FIELD(0x20, uint32_t, ship);
    EXE_FIELD(0x24, int32_t, posts);                                         // how many
    EXE_FIELD(0x74, uint32_t, figures);
    EXE_FIELD(0x78, uint32_t, figuresEnd);
    EXE_FIELD(0x80, uint32_t, skipSize);                                     // bits of the men to leave out: the size, then their words
}; };
struct UnitPath { union { EXE_FIELD(0x84, float, clock); EXE_FIELD(0x130, float, pace); EXE_FIELD(0x14C, uint32_t, ship); }; };          // UnitPathRuntime
struct Gun { union {
    EXE_FIELD(0x3B8, uint8_t, destroyed);
    EXE_FIELD(0x3CC, uint32_t, muzzleNode);
    EXE_FIELD(0x3F0, uint32_t, unit);
    EXE_FIELD(0x3F4, uint32_t, gunClass);
    EXE_FIELD(0x448, int32_t, barrels);
    EXE_FIELD(0x480, float, yaw);                                            // of the barrels in the ship, + to port (a turret counts the other way round)
}; };
struct GunClass { union { EXE_FIELD(0x54, uint32_t, name); EXE_FIELD(0x80, int32_t, category); EXE_FIELD(0x9C, uint32_t, muzzles); }; };      // muzzles: first, end

struct View { union {                                                        // owners::view: the screens over the running mission
    EXE_FIELD(0x4C, uint32_t, optics);                                       // of the player: Optics
    EXE_FIELD(0x78, uint32_t, shipScreen);
    EXE_FIELD(0xCC, uint32_t, pickScreen);
}; };
struct ShipScreen { union { EXE_FIELD(0x34, uint32_t, page); EXE_FIELD(0x18C, uint8_t, hitMarks); }; };
struct PickScreen { union { EXE_FIELD(0x4C, uint32_t, unit); }; };           // the unit under the crosshair
struct PlaneScreen { union { EXE_FIELD(0xB4, uint32_t, page); EXE_FIELD(0x168, uint32_t, plane); }; };           // HudPlaneScreen
struct Widget { union { EXE_FIELD(0x94, float, overbright); }; };             // the shader's cOverbrightFactor
struct ScreenSettings { union { EXE_FIELD(0x14, uint32_t, width); EXE_FIELD(0x18, uint32_t, height); EXE_FIELD(0x1E, uint8_t, fullScreen); EXE_FIELD(0x78, uint32_t, sizePlace); }; };   // the game's settings: the picture's size, its place in the list of sizes
#undef EXE_FIELD
static_assert(offsetof(Ship, depths) == 0x1200 && offsetof(FlagCloth, textureCorners) == 0x64 && offsetof(Entity, world.place) == 0xFC &&
              offsetof(World, firstChain) == 0x18 && offsetof(Ship, repair) == 0xA20 && sizeof(Repair) == 0x78 && sizeof(Chain) == 0xC && sizeof(Axes) == 0x40);

// The low and the high 64 KB of the 32-bit space hold nothing: a word there is no object (a number, a freed or an unset field).
constexpr uint32_t kNoObjectBelow = 65536u, kNoObjectFrom = 4294901760u;
inline bool plausible(uint32_t address) { return address >= kNoObjectBelow && address < kNoObjectFrom; }
}  // namespace exe_fields
#ifdef _MSC_VER
#pragma warning(pop)
#endif
