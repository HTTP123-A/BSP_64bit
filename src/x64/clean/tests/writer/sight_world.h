// sight_world.h - the made-up world of sight_test.cpp: big zeroed objects, every field that the functions read is set in makeWorld; note takers for all they call.
#pragma once
#include "notes.h"
#include "../../own/shared/strings.h"
#include "../../own/weapons/racks/racks_types.h"

namespace weapons::racks {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
struct World {
    u8 unit[0x1100], target[0x1100], gun[0x700], shot[0x600], carrier[2][0x200], shotClass[0x110], gunClass[0x100], unitClass[0x600], model[0x50], racks[3][0x400], parts[3][0x700], squadron[0x200];
    u8 settings[0xB0], director[0x230], crews[0x100], bridge[0x20], aimError[0x90], bot[0xA0], origin[0x10], planeClass[0x140], fuse[0x30], cache[0x10];
    Ammunition ammunition[3];
    u32 line[8], predicate[0x20], lookout[8], modes[3][5], group[8], mix[10], effects[4][0x10], game[0x880], cacheItems[8], classes[8][0x40];
    float errors[60];
    Vec3 a, b, out;
    u32 table[160], flightTable[20], classTable[16];
};
World* world = nullptr;
u32 typeName;
template <class T> T& at(void* base, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset); }
u32 quiet(u32 a, u32 b) {                                                 // an answer that is not written down
    u32 h = seed ^ a * 0x9E3779B1u ^ b * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3CE5; h ^= h >> 13;
    return h;
}
std::string sayVec(const Vec3& v) { return say("%.1f %.1f %.1f ", v.x + 0.013f, v.y + 0.013f, v.z + 0.013f); }
std::string sayMatrix(const Matrix& m) { return sayVec(m.right * 10.0f) + sayVec(m.up * 10.0f) + sayVec(m.forward * 10.0f) + sayVec(m.place); }
STUB(other, 0, kAny, 0, 0); STUB(forget, 0, kAny, 0, 0); STUB(stopWatching, 0, kAny, 0, 0); STUB(torpedoes, 1, kAny, 2, 0); STUB(artillery, 1, kAny, 2, 0); STUB(antiAir, 1, kAny, 2, 0); STUB(charges, 1, kAny, 2, 0);
STUB(deck, 0, kYesNo, 0, 0); STUB(tubes, 0, kYesNo, 0, 0); STUB(takeRound, 1, kAny, 0, 0); STUB(hasRound, 1, kYesNo, 0, 0); STUB(setReload, 3, kAny, 0, 4); STUB(placeDevice, 0, kAny, 0, 0); STUB(resizeModes, 1, kAny, 0, 0);
STUB(loadModel, 1, kAny, 0, 0); STUB(needModel, 1, kAny, 0, 0); STUB(ordnance, 1, kAny, 0, 0); STUB(hasOrdnance, 2, kYesNo, 0, 0); STUB(mixed, 1, kAny, 0, 2); STUB(empty, 0, kYesNo, 0, 0); STUB(slot9, 1, kAny, 0, 0);
STUB(slot15, 0, kAny, 0, 0); STUB(slot8, 1, kAny, 0, 2); STUB(readState, 0, kAny, 0, 0); STUB(visible, 1, kAny, 0, 0); STUB(stepBomb, 1, kAny, 0, 2); STUB(activate, 0, kAny, 0, 0); STUB(loadGun, 0, kAny, 0, 0);
STUB(nodeFlags, 0, kAny, 0, 0); STUB(setSquadron, 1, kAny, 0, 0); STUB(isKamikaze, 0, kYesNo, 0, 0); STUB(sub11, 0, kAny, 0, 0);
void noteKind(Cpu& c) { leaveStub(c, 1, 0xAB00 | static_cast<u32>(quiet(c.ecx - worldFirst, argument(c, 1)) % 100 < 60)); }
void noteRefresh(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }
void noteSettings(Cpu& c) { leaveStub(c, 0, addressOf(world->settings)); }
void noteVelocity(Cpu& c) { *x32::gp<Vec3>(argument(c, 1)) = {12, -1, 7}; leaveStub(c, 1, argument(c, 1)); }
template <u32 N> void noteNumber(Cpu& c) { leaveStub(c, 0, 0x100 + N); }
void noteSkill(Cpu& c) { leaveStub(c, 0, 2); }
void noteRadius(Cpu& c) { leaveStubFloat(c, 0, 4.0f); }
void noteRandom(Cpu& c) { const float a = floatArgument(c, 1), b = floatArgument(c, 2); leaveStubFloat(c, 2, a + (b - a) * 0.3f); }
void noteDrop(Cpu& c) { leaveStubFloat(c, 0, static_cast<float>(quiet(1, 1) % 30)); }
void hitSomething(u32 hit, bool isHit) {
    if (!isHit || !hit) return;
    x32::m32(hit) = quiet(2, 2) % 4 ? addressOf(world->target) : 0;
    *x32::gp<Vec3>(hit + 8) = {5, static_cast<float>(quiet(3, 3) % 20) - 10.0f, 6};
}
void noteWorldLine(Cpu& c) {
    answer("world line " + nameOf(c.ecx) + say(" %X %d ", argument(c, 1), argument(c, 5)) + sayVec(*x32::gp<Vec3>(argument(c, 2))) + sayVec(*x32::gp<Vec3>(argument(c, 3))));
    const bool hit = quiet(4, 4) & 1; hitSomething(argument(c, 4), hit); leaveStub(c, 5, 0x700 | static_cast<u32>(hit));
}
void noteFirstLine(Cpu& c) {
    answer(say("first %X %X %X ", c.ecx, argument(c, 3), argument(c, 5)) + sayVec(*x32::gp<Vec3>(argument(c, 1))) + sayVec(*x32::gp<Vec3>(argument(c, 2))));
    const bool hit = quiet(5, 5) & 1; hitSomething(argument(c, 4), hit); leaveStub(c, 5, 0x700 | static_cast<u32>(hit));
}
void noteNearestLine(Cpu& c) {
    answer(say("nearest %X %X %X %d ", c.ecx, argument(c, 3), argument(c, 4), argument(c, 6)) + sayVec(*x32::gp<Vec3>(argument(c, 1))) + sayVec(*x32::gp<Vec3>(argument(c, 2))));
    const bool hit = quiet(6, 6) % 3 != 0; hitSomething(argument(c, 5), hit); leaveStub(c, 6, 0x700 | static_cast<u32>(hit));
}
void noteTree(Cpu& c) {
    answer(say("tree %X %d %d ", c.ecx, argument(c, 3), argument(c, 5)) + sayVec(*x32::gp<Vec3>(argument(c, 1))) + sayVec(*x32::gp<Vec3>(argument(c, 2))));
    const bool hit = quiet(7, 7) & 1; hitSomething(argument(c, 4), hit); leaveStub(c, 5, 0x700 | static_cast<u32>(hit));
}
void noteQueueHit(Cpu& c) {
    const u32* h = x32::gp<u32>(c.ecx);
    std::string text = "queue " + nameOf(h[0]) + " " + nameOf(h[1]);
    for (int i = 2; i < 11; ++i) text += say(" %.1f", std::bit_cast<float>(h[i]));
    answer(text + " " + sayVec(*x32::gp<Vec3>(c.edx)));
    leaveStub(c, 0, 0);
}
void noteScore(Cpu& c) { answer(say("score %X ", c.ecx) + nameOf(argument(c, 1))); leaveStub(c, 2, 0); }
void noteExplode(Cpu& c) {
    answer("explode " + sayVec(*x32::gp<Vec3>(c.ecx)) + nameOf(c.edx) + " " + nameOf(argument(c, 1)) + say(" %d %d %d", argument(c, 2) & 0xFF, argument(c, 3), argument(c, 4)));
    leaveStub(c, 4, 0);
}
void noteEffect(Cpu& c) {
    answer(say("effect in %X ", c.edx) + nameOf(argument(c, 1)) + " " + sayVec(*x32::gp<Vec3>(argument(c, 2))) + say("%d %d", argument(c, 3), argument(c, 4)));
    --at<s32>(x32::gp<u8>(argument(c, 1)), 4);
    ++world->effects[3][1];
    x32::m32(c.ecx) = addressOf(world->effects[3]);
    leaveStub(c, 4, c.ecx);
}
void noteIntercept(Cpu& c) {
    answer("intercept " + sayVec(*x32::gp<Vec3>(c.ecx)) + nameOf(c.edx) + say(" %.1f ", floatArgument(c, 1)) + sayVec(*x32::gp<Vec3>(argument(c, 2))));
    *x32::gp<Vec3>(argument(c, 3)) = {1, 2, 3};
    leaveStub(c, 4, 1);
}
void noteDirection(Cpu& c) {
    const float yaw = floatArgument(c, 1), pitch = floatArgument(c, 2);
    *x32::gp<Vec3>(c.ecx) = {std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch)};
    leaveStub(c, 2, c.ecx);
}
void noteSees(Cpu& c) { answer("sees " + nameOf(c.ecx) + say(" %.1f %.1f %.1f", floatArgument(c, 1), floatArgument(c, 2), floatArgument(c, 3))); leaveStub(c, 3, 0x700 | (quiet(8, 8) & 1)); }
void notePoints(Cpu& c) { leaveStub(c, 0, 0x700 | (quiet(9, 9) & 1)); }
void notePredicate(Cpu& c) {
    answer("predicate " + sayVec(*x32::gp<Vec3>(argument(c, 1))) + nameOf(argument(c, 2)) + " " + nameOf(argument(c, 3)) + say(" %.1f", floatArgument(c, 4)));
    leaveStub(c, 4, 0x700 | (quiet(10, 10) & 1));
}
void noteLeader(Cpu& c) { leaveStub(c, 0, quiet(11, 11) % 3 ? addressOf(world->target) : 0); }
void noteWatch(Cpu& c) { answer("watch " + nameOf(c.ecx) + " by " + nameOf(c.edx)); leaveStub(c, 0, 0); }
void noteBase(Cpu& c) { x32::gp<u32>(c.ecx)[4] = argument(c, 1); leaveStub(c, 1, c.ecx); }
void noteBroadcast(Cpu& c) {
    const u32* m = x32::gp<u32>(argument(c, 1));
    answer("broadcast " + nameOf(c.ecx) + say(" %X %X %d %d %d %d", m[0], m[4], m[1], m[7] & 0xFF, m[8], argument(c, 2)));
    leaveStub(c, 2, 0);
}
void noteRoute(Cpu& c) {
    const u32* m = x32::gp<u32>(argument(c, 1));
    answer("route " + nameOf(c.ecx) + say(" %X %X %d %d ", m[4], m[7] & 0xFFFF, argument(c, 2), argument(c, 3)) + sayVec(*reinterpret_cast<const Vec3*>(m + 8)));
    leaveStub(c, 3, 0);
}
void noteShotClass(Cpu& c) { answer(say("class %d", c.edx)); ++world->effects[2][1]; x32::m32(c.ecx) = addressOf(world->effects[2]); leaveStub(c, 0, c.ecx); }
void noteParties(Cpu& c) { leaveStub(c, 0, quiet(12, 12) % 3 ? 1 : 2); }
template <int ARGUMENTS, u32 FLIGHT> void noteMade(Cpu& c) {              // a constructor
    answer(ARGUMENTS ? say("made with %d", argument(c, 1)) : "made");
    x32::m32(c.ecx) = addressOf(world->table);
    x32::m32(c.ecx + FLIGHT) = addressOf(world->flightTable);
    leaveStub(c, ARGUMENTS, c.ecx);
}
void noteScene(Cpu& c) { answer(say("scene %d %X ", argument(c, 1), argument(c, 2)) + sayMatrix(*x32::gp<Matrix>(argument(c, 3)))); leaveStub(c, 3, 0); }
void noteBag(Cpu& c) { leaveStub(c, 1, 0); }
void noteEnd(Cpu& c) { leaveStub(c, 0, 0); }
void noteAddInt(Cpu& c) { answer(say("%s=%d", x32::gp<const char>(argument(c, 1)), argument(c, 2))); leaveStub(c, 2, 0); }
void noteAddFloat(Cpu& c) { answer(say("%s=%.1f", x32::gp<const char>(argument(c, 1)), floatArgument(c, 2))); leaveStub(c, 2, 0); }
void noteAddVector(Cpu& c) { answer(say("%s=%.1f %.1f %.1f", x32::gp<const char>(argument(c, 1)), floatArgument(c, 2), floatArgument(c, 3), floatArgument(c, 4))); leaveStub(c, 4, 0); }
void noteSquadron(Cpu& c) {
    answer(say("squadron %d %s %d %d ", c.ecx, x32::gp<const char>(c.edx), argument(c, 1), argument(c, 4)) + sayMatrix(*x32::gp<Matrix>(argument(c, 2))));
    leaveStub(c, 4, addressOf(world->squadron));
}
void noteKeep(Cpu& c) { x32::m32(c.ecx) = 0x5150; leaveStub(c, 1, c.ecx); }
void noteSaved(Cpu& c) { std::memset(x32::gp<u8>(argument(c, 1)), 0, 20); leaveStub(c, 1, argument(c, 1)); }
void noteAppendLua(Cpu& c) { leaveStub(c, 1, 0); }
void noteKey(Cpu& c) { answer(say("key %d %s", argument(c, 1), x32::gp<const char>(argument(c, 2)))); leaveStub(c, 2, 0); }
void noteField(Cpu& c) {
    const char* key = x32::gp<const char>(argument(c, 2));
    const u32 type = argument(c, 3), to = argument(c, 4);
    answer(say("field %d %s %d ", argument(c, 1), key, type) + nameOf(to));
    if (type == 1) x32::m32(to) = 7; else if (type == 2) *x32::gp<float>(to) = 2.5f; else x32::m8(to) = 1;
    leaveStub(c, 4, 0);
}
void noteGlobals(Cpu& c) { answer("globals " + nameOf(c.ecx)); leaveStub(c, 1, argument(c, 1)); }
void noteName(Cpu& c) { answer(say("name %s", x32::gp<const char>(argument(c, 2)))); leaveStub(c, 2, argument(c, 1)); }
void noteIndex(Cpu& c) { answer(say("index %d", argument(c, 2))); leaveStub(c, 2, argument(c, 1)); }
void noteText(Cpu& c) { leaveStub(c, 0, typeName); }
void noteSetBool(Cpu& c) { answer("set " + std::string(x32::gp<game::String>(argument(c, 1))->view()) + say(" %d", argument(c, 2) & 0xFF)); leaveStub(c, 2, 0); }
template <u32 WHICH> void noteMadeClass(Cpu& c) { x32::m32(c.ecx) = addressOf(world->classTable); x32::m32(c.ecx + 4) = 1; x32::m32(c.ecx + 8) = WHICH; leaveStub(c, 0, c.ecx); }
void noteCache(Cpu& c) { leaveStub(c, 0, addressOf(world->cache)); }
void noteResize(Cpu& c) { answer(say("resize %d", argument(c, 1))); x32::m32(c.ecx + 4) = argument(c, 1); leaveStub(c, 1, 0); }
void noteLoadFields(Cpu& c) { answer(say("load class kind %d", x32::m32(c.ecx + 8))); leaveStub(c, 1, 0); }
void noteLoadEffect(Cpu& c) { answer("load effect " + std::string(x32::gp<game::String>(c.ecx)->view())); leaveStub(c, 0, 0x99); }

