// plane_fx_component_step.cpp - one step of what one hears and sees of a plane's engines (7EB380): the throttle and the engine
// speed follow the pilot's lever, the engines start and fall quiet with the flight state, each engine turns with the power, and
// the four sounds get their values: the engine (volume, Doppler pitch, "rpm", "load", "Pass" when the plane flies by the camera),
// the dive siren and two sounds that follow the plane's speed share in a dive.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/vectors.h"
#include "own/hot_node.h"
#include <cmath>
#include <cstring>

namespace planes_plane_fx_component_step {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;
namespace rdata = ::game::exe::var::rdata;
namespace ultra = ::game::exe::var::ultra;

// ---- the game's objects, the fields used here
struct Parent { u8 unknown00[0xCC]; Matrix world; };                      // CC
static_assert(offsetof(Parent, world) == 0xCC);
struct PlaneClass { u8 unknown00[0x188]; float topSpeed; };               // 188
static_assert(offsetof(PlaneClass, topSpeed) == 0x188);
struct Plane {
    u8 unknown00[0x3C]; Ref<Parent> parent;                               // 3C what the plane stands on, or null
    u8 unknown40[0x1D]; u8 hasSiren;                                      // 5D
    u8 unknown5E[0x16]; Matrix local;                                     // 74
    u8 unknownB4[0x14]; u8 worldFresh;                                    // C8
    u8 unknownC9[3]; Matrix world;                                        // CC, its place at FC
    u8 worldMoved;                                                        // 10C
    u8 unknown10D[0x42B]; Ref<PlaneClass> cls;                            // 538
    u8 unknown53C[0x1F0]; u8 flight[4];                                   // 72C the flight state (virtual slot 14: flies)
    u8 unknown730[0x1D0]; s32 state;                                      // 900
    u8 unknown904[0xEC]; float lever;                                     // 9F0 the throttle the pilot asks for
    u8 unknown9F4[4]; u8 boosted;                                         // 9F8
    u8 unknown9F9[0x1CF]; u8 keptRunning;                                 // BC8
    u8 unknownBC9[0x5B]; u8 committed;                                    // C24
};
static_assert(offsetof(Plane, parent) == 0x3C && offsetof(Plane, hasSiren) == 0x5D && offsetof(Plane, local) == 0x74);
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, world) == 0xCC && offsetof(Plane, worldMoved) == 0x10C);
static_assert(offsetof(Plane, cls) == 0x538 && offsetof(Plane, flight) == 0x72C && offsetof(Plane, state) == 0x900);
static_assert(offsetof(Plane, lever) == 0x9F0 && offsetof(Plane, boosted) == 0x9F8);
static_assert(offsetof(Plane, keptRunning) == 0xBC8 && offsetof(Plane, committed) == 0xC24);

struct Camera { u8 unknown00[0x5C]; u8 flags; u8 unknown5D[0xC3]; Vec3 place; u8 unknown12C[0x8C]; Vec3 velocity; };   // 5C, 120, 1B8
static_assert(offsetof(Camera, flags) == 0x5C && offsetof(Camera, place) == 0x120 && offsetof(Camera, velocity) == 0x1B8);
struct Game { u8 unknown00[0x19FC]; Ref<Camera> camera; };                // 19FC
static_assert(offsetof(Game, camera) == 0x19FC);

// the sound settings of the mission
struct Sounds {
    u8 unknown00[0x14]; float soundSpeed; float dopplerLow; float dopplerHigh;   // 14, 18, 1C
    u8 unknown20[0x10]; float passDistance; float passTime;                      // 30, 34
};
static_assert(offsetof(Sounds, soundSpeed) == 0x14 && offsetof(Sounds, dopplerHigh) == 0x1C);
static_assert(offsetof(Sounds, passDistance) == 0x30 && offsetof(Sounds, passTime) == 0x34);

