// sinking_spray.cpp - the effects of a ship that goes down: spray and bubbles on the water over its hull (SinkEffect of the settings), and the end of all
// the effects and sounds it had while it was afloat.
#include "own/shared/game.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects_sinking_spray {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct EffectKind { u32 table; s32 users; };
struct SoundPart { u32 table; s32 users; };
struct PointEffect { u32 table; s32 users; u8 isStopped, isReleased; };      // isReleased: nobody needs it any more, it goes when its last particle has gone
AT(PointEffect, isReleased, 0x9);

// ---- counted objects, through the game's imports; function 0 of the class table deletes
template <class T> void hold(T* object) { if (object) call(global<u32>(exe::var::imports::interlockedIncrement), 0, {&object->users}); }
template <class T> void letGo(T* object) {
    if (object && call<s32>(global<u32>(exe::var::imports::interlockedDecrement), 0, {&object->users}) == 0) callVirtual(object, 0);
}

// ---- spray over a sinking hull
struct Matrix { float right[3], rightW, up[3], upW, ahead[3], aheadW, x, y, z, w; };
static_assert(sizeof(Matrix) == 0x40);
struct BodyFrame {                                                           // where the body of the physics stands: a point p is at place + p.x right + p.y up + p.z ahead
    Vec3 right, up, ahead, place;
    Vec3 toWorld(Vec3 p) const {                                             // the sums in the order of the exe
        return {right.x * p.x + up.x * p.y + ahead.x * p.z + place.x,
                right.y * p.x + up.y * p.y + ahead.y * p.z + place.y,
                right.z * p.x + up.z * p.y + ahead.z * p.z + place.z};
    }
};
struct HullBody { u8 unknown00[0x2C]; Ref<void> physics; };
AT(HullBody, physics, 0x2C);
struct Settings { u8 unknown000[0x72C]; Ref<EffectKind> sinkEffect; };       // SinkEffect
AT(Settings, sinkEffect, 0x72C);
struct Game { u8 unknown0000[0x19EC]; Ref<void> sceneRoot; };
AT(Game, sceneRoot, 0x19EC);

constexpr u32 kSimulationRandom = 1;                                         // a stream of the random numbers
constexpr u32 kOneStepIn = 5;                                                // makes spray, by chance
constexpr float kWaterHeight = 0.0f;                                         // m

float randomBetween(float low, float high) { return callFloat(exe::fn::random::between, kSimulationRandom, {low, high}); }

