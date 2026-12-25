// cases_shipai.cpp - how the computer's captain gets round torpedoes, zones and ships: our C++ (own/ai) against the frozen translation
// modules: own/ai/torpedo_avoidance.cpp own/ai/ship_layers.cpp own/ai/avoided_sides.cpp own/ai/free_bearing.cpp own/ai/hull_geometry.cpp
// lifted: 9E04E0 9ECA20 9EC770 9DC2E0 9DE2F0 438B10 415550 415510 6BC0C0 419260 4142E0 414C60 419010 412170 412180 4120D0 4121B0 417D60 4121A0
#include "../effects_twin/twin.h"
#include "own/ai/driver_state.h"
#include "own/ai/zone_search.h"
#include "own/weapons/director/state/settings.h"
#include <cmath>
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe
DIRECT(9DC060) DIRECT(811A30) DIRECT(9D67F0) DIRECT(9D56F0)
DIRECT(4218E0) DIRECT(424C40) DIRECT(412170) DIRECT(412180) DIRECT(4120D0) DIRECT(4121B0) DIRECT(417D60) DIRECT(4178F0) DIRECT(417B10) DIRECT(70E450) DIRECT(778890) DIRECT(80FC30) DIRECT(80E160) DIRECT(4158E0) DIRECT(416270) DIRECT(9D7050) DIRECT(419260) DIRECT(4142E0) DIRECT(98A8E0)
namespace game::ai {                                                       // ordinary functions of ship_steering.cpp and ship_heading.cpp: answered in the same way
bool mayAvoidTorpedoes(const Navigation* navigation) { return game::call<bool>(0x9DA1D0, navigation); }
void chooseThrottle(const ThrottlePrices* prices, float* throttle, float lowest, float highest) { game::call(0x9D6B40, prices, {throttle, lowest, highest}); }
float headingOf(const Point& way) { return game::callFloat(0x414EB0, &way); }
static ZoneSearch search;                                                  // of the only object of a round
ZoneSearch& zoneSearchOf(const void* at) { const auto* shell = static_cast<const ZoneSearchShell*>(at); search = {shell->isOn, shell->box, shell->depth, shell->lines}; return search; }
float exactLength(const Point& way) { return game::callFloat(0x414C60, &way); }
Steering& steeringOf(const void* navigation) { return *reinterpret_cast<Steering*>(reinterpret_cast<uintptr_t>(navigation) + 0x1C4); }      // no owner here: the game's own words
}  // namespace game::ai
static u32 low(const void* object) { return static_cast<u32>(reinterpret_cast<uintptr_t>(object)); }
weapons::director::ShipSettings& weapons::director::shipSettingsOf(const void* director) {
    static ShipSettings made; made.avoidsTorpedoes = m8(low(director) + 0x240); made.avoidsShips = m8(low(director) + 0x241); made.avoidsLand = m8(low(director) + 0x242); return made;
}
units::RoleState& units::roleOf(const void* unit) { static RoleState role; role.group = m32(low(unit) + 0x284); return role; }
#if defined(__GNUC__)                                                      // the exe's fsin and fcos; ours takes the C library's
extern "C" void x87_sin(double* x) { long double v = *x; __asm__("fsin" : "+t"(v)); *x = static_cast<double>(v); }
extern "C" void x87_cos(double* x) { long double v = *x; __asm__("fcos" : "+t"(v)); *x = static_cast<double>(v); }
#else
extern "C" void x87_sin(double* x) { *x = std::sin(*x); }
extern "C" void x87_cos(double* x) { *x = std::cos(*x); }
#endif

namespace {
constexpr float kPi = 3.14159265f;
using game::ai::Point;
void put(u32 at, Point p) { mf(at) = p.x; mf(at + 4) = p.y; }
Point get(u32 at) { return {mf(at), mf(at + 4)}; }
Point towards(float heading) { return {std::sin(heading), std::cos(heading)}; }                                            // 0 = north, clockwise
Point plus(Point a, Point b, float k) { return {a.x + b.x * k, a.y + b.y * k}; }
Point somewhere(float reach) { return {real(-reach, reach), real(-reach, reach)}; }
// the arc cosine and arc tangent of the C library: the exe calls them with the number on the FPU, ours calls ours
void libraryIsKnown() {
    callee(0xBF9940, {"acos", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) { c.st[c.top & 7] = std::acos(c.st[c.top & 7]); }, Pops::All, false});
    callee(0xBF8490, {"atan", "x x", 0, Gives::Nothing, [](Cpu& c, Answer&) { c.st[c.top & 7] = std::atan(c.st[c.top & 7]); }, Pops::All, false});
}

