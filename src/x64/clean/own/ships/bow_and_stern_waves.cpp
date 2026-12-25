// bow_and_stern_waves.cpp - the white water at the bow and at the stern of every ship, set anew in each step. Both are effects of the class of the ship (its files
// call them BowWave and WaveStern). What decides what:
//   place     the maker of the model has drawn two points down the stem ("wave") and two down the stern ("wave_stern"). The wave stands where the line through
//             them meets the surface of the sea, so it climbs and sinks on the hull as the ship pitches and the sea rolls by
//   depth     no water between the two points: the bow hangs in the air, or a submarine has gone under. After 0.8 s of that the wave stops; with water there it starts again
//   speed     the foam is as strong as the share of the top speed the ship makes (strengthPerSpeed * speed): a slow freighter
//             at full speed foams like a destroyer at full speed
//   size      only the bow wave is told how wide, high and long the ship is, which way it points and where its rudder stands
#include "../shared/owners.h"
#include "../shared/vectors.h"
#include "../shared/views.h"
#include "../shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game {
namespace {
constexpr float kDrySeconds = 0.8f;                                        // so long a wave outlives the water under it: a short hop over a trough does not end it
constexpr int kSpeedAhead = 14;                                            // slot of the ship's class table: metres per second along the ship, below 0 = astern

struct WavePoints { Vec3 first, second; };                                 // metres, in the axes of the ship
struct ShipClass {
    union {
        FIELD(0x0A0, float, length); FIELD(0x0A4, float, width); FIELD(0x0A8, float, height);     // metres
        FIELD(0x500, float, topSpeed);                                     // metres per second
        FIELD(0x638, WavePoints, stern);
    };
};
struct WaveEffect {
    union {
        FIELD(0x2C, u32, measuresMovement);                                // 0: the movement below is given, not measured from place to place
        FIELD(0x50, float, strengthPerSpeed); FIELD(0x54, float, speed);
        FIELD(0x58, float, rudder);                                        // kept with every point of the foam trail
        FIELD(0x68, Vec3, movement);                                       // here only a direction: where the ship points
        FIELD(0x74, float, shipWidth); FIELD(0x78, float, shipHeight); FIELD(0x7C, float, shipLength);
    };
};
struct WavingShip {
    union {
        FIELD(0x0C8, u8, isWorldKnown); FIELD(0x0CC, Matrix, world);
        FIELD(0x538, Ref<ShipClass>, shipClass);
        FIELD(0x984, float, rudder);                                       // where it stands, -1 ... 1
        FIELD(0x9E8, Ref<WaveEffect>, bowWave); FIELD(0x9EC, Ref<WaveEffect>, sternWave);
        FIELD(0x9F8, float, bowIsDry); FIELD(0x9FC, float, sternIsDry);    // seconds since the wave last had water
        FIELD(0x1054, WavePoints, bow);                                    // a copy of what the class has
    };
};
struct Sea;
struct Game { union { FIELD(0x19F0, Ref<Sea>, sea); }; };
Sea* theSea() { return owners::game<Ref<Game>>()->sea.get(); }

float heightOfSea(float x, float z) { return callFloatVia(k3_0078CF20, exe::fn::sea::waveHeight, theSea(), {x, z}); }       // with the waves
void restart(WaveEffect* wave) { callVia(k3_00866B70, exe::fn::effect::stop, wave); }                                       // nothing to do while it runs
void stop(WaveEffect* wave) { callVia(k3_00867B10, exe::fn::pointEffect::stopAllParts, wave); }                             // what floats on the water fades by itself
void setPlace(WaveEffect* wave, const Vec3& place) { callVia(k3_004842C0, exe::fn::shot::touchWater, wave, {&place}); }
const Matrix& worldOf(WavingShip* ship) { return *callVia<const Matrix*>(k3_0042D7E0, exe::fn::other::BSP_EntityPose_GetWorldMatrix, ship); }
Vec3 inWorld(WavingShip* ship, const Vec3& point) {
    if (!ship->isWorldKnown) callVia(k3_00414DB0, exe::fn::entity::refreshWorld, ship);
    Vec3 out;
    callRegistersVia(k3_00439820, exe::fn::other::BSP_Vector3f_TransformProjectPoint, &out, &point, {&ship->world, 0});
    return out;
}

// the height of the sea is asked for at the first point only: both lie close together
template <class Real> float shareOfWay(float from, float to, float height) { return static_cast<float>((Real{height} - from) / (Real{to} - from)); }
Vec3 meetsSea(const WavePoints& line) {
    const Vec3 &a = line.first, &b = line.second;
    const float height = heightOfSea(a.x, a.z);
    const float share = WorkingPrecision{}.single ? shareOfWay<float>(a.y, b.y, height) : shareOfWay<double>(a.y, b.y, height);
    return a + (b - a) * share;                                            // may lie beyond the two points
}
bool isBetween(float height, float a, float b) { return (height > b && a > height) || (b > height && height > a); }

// what both waves share. False: there has been no water for too long, the wave has been stopped
bool followWater(WavingShip* ship, WaveEffect* wave, const WavePoints& points, float& isDry, float seconds, Vec3& place) {
    WavePoints line;
    line.first = inWorld(ship, points.first);
    line.second = inWorld(ship, points.second);
    place = meetsSea(line);
    if (isBetween(place.y, line.first.y, line.second.y)) {
        isDry = 0.0f;
    } else {
        isDry += seconds;
        if (isDry > kDrySeconds) {
            stop(wave);
            return false;
        }
    }
    restart(wave);
    wave->speed = callVirtualFloat(ship, kSpeedAhead);
    return true;
}

// 834820
void updateBowWave(WavingShip* ship, float seconds) {
    WaveEffect* const wave = ship->bowWave.get();
    if (!wave || !owners::game<Ref<Game>>() || !theSea()) return;
    Vec3 place;
    if (!followWater(ship, wave, ship->bow, ship->bowIsDry, seconds, place)) return;
    wave->rudder = ship->rudder;
    wave->strengthPerSpeed = 1.0f / ship->shipClass->topSpeed;
    setPlace(wave, place);
    const Matrix& world = worldOf(ship);
    wave->movement = world.front.v;
    wave->measuresMovement = 0;
    const ShipClass& kind = *ship->shipClass.get();
    wave->shipWidth = kind.width;
    wave->shipHeight = kind.height;
    wave->shipLength = kind.length;
}
// 834CC0. Unlike the bow wave it takes for granted that there is a game with a sea
void updateSternWave(WavingShip* ship, float seconds) {
    WaveEffect* const wave = ship->sternWave.get();
    if (!wave) return;
    const ShipClass& kind = *ship->shipClass.get();
    Vec3 place;
    if (!followWater(ship, wave, kind.stern, ship->sternIsDry, seconds, place)) return;
    wave->strengthPerSpeed = 1.0f / kind.topSpeed;
    setPlace(wave, place);
}
}  // namespace

static x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::UnitInstance_UpdateBowWave), "ship_waves", "update_bow_wave", GAME_MEMBER(updateBowWave)},
    {EXE_ROW(fn::ocean::UnitInstance_UpdateSternWave), "ship_waves", "update_stern_wave", GAME_MEMBER(updateSternWave)},
};
static const bool installed = install(rows);
}  // namespace game
