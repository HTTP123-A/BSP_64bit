// unit_damage_smoke.cpp - the smoke of a damaged unit, and how much of a unit's own effects is drawn.
//   DamageSmoke (a part of the unit, unit+10A0): the more a unit is damaged, the more places it has that smoke. Each place burns 5 to 10 s, then the
//   next effect starts somewhere else on the hull; 30 s after the last hit nothing new starts, nor on a hull that lies deep under water.
//   The class file gives the kinds and their number: DamageSmoke = { MaxNumber, Effect = { ... } }.
#include "own/shared/game.h"
#include "own/exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/ships/role_state.h"   // how much of a unit is drawn lives in the owner of the role layer

namespace effects_unit_damage_smoke {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct EffectKind { u32 table; s32 users; };
struct PointEffect { u32 table; s32 users; u8 isStopped, isReleased; };      // isReleased: nobody needs it any more, it goes when its last particle has gone
AT(PointEffect, isReleased, 0x9);
struct Matrix { float right[3], rightW, up[3], upW, ahead[3], aheadW, x, y, z, w; };
static_assert(sizeof(Matrix) == 0x40);

void complain() { call(exe::fn::crt::invalidParameter, 0); }                 // the exe's checked iterators: the list is broken
template <class T> struct Vector {                                           // std::vector of the exe, with its checks
    u32 unknown00;
    Ref<T> first, last, room;

    u32 size() const { return first ? static_cast<u32>(static_cast<s32>(last.address - first.address) / static_cast<s32>(sizeof(T))) : 0; }
    T* begin() const { if (first.address > last.address) complain(); return first.get(); }
    T* end() const { T* const to = last.get(); if (first.address > last.address) complain(); return to; }
    T& at(u32 i) const { if (!first || i >= size()) complain(); return first.get()[i]; }
};
struct Place { Ref<PointEffect> effect; float secondsLeft; };                // one smoking place; secondsLeft: until it is lit anew
static_assert(sizeof(Place) == 0x8);
using Places = Vector<Place>;

struct UnitClass {
    u8 unknown000[0xA0];
    float length, width, height;                                             // of the hull, m
};
AT(UnitClass, length, 0xA0); AT(UnitClass, height, 0xA8);
struct Unit {
    u8 unknown000[0xC8];
    u8 worldIsFresh, unknown0C9[3];
    Matrix world;
    u8 unknown10C[0x398];
    Ref<void> modelNode;
    u8 unknown4A8[0x90];
    Ref<UnitClass> unitClass;
    u8 unknown53C[0x494];
    float shownVisibility;                                                   // what its effects were told last; 10 = nothing yet
    u8 unknown9D4[0x14];
    Ref<PointEffect> bowWave, sternWave, bowSpray[2];                        // BowWave, WaveStern and BowParticle of the class file
    u8 unknown9F8[8];
    Ref<PointEffect> propellerFoam[4];                                       // RotorParticle
    u8 unknownA10[4];
    Ref<Ref<PointEffect>> funnelSmoke;                                       // Smoke: one for each funnel
    s32 funnelSmokeCount;
    u8 unknownA1C[0x128];
    Ref<PointEffect> unknownB44[4];                                          // ?
    Ref<PointEffect> sinkingBubbles[5];
};
AT(Unit, worldIsFresh, 0xC8); AT(Unit, world, 0xCC); AT(Unit, modelNode, 0x4A4); AT(Unit, unitClass, 0x538); AT(Unit, shownVisibility, 0x9D0); AT(Unit, bowWave, 0x9E8);
AT(Unit, bowSpray, 0x9F0); AT(Unit, propellerFoam, 0xA00); AT(Unit, funnelSmoke, 0xA14); AT(Unit, unknownB44, 0xB44); AT(Unit, sinkingBubbles, 0xB54);
struct DamageSmoke {
    u32 table;
    float visibility;                                                        // of the unit, set before each step
    Places places;
    Vector<Ref<EffectKind>> kinds;
    Ref<Unit> unit;
    s32 mostPlaces;                                                          // MaxNumber of the class file
    float sinceHit;                                                          // s
};
AT(DamageSmoke, places, 0x8); AT(DamageSmoke, kinds, 0x18); AT(DamageSmoke, unit, 0x28); AT(DamageSmoke, mostPlaces, 0x2C); AT(DamageSmoke, sinceHit, 0x30);

constexpr float kSmokesAfterHitSeconds = 30.0f, kLeastBurnSeconds = 5.0f, kMostBurnSeconds = 10.0f;
constexpr float kLowestHeightM = -5.0f;                                      // a hull below this starts no new smoke
constexpr float kShareOfHull = 0.3f;                                         // the smoke starts within this share of the hull's size around its middle
constexpr u32 kSimulationRandom = 1, kShowRandom = 0;                        // the streams of the random numbers

// ---- counted objects, through the game's imports; function 0 of the class table deletes
template <class T> void hold(T* object) { if (object) call(global<u32>(exe::var::imports::interlockedIncrement), 0, {&object->users}); }
template <class T> void letGo(T* object) {
    if (object && call(global<u32>(exe::var::imports::interlockedDecrement), 0, {&object->users}) == 0) callVirtual(object, 0);
}
void replace(Ref<PointEffect>& place, PointEffect* with) {
    PointEffect* const before = place.get();
    if (before == with) return;
    setRef(place, with);
    hold(with);
    letGo(before);
}
void setVisibility(Ref<PointEffect> effect, float share) { if (effect) call(exe::fn::other::BSP_EffectGroup_SetScalar, effect, {share}); }
float randomBetween(float low, float high) { return callFloat(exe::fn::random::between, kSimulationRandom, {low, high}); }

// 822560
// std::vector::resize: new places are copies of model, which belongs to this function
void resizePlaces(Places* places, u32 count, Place model) {
    const u32 size = places->size();
    if (size < count) {
        call(exe::fn::other::STL_Vector_InsertN_0081E8C0, places, {places, places->end(), count - size, &model});
    } else if (places->first && count < size) {
        Place* const last = places->end();
        Place* const from = places->begin() + count;
        if (addressOf(from) > places->last.address || addressOf(from) < places->first.address) complain();
        u32 next[2];                                                         // the iterator behind the erased places, not needed
        call(exe::fn::effects::fn_81DBD0, places, {next, places, from, places, last});
    }
    letGo(model.effect.get());
}

// 822770
// damage: 0 whole .. 1 destroyed. The places only ever get more
void growPlaces(DamageSmoke* self, float damage) {
    const s32 most = self->mostPlaces;
    const s32 wanted = static_cast<s32>(x32::xmul(cpu().cw, most + 1, damage));                      // rounded as the exe does: a whole number may hang on the last bit
    const s32 count = wanted < most ? wanted : most;
    if (static_cast<u32>(count) > self->places.size()) call(exe::fn::effects::fn_822560, &self->places, {count, 0, 0.0f});
}

void putOut(Place& place) {
    PointEffect* const effect = place.effect.get();
    if (!effect) return;
    call(exe::fn::pointEffect::stopAllParts, effect);
    effect->isReleased = 1;
    letGo(place.effect.get());
    setRef<PointEffect>(place.effect, nullptr);
}

void light(const DamageSmoke* self, Place& place, float reachAcross, float reachAlong, float height) {
    place.secondsLeft = randomBetween(kLeastBurnSeconds, kMostBurnSeconds);
    Matrix at{{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, 0, height, 0, 1};
    at.z = randomBetween(-reachAlong, reachAlong);
    at.x = randomBetween(-reachAcross, reachAcross);
    void* const node = self->unit->modelNode.get();
    const u32 kindCount = self->kinds.size();                                // 0 (a class file with MaxNumber but an empty Effect list) ends the exe here, too: division by zero
    EffectKind* const kind = self->kinds.at(call(exe::fn::random::bits, kShowRandom) % kindCount).get();
    hold(kind);                                                              // the call takes one reference
    Ref<PointEffect> made{};
    const auto* const started = callRegisters<const Ref<PointEffect>*>(exe::fn::effect::startOnNode, &made, node, {kind, &at, 1, 0, 0});
    replace(place.effect, started->get());
    letGo(made.get());
}

// 8227E0
void step(DamageSmoke* self, float seconds) {
    const float health = callFloat(exe::fn::entity::health, self->unit);     // 0 .. 1
    call(exe::fn::effects::BSP_UnitDamageSmoke_GrowSlots, self, {1.0f - health});
    self->sinceHit += seconds;
    const Unit* const unit = self->unit.get();
    const UnitClass* const hull = unit->unitClass.get();
    const float reachAcross = hull->width * kShareOfHull, reachAlong = hull->length * kShareOfHull, height = hull->height * kShareOfHull;
    bool mayLight = false;
    if (self->sinceHit < kSmokesAfterHitSeconds) {
        if (!unit->worldIsFresh) call(exe::fn::entity::refreshWorld, unit);
        mayLight = unit->world.y > kLowestHeightM;
    }
    for (u32 i = 0; i < self->places.size(); ++i) {
        Place& place = self->places.at(i);
        setVisibility(place.effect, self->visibility);
        place.secondsLeft -= seconds;
        if (!(place.secondsLeft <= 0.0f)) continue;
        putOut(place);
        if (mayLight) light(self, place, reachAcross, reachAlong, height);
    }
}

// 815AA0
// bowSpray: 1 while the unit runs ahead, 0 while it goes astern. The other effects are told only when the visibility has changed
void showEffects(Unit* unit, float bowSpray) {
    const bool isWhole = global<u8>(exe::var::showsAll) != 0 || ::units::roleOf(unit).forcedVisible != 0;
    const float visibility = isWhole ? 1.0f : ::units::roleOf(unit).visibility;
    for (Ref<PointEffect> spray : unit->bowSpray) setVisibility(spray, visibility * bowSpray);
    if (unit->shownVisibility == visibility) return;
    unit->shownVisibility = visibility;
    setVisibility(unit->bowWave, visibility);
    setVisibility(unit->sternWave, visibility);
    for (Ref<PointEffect> foam : unit->propellerFoam) setVisibility(foam, visibility);
    for (s32 i = 0; i < unit->funnelSmokeCount; ++i) setVisibility(unit->funnelSmoke.get()[i], visibility);
    for (Ref<PointEffect> effect : unit->unknownB44) setVisibility(effect, visibility);
    for (Ref<PointEffect> bubbles : unit->sinkingBubbles) setVisibility(bubbles, visibility);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_822560), "effects_unit_damage_smoke", "resizePlaces", GAME_MEMBER(resizePlaces)},
    {EXE_ROW(fn::effects::BSP_UnitDamageSmoke_GrowSlots), "effects_unit_damage_smoke", "growPlaces", GAME_MEMBER(growPlaces)},
    {EXE_ROW(fn::effects::BSP_UnitDamageSmoke_Tick), "effects_unit_damage_smoke", "step", GAME_MEMBER(step)},
    {EXE_ROW(fn::effects::UnitInstance_PublishEffectIntensity), "effects_unit_damage_smoke", "showEffects", GAME_MEMBER(showEffects)},
};
extern "C" const x32::Fn k3a_00822560 = GAME_MEMBER(resizePlaces); extern "C" void k3_00822560(x32::Cpu& c) { k3a_00822560(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects_unit_damage_smoke