// ---- a ship with its captain's navigation; what a test does not set is chance, so that a wrong word shows
struct Captain { u32 navigation, ship, type, controller; float heading; Point place, ahead; };
void slot(u32 object, u32 number, u32 function) { m32(m32(object) + 4 * number) = function; }
u32 newUnit(u32 bytes) {
    const u32 unit = arena(bytes), slots = arena(4 * 160); fill(unit, bytes); m32(unit) = slots;
    for (u32 i = 0; i < 160; ++i) m32(slots + 4 * i) = 0xDEAD0000 + i;                                                     // a slot nobody may call
    return unit;
}
Captain newCaptain() {
    Captain c{arena(0xC00), newUnit(0x1020), arena(0x810), arena(16), 0, somewhere(9000), {}};
    fill(c.navigation, 0xC00); fill(c.type, 0x810);
    c.heading = chance(0.2f) ? 0.0f : real(0, 2 * kPi); c.ahead = towards(c.heading);
    m32(c.navigation + 0x3FC) = c.ship; m32(c.ship + 0x538) = c.type; m32(c.ship + 0x1018) = c.controller;
    mf(c.ship + 0x9C8) = real(40, 130); mf(c.ship + 0x9CC) = real(5, 20);
    mf(c.type + 0xA0) = real(60, 270); mf(c.type + 0x500) = real(8, 20); mf(c.type + 0x504) = real(0.1f, 1.5f);
    put(c.navigation + 0x184, c.place); put(c.navigation + 0x1AC, c.ahead); put(c.navigation + 0x19C, {-c.ahead.y, c.ahead.x}); put(c.navigation + 0x1A4, {c.ahead.y, -c.ahead.x});
    mf(c.navigation + 0x3C4) = mf(c.type + 0x500);
    const float heading = c.heading; slot(c.ship, 20, madeUp({"heading", "i x", 0, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = heading; }}));
    return c;
}