// the game's tuning: four ramps of the dive sounds over the speed share, the engine values
struct DiveRamp { float from, to, fromValue, toValue; };
struct Tuning {
    u8 unknown00[0x24];
    float windVolumeFrom, windVolumeTo;                                   // 24, 28 (values 0 .. 1)
    DiveRamp windPitch;                                                   // 2C .. 38
    float roarVolumeFrom, roarVolumeTo;                                   // 3C, 40 (values 0 .. 1)
    DiveRamp roarPitch;                                                   // 44 .. 50
    u8 unknown54[0x120]; float idlePower, fullPower;                       // 174, 178 the power at no speed and full speed
    u8 unknown17C[0x530]; float quietAt;                                  // 6AC
    u8 unknown6B0[4]; float pitchScale;                                   // 6B4
    u8 unknown6B8[0x14]; float idleVolume;                                // 6CC
};
static_assert(offsetof(Tuning, windVolumeFrom) == 0x24 && offsetof(Tuning, windPitch) == 0x2C);
static_assert(offsetof(Tuning, roarVolumeFrom) == 0x3C && offsetof(Tuning, roarPitch) == 0x44);
static_assert(offsetof(Tuning, idlePower) == 0x174 && offsetof(Tuning, fullPower) == 0x178 && offsetof(Tuning, quietAt) == 0x6AC);
static_assert(offsetof(Tuning, pitchScale) == 0x6B4 && offsetof(Tuning, idleVolume) == 0x6CC);

struct Engine;                                                            // virtual slot 4: step(power, seconds)
struct SoundHandle;                                                       // virtual slot 7: set(name, value)
struct EngineSound { u8 unknown00[0x10]; Ref<SoundHandle> handle; u8 unknown14[8]; float pitch; float offset; u8 unknown24[4]; float volume; };
static_assert(offsetof(EngineSound, handle) == 0x10 && offsetof(EngineSound, pitch) == 0x1C);
static_assert(offsetof(EngineSound, offset) == 0x20 && offsetof(EngineSound, volume) == 0x28 && sizeof(EngineSound) == 0x2C);
struct Throttle { float value, rate, target; };                           // value steps to the target by rate per second

// the engines of a plane with their sounds (PlaneFxComponent)
struct Engines {
    u32 table; Ref<Plane> plane; Ref<Ref<Engine>> items; s32 count;      // 4, 8, C
    u8 unknown10[4]; u8 isLoud;                                           // 14 the engines run and are heard
    u8 unknown15[3]; Throttle throttle;                                   // 18
    float changeDelay; u8 flies; u8 unknown29[3]; float changeSeconds;    // 24, 28, 2C
    float loudness, speed, speedWanted, speedRate;                        // 30, 34, 38, 3C
    float quietSeconds, sirenSeconds;                                     // 40, 44
    EngineSound engine, siren, wind, roar;                                // 48, 74, A0, CC
};
static_assert(offsetof(Engines, plane) == 4 && offsetof(Engines, count) == 0xC && offsetof(Engines, isLoud) == 0x14);
static_assert(offsetof(Engines, throttle) == 0x18 && offsetof(Engines, changeDelay) == 0x24 && offsetof(Engines, flies) == 0x28);
static_assert(offsetof(Engines, changeSeconds) == 0x2C && offsetof(Engines, loudness) == 0x30 && offsetof(Engines, speedRate) == 0x3C);
static_assert(offsetof(Engines, quietSeconds) == 0x40 && offsetof(Engines, sirenSeconds) == 0x44);
static_assert(offsetof(Engines, engine) == 0x48 && offsetof(Engines, siren) == 0x74 && offsetof(Engines, wind) == 0xA0);
static_assert(offsetof(Engines, roar) == 0xCC);

// ---- the exe's frame words (from entry - 156); callees get the addresses of offset, velocity and turned. The exe reuses
// several words for more than one value: the names say the main one.
struct Work {
    float scratch;                                                        // -9C
    float volume;                                                         // -98 (first the engine speed, at the end the speed share)
    float load;                                                           // -94 (at the end a dive ramp)
    float power;                                                          // -90 the power the engines get (then distances, Doppler)
    float distanceNow;                                                    // -8C
    Vec3 offset;                                                          // -88 from the camera
    Vec3 before;                                                          // -7C the place one step ago (-7C also a double, and a sum)
    float diveRamp;                                                       // -70
    Vec3 step;                                                            // -6C the way of one step, then the camera's place
    Vec3 place;                                                           // -60 the relative velocity, then the plane's place
    float fromCameraY, fromCameraX;                                       // -54, -50
    Vec3 velocity;                                                        // -4C
    Matrix turned;                                                        // -40
};
static_assert(offsetof(Work, offset) == 0x14 && offsetof(Work, before) == 0x20 && offsetof(Work, step) == 0x30);
static_assert(offsetof(Work, fromCameraY) == 0x48 && offsetof(Work, velocity) == 0x50 && offsetof(Work, turned) == 0x5C);
static_assert(sizeof(Work) == 156);

