// plane_fx_component_step.cpp - one step of what one hears and sees of a plane's engines (7EB380): the throttle and the engine
// speed follow the pilot's lever, the engines start and fall quiet with the flight state, each engine turns with the power, and
// the four sounds get their values: the engine (volume, Doppler pitch, "rpm", "load", "Pass" when the plane flies by the camera),
// the dive siren and two sounds that follow the plane's speed share in a dive.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/vectors.h"
#include "own/hot_node.h"
#include "own/guest_field.h"
#include "own/native64/marshal_engine_power.h"
#include "engine_effects.h"
#include "airframe.h"
#include "own/shared/k3_direct.h"
#include "engine_power.h"
#include "own/generated_planes/xplanes7ec490e_calls.h"
#include "own/auto/checked_iterators.h"
#include <cmath>
#include <cstring>
#include "air_fx.h"

namespace ultra { int IniInt(const char*, const char*, int); }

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

using game::planes::Engine;
struct SoundHandle;                                                       // virtual slot 7: set(name, value)
struct EngineSound { u8 unknown00[0x10]; Ref<SoundHandle> handle; u8 unknown14[8]; float pitch; float offset; u8 unknown24[4]; float volume; };
static_assert(offsetof(EngineSound, handle) == 0x10 && offsetof(EngineSound, pitch) == 0x1C);
static_assert(offsetof(EngineSound, offset) == 0x20 && offsetof(EngineSound, volume) == 0x28 && sizeof(EngineSound) == 0x2C);

// the engines of a plane with their sounds (PlaneFxComponent)
struct Engines {
    u32 table; Ref<Plane> plane; Ref<Ref<Engine>> items; s32 count;      // 4, 8, C
    s32 capacity; u8 isLoud;                                           // 14 the engines run and are heard
    u8 unknown15[3]; float throttle, throttleRate, target;                                   // 18
    float changeDelay; u8 flies; u8 unknown29[3]; float changeSeconds;    // 24, 28, 2C
    float loudness, speed, speedWanted, speedRate;                        // 30, 34, 38, 3C
    float quietSeconds, sirenSeconds;                                     // 40, 44
    EngineSound engine, siren, wind, roar;                                // 48, 74, A0, CC
    u32 loops, loopCount, loopCapacity;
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
    const u32 base = native64::shellAddress(plane);
    const u32 local = hot::guestField(base, offsetof(Plane, local));
    const Matrix* world = pointer<Matrix>(local);
    const u32 parent = plane->parent.address;                             // the exe adds in 32 bits
    if (parent != 0) world = call<const Matrix*>(fn::ship::multiplied, local, {&w.turned, parent + static_cast<u32>(offsetof(Parent, world))});
    call(fn::other::BSP_Matrix_Copy4x4X87, hot::guestField(base, offsetof(Plane, world)), {world});
    plane->worldFresh = 1;
    plane->worldMoved = 0;
}
void setSound(void* handle, u32 name, float value) {
    if (handle) callVirtual(handle, kSoundSetSlot, {name, value});
}

using game::planes::EnginePower;
using PowerMap = native64::EnginePowerMarshal;
Owners<EnginePower>& powers() {
    static Owners<EnginePower> all;
    return all;
}
const bool powerTwins = native64::registerTwin<Engines, EnginePower, PowerMap, powers>();

EnginePower& powerOf(Engines* self) {
    return *powers().adopt(native64::shellAddress(self), [self](EnginePower& power) {
        native64::Check check;
        if (!PowerMap::importFrom(*self, power, check)) ownerStop(check.why, self);
    });
}