// ---- 0x9E04E0: the way out of the torpedoes' paths
constexpr float kDegrees8 = 0.13962634f, kDegrees172 = 3.0019665f;
u32 newTrack(const Captain& c, float turnRadius) {
    const u32 track = arena(0x68 + 0x14), fresh = track + 0x68; fill(track, 0x68);                                          // fresh: heading, direction and place once 9DC060 has looked
    mf(track) = chance(0.9f) ? 5.0f : real(0, 30); mf(track + 4) = chance(0.9f) ? 6.0f : real(0, 30); mf(track + 8) = 12.0f;
    mf(track + 0xC) = oneOf({600.0f, 1500.0f, real(0, 1000)}); mf(track + 0x10) = 3.0f; mf(track + 0x14) = chance(0.93f) ? real(1, 100) : oneOf({0.0f, 0.25f, -1.0f, NAN});
    mf(track + 0x18) = chance(0.95f) ? real(15, 30) : oneOf({0.0f, -5.0f, 1e-3f}); m8(track + 0x64) = chance(0.05f) ? oneOf<u8>({1, 0x80}) : 0;
    const float angle = oneOf({real(-kPi, kPi), real(-1, 1), real(0.1f, 0.2f) * (chance() ? 1.0f : -1.0f), real(2.9f, 3.1f) * (chance() ? 1.0f : -1.0f),
        kDegrees8, -kDegrees8, kDegrees172, -kDegrees172, 0.0f, 1.0f, -1.0f, kPi / 2, real(-20, 20), kPi / 2 + real(-0.2f, 0.2f)});
    const float heading = c.heading - angle; const Point way = towards(heading);
    const float along = chance(0.6f) ? real(-150, 150) : real(-800, 800), before = chance(0.6f) ? real(0, 250) : real(-200, 1500);
    Point place = plus(plus(c.place, c.ahead, along), way, -before);                                                       // so far before the point where it crosses the ship's way
    const float room = mf(c.ship + 0x9CC) + 20, across = turnRadius * real(-2, 2);
    if (chance(0.25f)) place = plus(plus(c.place, way, -before), {-way.y, way.x}, oneOf({real(-room - 40, room + 40), across, 0.0f}));     // nearly on the ship's way
    if (chance(0.03f)) place = c.place;
    mf(fresh) = heading; put(fresh + 4, way); put(fresh + 12, place);
    const u32 torpedo = arena(0x48C), boat = arena(16); fill(torpedo, 0x48C); mf(torpedo + 0x488) = chance(0.9f) ? real(3, 60) : oneOf({3.0f, 2.99f, 0.0f, NAN});
    m32(track + 0x48) = chance(0.85f) ? torpedo : 0; m32(track + 0x60) = m32(track + 0x48) && chance(0.8f) ? 0 : chance(0.85f) ? boat : 0;
    return track;
}
void torpedoesAreKnown(const Captain& c, float turnRadius) {
    through(0x438B10); through(0x415550); libraryIsKnown();
    const float speed = oneOf({real(0, 20), real(0, 5), mf(c.type + 0x500), real(-8, 0), 0.0f}), throttle = oneOf({real(-1, 1), 0.0f, -0.0f, -1.0f, 1.0f, NAN});
    callee(0x92D730, {"speedAhead", "i x", 0, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = speed; }});
    callee(0x9DA1D0, {"mayAvoidTorpedoes", "i x", 0, Gives::Al, [](Cpu&, Answer& a) { a.eax = a.eax % 16 ? 1 : 0; }});
    callee(0x9DC060, {"refreshTrack", "p104 x", 0, Gives::Al, [](Cpu& k, Answer&) { for (u32 i = 0; i < 5; ++i) m32(k.ecx + 0x20 + 4 * i) = m32(k.ecx + 0x68 + 4 * i); }});
    callee(0x811A30, {"turnCircleRadius", "i x f", 1, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = turnRadius; }});
    callee(0x9D67F0, {"addUnitPrice", "i x f f", 2, Gives::Nothing});
    callee(0x9D6B40, {"chooseThrottle", "i x p4 f f", 3, Gives::Al, [=](Cpu& k, Answer&) { mf(argument(k, 0)) = throttle; }});
    callee(0x9D56F0, {"addPrice", "i x f f i", 3, Gives::Nothing});
    callee(0x6952A0, {"unwatch", "i p24", 0, Gives::Nothing}); callee(0x695870, {"endWatch", "p24 x", 0, Gives::Nothing});
    callee(0xBF65AC, {"free", "x x p104", 1, Gives::Nothing, {}, Pops::None});
}
}  // namespace
static void avoidTorpedoes() {
    const Captain c = newCaptain(); const float turnRadius = oneOf({real(80, 400), real(0, 60), real(0, 15)}); torpedoesAreKnown(c, turnRadius);
    mf(c.navigation + 0x354) = oneOf({real(-2, 5), 0.0f, -0.0f, -1.0f, NAN}); if (chance(0.03f)) mf(c.navigation + 0x3C4) = 0;
    const s32 count = oneOf<s32>({0, -1, 1, 1, 1, 2, 3, 6}); m32(c.navigation + 0x400) = count;
    for (s32 i = 0; i < count; ++i) m32(c.navigation + 0x404 + 4 * i) = newTrack(c, turnRadius);
    both({0x9E04E0, "avoidTorpedoes", 1, Pops::All, Gives::Nothing}, c.navigation, 0, {bits(oneOf({0.05f, 0.25f, 0.0f, real(0, 1)}))});
}
TWIN(torpedoes) {
    unreached(0x9E1046, "a track that is null: its time was counted down before that, so the exe has already read it");
    for (int i = 0; i < 12; ++i) avoidTorpedoes();
}