constexpr u32 kFrameBytes = 172;                                          // sub esp,9Ch and four pushed registers
constexpr s32 kWorkAt = -156;
constexpr int kFliesSlot = 14, kIsKindSlot = 23, kVelocitySlot = 13, kSpeedSlot = 14, kEngineStepSlot = 4, kSoundSetSlot = 7;
constexpr u32 kCarrierPlane = 23;
constexpr u8 kCameraWorldFresh = 2;
constexpr u32 kBoostMilliseconds = 500;
enum PlaneState : s32 { kDiving = 4, kDiving2 = 5, kDiving3 = 6, kDiving4 = 7 };   // ? the states that hear the dive sounds

constexpr u32 kPrecisionBits = 768;                                      // the precision field of the x87 control word; 0 = 24 bits

// every x87 result rounded as the exe's control word says: 24 bits (the device thread) or 53 bits (the workers)
struct X87 {
    bool bits24;
    double operator()(double x) const { return bits24 ? hot::roundTo24Bits(x) : x; }
};

float fl(u32 address) { return global<float>(address); }
double dbl(u32 address) { return global<double>(address); }
float rounded(double v) { return static_cast<float>(v); }
float ramp(float a, float b, float c, float d, float e) { return callFloat(fn::math::rampThroughTwo, 0, {a, b, c, d, e}); }
// a callee's st0 as the exe uses it before any store (not rounded to float)
double callRaw(u32 function, Word self, std::initializer_list<Word> arguments = {}) {
    Cpu& c = cpu();
    call(function, self, arguments);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}
// the length of a vector as the exe adds its squares (the sum stored as a float in slot); 0 for a very short one
float lengthOf(const X87& r, const Vec3& v, float& slot) {
    slot = rounded(r(r(r(double(v.y) * v.y) + r(double(v.x) * v.x)) + r(double(v.z) * v.z)));
    if (!(slot > dbl(rdata::rdata_CE3820))) return 0.0f;                   // 1e-10
    slot = rounded(r(std::sqrt(double(slot))));
    return slot;
}
Vec3 difference(const X87& r, const Vec3& a, const Vec3& b) {             // each part rounded to a float
    return {rounded(r(double(a.x) - b.x)), rounded(r(double(a.y) - b.y)), rounded(r(double(a.z) - b.z))};
}
// the plane's world matrix, made again when it is old: the local one, on what the plane stands on
void freshWorld(Plane* plane, Work& w) {
    if (plane->worldFresh != 0) return;
    if (plane->parent) call(fn::entity::refreshWorld, plane->parent.get());
    u32 world = addressOf(&plane->local);
    const u32 parent = plane->parent.address;                             // the exe adds in 32 bits
    if (parent != 0) world = call(fn::ship::multiplied, &plane->local, {&w.turned, parent + static_cast<u32>(offsetof(Parent, world))});
    call(fn::other::BSP_Matrix_Copy4x4X87, &plane->world, {world});
    plane->worldFresh = 1;
    plane->worldMoved = 0;
}
void setSound(EngineSound& sound, u32 name, float value) {
    if (sound.handle) callVirtual(sound.handle.get(), kSoundSetSlot, {name, value});
}