void publishSounds(Engines* self, const EnginePower& power) {
    self->engine.handle.address = native64::shellAddress(power.engineSound);
    self->siren.handle.address = native64::shellAddress(power.sirenSound);
    self->wind.handle.address = native64::shellAddress(power.windSound);
    self->roar.handle.address = native64::shellAddress(power.roarSound);
}
void collectSounds(Engines* self, EnginePower& power) {
    power.engineSound = self->engine.handle.get();
    power.sirenSound = self->siren.handle.get();
    power.windSound = self->wind.handle.get();
    power.roarSound = self->roar.handle.get();
}
// The four sound records (engine, siren, wind, roar) belong to the exe's sound code, which works on them in the shell: their handles start,
// stop (StopAllEffects, StopEffectC set them to 0) and end there. A body that hands them to that code is one meeting: publishSounds before,
// inside it this body and the exe use the shell's handles only, collectSounds after. The owner is never read in between: after a stop it
// still held the old handle, and a later start wrote that ended handle back into the shell (word watch 21/12: startChannel, EffectVector_Destruct).
struct SoundMeeting {
    Engines* self;
    EnginePower& power;
    const ::game::watch::Lend lend;                                       // the shell is current by design until collectSounds
    SoundMeeting(Engines* engines, EnginePower& owner)
        : self(engines), power(owner), lend((publishSounds(engines, owner), native64::shellAddress(engines)), sizeof(Engines)) {}
    ~SoundMeeting() { collectSounds(self, power); }
    SoundMeeting(const SoundMeeting&) = delete;
};
// inside a SoundMeeting only
void startChannel(EngineSound& sound, bool running) { call(fn::planes::startSound, &sound, {running}); }

Engines* beginEngines(Engines* self) {
    self->table = rdata::rdata_D05E94;
    self->items.address = self->count = self->capacity = 0;
    auto& power = *powers().make(native64::shellAddress(self));
    power.throttle = power.target = power.throttleRate = power.changeDelay = 1;
    // The constructor leaves these three words alone.
    std::memcpy(&power.speed, &self->speed, sizeof(float));
    std::memcpy(&power.speedWanted, &self->speedWanted, sizeof(float));
    std::memcpy(&power.speedRate, &self->speedRate, sizeof(float));
    self->flies = 0;
    self->changeSeconds = 0;
    {
        const ::game::watch::Lend meeting(native64::shellAddress(self), sizeof(Engines));   // the records are made in the shell; the owner takes their handles
        for (auto* sound : {&self->engine, &self->siren, &self->wind, &self->roar})
            call(fn::other::BSP_EffectVector_Construct_00D05AB8, sound);
        collectSounds(self, power);
    }
    self->loops = self->loopCount = self->loopCapacity = 0;
    return self;
}
air_fx::Pool ribbonPool;
struct Ribbon {
    Counted<CountedObject> effect{};
    int row = 0;
    ~Ribbon() { if (effect) ribbonPool.returnSlot(); }
    void stop() {
        if (effect) {
            game::planes::stopEngineEffect(effect);
            ribbonPool.returnSlot();
        }
        row = 0;
    }
    void update(int wanted, int quality, void* node, Vec3 offset) {
        if (row == wanted) return;
        stop();
        if (!wanted || !ribbonPool.take(quality)) return;
        using Handle = Counted<CountedObject>;
        OnGameStack<Handle, sizeof(Handle)> kind, made;
        OnGameStack<Vec3, sizeof(Vec3)> place;
        *place.get() = offset;
        call(fn::effects::effectById, call(fn::effects::effectKinds, 0), {kind.get(), wanted, 0u});
        if (*kind.get()) {
            // The node takes the kind reference. Keep the returned effect until emission stops.
            callRegisters(fn::planes::effectOnPart, made.get(), node, {kind.get()->get(), place.get(), 1, 0, 0});
            effect.address = made.get()->address;
        }
        if (!effect) ribbonPool.returnSlot();
        else row = wanted;
    }
};
struct FlightMist {
    Vec3 previous{};
    bool sampled = false;
    Ribbon trails[4];
};
Owners<FlightMist>& mistOwners() {
    static Owners<FlightMist> owners;
    return owners;
}
void updateMist(Engines* self, Vec3 velocity, float seconds, float distance) {
    static const air_fx::Settings settings{
        ::ultra::IniInt("air_fx", "contrails", 1) != 0, ::ultra::IniInt("air_fx", "vapour", 1) != 0,
        ::ultra::IniInt("air_fx", "quality", 2)};
    if ((!settings.contrails && !settings.vapour) || settings.quality <= 0 || !(seconds > 0)) return;
    const auto key = native64::shellAddress(self);
    auto* mist = mistOwners().of(key);
    Plane* plane = self->plane.get();
    auto* node = pointer<void>(as<game::xplanes7ec490e::Entity>(plane)->field_4A4);
    if (!self->flies || !node || !plane->cls || !(distance <= 15000)) {
        if (mist) {
            for (auto& trail : mist->trails) trail.stop();
            mist->sampled = false;
        }
        return;
    }
    if (!mist) mist = mistOwners().make(key);
    const float speed = length(velocity);
    const float normal = mist->sampled && speed > 1 ? length(cross(velocity, mist->previous)) / speed : 0;
    mist->previous = velocity;
    mist->sampled = true;
    const int row = air_fx::choose(settings, plane->world.place.v.y, distance, air_fx::load(normal, seconds),
                                   global<u8>(var::weather::isRaining) != 0);
    const auto mounts = game::planes::engineMounts(plane->cls.get());
    const int count = std::min({4, self->count, static_cast<int>(mounts.size())});
    float tip = 5.5f;
    if (row == air_fx::Tip)
        for (int i = 0; i < count; ++i) tip = std::max(tip, 1.7f * std::fabs(mounts[i].x));
    for (int i = 0; i < 4; ++i) {
        int wanted = 0;
        Vec3 place{};
        if (row == air_fx::Tip) {
            const float side = i % 2 ? 1.0f : -1.0f;
            if (i < 2) {
                wanted = row;
                place = {side * tip, 0, -0.5f};
            } else if (settings.quality > 1) {
                wanted = air_fx::Sheet;
                place = {side * tip * 0.53f, 0.25f, 0.6f};
            }
        } else if (row && i < count && !self->items[i]->isOff) {
            wanted = row;
            place = mounts[i];
            place.z -= 0.8f;
        }
        mist->trails[i].update(wanted, settings.quality, node, place);
    }
}