namespace {
// ---- 0x9ECA20: the layer of the forbidden zones. The zones are circles here, wider in the higher layers
struct Circle { Point centre; float radius; };
u32 newLayers(const std::vector<Point>& centres, float reach) {
    const u32 layers = arena(0x78), count = chance(0.04f) ? 0 : 1 + number(5); fill(layers, 0x78); m32(layers + 0x58) = count; if (!count) m32(layers + 8) = 0;
    s32 layer = static_cast<s32>(number(3)) - 1;
    for (u32 i = 0; i < count; ++i, layer += 1 + static_cast<s32>(number(3))) {
        const u32 zones = arena(0x20 + 12 * 8); fill(zones, 0x20); m32(layers + 8 + 4 * i) = zones; m32(zones + 0x10) = layer; m32(zones + 0x1C) = static_cast<u32>(centres.size());
        for (u32 k = 0; k < centres.size(); ++k) { put(zones + 0x20 + 12 * k, centres[k]); mf(zones + 0x28 + 12 * k) = reach * (i + (k & 1)) / 3.0f; }
    }
    return layers;
}
float farFrom(Point a, Point b) { return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)); }
u32 zoneRound(u32 zones, Point p) {                                        // null = none
    if (zones) for (u32 k = 0; k < m32(zones + 0x1C); ++k) if (farFrom(get(zones + 0x20 + 12 * k), p) < mf(zones + 0x28 + 12 * k)) return zones + 0x20 + 12 * k;
    return 0;
}
void layersAreKnown(u32 layers, u32 settings, bool isStuck) {
    for (u32 va : {0x412170u, 0x412180u, 0x4120D0u, 0x4121B0u, 0x417D60u, 0x4121A0u, 0x414C60u, 0x419010u}) through(va);
    libraryIsKnown();
    callee(0x4218E0, {"layers", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = layers; }, Pops::All, false});           // asked for more often by the exe; it only makes them once
    callee(0x424C40, {"settings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = settings; }, Pops::All, false});
    callee(0x4178F0, {"zoneAt", "i x p8", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = zoneRound(c.ecx, get(argument(c, 0))); }});
    callee(0x417B10, {"freeWaterNear", "i x o8 x f i", 4, Gives::Eax, [=](Cpu& c, Answer& a) {
        Point p = get(argument(c, 1));                                     // the exe gives the goal where it lies, ours a copy: where it lies does not matter, the answer tells what it is
        if (const u32 zone = isStuck ? 0 : zoneRound(c.ecx, p)) { const Point way = {p.x - mf(zone), p.y - mf(zone + 4)}; const float now = farFrom(way, {0, 0}), out = mf(zone + 8) + argumentFloat(c, 2); p = now > 0 ? plus(get(zone), way, out / now) : plus(p, {1, 0}, out); }
        put(argument(c, 0), p); a.eax = argument(c, 0);
    }});
}
}  // namespace
static void keepLayer() {
    const Captain c = newCaptain(); const u32 nav = c.navigation, settings = arena(0x220); fill(settings, 0x220);
    const Point goal = chance(0.2f) ? c.place : plus(c.place, somewhere(1), oneOf({5.0f, 400.0f, 4000.0f}));
    const float keeps = mf(c.ship + 0x9C8); const Point ahead = plus(c.place, c.ahead, keeps), astern = plus(c.place, c.ahead, -keeps); put(nav + 0x174, ahead); put(nav + 0x17C, astern);
    std::vector<Point> centres; for (Point p : {c.place, goal, ahead, astern}) if (chance()) centres.push_back(plus(p, somewhere(1), oneOf({0.0f, 30.0f, 300.0f})));
    const bool isOffGoal = chance(0.25f); if (isOffGoal) { const Point way{goal.x - c.place.x, goal.y - c.place.y}; centres.assign(1, plus(goal, way, 0.05f)); }              // shallow water round the goal, more of it in the higher layers
    const u32 layers = newLayers(centres, oneOf({3.0f, 100.0f, 400.0f, 1500.0f})); layersAreKnown(layers, settings, chance(0.1f));
    for (u32 at = 0x1F4; at <= 0x204; at += 8) { mf(settings + at) = real(0.2f, 2); mf(settings + at + 4) = real(2, 5); }
    const float share = real(0, 1), speed = oneOf({real(-8, 20), real(-2, 2), 0.0f, -0.0f, mf(c.type + 0x500) * 0.1f}), reference = chance(0.95f) ? real(8, 20) : 0.0f;
    callee(0xBD2F10, {"randomBetween", "i x f f", 2, Gives::Float, [=](Cpu& k, Answer& a) { a.st0 = argumentFloat(k, 0) + (argumentFloat(k, 1) - argumentFloat(k, 0)) * share; }});
    callee(0x92D730, {"speedAhead", "i x", 0, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = speed; }});
    callee(0x80FC30, {"referenceSpeed", "i x", 0, Gives::Float, [=](Cpu&, Answer& a) { a.st0 = reference; }});
    const auto anyLayer = [] { return static_cast<u32>(static_cast<s32>(number(14)) - 2); };
    const u32 leads = chance(), wanted = anyLayer(), isLanding = chance(0.3f), isAshore = chance();
    callee(0x778890, {"leads", "i x", 0, Gives::Al, [=](Cpu&, Answer& a) { a.eax = leads; }});
    callee(0x70E450, {"layerOfFormation", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = wanted; }});
    slot(c.ship, 133, madeUp({"layerOfShip", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = wanted; }}));
    slot(c.ship, 23, madeUp({"isKind", "i x i", 1, Gives::Al, [=](Cpu& k, Answer& a) { a.eax = isLanding && argument(k, 0) == 12; }}));
    slot(c.ship, 67, madeUp({"goesAshore", "i x", 0, Gives::Al, [=](Cpu&, Answer& a) { a.eax = isAshore; }}));
    m32(c.ship + 0x284) = arena(16); floats(nav + 0x148, 1, 0);               // the sign of a NaN (a reference speed of 0) is no matter
    m32(c.type + 0x560) = anyLayer(); if (chance(0.03f)) m32(nav + 0x3FC) = 0;
    for (u32 at : {0x148u, 0x170u, 0x314u}) mf(nav + at) = oneOf({real(-1, 1), real(-1, 0.1f), 0.25f, 5.0f, 0.0f, NAN});
    for (u32 at : {0x164u, 0x16Cu, 0x308u, 0x30Cu, 0x310u}) m32(nav + at) = anyLayer();
    put(nav + 0x158, chance(0.2f) ? c.place : somewhere(9000)); put(nav + 0x31C, oneOf<Point>({goal, plus(goal, {1, 0}, 1), somewhere(9000)}));
    const u32 mode = oneOf<u32>({0, 1, 2, 2, 3, 3}); m32(nav + 0x1C4) = mode; put(nav + 0x1DC, goal);
    const s32 lowest = m32(layers + 0x58) ? static_cast<s32>(m32(m32(layers + 8) + 0x10)) : 0;                               // a goal's layer below it: the exe looks for a lower one for ever
    for (u32 at : {0x164u, 0x310u}) if ((at == 0x310 || mode < 2) && static_cast<s32>(m32(nav + at)) < lowest) m32(nav + at) = static_cast<u32>(lowest);
    mf(nav + 0x318) = oneOf({0.0f, real(1, 100), 5000.0f, farFrom(goal, c.place) * real(0.5f, 1), farFrom(goal, c.place) * real(0.9f, 1)}); mf(nav + 0x3C8) = real(0, 600);
    if (isOffGoal) { m32(nav + 0x310) = static_cast<u32>(lowest); mf(nav + 0x148) = mf(nav + 0x314) = 5; mf(nav + 0x170) = -1; mf(nav + 0x318) = farFrom(goal, c.place) * real(0.6f, 1); }
    both({0x9ECA20, "keepLayer", 1, Pops::All, Gives::Nothing}, nav, 0, {bits(oneOf({0.05f, 0.25f, 0.0f, real(0, 1)}))});
}
TWIN(layers) {
    for (u32 label : {0x417D73u, 0x417DA1u}) unreached(label, "the layer below is asked for only from a layer that is not above the highest of the map");
    unreached(0x419033, "the ramps of this function have two different ends each");
    for (int i = 0; i < 12; ++i) keepLayer();
}