void replaceAll(World& w) {
    static const u32 unknown = addressFor(note<&s_other>);
    static const std::pair<int, u32> entity[] = {
        {8, addressFor(noteNumber<8>)}, {11, addressFor(note<&s_sub11>)}, {13, addressFor(noteVelocity)}, {21, addressFor(noteRadius)}, {23, addressFor(noteKind)}, {38, addressFor(noteScene)}, {44, addressFor(noteNumber<44>)},
        {75, addressFor(noteSkill)}, {125, addressFor(note<&s_hasRound>)}, {126, addressFor(note<&s_takeRound>)}, {131, addressFor(note<&s_empty>)}, {136, addressFor(note<&s_ordnance>)}};
    static const std::pair<int, u32> flight[] = {{1, addressFor(notePredicate)}, {8, addressFor(note<&s_slot8>)}, {9, addressFor(note<&s_slot9>)}, {15, addressFor(note<&s_slot15>)}};
    static const u32 fields = addressFor(noteLoadFields), mixed = addressFor(note<&s_mixed>);
    for (u32& t : w.table) t = unknown;
    for (u32& t : w.flightTable) t = unknown;
    for (u32& t : w.classTable) t = unknown;
    for (const auto& [slot, f] : entity) w.table[slot] = f;
    for (const auto& [slot, f] : flight) w.flightTable[slot] = f;
    w.classTable[6] = fields;
    w.classTable[8] = mixed;
    static const std::pair<u32, x32::Fn> replaced[] = {
        {::game::exe::fn::entity::refreshWorld, noteRefresh}, {::game::exe::fn::entity::forgetWorld, note<&s_forget>}, {0x432650, noteSettings}, {::game::exe::fn::random::between, noteRandom}, {0x7BD120, noteDrop}, {0x904400, noteWorldLine}, {0x98ADD0, noteFirstLine},
        {0x98B130, noteNearestLine}, {0x42E630, noteNumber<0x30>}, {0x4704B0, noteEnd}, {0x901C20, noteIntercept}, {0x4B4D80, noteDirection}, {0x864680, noteSees}, {0x862C00, notePoints}, {0x8527A0, note<&s_deck>}, {0x8527E0, note<&s_tubes>},
        {0x7788D0, noteLeader}, {0x861D70, note<&s_torpedoes>}, {0x861CD0, note<&s_artillery>}, {0x861D20, note<&s_antiAir>}, {0x861DC0, note<&s_charges>}, {::game::exe::fn::entity::watchEnds, note<&s_stopWatching>}, {::game::exe::fn::entity::watch, noteWatch},
        {::game::exe::fn::gun::setReload, note<&s_setReload>}, {0x4426C0, note<&s_placeDevice>}, {0x72B6D0, note<&s_resizeModes>}, {0x75B430, noteBase}, {0x77C7B0, noteBroadcast}, {::game::exe::fn::message::sendToHost, noteRoute}, {0x879590, note<&s_loadModel>},
        {0x43EBD0, note<&s_needModel>}, {0x6EAFE0, noteShotClass}, {0x7B91C0, note<&s_hasOrdnance>}, {0x98AC20, noteTree}, {0x926E80, noteQueueHit}, {0x915F20, noteScore}, {0x84BAD0, noteExplode}, {::game::exe::fn::effect::startAtPlace, noteEffect},
        {0x803510, noteParties}, {0x779AA0, note<&s_isKamikaze>}, {0x856050, noteMade<1, 0x310>}, {0x70CAE0, noteMade<0, 0x170>}, {0x6FE950, noteMade<1, 0x310>}, {0x6FF800, noteMade<1, 0x310>}, {0x923870, noteScene},
        {0x77FAD0, note<&s_readState>}, {0x6E0B40, note<&s_visible>}, {0x6E1300, note<&s_stepBomb>}, {0x6E2E10, note<&s_activate>}, {::game::exe::fn::bag::make, noteBag}, {::game::exe::fn::bag::addInt, noteAddInt}, {::game::exe::fn::bag::addFloat, noteAddFloat},
        {0x8F37E0, noteAddVector}, {::game::exe::fn::bag::end, noteEnd}, {::game::exe::fn::squadron::create, noteSquadron}, {::game::exe::fn::bag::keep, noteKeep}, {0x6FE910, note<&s_setSquadron>}, {0x9238A0, noteSaved}, {0x442220, noteAppendLua}, {0xBD8E20, noteKey},
        {0xBD6830, noteField}, {0xBD7A20, noteEnd}, {0x441A20, noteEnd}, {0x72F060, note<&s_loadGun>}, {0x729700, note<&s_nodeFlags>}, {0xB67980, noteGlobals}, {0xB67800, noteName}, {0xB67720, noteIndex}, {0xB662B0, noteText},
        {0xB673A0, noteSetBool}, {0xB67700, noteEnd}, {0x6E9B70, noteCache}, {0x6E86F0, noteResize}, {0x7188A0, noteLoadEffect}, {0x6E8320, noteMadeClass<1>}, {0x6EA200, noteMadeClass<8>}, {0x6EA260, noteMadeClass<9>},
        {0x6EA4F0, noteMadeClass<10>}, {0x6EA3A0, noteMadeClass<11>}, {0x6EA6B0, noteMadeClass<12>}, {0x6EA7F0, noteMadeClass<13>}, {0x6EA870, noteMadeClass<14>}, {0x6EA720, noteMadeClass<15>}, {0x6EA470, noteMadeClass<16>},
        {0x6EA330, noteMadeClass<17>}, {0x6EA5E0, noteMadeClass<18>}};
    static bool isReady = false;
    if (!isReady) for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    isReady = true;
}
Matrix anyAxes(Random& r) {
    const float a = r.number(-3, 3), s = std::sin(a), c = std::cos(a), b = r.number(-0.5f, 0.5f);
    return {{c, 0, -s}, 0, {-s * std::sin(b), std::cos(b), -c * std::sin(b)}, 0, {s * std::cos(b), std::sin(b), c * std::cos(b)}, 0, {r.number(-300, 300), r.number(-20, 100), r.number(-300, 300)}, 1};
}
void makeWorld(Random& r) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 petrel = addressOf(std::strcpy(fresh<char>(16), "Petrel"));
    static const char* const types[] = {"bullet", "Artillery", "Kamikaze", "Bomb", "Torpedo", "DepthCharge", "DummyTarget", "DummyKamikazePlane", "DummySubmarine", "Paratrooper", "Flak", "Rocket", "WaterMine", "Laser"};
    static char* const typeTexts = fresh<char>(14 * 32);
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;                                       // forget what the case before asked for
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    replaceAll(w);
    for (int i = 0; i < 14; ++i) std::strcpy(typeTexts + 32 * i, types[i]);
    typeName = addressOf(typeTexts + 32 * r.below(14));
    for (u8* e : {w.unit, w.target, w.gun, w.shot, w.carrier[0], w.carrier[1], w.racks[0], w.racks[1], w.racks[2], w.parts[0], w.parts[1], w.parts[2]}) {
        at<u32>(e, 0) = addressOf(w.table);
        at<Matrix>(e, 0x74) = anyAxes(r); at<Matrix>(e, 0xCC) = anyAxes(r); e[0xC8] = r.chance(60);
        at<u32>(e, 0x54) = static_cast<u32>(r.below(2)); at<u32>(e, 0x58) = static_cast<u32>(r.below(9)); at<u32>(e, 0x180) = 0x18; at<u32>(e, 0x174) = 0x50033;
        e[0x5C] = r.chance(90);
        for (u32 o : {0x5Du, 0x5Eu, 0x5Fu, 0x60u}) e[o] = r.chance(10);
    }
    for (u8* u : {w.unit, w.target}) {
        at<u32>(u, 0x538) = r.chance(90) ? addressOf(w.unitClass) : 0; at<s32>(u, 0x390) = r.below(4); u[0x4A0] = r.chance(50); u[0xC3A] = r.chance(30);
        at<u32>(u, 0x738) = addressOf(w.parts[0]); at<u32>(u, 0x34) = r.chance(70) ? 0x99 : 0;
    }
    at<u32>(w.unit, 0x538) = addressOf(w.unitClass);
    at<u32>(w.unitClass, 0x50) = r.chance(70) ? addressOf(w.model) : 0; at<float>(w.unitClass, 0xA8) = 9;
    at<float>(w.model, 0x2C) = r.number(-9, 0); at<float>(w.model, 0x38) = r.number(0, 30);
    for (u32 o = 0x510; o < 0x51C; o += 4) at<float>(w.unitClass, o) = r.chance(80) ? r.number(1, 90) : 0.0f;
    at<u32>(w.unitClass, 0x51C) = addressOf(w.effects[0]);
    for (auto& e : w.effects) { e[0] = addressOf(w.classTable); e[1] = 5; }
    for (u32 o = 0x88; o < 0xA8; o += 4) at<float>(w.settings, o) = r.number(0.2f, 5);
    for (float& e : w.errors) e = r.number(0, 1);
    global<u32>(0xE19994) = addressOf(w.errors);
    // shots and guns
    at<u32>(w.shotClass, 0) = addressOf(w.classTable); at<s32>(w.shotClass, 0xC) = 31; at<float>(w.shotClass, 0x50) = r.number(50, 900); at<float>(w.shotClass, 0x58) = 5; at<float>(w.shotClass, 0x60) = r.number(50, 900);
    at<float>(w.shotClass, 0x70) = 3; at<float>(w.shotClass, 0xD8) = r.number(0, 0.5f); at<float>(w.shotClass, 0xDC) = r.number(1, 5); at<float>(w.shotClass, 0xE0) = 10; at<float>(w.shotClass, 0xE4) = 60;
    for (int i = 0; i < 3; ++i) at<u32>(&w.ammunition[i], 0x34) = i == 2 && r.chance(50) ? 0 : addressOf(w.shotClass);
    at<u32>(w.gunClass, 0x38) = static_cast<u32>(r.below(2)); w.gunClass[0x44] = r.chance(20); at<u32>(w.gunClass, 0x74) = addressOf(w.ammunition); at<s32>(w.gunClass, 0x78) = r.below(4); at<s32>(w.gunClass, 0x80) = r.below(9);
    for (u8* g : {w.gun, w.parts[0], w.parts[1], w.parts[2]}) {
        at<u32>(g, 0x3C) = addressOf(w.unit); at<u32>(g, 0x3F0) = addressOf(w.unit); at<u32>(g, 0x3F4) = addressOf(w.gunClass); at<u32>(g, 0x3F8) = addressOf(w.ammunition);
        at<u32>(g, 0x3A8) = addressOf(w.modes); at<s32>(g, 0x3AC) = r.below(4); at<s32>(g, 0x3FC) = r.below(3); at<s32>(g, 0x448) = r.below(4); at<s32>(g, 0x43C) = r.below(4); at<s32>(g, 0x440) = r.below(4) - 1;
        at<float>(g, 0x474) = r.number(0, 20);
        if (r.chance(80)) at<u32>(g, 0x398) = addressOf(w.bot);
    }
    for (auto& m : w.modes) m[2] = static_cast<u32>(1 + r.below(4));
    const int parts = r.below(4);
    u8* whole = r.chance(50) ? w.unit : w.gun;
    for (int i = 0; i < parts; ++i) at<u32>(i ? w.parts[i - 1] : whole, i ? 0x44 : 0x48) = addressOf(w.parts[i]);
    for (u32 i = 0; i < 3; ++i) at<u32>(w.unit, 0x974 + 4 * i) = addressOf(w.racks[i]);
    at<s32>(w.unit, 0x994) = r.below(4);
    w.mix[3] = addressOf(&w.mix[8]); w.mix[4] = static_cast<u32>(r.below(2)); w.mix[6] = addressOf(&w.mix[9]); w.mix[7] = static_cast<u32>(r.below(2));
    w.mix[8] = r.chance(70) ? addressOf(w.effects[0]) : 0; w.mix[9] = addressOf(w.effects[1]);
    // what the crews remember
    const int seen = r.below(3);
    auto* memory = static_cast<u32*>(game::allocate(6 * 12));
    for (int i = 0; i < seen; ++i) { memory[3 * i] = addressOf(r.chance(40) ? w.target : w.gun); memory[3 * i + 1] = static_cast<u32>(r.below(2)); memory[3 * i + 2] = std::bit_cast<u32>(r.number(0, 2)); }
    w.lookout[1] = addressOf(memory); w.lookout[2] = static_cast<u32>(seen); w.lookout[3] = static_cast<u32>(r.chance(50) ? seen : 6);
    w.line[1] = addressOf(w.gun); w.line[2] = r.chance(85) ? addressOf(w.predicate) : 0; w.line[3] = w.lookout[1]; w.line[4] = w.lookout[2]; w.line[5] = w.lookout[3];
    w.predicate[0] = addressOf(w.flightTable);
    for (u32 o = 0x70; o < 0x7D; ++o) w.crews[o] = r.chance(50);
    at<u32>(w.crews, 4) = r.chance(90) ? addressOf(w.unit) : 0; at<u32>(w.crews, 0x50) = r.chance(80) ? addressOf(w.unit) : 0;
    for (u32 o : {0x3Cu, 0x3Du, 0x220u, 0x221u, 0x222u, 0x223u}) w.director[o] = r.chance(50);
    at<u32>(w.bridge, 0) = addressOf(w.crews); at<u32>(w.bridge, 4) = addressOf(w.director); at<s32>(w.bridge, 8) = r.below(5);
    for (u32 o = 0xC; o < 0x11; ++o) w.bridge[o] = r.chance(50);
    for (u32 o : {0x74u, 0x78u, 0x7Cu, 0x84u}) at<float>(w.aimError, o) = r.number(0, 20);
    w.aimError[0x88] = r.chance(40);
    // the flying bomb and the depth charge are w.shot, the rack is w.gun
    at<u32>(w.shot, 0x310) = addressOf(w.flightTable); at<u32>(w.shot, 0x314) = addressOf(w.shotClass); at<Vec3>(w.shot, 0x318) = r.chance(80) ? anyAxes(r).place : Vec3{0, 0, 0};
    w.shot[0x354] = r.chance(50); at<u32>(w.shot, 0x188) = 4; at<float>(w.shot, 0x480) = r.chance(50) ? -1.0f : r.number(0, 10); at<s32>(w.shot, 0x484) = 55; at<s32>(w.shot, 0x4A0) = 3;
    if (r.chance(50)) at<u32>(w.shot, 0x47C) = addressOf(w.target);
    if (r.chance(20)) at<u32>(w.shot, 0x49C) = addressOf(w.squadron);
    at<u32>(w.planeClass, 0x13C) = r.chance(80) ? petrel : 0; at<s32>(w.planeClass, 0x70) = 77;
    at<s32>(w.origin, 4) = 2 + r.below(2);
    for (u8* e : {w.shot, w.gun}) at<u32>(e, 0xC0) = r.chance(70) ? addressOf(w.origin) : 0;
    at<float>(w.fuse, 4) = 1.5f; at<float>(w.fuse, 8) = 2.5f; at<u32>(w.fuse, 0x20) = r.chance(60) ? addressOf(w.target) : 0;
    at<u32>(w.cache, 4) = addressOf(w.cacheItems); at<s32>(w.cache, 8) = r.below(5);
    for (int i = 0; i < at<s32>(w.cache, 8); ++i) if (r.chance(40)) { w.cacheItems[i] = addressOf(w.classes[i]); w.classes[i][1] = 3; }
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    w.game[0x1FE4 / 4] = static_cast<u32>(r.below(3)); w.game[0x19CC / 4] = 0x771; w.game[0x19EC / 4] = 0x772; w.game[0x21A0 / 4] = 0x773;
    global<float>(::game::exe::var::gameTime) = 10;
    global<Vec3>(::game::exe::var::nowhere) = {-1, -2, -3};
    w.a = anyAxes(r).place; w.b = anyAxes(r).forward;
}
}  // namespace
}  // namespace weapons::racks