// the throttle follows the lever; the engine speed follows the throttle, its rate of change held to +-1.6 and to 3 times the
// way still to go; the load comes from the rate, 0 .. 1
void throttleAndLoad(const X87& r, Engines* self, float seconds, Work& w) {
    self->throttle.target = x87Copy(self->plane->lever);
    w.scratch = rounded(r(double(self->throttle.rate) * seconds));
    call(fn::math::stepTowards, &self->throttle, {x87Copy(self->throttle.target), w.scratch});
    w.scratch = self->throttle.value;
    self->speedWanted = w.scratch;
    const double push = r(r(double(w.scratch) - self->speed) * dbl(rdata::rdata_CE3D40));   // 0.8
    self->speedRate = rounded(r(r(push * seconds) + self->speedRate));
    w.load = self->speedRate;
    float rate = w.load;
    if (dbl(rdata::rdata_D086A0) > rate) rate = fl(rdata::rdata_D08698);  // -1.6
    else if (rate > dbl(rdata::rdata_CE3D48)) rate = fl(rdata::rdata_D06BB4);   // 1.6
    self->speedRate = rate;

    w.scratch = x87Copy(self->speedWanted);
    w.volume = x87Copy(self->speed);
    const bool rising = w.scratch > w.volume;
    w.load = rounded(r(r(double(w.scratch) - w.volume) * dbl(rdata::rdata_D7A2B0)));   // 3
    if (rising ? self->speedRate > w.load : w.load > self->speedRate) self->speedRate = w.load;

    w.scratch = x87Copy(self->speedRate);
    self->speed = rounded(r(double(w.volume) + r(seconds * double(w.scratch))));
    w.load = rounded(r(r(double(w.scratch) * dbl(rdata::rdata_D08690)) + dbl(rdata::rdata_D7A280)));   // rate * 2.7 + 0.5
    if (0.0 > w.load) w.load = 0.0f;
    else if (w.load > fl(rdata::rdata_D7A24C)) w.load = fl(rdata::rdata_D7A24C);   // 1
}

// the flight state of the plane is taken over when it has stayed for changeDelay seconds
void followFlightState(const X87& r, Engines* self, float seconds, Work& w) {
    Plane* plane = self->plane.get();
    const u8 flies = static_cast<u8>(callVirtual(plane->flight, kFliesSlot));
    if (flies == self->flies) {
        self->changeSeconds = 0.0f;
        return;
    }
    w.scratch = rounded(r(double(self->changeSeconds) + seconds));
    self->changeSeconds = w.scratch;
    if (w.scratch > self->changeDelay) self->flies = flies;
}

// the engines must be loud: the plane flies, and it is no carrier plane, or it is kept running or committed
bool mustBeLoud(Engines* self) {
    if (self->flies == 0) return false;
    Plane* plane = self->plane.get();
    if (plane->keptRunning != 0) return true;
    if (!(callVirtual(plane, kIsKindSlot, {kCarrierPlane}) & 255)) return true;
    return plane->committed != 0;
}

// loud engines grow louder; the power follows the speed. They fall quiet after 3 seconds without speed when they need not be loud
void stepLoud(const X87& r, Engines* self, float seconds, bool loud, const Tuning* tuning, Work& w) {
    w.power = rounded(r(double(self->loudness) + seconds));
    const float loudness = 1.0 > w.power ? w.power : fl(rdata::rdata_D7A24C);
    w.volume = x87Copy(self->speed);
    self->loudness = loudness;
    w.power = ramp(0.0f, x87Copy(tuning->idlePower), 1.0f, x87Copy(tuning->fullPower), w.volume);
    if (!loud && w.volume == 0.0f) {
        w.volume = rounded(r(double(self->quietSeconds) + seconds));
        self->quietSeconds = w.volume;
        if (!(w.volume > fl(rdata::rdata_CE3854))) return;                // 3 seconds
        self->isLoud = 0;
        self->quietSeconds = 0.0f;
        call(fn::planes::BSP_PlaneFxComponent_StopAllEffects, self);
        return;
    }
    self->quietSeconds = 0.0f;
}