// 933BB0
// a point of the box around the hull, half way up in the body's own space: where it is under water, spray starts above it
void sprayAboveHull(HullBody* self) {
    if (call(exe::fn::random::bits, kSimulationRandom) % kOneStepIn != 0) return;
    const Settings* const settings = call<const Settings*>(exe::fn::settings::get, 0);
    Vec3 low{}, high{};
    call(exe::fn::ship::sprayAbove, self->physics, {&low, &high});           // the box of the body
    Vec3 onHull{};
    onHull.x = randomBetween(low.x, high.x);
    onHull.z = randomBetween(low.z, high.z);
    const Vec3 inWorld = call<const BodyFrame*>(exe::fn::object::fieldAt8Accessor, self->physics)->toWorld(onHull);
    if (!(kWaterHeight > inWorld.y)) return;

    const Matrix at{{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, inWorld.x, kWaterHeight, inWorld.z, 1};
    const Ref<void> root = owners::game<Ref<Game>>()->sceneRoot;
    EffectKind* const kind = settings->sinkEffect.get();
    hold(kind);                                                              // the call takes one reference
    Ref<PointEffect> made{};
    PointEffect* const spray = callRegisters<const Ref<PointEffect>*>(exe::fn::effect::startAtMatrix, &made, root, {kind, &at, 0, 0})->get();
    letGo(made.get());
    if (spray) spray->isReleased = 1;
}

// ---- the end of the effects of a ship
void complain() { call(exe::fn::crt::invalidParameter, 0); }                 // the exe's checked iterators: the list is broken
template <class T> struct Vector {                                           // std::vector of the exe, with its checks
    u32 unknown00;
    Ref<T> first, last, room;

    u32 size() const { return first ? static_cast<u32>(static_cast<s32>(last.address - first.address) / static_cast<s32>(sizeof(T))) : 0; }
    T& at(u32 i) const { if (!first || i >= size()) complain(); return first.get()[i]; }
};
enum Sound { kBowWaveSound, kPropellerSound, kEngineSound, kSonarSound };     // OrrHullamEfx, HajoCsavarEfx, EngineSoundEfx, SonarPing: SoundEfx of the class file
struct Unit {
    u8 unknown000[0x9E8];
    Ref<PointEffect> bowWave, sternWave, bowSpray[2];                        // BowWave, WaveStern and BowParticle of the class file
    u8 unknown9F8[8];
    Ref<PointEffect> propellerFoam[4];                                       // RotorParticle
    u8 unknownA10[4];
    Ref<Ref<PointEffect>> funnelSmoke;                                       // Smoke: one for each funnel
    s32 funnelSmokeCount;
    u8 unknownA1C[0x128];
    Ref<PointEffect> unknownB44[4];                                          // ?
    Ref<PointEffect> sinkingBubbles[5];
    u8 unknownB68[0x3C];
    Ref<PointEffect> sounds[4];                                              // by Sound: effects that are only heard
    Ref<SoundPart> soundParts[4];                                            // the part "Sound" of each
    u8 unknownBC4[0x550];
    Vector<Ref<PointEffect>> unknown1114;                                    // ? one for each record of a list of the class
};
AT(Unit, bowWave, 0x9E8); AT(Unit, bowSpray, 0x9F0); AT(Unit, propellerFoam, 0xA00); AT(Unit, funnelSmoke, 0xA14); AT(Unit, unknownB44, 0xB44);
AT(Unit, sinkingBubbles, 0xB54); AT(Unit, sounds, 0xBA4); AT(Unit, soundParts, 0xBB4); AT(Unit, unknown1114, 0x1114);

void stop(PointEffect* effect) {
    call(exe::fn::pointEffect::stopAllParts, effect);
    effect->isReleased = 1;
}
template <class T> void clear(Ref<T>& place) {
    letGo(place.get());
    setRef<T>(place, nullptr);
}
bool putOut(Ref<PointEffect>& place) {                                       // false: there was none
    if (!place) return false;
    stop(place.get());
    clear(place);
    return true;
}

// 818970
// a ship is a wreck from now on: what it stirred up, smoked and sounded ends, each effect when its last particle has gone
void stopEffects(Unit* unit) {
    for (Sound sound : {kSonarSound, kEngineSound, kBowWaveSound, kPropellerSound})
        if (putOut(unit->sounds[sound])) clear(unit->soundParts[sound]);
    for (Ref<PointEffect>& spray : unit->bowSpray) putOut(spray);
    putOut(unit->bowWave);
    putOut(unit->sternWave);
    for (Ref<PointEffect>& foam : unit->propellerFoam) putOut(foam);
    Ref<PointEffect>* const smoke = unit->funnelSmoke.get();
    for (Ref<PointEffect>* const end = smoke + unit->funnelSmokeCount, *place = smoke; place != end; ++place) putOut(*place);
    const Vector<Ref<PointEffect>>& others = unit->unknown1114;
    for (u32 i = 0; i < others.size(); ++i) {
        if (!others.at(i)) continue;
        stop(others.at(i).get());
        clear(others.at(i));                                                 // looked up again, as the exe does
    }
    for (Ref<PointEffect>& bubbles : unit->sinkingBubbles) putOut(bubbles);
    for (Ref<PointEffect>& effect : unit->unknownB44) putOut(effect);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shipSystems::sinkSprayEffect), "effects_sinking_spray", "sprayAboveHull", GAME_MEMBER(sprayAboveHull)},
    {EXE_ROW(fn::ships::BSP_ShipUnit_StopWreckEffects), "effects_sinking_spray", "stopEffects", GAME_MEMBER(stopEffects)},
};
extern "C" const x32::Fn k3a_00933BB0 = GAME_MEMBER(sprayAboveHull); extern "C" void k3_00933BB0(x32::Cpu& c) { k3a_00933BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00818970 = GAME_MEMBER(stopEffects); extern "C" void k3_00818970(x32::Cpu& c) { k3a_00818970(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects_sinking_spray