// ---- 0x9EC770: whose ships it keeps clear of
TWIN(sides) {
    const Captain c = newCaptain(); const u32 director = arena(0x260), settings = arena(0x220); fill(director, 0x260); fill(settings, 0x220);
    m8(director + 0x241) = oneOf<u8>({0, 1, 1, 0x80}); m8(settings + 4) = oneOf<u8>({0, 1, 1, 0x80});
    callee(0x80E160, {"directorOf", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = director; }});
    callee(0x424C40, {"settings", "x x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = settings; }, Pops::All, false});
    m32(c.navigation + 0x3F0) = oneOf<u32>({0xFFFFFFFF, 0x80000000, 0, 1, 2, 3, 4});
    both({0x9EC770, "sideCounts", 1, Pops::All, Gives::Al}, c.navigation, 0, {oneOf<u32>({0, 1, 2, 3, 4, 0x103, 0xFFFFFFFF})});
}

namespace {
// ---- 0x9DC2E0: a free bearing. The zones are rings of outline pieces, clockwise or not
u32 newRing(Point centre, float radius, u32 corners, bool isClockwise) {
    const u32 first = arena(0x20 * corners); const float start = real(0, 6), step = (isClockwise ? 2 : -2) * kPi / corners; fill(first, 0x20 * corners);
    const auto corner = [&](u32 i) { return plus(centre, towards(start + step * (i % corners)), radius); };
    for (u32 i = 0; i < corners; ++i) {
        const u32 piece = first + 0x20 * i; put(piece, corner(i)); put(piece + 8, corner(i + 1));
        m32(piece + 0x10) = first + 0x20 * ((i + 1) % corners); m32(piece + 0x14) = first + 0x20 * ((i + corners - 1) % corners); m32(piece + 0x18) = 0; m8(piece + 0x1C) = i + 1 == corners;
    }
    if (chance(0.2f)) m32(first + 0x20 * (corners - 1) + 0x10) = m32(first + 0x14) = 0;                                      // an open one: cut off by the box
    if (chance(0.1f)) m8(first + 0x20 * (corners - 1) + 0x1C) = m32(first + 0x20 * (corners - 1) + 0x10) ? 1 : 0;
    return first;
}
u32 after(u32 piece) { const u32 next = m8(piece + 0x1C) ? 0 : m32(piece + 0x10); return next ? next : m32(piece + 0x18); }
float acrossOf(Point a, Point b) { return a.x * b.y - a.y * b.x; }
bool meets(Point a, Point b, Point c, Point d, Point* at) {
    const Point r{b.x - a.x, b.y - a.y}, s{d.x - c.x, d.y - c.y}, q{c.x - a.x, c.y - a.y}; const float k = acrossOf(r, s); if (k == 0) return false;
    const float t = acrossOf(q, s) / k, u = acrossOf(q, r) / k; if (t < 0 || t > 1 || u < 0 || u > 1) return false;
    *at = plus(a, r, t); return true;
}
void outlinesAreKnown(u32 first, float walks, float misses) {                // walks = the share of the walks that find a corner; misses = of the lines that slip through a zone, so that one lies across the way
    for (u32 va : {0x415510u, 0x415550u, 0x414C60u, 0x438B10u, 0x6BC0C0u}) through(va);
    libraryIsKnown();
    callee(0x414EB0, {"headingOf", "p8 x", 0, Gives::Float, [](Cpu& c, Answer& a) { const float h = kPi / 2 - std::atan2(mf(c.ecx + 4), mf(c.ecx)); a.st0 = h < 0 ? h + 2 * kPi : h; }});
    callee(0x9D7050, {"refreshZones", "i x p20", 1, Gives::Nothing, [=](Cpu& c, Answer&) { m32(c.ecx + 0x18) = first; game::ai::search.lines.first = first; }});
    callee(0x4158E0, {"firstHit", "i x p8 p8 o8", 3, Gives::Eax, [=](Cpu& c, Answer& a) {
        const Point from = get(argument(c, 0)); Point to = get(argument(c, 1)); const bool isMissed = a.eax % 1000 < misses * 1000; a.eax = 0;
        if (!isMissed) for (u32 piece = m32(c.ecx); piece; piece = after(piece)) if (meets(from, to, get(piece), get(piece + 8), &to)) a.eax = piece;
        put(argument(c, 2), to);
    }});
    callee(0x416270, {"walk", "x x i p8 f i i o8", 6, Gives::Al, [=](Cpu& c, Answer& a) {                                    // to the corner that stands out most on that side
        const Point from = get(argument(c, 1)); const bool isOn = (argument(c, 3) & 0xFF) != 0; const bool isFound = a.eax % 1000 < walks * 1000; u32 piece = argument(c, 0); Point best = get(piece);
        for (u32 i = 0; i < 12 && piece; ++i, piece = m32(piece + (isOn ? 0x10 : 0x14))) {
            const Point p = get(piece + (isOn ? 8 : 0)); const float k = acrossOf({best.x - from.x, best.y - from.y}, {p.x - from.x, p.y - from.y}); if (isOn ? k > 0 : k < 0) best = p;
        }
        if (isFound) put(argument(c, 5), best);
        a.eax = isFound ? 1 : 0;
    }});
}
}  // namespace
static void findBearing() {
    const u32 shell = arena(0x20), query = arena(0x24); fill(shell, 0x20); fill(query, 0x24);
    const Point from = somewhere(9000), ahead = towards(oneOf({real(0, 2 * kPi), real(0, 2 * kPi), 0.0f, kPi, 7.5f, -4.0f})); const float reach = oneOf({real(100, 3000), real(10, 100), 10.0f, 9.99f, 0.0f});
    const auto room = [] { return oneOf({real(0, 300), real(0, 300), 0.0f, 0.5f, 1.0f, real(300, 3000)}); };
    put(query, from); put(query + 8, chance(0.95f) ? ahead : Point{0, 0}); mf(query + 0x10) = room(); mf(query + 0x14) = room(); mf(query + 0x18) = reach;
    u32 first = 0, last = 0;
    for (u32 i = 0, count = oneOf<u32>({0, 1, 1, 2, 3, 5}); i < count; ++i) {
        const Point beside = chance() ? Point{-ahead.y, ahead.x} : Point{ahead.y, -ahead.x}; const float size = oneOf({real(5, 100), real(50, 600)});
        const Point centre = plus(plus(from, ahead, real(-0.2f, 1.2f) * reach), beside, oneOf({0.0f, real(0, 1) * size, size + real(-20, 200), real(0, 600)})); const u32 corners = 3 + number(6), ring = newRing(centre, size, corners, chance(0.7f));
        if (last) for (u32 k = 0, piece = last; k < 12 && piece; ++k, piece = m32(piece + 0x10)) m32(piece + 0x18) = ring; else first = ring;
        last = ring;
    }
    m8(shell) = chance(0.96f) ? oneOf<u8>({1, 0x80}) : 0; m32(shell + 0x18) = chance(0.2f) ? 0 : 0xDEAD0000; outlinesAreKnown(first, oneOf({1.0f, 0.8f, 0.4f, 0.0f}), oneOf({0.0f, 0.0f, 0.5f}));
    both({0x9DC2E0, "freeBearing", 1, Pops::All, Gives::Al}, shell, 0, {query});
}
TWIN(bearing) { for (int i = 0; i < 12; ++i) findBearing(); }

// ---- 0x9DE2F0: where the ship and its two ends lie
TWIN(hull) {
    for (u32 va : {0x419260u, 0x4142E0u}) through(va);
    libraryIsKnown();
    const Captain c = newCaptain(); const u32 nav = c.navigation, node = arena(0x160), ship = c.ship; const bool hasNode = chance(0.7f); fill(node, 0x160);
    for (u32 at = 0x13C; at <= 0x150; at += 4) mf(node + at) = real(-60, 60);
    const float across = real(-0.1f, 0.1f); const float axes[16] = {c.ahead.y, 0, -c.ahead.x, 0, across, 1, across, 0, c.ahead.x, real(-0.1f, 0.1f), c.ahead.y, 0, c.place.x, real(-2, 2), c.place.y, 1};
    const u32 fresh = ship + 0xCC; for (u32 i = 0; i < 16; ++i) mf(fresh + 4 * i) = real(-9000, 9000);
    if (chance(0.05f)) for (u32 i = 8; i < 11; ++i) mf(fresh + 4 * i) = 0;
    const bool staysOld = chance(0.1f), isFresh = chance(); std::vector<float> now(axes, axes + 16); m8(ship + 0xC8) = isFresh ? oneOf<u8>({1, 0x80}) : 0; if (isFresh && chance(0.9f)) for (u32 i = 0; i < 16; ++i) mf(fresh + 4 * i) = axes[i];
    callee(0x414DB0, {"refreshWorld", "i x", 0, Gives::Nothing, [=](Cpu& k, Answer&) { for (u32 i = 0; i < 16; ++i) mf(k.ecx + 0xCC + 4 * i) = now[i]; m8(k.ecx + 0xC8) = staysOld ? 0 : 1; }});
    slot(ship, 8, madeUp({"collisionNode", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = hasNode ? node : 0; }, Pops::All, false}));                          // the exe asks twice
    callee(0x98A8E0, {"boundsOf", "i x o12 o12", 2, Gives::Nothing, [](Cpu& k, Answer&) { for (u32 i = 0; i < 3; ++i) { mf(argument(k, 0) + 4 * i) = mf(k.ecx + 0x13C + 4 * i); mf(argument(k, 1) + 4 * i) = mf(k.ecx + 0x148 + 4 * i); } }});
    mf(nav + 0x3E4) = oneOf({real(20, 200), real(20, 200), 0.0f}); mf(nav + 0x1B8) = oneOf({real(50, 900), 0.0f});
    both({0x9DE2F0, "layOutHull", 0, Pops::All, Gives::Nothing}, nav, 0, {});
}