// quiet engines fade out; they start when they must be loud, or after 1 second with speed
void stepQuiet(const X87& r, Engines* self, float seconds, bool loud, Work& w) {
    w.volume = rounded(r(double(self->loudness) - seconds));
    const float loudness = w.volume > 0.0 ? w.volume : 0.0f;
    w.volume = rounded(r(seconds + double(self->quietSeconds)));
    self->loudness = loudness;
    self->quietSeconds = w.volume;
    if (loud || (w.volume > fl(rdata::rdata_D7A24C) && self->speed > 0.0f)) {
        if (!(seconds > 0.0f)) return;
        call(fn::planes::startSound, &self->engine, {1});
        call(fn::planes::startLoops, self);
        self->isLoud = 1;
        w.power = 0.0f;
        self->quietSeconds = 0.0f;
        return;
    }
    if (loudness == 0.0f) {
        call(fn::other::BSP_EffectHolder_StopEffectC_007e1b30, &self->engine);
        call(fn::planes::BSP_PlaneFxComponent_StopAllEffects, self);
    }
}

// an .ultra patch of ours (1252604): for half a second after the player's plane was boosted, its engines get more power
void boostPower(Engines* self, float& power) {
    Plane* plane = self->plane.get();
    if (plane == nullptr || addressOf(plane) != global<u32>(ultra::ultra_1253088)) return;
    const u32 now = call(global<u32>(var::import::kernel32_GetTickCount), 0);
    if (now - global<u32>(ultra::ultra_125308C) > kBoostMilliseconds) return;
    float speed = global<float>(ultra::ultra_125309C);
    if (!(speed > fl(ultra::ultra_1252150))) speed = fl(ultra::ultra_1252150);
    float share = fl(ultra::ultra_1252170);
    speed /= fl(ultra::ultra_1252184);
    if (!(share < speed)) share = speed;
    float most = power;
    if (!(most < fl(ultra::ultra_1252168))) most = fl(ultra::ultra_1252168);
    const float lowest = share * fl(ultra::ultra_1252160);
    const float gain = share * fl(ultra::ultra_125215C);
    float boosted = fl(ultra::ultra_1252168) - most;
    boosted *= gain;
    boosted += power;
    float result = lowest > boosted ? lowest : boosted;
    if (plane->boosted != 0) result *= fl(ultra::ultra_125216C);
    power = result;
}

// the engine's volume: full while it must be loud, else the idle volume less what the speed takes away
float engineVolume(const X87& r, Engines* self, bool loud, const Tuning* tuning, Work& w) {
    if (loud) return fl(rdata::rdata_D7A24C);
    double volume;
    if (self->isLoud == 0) volume = r(double(tuning->idleVolume) - dbl(rdata::rdata_D7A210));
    else {
        const double idle = double(tuning->idleVolume);                     // the exe keeps it as a double in its frame
        std::memcpy(&w.before.x, &idle, sizeof idle);
        const double taken = callRaw(fn::math::rampThroughTwo, 0, {0.0f, 1.0f, x87Copy(tuning->quietAt), 0.0f, x87Copy(self->speed)});
        double kept;
        std::memcpy(&kept, &w.before.x, sizeof kept);
        volume = r(kept - taken);
    }
    w.power = rounded(volume);
    return 1.0 > w.power ? w.power : fl(rdata::rdata_D7A24C);
}

