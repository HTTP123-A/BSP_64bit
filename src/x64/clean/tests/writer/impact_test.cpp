// impact_test.cpp - own/weapons/shots/impact.cpp against the exe: a shot on its way of one step, a unit, water, soldiers of a landing.
#include "notes.h"
#include "../../own/weapons/shots/shots_types.h"

namespace weapons::shots {
using namespace test;
namespace {
constexpr int kSoldiers = 4;
struct SoldierNode { u32 next, previous, cls, entity; u8 unknown08[0x24]; s32 state; float seconds; };
struct LandingNode { u32 left, parent, right, id, landing; u8 black, isEnd, unknown[2]; };
struct World {
    u8 shot[0x1000], hit[0x1000], target[0x1000], shooter[0x200], cls[0x100], landing[2][0xE0];
    Flight flight;
    u32 steering[1], task[2], taskTarget[0x24], holder[0x10], game[0x880], kinds;
    Vec3 segments[16]; s32 segmentCount; Vec3 along;
    Entity soldierEntities[2][kSoldiers];
    SoldierNode soldierHeads[2][3], soldiers[2][kSoldiers];
    LandingNode landingHead, landings[2];
    u8 soldierClass[0x70];
    u32 deaths[6];
    u32 impact[0x1C];
    u32 entityTable[80], flightTable[16], steeringTable[16];
};
World* world = nullptr;
template <class T> T& at(void* base, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset); }
u32 quiet(u32 a, u32 b) {                                                 // an answer that is not written down: our version asks in another order, that is no difference
    u32 h = seed ^ a * 0x9E3779B1u ^ b * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3CE5; h ^= h >> 13;
    return h;
}
std::string sayVec(const Vec3& v) { return say("%.1f %.1f %.1f ", v.x + 0.013f, v.y + 0.013f, v.z + 0.013f); }
STUB(kill, 1, kAny, 0, 0); STUB(route, 3, kAny, 0, 0); STUB(crash, 0, kAny, 0, 0); STUB(stops, 0, kAny, 0, 0); STUB(plays, 3, kAny, 0, 0); STUB(group, 1, kAny, 0, 2);
STUB(comesOut, 1, kAny, 0, 0); STUB(divesIn, 1, kAny, 0, 0); STUB(other, 0, kAny, 0, 0); STUB(news, 1, kYesNo, 0, 0);
void noteKind(Cpu& c) {
    const u32 kind = argument(c, 1), percent = kind == 0x3A ? 85 : kind == 0xF || kind == 0x2A ? 50 : 30;
    leaveStub(c, 1, 0xAB00 | static_cast<u32>(quiet(c.ecx - worldFirst, kind) % 100 < percent));
}
void noteTold(Cpu& c) {
    const u32* n = x32::gp<u32>(argument(c, 1));
    leaveStub(c, 1, 0x700 | (answer(say("told %s: %d %s", nameOf(c.ecx).c_str(), n[0], nameOf(n[1]).c_str())) >> 8 & 1));
}
void noteIgnored(Cpu& c) { leaveStub(c, 0, 0x1234); }
void noteRadius(Cpu& c) { leaveStubFloat(c, 0, 3.5f); }
void noteSwims(Cpu& c) { leaveStub(c, 0, quiet(1, 1) % 3); }
void noteEnds(Cpu& c) { leaveStub(c, 0, 0x500 | (quiet(2, 1) & 1)); }
void noteSteers(Cpu& c) { leaveStub(c, 0, 0x500 | (quiet(3, 1) & 1)); }
void noteRandom(Cpu& c) { const float a = floatArgument(c, 1), b = floatArgument(c, 2); leaveStubFloat(c, 2, a + (b - a) * 0.25f); }
void noteWord(Cpu& c) { leaveStub(c, 0, quiet(4, 4)); }
void noteSpawn(Cpu& c) { answer("effect " + nameOf(c.ecx) + " " + sayVec(*x32::gp<Vec3>(c.edx)) + nameOf(argument(c, 1))); leaveStub(c, 1, 0); }
void noteMessage(Cpu& c) {
    answer(say("message %d %d ", argument(c, 1), argument(c, 2)) + sayVec(*x32::gp<Vec3>(argument(c, 3))) + nameOf(argument(c, 4)));
    leaveStub(c, 4, 0x4321);
}
void noteQueue(Cpu& c) {
    const u32* h = x32::gp<u32>(c.ecx);
    answer("queue " + nameOf(h[0]) + " " + nameOf(h[1]) + " " + sayVec(*x32::gp<Vec3>(c.ecx + 8)) + say("%.1f ", std::bit_cast<float>(h[5])) + sayVec(*x32::gp<Vec3>(c.edx) * 10.0f));
    leaveStub(c, 0, 0);
}
void noteExplode(Cpu& c) {
    answer("explode " + sayVec(*x32::gp<Vec3>(c.ecx)) + nameOf(c.edx) + say(" %.2f %d ", *x32::gp<float>(argument(c, 1)), argument(c, 2) & 0xFF) + nameOf(argument(c, 3)) + " " + nameOf(argument(c, 4)));
    leaveStub(c, 4, 0);
}
void noteSweep(Cpu& c) {
    answer(say("sweep %X ", c.ecx) + nameOf(argument(c, 1)) + " " + nameOf(argument(c, 2)));
    const u32 n = quiet(5, 5);
    if (n & 1) { x32::m32(argument(c, 3)) = n & 14 ? addressOf(world->hit) : 0; *x32::gp<Vec3>(argument(c, 3) + 8) = {10, 20, 30}; }
    leaveStub(c, 3, 0x900 | (n & 1));
}
void noteIndex(Cpu& c) { leaveStub(c, 0, 0x77); }
template <int OUT> void noteWater(Cpu& c) {
    answer(say("water %d ", OUT) + nameOf(c.edx));
    *x32::gp<Vec3>(c.ecx) = {7, 0, 8};
    x32::m8(c.ecx + 12) = quiet(6, 6) % 4 != 0;
    leaveStub(c, 0, c.ecx);
}
void noteRefresh(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }

void makeWorld(Random& r) {
    if (!world) { world = fresh<World>(); }
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 unknown = addressFor(note<&s_other>), kind = addressFor(noteKind), told = addressFor(noteTold), ignored = addressFor(noteIgnored), radius = addressFor(noteRadius), swims = addressFor(noteSwims),
        ends = addressFor(noteEnds), out = addressFor(note<&s_comesOut>), in = addressFor(note<&s_divesIn>), steers = addressFor(noteSteers);
    const std::pair<u32, x32::Fn> replaced[] = {
        {::game::exe::fn::entity::refreshWorld, noteRefresh}, {::game::exe::fn::random::between, noteRandom}, {0x84B6F0, noteSpawn}, {0x84B000, noteMessage}, {0x77C2A0, note<&s_route>}, {0x926D90, note<&s_kill>}, {0x926E80, noteQueue},
        {0x84BAD0, noteExplode}, {0x42E630, noteIndex}, {0x98B370, noteSweep}, {0x84B380, noteWater<0>}, {0x84B4B0, noteWater<1>}, {0x7BC4E0, note<&s_crash>}, {0xBD2FC0, noteWord}, {0x480BF0, note<&s_stops>},
        {0x4B0F80, note<&s_plays>}, {0x480C20, note<&s_group>}};
    static bool isReady = false;
    if (!isReady) for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    isReady = true;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    for (u32& f : w.entityTable) f = unknown;
    for (u32& f : w.flightTable) f = unknown;
    w.entityTable[21] = radius; w.entityTable[23] = kind; w.entityTable[44] = ignored; w.entityTable[62] = told;
    w.flightTable[9] = out; w.flightTable[10] = in; w.flightTable[11] = swims; w.flightTable[12] = ends;
    w.steeringTable[14] = steers;
    for (u8* e : {w.shot, w.hit, w.target, w.shooter}) at<u32>(e, 0) = addressOf(w.entityTable);
    if (r.chance(60)) at<u32>(w.hit, 0x3C) = addressOf(w.target);
    for (u8* e : {w.shot, w.hit}) at<u32>(e, 0x9D4) = static_cast<u32>(r.below(3));
    at<float>(w.shot, 0x908) = r.number(0, 4);
    if (r.chance(80)) at<u32>(w.shot, 0xBF4) = addressOf(w.task);
    w.task[1] = addressOf(w.taskTarget); w.taskTarget[0x7C / 4] = addressOf(r.chance(60) ? w.hit : w.target);
    at<s32>(w.shot, 0xC18) = r.below(4);
    at<u32>(w.shot, 0x72C) = addressOf(w.steeringTable);
    w.shot[0x5D] = r.chance(30); w.shot[0x60] = r.chance(30);
    at<u32>(w.shot, 0x310) = addressOf(w.flightTable);
    w.flight.table = addressOf(w.flightTable);
    setRef(w.flight.entity, reinterpret_cast<Entity*>(w.shot));
    at<u8>(&w.flight, 0x45) = r.chance(60);
    at<s32>(w.cls, 8) = r.chance(50) ? 0x10 + r.below(2) : 5;
    w.cls[0x6C] = r.chance(60); w.cls[0x74] = r.chance(40);
    for (u32 o = 0xAC; o < 0xBC; o += 4) at<float>(w.cls, o) = r.number(10, 90);
    const float size = r.chance(50) ? 30.0f : 6.0f;
    w.segmentCount = r.chance(95) ? 1 + r.below(3) : 0;
    const auto any = [&] { return Vec3{r.number(-size, size), r.number(-4, 4), r.number(-size, size)}; };
    for (Vec3& v : w.segments) v = any();
    if (r.chance(5)) w.segments[1] = w.segments[0];
    w.along = r.chance(30) ? Vec3{0, 0, 0} : any();
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    w.game[0x1FE4 / 4] = static_cast<u32>(r.below(3));
    w.game[0x21D0 / 4] = addressOf(w.holder);
    // landings: a tree of at most two, the second to the right of the first
    const int landings = r.below(3);
    w.holder[11] = addressOf(&w.landingHead); w.holder[12] = static_cast<u32>(landings);
    const u32 head = addressOf(&w.landingHead), first = addressOf(&w.landings[0]), second = addressOf(&w.landings[1]);
    w.landingHead = {landings ? first : head, landings ? first : head, landings == 2 ? second : landings ? first : head, 0, 0, 1, 1, {}};
    w.landings[0] = {head, head, landings == 2 ? second : head, 1, addressOf(w.landing[0]), 1, 0, {}};
    w.landings[1] = {head, first, head, 2, addressOf(w.landing[1]), 0, 0, {}};
    for (int l = 0; l < 2; ++l) {
        u8* landing = w.landing[l];
        at<Vec3>(landing, 0x9C) = {-20, -5, l ? 0.0f : -20.0f}; at<Vec3>(landing, 0xA8) = {20, 5, 20};
        for (int row = 0; row < 3; ++row) {
            SoldierNode& rowHead = w.soldierHeads[l][row];
            rowHead.next = rowHead.previous = addressOf(&rowHead);
            at<u32>(landing, 0xB4 + 12 * static_cast<u32>(row) + 4) = addressOf(&rowHead);
        }
        for (int i = 0; i < kSoldiers; ++i) {
            Entity& e = w.soldierEntities[l][i];
            e.table = addressOf(w.entityTable); e.worldIsFresh = r.chance(50); e.world.place = {r.number(-12, 12), r.number(-2, 2), r.number(-12, 12)};
            e.world.w3 = 1; localOf(&e) = e.world;
            SoldierNode& s = w.soldiers[l][i];
            SoldierNode& rowHead = w.soldierHeads[l][r.below(3)];
            s.cls = addressOf(w.soldierClass); s.entity = addressOf(&e); s.state = r.below(4);
            s.next = addressOf(&rowHead); s.previous = rowHead.previous;
            x32::m32(rowHead.previous) = addressOf(&s); rowHead.previous = addressOf(&s);
        }
    }
    at<float>(w.soldierClass, 0x1C) = 7; w.soldierClass[0x39] = r.chance(50);
    at<u32>(w.soldierClass, 0x60) = addressOf(w.deaths); at<u32>(w.soldierClass, 0x64) = at<u32>(w.soldierClass, 0x68) = addressOf(w.deaths + 2 * (1 + r.below(3)));
    w.impact[0] = addressOf(&w.flight); w.impact[1] = addressOf(w.shooter); w.impact[2] = addressOf(w.cls);
    for (int i = 4; i < 7; ++i) w.impact[i] = std::bit_cast<u32>(r.number(-1, 1));
    if (r.chance(80)) w.impact[7] = addressOf(w.hit);
    w.impact[8] = addressOf(w.shot);
    for (int i = 9; i < 12; ++i) w.impact[i] = std::bit_cast<u32>(r.number(-90, 90));
}
std::string sayWorld() {
    World& w = *world;
    auto* shot = reinterpret_cast<Entity*>(w.shot);
    std::string text = sayVec(shot->world.place) + say("fresh %d %d patience %d soldiers ", shot->worldIsFresh, shot->inverseIsFresh, at<s32>(w.shot, 0xC18));
    for (auto& landing : w.soldiers) for (SoldierNode& s : landing) text += say("%d %.0f ", s.state, s.seconds);
    return text;
}
using Call = std::function<std::string(Run&, Random&, World&)>;
void test1(const char* name, u32 address, const Call& f) {
    compare(name, address, 6000, [&f](Run& run, Random& r) { makeWorld(r); std::string text = f(run, r, *world); return text + sayWorld() + notes; });
}
void run() {
    test1("passesNear", 0x428090, [](Run& run, Random& r, World& w) { if (dot(w.segments[0] - w.segments[1], w.segments[0] - w.segments[1]) == 0.0f) w.segments[1].x += 1.0f; const u32 n = run(0x428090, &w.along, {r.number(0.1f, 9), &w.segments[1]}, &w.segments[0]); return say("= %d ", n & 0xFF); });
    test1("hitSoldiers", 0x428420, [](Run& run, Random&, World& w) { w.segments[1].x += 0.5f; run(0x428420, w.segments, {5.0f}); return std::string(); });
    test1("tellOwners", 0x84AFD0, [](Run& run, Random& r, World& w) { w.task[0] = 1; run(0x84AFD0, r.chance(90) ? addressOf(w.hit) : 0, {w.task}); return std::string(); });
    test1("bombOf", 0x84B650, [](Run& run, Random& r, World& w) { const u32 n = run(0x84B650, r.chance(90) ? addressOf(w.hit) : 0); return "= " + nameOf(n) + " "; });
    test1("showImpact", 0x84B8C0, [](Run& run, Random& r, World& w) { run(0x84B8C0, r.below(6), {r.below(4), &w.segments[2], &w.along}, w.cls); return std::string(); });
    test1("finish", 0x84BC60, [](Run& run, Random& r, World& w) {
        const bool hits = w.impact[7] != 0;
        const u32 n = run(0x84BC60, &w.flight, {r.below(2), w.impact, hits && r.chance(70) ? 1 : 2, &w.along}, r.below(2)); return say("= %d ", n); });
    test1("traceStep", 0x84BF00, [](Run& run, Random& r, World& w) {
        if (!w.segmentCount) w.segmentCount = 1;
        const u32 n = run(0x84BF00, r.below(2), {w.segments, &w.flight, r.chance(70) ? w.shooter : nullptr, w.cls, &w.along, 0}, r.below(2)); return say("= %d ", n); });
}
Group group("impact", run);
}  // namespace
}  // namespace weapons::shots