void stopAllEffects(Engines* self) {
    call(fn::planes::BSP_PlaneFxComponent_StopAllEffects, self);
}
void freeEngineArray(u32 data) { call(fn::crt::free, 0, {data}); }

void endEngines(Engines* self) {
    const auto key = native64::shellAddress(self);
    if (auto* mist = mistOwners().of(key)) {
        for (auto& trail : mist->trails) trail.stop();
        mistOwners().drop(key);
    }
    publishSounds(self, powerOf(self));
    const ::game::watch::Lend meeting(native64::shellAddress(self), sizeof(Engines));   // the records stop and end in the shell; the owner ends with them
    self->table = rdata::rdata_D05E94;
    stopAllEffects(self);
    for (s32 i = 0; i < self->count; ++i) {
        auto* engine = self->items[i].get();
        if (!engine) continue;
        engine->fire.set(nullptr);
        call(fn::ship::deleteSlot, 0, {engine});
    }
    call(fn::other::BSP_LiveEffectReferences_Resize, &self->loops, {0});
    freeEngineArray(self->loops);
    for (auto* sound : {&self->roar, &self->wind, &self->siren, &self->engine})
        call(fn::other::BSP_EffectVector_Destruct_00D05AB8, sound);
    call(fn::other::fn_7C3000, &self->items, {0});
    freeEngineArray(self->items.address);
    powers().drop(native64::shellAddress(self));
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
    if (w.scratch > powerOf(self).changeDelay) self->flies = flies;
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
void stepLoud(const X87& r, Engines* self, const EnginePower& power, float seconds, bool loud, const Tuning* tuning, Work& w) {
    w.power = rounded(r(double(self->loudness) + seconds));
    const float loudness = 1.0 > w.power ? w.power : fl(rdata::rdata_D7A24C);
    w.volume = x87Copy(power.speed);
    self->loudness = loudness;
    w.power = ramp(0.0f, x87Copy(tuning->idlePower), 1.0f, x87Copy(tuning->fullPower), w.volume);
    if (!loud && w.volume == 0.0f) {
        w.volume = rounded(r(double(self->quietSeconds) + seconds));
        self->quietSeconds = w.volume;
        if (!(w.volume > fl(rdata::rdata_CE3854))) return;                // 3 seconds
        self->isLoud = 0;
        self->quietSeconds = 0.0f;
        stopAllEffects(self);
        return;
    }
    self->quietSeconds = 0.0f;
}

// quiet engines fade out; they start when they must be loud, or after 1 second with speed
void stepQuiet(const X87& r, Engines* self, const EnginePower& power, float seconds, bool loud, Work& w) {
    w.volume = rounded(r(double(self->loudness) - seconds));
    const float loudness = w.volume > 0.0 ? w.volume : 0.0f;
    w.volume = rounded(r(seconds + double(self->quietSeconds)));
    self->loudness = loudness;
    self->quietSeconds = w.volume;
    if (loud || (w.volume > fl(rdata::rdata_D7A24C) && power.speed > 0.0f)) {
        if (!(seconds > 0.0f)) return;
        startChannel(self->engine, true);
        call(fn::planes::startLoops, self);
        self->isLoud = 1;
        w.power = 0.0f;
        self->quietSeconds = 0.0f;
        return;
    }
    if (loudness == 0.0f) {
        call(fn::other::BSP_EffectHolder_StopEffectC_007e1b30, &self->engine);
        stopAllEffects(self);
    }
}

// an .ultra patch of ours (1252604): for half a second after the player's plane was boosted, its engines get more power
void boostPower(Engines* self, float& power) {
    Plane* plane = self->plane.get();
    if (plane == nullptr || plane != global<Ref<Plane>>(ultra::ultra_1253088).get()) return;
    const u32 now = call(global<u32>(var::import::kernel32_GetTickCount), 0);
    if (now - global<u32>(ultra::ultra_125308C) > kBoostMilliseconds) return;
    float speed = fl(ultra::ultra_125309C);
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
float engineVolume(const X87& r, Engines* self, const EnginePower& power, bool loud, const Tuning* tuning, Work& w) {
    if (loud) return fl(rdata::rdata_D7A24C);
    double volume;
    if (self->isLoud == 0) volume = r(double(tuning->idleVolume) - dbl(rdata::rdata_D7A210));
    else {
        const double idle = double(tuning->idleVolume);                     // the exe keeps it as a double in its frame
        std::memcpy(&w.before.x, &idle, sizeof idle);
        const double taken = callRaw(fn::math::rampThroughTwo, 0, {0.0f, 1.0f, x87Copy(tuning->quietAt), 0.0f, x87Copy(power.speed)});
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
    const Camera* listener = owners::game<Ref<Game>>()->camera.get();
    Plane* plane = self->plane.get();
    const Vec3* velocity = callVirtual<const Vec3*>(plane, kVelocitySlot, {&w.offset});
    const Vec3 flightVelocity = *velocity;
    w.place = difference(r, *velocity, listener->velocity);
    w.step = {rounded(r(double(w.place.x) * seconds)), rounded(r(double(w.place.y) * seconds)), rounded(r(seconds * double(w.place.z)))};
    freshWorld(plane, w);
    w.before.x = rounded(r(double(plane->world.place.v.x) - w.step.x));
    w.before.y = rounded(r(double(plane->world.place.v.y) - w.step.y));
    const float placeZ = plane->world.place.v.z;
    plane = self->plane.get();
    w.before.z = rounded(r(double(placeZ) - w.step.z));
    freshWorld(plane, w);
    w.place = plane->world.place.v;

    Camera* camera = owners::game<Ref<Game>>()->camera.get();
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
    updateMist(self, flightVelocity, seconds, w.distanceNow);

    const Sounds* sounds = owners::sounds<Ref<Sounds>>().get();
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
    const Sounds* sounds = owners::sounds<Ref<Sounds>>().get();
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
                startChannel(self->siren, true);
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
    startChannel(self->wind, false);
    self->wind.volume = w.load;
    self->wind.pitch = w.diveRamp;
    w.load = ramp(x87Copy(tuning->roarVolumeFrom), 0.0f, x87Copy(tuning->roarVolumeTo), 1.0f, w.volume);
    w.diveRamp = ramp(x87Copy(tuning->roarPitch.from), x87Copy(tuning->roarPitch.fromValue), x87Copy(tuning->roarPitch.to),
                      x87Copy(tuning->roarPitch.toValue), w.volume);
    startChannel(self->roar, false);
    self->roar.volume = w.load;
    self->roar.pitch = w.diveRamp;
}

bool hearsDive(const Plane* plane) {
    if (plane == nullptr) return false;
    const s32 state = planes::statusOf(reinterpret_cast<const planes::Plane*>(plane)).state;
    return state == kDiving4 || state == kDiving3 || state == kDiving || state == kDiving2;
}

// 7EB380
// one step of seconds. The answer is the eax the exe has at its end (the last sound's step).
u32 step(Engines* self, float seconds) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    Work& w = frameWord<Work>(entry, kWorkAt);
    const X87 r{(cpu().cw & kPrecisionBits) == 0};

    auto& power = powerOf(self);
    const SoundMeeting meeting(self, power);
    w.load = power.step(r, x87Copy(self->plane->lever), power.throttleRate, seconds);
    w.scratch = power.speedRate;
    const Tuning* tuning = call<const Tuning*>(fn::settings::tuning, 0);
    followFlightState(r, self, seconds, w);
    const bool loud = mustBeLoud(self);
    w.power = 0.0f;
    if (self->isLoud != 0) stepLoud(r, self, power, seconds, loud, tuning, w);
    else stepQuiet(r, self, power, seconds, loud, w);

    boostPower(self, w.power);
    for (s32 i = 0; i < self->count; ++i) callVirtual(self->items[i].get(), kEngineStepSlot, {x87Copy(w.power), x87Copy(seconds)});

    w.volume = engineVolume(r, self, power, loud, tuning, w);
    dopplerPitch(r, self, seconds, tuning, w);
    setSound(self->engine.handle.get(), var::text::rpm, x87Copy(power.speed));
    setSound(self->engine.handle.get(), var::text::load, x87Copy(w.load));
    setSound(self->engine.handle.get(), var::text::Pass, passValue(r, self, w));

    if (seconds > fl(rdata::rdata_D7A218) && hearsDive(self->plane.get())) diveSounds(r, self, seconds, tuning, w);

    u32 result = 0;
    for (auto* sound : {&self->engine, &self->siren, &self->wind, &self->roar})
        result = call(fn::planes::BSP_PlaneEngineSound_StepParams, sound, {x87Copy(seconds)});
    return result;                                                        // the meeting's end gives the owner the handles
}

extern "C" const x32::Fn k3a_007CD520 = GAME_MEMBER(beginEngines);
extern "C" void k3_007CD520(x32::Cpu& c) { k3a_007CD520(c); }
extern "C" const x32::Fn k3a_007EC490 = GAME_MEMBER(endEngines);
extern "C" void k3_007EC490(x32::Cpu& c) { k3a_007EC490(c); }
namespace fx = game::xplanes7ec490e;

bool largePlane(fx::Entity* plane) {
    return callVirtual<bool>(plane, 23, {16}) || callVirtual<bool>(plane, 23, {22});
}

void bindLoop(EngineSound& sound, fx::Entity* plane, s32& slot, u32 smallName, u32 largeName, float pitch, float volume) {
    if (!slot) {
        OnGameStack<String, sizeof(String)> name;
        OnGameStack<fx::EffectHandle, sizeof(fx::EffectHandle)> effect;
        fx::exe::NativeString_Assign(name.get(), largePlane(plane) ? largeName : smallName);
        const auto acquired = fx::exe::EffectHandle_AcquireByName(effect.get(), name.get(), 1);
        fx::exe::function_440580(&slot, acquired);
        if (auto* temporary = effect.get()->field_0.get()) letGo(temporary);
        name.get()->destroy();
    }
    if (slot) fx::exe::PlaneEngineBase_Bind(&sound, plane->field_4A4, &slot, volume, pitch);
}

void makeEngines(Engines* self, fx::Entity* plane, fx::Object_11& cls) {
    const s32 count = cls.field_140;
    OnGameStack<fx::Object_10, sizeof(fx::Object_10)> offsets;
    auto* list = offsets.get();
    fx::exe::STL_CheckedFloatVector_Resize(list, count + 1, 0);
    const float first = fx::exe::Random_UniformFloatRange(1, 0, 0.2f);
    const float last = fx::exe::Random_UniformFloatRange(1, 8.0f, 1.0f);
    const X87 round{(cpu().cw & kPrecisionBits) == 0};
    const double range = round(double(last) - first);
    auto offset = [&](s32 i) -> float& {
        checked::checkIndex<4>(list, i);
        return as<float>(list->field_4.get())[i];
    };
    // Shuffle one extra offset so a single engine can use either end.
    for (s32 i = 0; i <= count; ++i) {
        const float fraction = float(round(double(i) / float(count)));
        offset(i) = float(round(round(fraction * range) + first));
    }
    for (s32 i = 1; i <= count; ++i) {
        const s32 other = fx::exe::RandomThreads_NextU32(1) % u32(i + 1);
        std::swap(offset(other), offset(i));
    }
    self->quietSeconds = 0;
    for (s32 i = 0; i < count; ++i) {
        const bool simple = cls.field_144 != 0;
        auto* engine = as<Engine>(allocate(simple ? sizeof(Engine) : 64));
        if (engine) {
            engine->table = simple ? fx::kTable_PlaneFxComponent__ : fx::kTable_PlaneFxComponent_;
            engine->fire.address = 0;
            engine->burns = engine->isOff = 0;
        }
        if (self->count == self->capacity)
            fx::exe::PodArray4_Reserve(&self->items, std::max(1, self->capacity * 2));
        setRef(self->items[self->count++], engine);
        auto* model = plane->field_6F4.get();
        const s32 visual = model ? model->field_160 : 0;
        const float phase = offset(i);
        callVirtual(self->items[i].get(), 0, {fx::exe::Entity_GetVisualClassField160(plane), visual, count <= 1 ? -1 : i, phase});
    }
    if (list->field_4) fx::exe::free(list->field_4.get());
}

void loadEngineClass(Engines* self, fx::Entity* plane, u32 flying) {
    setRef(self->plane, as<Plane>(plane));
    auto& cls = *plane->unitClass.get();
    self->sirenSeconds = 0;
    auto& power = powerOf(self);
    const SoundMeeting meeting(self, power);
    power.throttleRate = largePlane(plane) ? 0.5f : 1.0f;
    auto* tuning = pointer<fx::Object_12>(fx::exe::GameTuning_GetSingleton(0));
    const float pitch = tuning->field_6B8, volume = tuning->field_6BC;
    auto& sound = *as<fx::PlaneFxComponent>(self);
    sound.field_4C = plane->field_4A4;
    auto* previous = sound.field_50.get();
    auto* next = cls.field_E8.get();
    if (previous != next) {
        setRef(sound.field_50, next);
        hold(next);
        if (previous && !call<s32>(imported(fx::kImport_InterlockedDecrement), 0, {&previous->field_4}))
            callVirtual(previous, 0);
    }
    sound.field_6C = volume;
    sound.field_60 = pitch;
    bindLoop(self->siren, plane, cls.field_F0, fx::kText_DyingSmallPlane, fx::kText_DyingBigPlane, pitch, volume);
    self->siren.offset = self->siren.volume = self->wind.offset = self->wind.volume = 0;
    bindLoop(self->roar, plane, cls.field_F8, fx::kText_FallingSmallPlane, fx::kText_FallingBigPlane, pitch, volume);
    self->roar.offset = self->roar.volume = 0;
    power.changeDelay = tuning->field_6C0;
    self->flies = u8(flying);
    self->changeSeconds = 0;
    self->isLoud = self->flies && (plane->field_BC8 || !callVirtual<bool>(plane, 23, {23}) || plane->field_C24);
    self->engine.offset = self->engine.volume = self->loudness = self->isLoud ? 1.0f : 0.0f;
    if (self->isLoud) fx::exe::PlaneFxComponent_StartClassLoops(self);
    else fx::exe::PlaneFxComponent_StopAllEffects(self, 0);
    makeEngines(self, plane, cls);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneFxComponent_LoadFromClass), "planes_plane_fx_component_step", "loadEngineClass", GAME_MEMBER(loadEngineClass)},
    {EXE_ROW(fn::planes::BSP_PlaneFxComponent_Construct), "planes_plane_fx_component_step", "beginEngines", k3a_007CD520},
    {EXE_ROW(fn::planes::BSP_PlaneFxComponent_Destruct), "planes_plane_fx_component_step", "endEngines", k3a_007EC490},
    {EXE_ROW(fn::planes::stepEffects), "planes_plane_fx_component_step", "PlaneFxComponent_Step", GAME_MEMBER(step)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace planes_plane_fx_component_step

void game::planes::restartPower(void* component, float power) {
    using namespace planes_plane_fx_component_step;
    powerOf(static_cast<Engines*>(component)).restart(power);
}

void game::planes::startEngineSound(void* component) {
    using namespace planes_plane_fx_component_step;
    auto* self = static_cast<Engines*>(component);
    const SoundMeeting meeting(self, powerOf(self));
    startChannel(self->engine, true);
}
void game::planes::publishEngineDelay(void* component) {
    using namespace planes_plane_fx_component_step;
    auto* self = static_cast<Engines*>(component);
    self->changeDelay = powerOf(self).changeDelay;
}
void game::planes::acceptEngineDelay(void* component) {
    using namespace planes_plane_fx_component_step;
    auto* self = static_cast<Engines*>(component);
    powerOf(self).changeDelay = self->changeDelay;
}