// Doppler: how fast the plane comes nearer to the camera, against the speed of sound, held to the mission's limits; the plane's
// place one step ago comes from its velocity relative to the camera's
void dopplerPitch(const X87& r, Engines* self, float seconds, const Tuning* tuning, Work& w) {
    const Camera* listener = global<Ref<Game>>(var::theGame)->camera.get();
    Plane* plane = self->plane.get();
    const u32 velocity = callVirtual(plane, kVelocitySlot, {&w.offset});
    w.place = difference(r, *x32::gp<Vec3>(velocity), listener->velocity);
    w.step = {rounded(r(double(w.place.x) * seconds)), rounded(r(double(w.place.y) * seconds)), rounded(r(seconds * double(w.place.z)))};
    freshWorld(plane, w);
    w.before.x = rounded(r(double(plane->world.place.v.x) - w.step.x));
    w.before.y = rounded(r(double(plane->world.place.v.y) - w.step.y));
    const float placeZ = plane->world.place.v.z;
    plane = self->plane.get();
    w.before.z = rounded(r(double(placeZ) - w.step.z));
    freshWorld(plane, w);
    w.place = plane->world.place.v;

    Camera* camera = global<Ref<Game>>(var::theGame)->camera.get();
    if (!(camera->flags & kCameraWorldFresh)) call(fn::node::refreshWorld, camera);
    w.step = {x87Copy(camera->place.x), x87Copy(camera->place.y), x87Copy(camera->place.z)};
    w.offset = difference(r, w.before, w.step);
    w.power = lengthOf(r, w.offset, w.scratch);                              // distance one step ago
    w.fromCameraX = rounded(r(double(w.place.x) - w.step.x));
    w.offset.x = w.fromCameraX;
    w.fromCameraY = rounded(r(double(w.place.y) - w.step.y));
    w.offset.y = w.fromCameraY;
    w.scratch = rounded(r(double(w.place.z) - w.step.z));
    w.offset.z = w.scratch;
    w.distanceNow = lengthOf(r, w.offset, w.distanceNow);

    const Sounds* sounds = global<Ref<Sounds>>(var::mission::sounds).get();
    const double closing = r(r(r(double(w.power) - w.distanceNow) / seconds) / sounds->soundSpeed);
    float doppler = sounds->dopplerHigh;
    w.before.x = doppler;
    w.power = rounded(closing);
    w.distanceNow = x87Copy(sounds->dopplerLow);
    if (w.distanceNow > w.power) doppler = w.distanceNow;
    else if (!(w.power > w.before.x)) doppler = w.power;
    w.power = doppler;
    self->engine.volume = w.volume;
    w.before.x = rounded(r(r(double(doppler) + dbl(rdata::rdata_D7A210)) * tuning->pitchScale));
    self->engine.pitch = w.before.x;
}

// "Pass": the plane comes nearest to the camera within 0.3 seconds of the mission's pass time, and nearer than its pass distance
float passValue(const X87& r, Engines* self, Work& w) {
    w.offset = difference(r, w.step, w.place);
    callVirtual(self->plane.get(), kVelocitySlot, {&w.velocity});
    const Vec3& v = w.velocity;
    w.before.x = rounded(r(r(r(double(v.y) * v.y) + r(double(v.x) * v.x)) + r(double(v.z) * v.z)));
    double nearestIn = dbl(rdata::rdata_CE4BD8);                          // 10000 seconds when it stands
    if (w.before.x > 0.0) {
        const float squared = w.before.x;
        w.before.x = rounded(r(r(r(double(v.x) * w.offset.x) + r(double(v.y) * w.offset.y)) + r(double(v.z) * w.offset.z)));
        nearestIn = r(double(w.before.x) / squared);
    }
    w.before.x = rounded(nearestIn);
    const Sounds* sounds = global<Ref<Sounds>>(var::mission::sounds).get();
    w.load = rounded(r(double(w.before.x) - r(double(sounds->passTime) * dbl(rdata::rdata_D7A280))));
    w.distanceNow = w.load > 0.0 ? w.load : fl(rdata::rdata_D7A208) - w.load;   // -0 - load
    if (!(dbl(rdata::rdata_D04368) > w.distanceNow)) return 0.0f;
    w.offset = {w.fromCameraX, w.fromCameraY, w.scratch};
    w.scratch = lengthOf(r, w.offset, w.before.x);
    if (!(sounds->passDistance > w.scratch)) return 0.0f;
    return fl(rdata::rdata_CE54A0);                                       // 0.2
}

