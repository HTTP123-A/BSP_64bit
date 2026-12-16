// shots_test.cpp - own/weapons/shots against the exe on a made-up world: a squadron of two planes with racks, one bullet, one bomb, classes of shots, settings.
#include "notes.h"
#include "../../own/weapons/shots/shots_types.h"
namespace weapons::shots {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;                                     // ora/int.h HEAP: the test heap only grows, this word is its end
constexpr int kRacks = 3;
struct World {
    PlaneSquadron squadron;
    Plane planes[2];
    Gun racks[2][kRacks];
    ShotClass classes[4];
    Ammunition ammunition[4];
    UnitClass unitClass;
    Counted<Mount> mountList[3];
    Mount mounts[3];
    u8 bombInRack[0x4E4];
    Entity other, part;
    u8 bullet[0x284], bomb[0x4E4];
    Node nodes[3];
    u32 models[3][4], trails[2][0x50], effects[4][0x20], made[0x20];
    u8 settings[0x3C0], tuning[0x560], controls[0x70], camera[0x460], input[0x1CE0], view[0xD0], viewCamera[0x50], vehicle[0x80C], targetClass[0x770], submarine[0x1204];
    u32 inputHolder[2], firing[2], game[0x680];
    float skills[40];
    u32 bot[0x17];
    GunClass tubeClass;
    u32 message[0x15];
    u32 homing[10];
    Vec3 in, out;
};
World* world = nullptr;
struct Tables { u32 plane[140], rack[140], thing[16], shotClass[16], flight[16], node[16], counted[8], step[8]; };
Tables* tables = nullptr;

// ---- what the functions call
STUB(stopWatching, 0, kAny, 0, 0); STUB(forget, 0, kAny, 0, 0); STUB(show, 2, kAny, 0, 2); STUB(stopEffect, 0, kAny, 0, 0); STUB(stopParts, 0, kAny, 0, 0); STUB(runSteps, 1, kAny, 0, 0);
STUB(carriesTorpedo, 1, kYesNo, 0, 0); STUB(carriesDepthCharge, 1, kYesNo, 0, 0); STUB(carriesRocket, 1, kYesNo, 0, 0); STUB(carriesMen, 1, kYesNo, 0, 0); STUB(carriesPilotBomb, 1, kYesNo, 0, 0);
STUB(retarget, 0, kAny, 0, 0); STUB(isLocal, 1, kYesNo, 0, 0); STUB(accuracy, 2, kNumber, 0, 6); STUB(other, 1, kAny, 0, 0); STUB(inAir, 1, kAny, 0, 2); STUB(inWater, 1, kAny, 0, 2);
STUB(bombInAir, 1, kAny, 0, 2); STUB(bombInWater, 1, kAny, 0, 2); STUB(reload, 0, kAny, 0, 0); STUB(holds, 2, kYesNo, 0, 0); STUB(count, 1, kAny, 0, 0); STUB(step, 1, kAny, 0, 2);
bool isThat(u32 object, u32 kind) { return answer(say("kind %s %X", nameOf(object).c_str(), kind)) >> 9 & 1; }
void noteKind(Cpu& c) { leaveStub(c, 1, 0xAB00 | static_cast<u32>(argument(c, 1) == 0x25 || isThat(c.ecx, argument(c, 1)))); }
void noteWatch(Cpu& c) { answer(say("watch %s by %s", nameOf(c.ecx).c_str(), nameOf(c.edx).c_str())); leaveStub(c, 0, 0); }
void noteRefresh(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }
void noteVelocity(Cpu& c) { auto* v = x32::gp<Vec3>(argument(c, 1)); *v = {60.0f, static_cast<float>(seed % 90) - 45.0f, -30.0f}; leaveStub(c, 1, argument(c, 1)); }
void noteSpeed(Cpu& c) { leaveStubFloat(c, 0, static_cast<float>(seed % 400)); }
void noteOrdnance(Cpu& c) { const u32 n = answer(say("ordnance %s %d", nameOf(c.ecx).c_str(), argument(c, 1))); leaveStub(c, 1, n % 5 == 4 ? 0 : addressOf(&world->classes[n % 4])); }
void noteFirst(Cpu& c) { const u32 n = answer(say("first %s %X", nameOf(c.ecx).c_str(), argument(c, 1))); leaveStub(c, 1, n % 3 == 2 ? 0 : addressOf(world->bombInRack)); }
void noteGround(Cpu& c) {
    const float x = floatArgument(c, 1), z = floatArgument(c, 2);
    leaveStubFloat(c, 2, 60.0f * std::sin(x * 0.001f) + 40.0f * std::cos(z * 0.002f));
}
void noteSwims(Cpu& c) { leaveStub(c, 0, seed >> 5 & 1); }
void noteCreate(Cpu& c) {                                                 // gives an effect back and lets go of its description, as the game does
    auto* description = x32::gp<Effect>(argument(c, 1));
    const auto* at = x32::gp<Vec3>(argument(c, 2));
    answer(say("create %s in %s at %.1f %.1f %.1f, %d %d", nameOf(addressOf(description)).c_str(), nameOf(c.edx).c_str(), at->x, at->y, at->z, argument(c, 3), argument(c, 4)));
    --description->users;
    auto* made = reinterpret_cast<Effect*>(world->made);
    ++made->users;
    x32::m32(c.ecx) = addressOf(made);
    leaveStub(c, 4, c.ecx);
}
std::string sayVec(const Vec3& v) { return say("%.1f %.1f %.1f ", v.x + 0.013f, v.y + 0.013f, v.z + 0.013f); }
std::string sayMatrix(const Matrix& m) { return sayVec(m.right * 10.0f) + sayVec(m.up * 10.0f) + sayVec(m.forward * 10.0f) + sayVec(m.place) + say("w %g %g %g %g ", m.w0, m.w1, m.w2, m.w3); }
void notePlace(Cpu& c) { answer("place effect " + nameOf(c.ecx) + " " + sayVec(*x32::gp<Vec3>(argument(c, 1)))); leaveStub(c, 1, 0); }
void noteTurn(Cpu& c) { answer("turn effect " + nameOf(c.ecx) + " " + sayMatrix(*x32::gp<Matrix>(argument(c, 1)))); leaveStub(c, 1, 0); }
void noteNodeMatrix(Cpu& c) { answer("node " + nameOf(c.ecx) + " " + sayMatrix(*x32::gp<Matrix>(argument(c, 1)))); leaveStub(c, 1, 0); }
void noteLaunchMatrix(Cpu& c) {
    answer("matrix of " + nameOf(c.ecx));
    auto* m = x32::gp<Matrix>(argument(c, 1));
    *m = {{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, {3, 4, 5}, 1};
    leaveStub(c, 1, argument(c, 1));
}
void noteSettings(Cpu& c) { leaveStub(c, 0, addressOf(world->settings)); }
void noteTuning(Cpu& c) { leaveStub(c, 0, addressOf(world->tuning)); }
void noteInput(Cpu& c) { leaveStub(c, 0, addressOf(world->inputHolder)); }
void noteFiring(Cpu& c) { leaveStub(c, 0, addressOf(world->firing)); }

void makeTables() {
    tables = fresh<Tables>();
    const u32 unknown = addressFor(note<&s_other>);
    for (u32* t = tables->plane; t < tables->plane + sizeof(Tables) / 4; ++t) *t = unknown;
    const u32 kind = addressFor(noteKind);
    u32* p = tables->plane;
    p[13] = addressFor(noteVelocity); p[14] = addressFor(noteSpeed); p[23] = kind; p[69] = addressFor(note<&s_inAir>); p[70] = addressFor(note<&s_inWater>);
    p[101] = addressFor(note<&s_bombInAir>); p[102] = addressFor(note<&s_bombInWater>);
    u32* r = tables->rack;
    r[23] = kind; r[128] = addressFor(note<&s_reload>); r[132] = addressFor(note<&s_holds>); r[134] = addressFor(noteFirst); r[135] = addressFor(note<&s_count>); r[136] = addressFor(noteOrdnance);
    tables->thing[6] = kind;
    tables->shotClass[2] = kind; tables->shotClass[7] = addressFor(noteSpeed);
    tables->flight[11] = addressFor(noteSwims);
    tables->node[13] = addressFor(noteNodeMatrix);
    tables->step[1] = addressFor(note<&s_step>);
    const std::pair<u32, x32::Fn> replaced[] = {
        {::game::exe::fn::entity::refreshWorld, noteRefresh}, {::game::exe::fn::unit::isLocalPlayersRole, note<&s_isLocal>}, {::game::exe::fn::settings::get, noteSettings},
        {::game::exe::fn::entity::forgetWorld, note<&s_forget>}, {::game::exe::fn::node::setVisibility, note<&s_show>}, {::game::exe::fn::effect::startAtPlace, noteCreate}, {::game::exe::fn::shot::touchWater, notePlace}, {::game::exe::fn::shot::splash, noteTurn},
        {::game::exe::fn::effect::stop, note<&s_stopEffect>}, {::game::exe::fn::pointEffect::stopAllParts, note<&s_stopParts>}, {::game::exe::fn::shot::runSteps, note<&s_runSteps>}, {::game::exe::fn::shot::launchMatrix, noteLaunchMatrix},
        {::game::exe::fn::armedPlane::carriesTorpedo, note<&s_carriesTorpedo>}, {::game::exe::fn::armedPlane::carriesDepthCharge, note<&s_carriesDepthCharge>}, {::game::exe::fn::armedPlane::carriesRocket, note<&s_carriesRocket>},
        {::game::exe::fn::armedPlane::carriesMen, note<&s_carriesMen>}, {::game::exe::fn::armedPlane::carriesPilotedBomb, note<&s_carriesPilotBomb>}, {::game::exe::fn::plane::groundHeight, noteGround}, {::game::exe::fn::plane::firingPlanes, noteFiring},
        {::game::exe::fn::randomWander::retarget, note<&s_retarget>}, {::game::exe::fn::input::get, noteInput}, {::game::exe::fn::settings::tuning, noteTuning}, {::game::exe::fn::settings::accuracyOf, note<&s_accuracy>},
        {::game::exe::fn::entity::watchEnds, note<&s_stopWatching>}, {::game::exe::fn::entity::watch, noteWatch}};
    for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
}

// ---- the world
Matrix anyAxes(Random& r) {
    const float a = r.number(-3, 3), s = std::sin(a), c = std::cos(a);
    Matrix m{{c, 0, -s}, 0, {0, 1, 0}, 0, {s, 0, c}, 0, {r.number(-500, 500), r.number(-20, 600), r.number(-500, 500)}, 1};
    if (r.chance(50)) { const float b = r.number(-1, 1); const Vec3 up = m.up * std::cos(b) + m.forward * std::sin(b); m.forward = m.forward * std::cos(b) - m.up * std::sin(b); m.up = up; }
    return m;
}
Vec3 anyVec(Random& r, float size) { return {r.number(-size, size), r.number(-size, size), r.number(-size, size)}; }
template <class T> T& at(void* base, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset); }
void makeEntity(Entity& e, Random& r, u32 table) {
    e.table = table;
    e.world = anyAxes(r); e.inverse = anyAxes(r); localOf(&e) = anyAxes(r);
    e.worldIsFresh = r.chance(50); e.inverseIsFresh = r.chance(50);
}
void makeFlight(Flight& f, Random& r, Entity* around) {
    World& w = *world;
    f.table = addressOf(tables->flight);
    setRef(f.cls, &w.classes[0]);
    f.velocity = r.chance(5) ? Vec3{0, 0, 0} : anyVec(r, 300);
    f.push = r.chance(50) ? anyVec(r, 50) : Vec3{0, 0, 0};
    f.trailPlace = anyVec(r, 3);
    f.settledPlace = anyVec(r, 400); f.placeBefore = anyVec(r, 400);
    f.isInWater = r.chance(60);
    f.ownerIsSafe = r.number(0, 2);
    if (r.chance(60)) setRef(f.owner.target, &w.other);
    setRef(f.entity, around);
    for (int i = 0; i < 2; ++i) {
        auto* trail = reinterpret_cast<Effect*>(w.trails[i]);
        trail->table = addressOf(tables->counted); trail->users = 5;
        if (r.chance(70)) (i ? f.airTrail : f.waterTrail).address = addressOf(trail);
        w.trails[i][0x44] = addressOf(&w.nodes[2]);
    }
}
void makeWorld(Random& r) {
    if (!world) { world = fresh<World>(); worldFirst = addressOf(world); worldEnd = addressOf(world + 1); makeTables(); }
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;                                       // forget what the case before asked for
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    char* text = fresh<char>(48);
    std::memcpy(text, "12.7 AA MG\0\0\0\0\0\0" "Type 93 heavy\0\0\0", 32);
    for (int i = 0; i < 4; ++i) {
        ShotClass& c = w.classes[i];
        c.table = addressOf(tables->shotClass);
        c.kind = r.chance(40) ? (r.chance(50) ? kTorpedoShot : kRocketShot) : r.below(19);
        if (r.chance(80)) setRef(c.name, static_cast<const char*>(text + 16 * r.below(2)));
        c.fliesStraight = r.chance(30);
        for (int k = 0; k < 2; ++k) {
            auto* e = reinterpret_cast<Effect*>(w.effects[k]);
            e->table = addressOf(tables->counted); e->users = 3;
            if (r.chance(70)) (k ? c.waterTrail : c.airTrail).address = addressOf(e);
        }
        c.speed = r.number(50, 900); c.seconds = r.number(1, 60); c.timeScale = r.number(0.5f, 2); c.rangeIsKnown = r.chance(10); c.givenRange = r.chance(80) ? r.number(100, 20000) : 0.0f;
        c.damageMin = r.number(10, 250); c.armourMin = r.number(10, 250);
        c.topSpeed = r.number(50, 400); c.acceleration = r.number(5, 90);
        c.valueE0 = r.chance(60) ? r.number(0.1f, 3) : 0.0f;
        c.swimSpeed = r.chance(50) ? r.number(5, 30) : 0.0f;
        setRef(w.ammunition[i].shot, reinterpret_cast<Shot*>(&c));
    }
    reinterpret_cast<Effect*>(w.made)->table = addressOf(tables->counted);
    reinterpret_cast<Effect*>(w.made)->users = 4;
    for (int i = 0; i < 3; ++i) { w.mounts[i].unknown0D = r.chance(40); w.mountList[i].address = addressOf(&w.mounts[i]); }
    setRef(w.unitClass.mounts.items, w.mountList); w.unitClass.mounts.count = w.unitClass.mounts.capacity = 3;
    for (int i = 0; i < 2; ++i) {
        Plane& p = w.planes[i];
        makeEntity(p, r, addressOf(tables->plane));
        p.world.place.y = r.number(-20, 900);
        setRef(p.cls, &w.unitClass);
        p.rackCount = r.below(kRacks + 1);
        for (int k = 0; k < kRacks; ++k) {
            Gun& g = w.racks[i][k];
            g.table = addressOf(tables->rack);
            setRef(g.ammunition, &w.ammunition[r.below(4)]);
            g.mountIndex = r.below(3);
            setRef(p.racks[k], &g);
            if (k + 1 < p.rackCount) setRef(g.next, static_cast<Entity*>(&w.racks[i][k + 1]));
        }
        if (p.rackCount) setRef(p.firstChild, static_cast<Entity*>(&w.racks[i][0]));
        p.shake = r.number(0, 1); p.isFiring = r.chance(60); p.isCommitted = r.chance(60);
        p.impactSeconds = r.number(9, 10.6f); p.impactHeight = r.number(0, 50);
        p.pitch = r.number(-1.4f, 1.4f); p.roll = r.number(-1.4f, 1.4f);
        setRef(p.controls, w.controls);
        at<u8>(&p, 0x9C3) = r.chance(50); at<u8>(&p, 0x9CB) = r.chance(50);
        if (i == 0 || r.chance(80)) setRef(w.squadron.planes[i], &p);
    }
    w.squadron.planeCount = w.squadron.planes[1] ? r.below(3) : r.below(2);
    if (r.chance(10)) { w.squadron.planes[0].address = 0; w.squadron.planeCount = 0; }
    w.controls[0x60] = r.chance(80); at<float>(w.controls, 0x64) = r.chance(30) ? 1.0f : 0.5f;
    global<game::u16>(::game::exe::var::pictureParity) = static_cast<game::u16>(r.below(2));
    global<float>(::game::exe::var::gameTime) = 10.0f + r.number(0, 1);
    global<float>(::game::exe::var::stepSeconds) = 0.02f;
    global<float>(::game::exe::var::releaseSpeed) = 3.0f;
    global<s32>(::game::exe::var::stepNumber) = 100;
    global<u8>(::game::exe::var::anyHoming) = r.chance(40);
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    w.game[0x19EC / 4] = 0x777;
    global<Vec3>(::game::exe::var::nowhere) = {-1, -2, -3};

    makeEntity(*reinterpret_cast<Entity*>(w.bombInRack), r, addressOf(tables->plane));
    setRef(at<Flight>(w.bombInRack, 0x310).cls, &w.classes[r.below(4)]);
    makeEntity(w.other, r, addressOf(tables->plane));
    makeEntity(w.part, r, addressOf(tables->plane));
    for (int i = 0; i < 3; ++i) { w.nodes[i].state = 2; w.nodes[i].world = anyAxes(r); at<u32>(&w.nodes[i], 0) = addressOf(tables->node); w.models[i][3] = addressOf(&w.nodes[i]); }
    auto* bullet = reinterpret_cast<Entity*>(w.bullet);
    auto* bomb = reinterpret_cast<Entity*>(w.bomb);
    makeEntity(*bullet, r, addressOf(tables->plane));
    makeEntity(*bomb, r, addressOf(tables->plane));
    if (r.chance(50)) { setRef(bullet->firstChild, &w.part); setRef(bomb->firstChild, &w.part); }
    if (r.chance(50)) setRef(bomb->parent, static_cast<Entity*>(&w.planes[0]));
    makeFlight(at<Flight>(w.bullet, 0x170), r, bullet);
    makeFlight(at<Flight>(w.bomb, 0x310), r, bomb);
    if (r.chance(70)) at<u32>(w.bullet, 0x280) = addressOf(w.models[0]);
    at<u32>(w.bomb, 0x3E4) = addressOf(tables->step);
    at<float>(w.bomb, 0x410) = r.chance(80) ? 1.0f : -1.0f;
    at<Matrix>(w.bomb, 0x418) = anyAxes(r);
    at<u8>(w.bomb, 0x458) = r.chance(70);
    if (r.chance(70)) at<u32>(w.bomb, 0x464) = addressOf(w.models[1]);
    if (r.chance(70)) at<u32>(w.bomb, 0x4A0) = addressOf(&w.part);
    at<Matrix>(w.bomb, 0x4A4) = anyAxes(r);
    w.message[3] = 98 + static_cast<u32>(r.below(4));
    for (int i = 0x3C / 4; i < 0x54 / 4; ++i) w.message[i] = std::bit_cast<u32>(r.number(-90, 90));
    if (r.chance(50)) w.homing[5] = addressOf(&w.other);

    for (u32 o = 0x240; o < 0x3A0; o += 4) at<float>(w.settings, o) = r.number(0, 1);
    for (u32 o = 0x240; o < 0x3A0; o += 0x58) { at<float>(w.settings, o) = 100; at<float>(w.settings, o + 4) = 250; }
    for (u32 o = 0x30; o < 0x44; o += 4) at<float>(w.settings, o) = r.number(0, 1);
    at<float>(w.tuning, 0x94) = r.number(0, 2); at<float>(w.tuning, 0x550) = r.number(0.3f, 1.2f);
    at<float>(w.camera, 0x454) = r.number(-1, 1);
    w.inputHolder[1] = addressOf(w.input);
    w.input[0x1CB0 + 0x28] = r.chance(70); at<float>(w.input, 0x1CB0 + 0x24) = r.chance(70) ? 0.5f : 0.0f;
    global<u32>(::game::exe::var::view) = addressOf(w.view); at<u32>(w.view, 0xCC) = addressOf(w.viewCamera); at<u32>(w.viewCamera, 0x4C) = r.chance(50);
    for (int i = 0; i < 40; ++i) w.skills[i] = r.number(0, 1);
    global<u32>(::game::exe::var::skills::torpedo) = addressOf(w.skills);
    w.tubeClass.ammunitionCount = r.below(2); setRef(w.tubeClass.ammunition, &w.ammunition[0]);
    setRef(w.racks[0][0].cls, &w.tubeClass);
    w.bot[0x34 / 4] = static_cast<u32>(r.below(4)); w.bot[0x58 / 4] = addressOf(&w.racks[0][0]);
    at<u32>(w.vehicle, 0) = addressOf(tables->thing); at<float>(w.vehicle, 0x500) = r.number(5, 13); w.vehicle[0x808] = r.chance(50);
    at<float>(w.targetClass, 0x764) = r.number(0, 9); at<float>(w.targetClass, 0x768) = r.number(0, 9);
    makeEntity(*reinterpret_cast<Entity*>(w.submarine), r, 0);
    at<float>(w.submarine, 0x1200) = r.number(-20, 600);
    w.in = r.chance(50) ? anyVec(r, 3) : anyVec(r, 0.5f);
    w.out = anyVec(r, 9);
}

// ---- what came out
std::string sayFlight(const Flight& f) {
    return "v " + sayVec(f.velocity) + "places " + sayVec(f.settledPlace) + sayVec(f.placeBefore) + say("water %d safe %.2f owner %s trails %s %s ", f.isInWater, f.ownerIsSafe, nameOf(f.owner.target.address).c_str(),
        nameOf(f.waterTrail.address).c_str(), nameOf(f.airTrail.address).c_str());
}
std::string sayShot(void* shot, u32 flight) {
    auto* e = static_cast<Entity*>(shot);
    std::string text = sayFlight(at<Flight>(shot, flight)) + say("fresh %d %d ", e->worldIsFresh, e->inverseIsFresh) + sayMatrix(localOf(e));
    for (int i = 0; i < 2; ++i) text += say("%d %.4f ", reinterpret_cast<Effect*>(world->trails[i])->users, at<float>(world->trails[i], 0x50));
    return text + say("made %d %.4f descriptions %d %d ", world->made[1], at<float>(world->made, 0x50), world->effects[0][1], world->effects[1][1]);
}
enum Shown { kEax, kBool, kFloat };
using Call = std::function<std::string(Run&, Random&, World&, Plane&)>;
void test1(const char* name, u32 address, const Call& f) {
    compare(name, address, 3000, [&f](Run& run, Random& r) { makeWorld(r); Plane& plane = world->planes[0]; std::string text = f(run, r, *world, plane); return text + notes; });
}
std::string shown(const Run& run, Shown how, u32 eax) { return how == kEax ? "= " + nameOf(eax) + " " : how == kBool ? say("= %d ", eax & 0xFF) : say("= %.4g ", run.number); }

void testPlanes() {
    for (const auto& [name, address, how] : {std::tuple{"firstBomb", 0x7B9510u, kEax}, {"canRelease", 0x7BB110u, kBool}, {"bombClearsPlane", 0x7BC7A0u, kBool}, {"leastTorpedoValue", 0x7BCE20u, kFloat},
             {"rocketDropOf", 0x7BD120u, kFloat}, {"rocketsLeft", 0x7C1DE0u, kEax}, {"bayHoldsBomb", 0x7CD9A0u, kBool}})
        test1(name, address, [address, how](Run& run, Random&, World&, Plane& p) { const u32 n = run(address, &p); return shown(run, how, n); });
    for (const auto& [name, address] : {std::pair{"carriesBombs", 0x7B9320u}, {"carriesDroppedRockets", 0x7B9480u}, {"isLevelEnough", 0x7C7750u}})
        test1(name, address, [address](Run& run, Random& r, World&, Plane& p) { const u32 n = run(address, &p, {r.below(2)}); return shown(run, kBool, n); });
    test1("rocketDistanceIndex", 0x7B3C00, [](Run& run, Random& r, World& w, Plane&) { const u32 n = run(0x7B3C00, r.chance(90) ? addressOf(&w.other) : 0); return shown(run, kEax, n); });
    test1("secondsToFall", 0x7BCC80, [](Run& run, Random& r, World&, Plane& p) { run(0x7BCC80, &p, {r.number(-50, 900)}); return shown(run, kFloat, 0); });
    test1("reloadRacks", 0x7C1D80, [](Run& run, Random&, World&, Plane& p) { run(0x7C1D80, &p); return std::string(); });
    test1("rocketToAim", 0x7C1EB0, [](Run& run, Random& r, World&, Plane& p) -> std::string {
        const u32 found = run(0x7C1EB0, &p, {r.below(2), r.below(2)}); return shown(run, kEax, found); });
    test1("bombImpact", 0x7C21D0, [](Run& run, Random&, World& w, Plane& p) { const u32 n = run(0x7C21D0, &p, {&w.out}); return shown(run, kEax, n) + sayVec(w.out) + say("%.2f %.2f ", p.impactSeconds, p.impactHeight); });
    test1("startFiring, endFiring", 0x7C74A0, [](Run& run, Random& r, World& w, Plane&) {
        auto& list = global<Array<Ref<Plane>>>(::game::exe::var::firingPlaneList);
        list = {};
        for (int i = 0; i < 6; ++i) { Plane& p = w.planes[r.below(2)]; run(p.isListedAsFiring ? 0x7C75A0 : 0x7C74A0, &p); }
        std::string text = say("%d %d: ", w.planes[0].isListedAsFiring, w.planes[1].isListedAsFiring);
        for (const Ref<Plane>& p : list) text += nameOf(p.address) + " ";
        return text; });
    test1("shakeCockpit", 0x7C7800, [](Run& run, Random&, World& w, Plane& p) { run(0x7C7800, &p, {w.camera}); return say("%.3f %.3f ", at<float>(w.camera, 0x3AC), at<float>(w.camera, 0x454)); });
    test1("reloadSquadron", 0x7ED650, [](Run& run, Random&, World& w, Plane&) { run(0x7ED650, &w.squadron); return say("%d ", w.squadron.racksAreFull); });
    for (const auto& [name, address] : {std::pair{"squadronHasBombs", 0x7ED7E0u}, {"squadronHasMen", 0x7ED830u}, {"squadronHasPilotBombs", 0x7ED880u}, {"squadronHasTorpedoes", 0x7ED8D0u}, {"squadronHasRockets", 0x7ED920u},
             {"squadronHasDroppedRockets", 0x7ED970u}, {"squadronHasDepthCharges", 0x7EDA10u}})
        test1(name, address, [address](Run& run, Random& r, World& w, Plane&) { const u32 n = run(address, &w.squadron, {r.below(2)}); return shown(run, kBool, n); });
    test1("leaderWaitsForKamikaze", 0x7EDA90, [](Run& run, Random&, World& w, Plane&) { const u32 n = run(0x7EDA90, &w.squadron); return shown(run, kBool, n); });
    test1("squadronAmmunition", 0x7EDAD0, [](Run& run, Random&, World& w, Plane&) { const u32 n = run(0x7EDAD0, &w.squadron); return shown(run, kEax, n); });
    test1("dropBeforeIgnition", 0x809DE0, [](Run& run, Random&, World& w, Plane&) { run(0x809DE0, &w.classes[0]); return shown(run, kFloat, 0); });
}
void testAccuracy() {
    test1("isSmallCraft", 0x827F70, [](Run& run, Random&, World& w, Plane&) { const u32 n = run(0x827F70, w.vehicle); return shown(run, kBool, n); });
    test1("isFastSmallCraft", 0x828EC0, [](Run& run, Random&, World& w, Plane&) { const u32 n = run(0x828EC0, w.vehicle); return shown(run, kEax, n); });
    test1("valueOf", 0x836EB0, [](Run& run, Random&, World& w, Plane&) { run(0x836EB0, w.targetClass, {&w.other}); return shown(run, kFloat, 0); });
    test1("setDefaults", 0x836EF0, [](Run& run, Random&, World& w, Plane&) { run(0x836EF0, w.settings + 0x240); std::string text; for (u32 o = 0x23C; o < 0x2A0; o += 4) text += say("%.2f ", at<float>(w.settings, o)); return text; });
    test1("accuracyAt", 0x8383D0, [](Run& run, Random& r, World& w, Plane&) { run(0x8383D0, w.settings + 0x240, {r.number(50, 300), r.chance(20) ? 0.1f * static_cast<float>(r.below(12)) : r.number(-0.1f, 1.2f)}); return say("= %.3f ", run.number); });
    test1("accuracyOf", 0x8386F0, [](Run& run, Random& r, World& w, Plane&) { run(0x8386F0, w.settings, {r.below(12), r.number(50, 300), r.number(0, 1)}); return say("= %.3f ", run.number); });
    test1("goodRange", 0x8387B0, [](Run& run, Random& r, World& w, Plane&) { run(0x8387B0, w.settings, {r.below(12), r.number(0, 1), r.number(50, 300), r.number(0, 1)}); return shown(run, kFloat, 0); });
    test1("canUseDeckGun", 0x8527A0, [](Run& run, Random&, World& w, Plane&) { const u32 n = run(0x8527A0, w.submarine); return shown(run, kBool, n); });
    test1("torpedoAttackRange", 0x901BA0, [](Run& run, Random& r, World& w, Plane&) { run(0x901BA0, w.bot, {r.number(0, 1), r.below(2)}); return shown(run, kFloat, 0); });
    test1("stepSpread", 0x95DC40, [](Run& run, Random& r, World& w, Plane&) {
        u8* ship = w.submarine;
        at<float>(ship, 0x63C) = r.number(0, 1); at<float>(ship, 0x640) = r.number(8, 11); ship[0x644] = r.chance(50); at<float>(ship, 0x708) = r.number(8, 11);
        run(0x95DC40, ship, {r.number(0, 1)}); return say("%.3f %.3f %d ", at<float>(ship, 0x63C), at<float>(ship, 0x640), ship[0x644]); });
}
void testFlight() {
    struct One { const char* name; u32 address; u32 offset; int kind; };  // kind: 0 no argument, 1 seconds, 2 yes or no; offset: of what the function is called with
    const One onBomb[] = {{"setVisible", 0x6E0B40, 0, 2}, {"settleBomb", 0x6E1010, 0x3E4, 0}, {"showBomb", 0x6E1060, 0x3E4, 1}, {"fall", 0x6E1510, 0, 1}, {"startMotor", 0x6E1CD0, 0x310, 0}, {"placeBomb", 0x6E2220, 0, 1},
        {"leaveWater", 0x6E6410, 0x310, 2}, {"ageOwner", 0x6E6900, 0x310, 1}, {"settleTorpedo", 0x855B00, 0x3E4, 0}, {"placeTorpedo", 0x855B30, 0, 1}};
    for (const One& f : onBomb) test1(f.name, f.address, [f](Run& run, Random& r, World& w, Plane&) {
        const Word argument = f.kind == 1 ? Word(r.number(0, 0.9f)) : Word(r.below(2));
        if (f.kind == 0) run(f.address, w.bomb + f.offset); else run(f.address, w.bomb + f.offset, {argument});
        return sayShot(w.bomb, 0x310) + say("visible %d ", w.bomb[0x459]) + sayMatrix(at<Matrix>(w.bomb, 0x418)) + sayMatrix(at<Matrix>(w.bomb, 0x4A4)) + sayMatrix(localOf(&w.part)); });
    const One onBullet[] = {{"slowDown", 0x6E65F0, 0, 1}, {"showBullet", 0x6E6750, 0x244, 1}, {"placeFallingBullet", 0x6E7670, 0, 1}, {"placeStraightBullet", 0x6E7760, 0, 1}, {"settleBullet", 0x6E7D50, 0x244, 0}};
    for (const One& f : onBullet) test1(f.name, f.address, [f](Run& run, Random& r, World& w, Plane&) {
        const float seconds = r.number(0, 0.9f);
        if (f.kind == 0) run(f.address, w.bullet + f.offset); else run(f.address, w.bullet + f.offset, {seconds});
        return sayShot(w.bullet, 0x170); });
    for (const auto& [name, address, offset] : {std::tuple{"flightSpeed", 0x6E2490u, 0x310u}, {"bombSpeed", 0x6E2890u, 0u}})
        test1(name, address, [address, offset](Run& run, Random&, World& w, Plane&) { run(address, w.bomb + offset); return shown(run, kFloat, 0); });
    test1("bulletSpeed", 0x6E7CD0, [](Run& run, Random&, World& w, Plane&) { run(0x6E7CD0, w.bullet); return shown(run, kFloat, 0); });
    test1("trailEnd", 0x6E0CD0, [](Run& run, Random&, World& w, Plane&) { run(0x6E0CD0, w.trails[0], {&w.out}); return sayVec(w.out); });
    test1("launch", 0x6E16D0, [](Run& run, Random&, World& w, Plane&) { run(0x6E16D0, w.bomb, {w.message}); return sayShot(w.bomb, 0x310) + sayVec(at<Vec3>(w.bomb, 0x348)) + sayMatrix(at<Matrix>(w.bomb, 0x418)); });
    const auto sayClass = [](const ShotClass& c) { return say("kind %d speed %.4g seconds %.4g scale %.4g range %.5g known %d entry %.4g ", c.kind, c.speed, c.seconds, c.timeScale, c.range, c.rangeIsKnown, c.entrySpeed); };
    for (const auto& [name, address] : {std::pair{"deriveRange", 0x6E9890u}, {"deriveTorpedoRange", 0x855A90u}})
        test1(name, address, [address, sayClass](Run& run, Random& r, World& w, Plane&) { if (r.chance(40)) w.classes[0].kind = r.chance(50) ? 1 : 4; const u32 n = run(address, &w.classes[0]); return shown(run, kBool, n) + sayClass(w.classes[0]); });
    test1("secondsToRange", 0x809E10, [](Run& run, Random& r, World& w, Plane&) { run(0x809E10, w.bomb, {r.number(10, 3000)}); return say("= %.2f ", run.number + 0.0007); });
    test1("setHomingTarget", 0x80AA20, [](Run& run, Random& r, World& w, Plane&) {
        run(0x80AA20, w.homing, {r.chance(30) ? nullptr : r.chance(50) ? static_cast<void*>(&w.other) : static_cast<void*>(&w.part), &w.in, r.number(0, 9)});
        std::string text = nameOf(w.homing[5]) + " "; for (int i = 6; i < 10; ++i) text += say("%.2f ", std::bit_cast<float>(w.homing[i])); return text; });
    test1("isShorterThan", 0x855C20, [](Run& run, Random& r, World& w, Plane&) { const u32 n = run(0x855C20, &w.in, {r.number(0, 3)}); return shown(run, kEax, n); });
}
void run() { testPlanes(); testAccuracy(); testFlight(); }
Group group("shots", run);
}  // namespace
}  // namespace weapons::shots