// the dive sounds: the siren starts after 2 seconds of a fast dive and stays 30 seconds; wind and roar follow the speed share
void diveSounds(const X87& r, Engines* self, float seconds, const Tuning* tuning, Work& w) {
    Plane* plane = self->plane.get();
    const PlaneClass* cls = plane->cls.get();
    w.volume = rounded(r(callRaw(x32::m32(*reinterpret_cast<const u32*>(plane) + 4 * kSpeedSlot), plane) / cls->topSpeed));
    if (self->plane->hasSiren != 0) {
        w.scratch = rounded(r(seconds + double(self->sirenSeconds)));
        self->sirenSeconds = w.scratch;
        if (dbl(rdata::rdata_CE7630) > w.scratch) {                       // 30
            if (w.scratch >= fl(rdata::rdata_CE3958) && w.volume > fl(rdata::rdata_CE3D30)) {   // 2 seconds, share 0.6
                call(fn::planes::startSound, &self->siren, {1});
                self->siren.offset = 0.0f;
                self->siren.volume = 0.0f;
                self->sirenSeconds = fl(rdata::rdata_CE38C8);             // 30
            }
        } else {
            w.before.x = rounded(r(seconds + double(w.scratch)));
            self->sirenSeconds = w.before.x;
            w.scratch = rounded(r(r(double(w.before.x) - dbl(rdata::rdata_CE7630)) * dbl(rdata::rdata_CE3D40)));
            self->siren.volume = 1.0 > w.scratch ? w.scratch : fl(rdata::rdata_D7A24C);
        }
    }
    w.load = ramp(x87Copy(tuning->windVolumeFrom), 0.0f, x87Copy(tuning->windVolumeTo), 1.0f, w.volume);
    w.diveRamp = ramp(x87Copy(tuning->windPitch.from), x87Copy(tuning->windPitch.fromValue), x87Copy(tuning->windPitch.to),
                      x87Copy(tuning->windPitch.toValue), w.volume);
    call(fn::planes::startSound, &self->wind, {0});
    self->wind.volume = w.load;
    self->wind.pitch = w.diveRamp;
    w.load = ramp(x87Copy(tuning->roarVolumeFrom), 0.0f, x87Copy(tuning->roarVolumeTo), 1.0f, w.volume);
    w.diveRamp = ramp(x87Copy(tuning->roarPitch.from), x87Copy(tuning->roarPitch.fromValue), x87Copy(tuning->roarPitch.to),
                      x87Copy(tuning->roarPitch.toValue), w.volume);
    call(fn::planes::startSound, &self->roar, {0});
    self->roar.volume = w.load;
    self->roar.pitch = w.diveRamp;
}

bool hearsDive(const Plane* plane) {
    if (plane == nullptr) return false;
    const s32 state = plane->state;
    return state == kDiving4 || state == kDiving3 || state == kDiving || state == kDiving2;
}

// 7EB380
// one step of seconds. The answer is the eax the exe has at its end (the last sound's step).
u32 step(Engines* self, float seconds) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    Work& w = frameWord<Work>(entry, kWorkAt);
    const X87 r{(cpu().cw & kPrecisionBits) == 0};

    throttleAndLoad(r, self, seconds, w);
    const Tuning* tuning = call<const Tuning*>(fn::settings::tuning, 0);
    followFlightState(r, self, seconds, w);
    const bool loud = mustBeLoud(self);
    w.power = 0.0f;
    if (self->isLoud != 0) stepLoud(r, self, seconds, loud, tuning, w);
    else stepQuiet(r, self, seconds, loud, w);

    boostPower(self, w.power);
    for (s32 i = 0; i < self->count; ++i) callVirtual(self->items[i].get(), kEngineStepSlot, {x87Copy(w.power), x87Copy(seconds)});

    w.volume = engineVolume(r, self, loud, tuning, w);
    dopplerPitch(r, self, seconds, tuning, w);
    setSound(self->engine, var::text::rpm, x87Copy(self->speed));
    setSound(self->engine, var::text::load, x87Copy(w.load));
    setSound(self->engine, var::text::Pass, passValue(r, self, w));

    if (seconds > fl(rdata::rdata_D7A218) && hearsDive(self->plane.get())) diveSounds(r, self, seconds, tuning, w);

    call(fn::planes::BSP_PlaneEngineSound_StepParams, &self->engine, {x87Copy(seconds)});
    call(fn::planes::BSP_PlaneEngineSound_StepParams, &self->siren, {x87Copy(seconds)});
    call(fn::planes::BSP_PlaneEngineSound_StepParams, &self->wind, {x87Copy(seconds)});
    return call(fn::planes::BSP_PlaneEngineSound_StepParams, &self->roar, {x87Copy(seconds)});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::stepEffects), "planes_plane_fx_component_step", "PlaneFxComponent_Step", GAME_MEMBER(step)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace planes_plane_fx_component_step
