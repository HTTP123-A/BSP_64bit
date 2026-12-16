// racks_test.cpp - own/weapons/racks against the exe: one rack with loose rounds and rounds as objects, a ship with catapults.
#include "notes.h"
#include "../../own/weapons/racks/racks_types.h"

namespace weapons::racks {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
constexpr int kParts = 4, kRounds = 6;
struct World {
    u8 gun[0x700], guns[3][0x700], unit[0x1300], squadron[0x400], plane[0x200], rounds[kRounds][0x200], parts[kParts][0x200], bomb[0x480], other[0x200];
    u8 unitClass[0x200], gunClass[0x100], planeClass[0x140], node[0x100], bombClass[0x10], origin[0x10], message[0x40];
    Ammunition ammunition;
    Mount mounts[2]; Counted<Mount> mountList[2];
    u32 loadout[2], loadoutNodes[3][3], loadoutItems[3][4], descriptor[0x90], bombNodes[6][3], game[0x880];
    float reload[4];
    Vec3 a, b;
    u32 table[160], partTable[16], classTable[16];
    u8 observed[0x20];
};
World* world = nullptr;
template <class T> T& at(void* base, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset); }
u32 quiet(u32 a, u32 b) {
    u32 h = seed ^ a * 0x9E3779B1u ^ b * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3CE5; h ^= h >> 13;
    return h;
}
std::string sayVec(const Vec3& v) { return say("%.2f %.2f %.2f ", v.x + 0.0013f, v.y + 0.0013f, v.z + 0.0013f); }
std::string sayMatrix(const Matrix& m) { return sayVec(m.right) + sayVec(m.up) + sayVec(m.forward) + sayVec(m.place); }
STUB(other, 0, kAny, 0, 0); STUB(load, 0, kAny, 0, 0); STUB(hasRound, 2, kYesNo, 0, 0); STUB(loose, 1, kAny, 0, 0); STUB(empty, 0, kYesNo, 0, 0); STUB(setAmmo, 1, kAny, 0, 0); STUB(setReload, 1, kAny, 0, 2);
STUB(fell, 1, kAny, 0, 0); STUB(apply, 1, kAny, 0, 0); STUB(rearm, 0, kAny, 0, 0); STUB(canStart, 1, kYesNo, 0, 0); STUB(initGun, 0, kAny, 0, 0); STUB(gunCanFire, 1, kYesNo, 0, 0);
STUB(gunFires, 0, kYesNo, 0, 0); STUB(gunMessage, 1, kAny, 0, 0); STUB(kill, 1, kAny, 0, 0); STUB(makeRounds, 1, kAny, 0, 0); STUB(enter, 0, kAny, 0, 0); STUB(leave, 0, kAny, 0, 0); STUB(append, 1, kAny, 0, 0);
STUB(erase, 1, kAny, 0, 0); STUB(setUp, 0, kAny, 0, 0); STUB(forget, 0, kAny, 0, 0); STUB(barrel, 3, kAny, 0, 4); STUB(mode, 0, kAny, 0, 0); STUB(stopWatching, 0, kAny, 0, 0); STUB(hasRound2, 2, kYesNo, 0, 0);
void noteKind(Cpu& c) { leaveStub(c, 1, 0xAB00 | static_cast<u32>(quiet(c.ecx - worldFirst, argument(c, 1)) % 100 < 60)); }
void noteLoose(Cpu& c) { leaveStub(c, 1, answer(say("loose %X", argument(c, 1))) % 5); }
template <u32 WHAT> void noteStep(Cpu& c) { answer(say("step %d ", WHAT) + nameOf(c.ecx) + say(" %.3f drops %d", floatArgument(c, 1), world->gun[0x498])); leaveStub(c, 1, 0); }
void noteLoadout(Cpu& c) { answer("loadout " + nameOf(c.ecx) + say(" %d", argument(c, 1))); leaveStub(c, 1, addressOf(world->loadout)); }
void noteBase(Cpu& c) { x32::gp<u32>(c.ecx)[4] = argument(c, 1) | 0xAB00; leaveStub(c, 1, c.ecx); }
void noteRoute(Cpu& c) {
    const u32* m = x32::gp<u32>(argument(c, 1));
    const u32 kind = m[4] & 0xFF;
    answer("route " + nameOf(c.ecx) + say(" %X %d %X, to %d %d", kind, m[1], m[0], argument(c, 2), argument(c, 3)) + (kind == 0xB3 ? say(" place %d", m[7]) : kind == 0xB2 ? say(" place %d %d", m[8], m[7] & 0xFF) : say(" %X", m[7])));
    leaveStub(c, 3, 0);
}
template <u32 KIND> void noteMade(Cpu& c) {                               // messages with one argument that the game makes
    u32* m = x32::gp<u32>(c.ecx);
    m[0] = 0xCCC; m[1] = 1; m[4] = KIND; m[7] = argument(c, 1);
    leaveStub(c, 1, c.ecx);
}
void noteFireMessage(Cpu& c) {
    answer("fire message " + nameOf(argument(c, 1)) + say(" %X ", argument(c, 2)) + nameOf(argument(c, 3)) + nameOf(argument(c, 4)) + nameOf(argument(c, 5)));
    leaveStub(c, 5, 0x4444);
}
void noteBroadcast(Cpu& c) { answer("broadcast " + nameOf(c.ecx) + say(" %X %d", argument(c, 1), argument(c, 2))); leaveStub(c, 2, 0); }
void noteLoadedClass(Cpu& c) { leaveStub(c, 1, quiet(1, argument(c, 1)) & 1 ? addressOf(world->bombClass) : 0); }
void noteBombClass(Cpu& c) { answer(say("class of %X", c.ecx)); leaveStub(c, 0, addressOf(world->bombClass)); }
void noteHandle(Cpu& c) { answer(say("handle %X", c.ecx & 0xFFFF)); leaveStub(c, 0, quiet(2, 2) & 1 ? addressOf(world->bomb) : 0); }
void noteNode(Cpu& c) { answer("node " + sayMatrix(*x32::gp<Matrix>(argument(c, 1)))); leaveStub(c, 1, 0); }
void noteRefresh(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }
void noteHeading(Cpu& c) { const float yaw = floatArgument(c, 1); leaveStubFloat(c, 1, 3.0f * std::sin(yaw * 7.0f + static_cast<float>(c.ecx - worldFirst))); }
void notePlaneClass(Cpu& c) { answer(say("plane class %d", c.ecx)); leaveStub(c, 0, addressOf(world->planeClass)); }
void notePoints(Cpu& c) { answer(say("points of %d", c.ecx)); leaveStubFloat(c, 0, static_cast<float>(quiet(3, 3) % 100)); }
void noteSkill(Cpu& c) { leaveStub(c, 0, 2); }
void noteBag(Cpu& c) { leaveStub(c, 1, 0); }
void noteEndBag(Cpu& c) { leaveStub(c, 0, 0); }
void noteAddInt(Cpu& c) { answer(say("%s=%d", x32::gp<const char>(argument(c, 1)), argument(c, 2))); leaveStub(c, 2, 0); }
void noteAddFloat(Cpu& c) { answer(say("%s=%.2f", x32::gp<const char>(argument(c, 1)), floatArgument(c, 2))); leaveStub(c, 2, 0); }
void noteSquadron(Cpu& c) {
    answer(say("squadron %d %s %d %d ", c.ecx, x32::gp<const char>(c.edx), argument(c, 1), argument(c, 4)) + sayMatrix(*x32::gp<Matrix>(argument(c, 2))));
    leaveStub(c, 4, quiet(4, 4) % 8 ? addressOf(world->squadron) : 0);
}
void noteKeep(Cpu& c) { x32::m32(c.ecx) = 0x5150; leaveStub(c, 1, c.ecx); }
void noteWatch(Cpu& c) { answer("watch " + nameOf(c.ecx) + " by " + nameOf(c.edx)); leaveStub(c, 0, 0); }
void noteVelocity(Cpu& c) { answer("velocity " + sayVec(*x32::gp<Vec3>(argument(c, 1)))); leaveStub(c, 1, 0); }

Matrix anyAxes(Random& r) {
    const float a = r.number(-3, 3), s = std::sin(a), c = std::cos(a);
    return {{c, 0, -s}, 0, {0, 1, 0}, 0, {s, 0, c}, 0, {r.number(-9, 9), r.number(-3, 3), r.number(-9, 9)}, 1};
}
void makeTables(World& w) {
    static const u32 unknown = addressFor(note<&s_other>);
    static const std::pair<int, u32> entity[] = {
        {23, addressFor(noteKind)}, {16, addressFor(noteVelocity)}, {75, addressFor(noteSkill)}, {111, addressFor(note<&s_setAmmo>)}, {112, addressFor(note<&s_setReload>)}, {116, addressFor(note<&s_canStart>)}, {125, addressFor(note<&s_fell>)},
        {128, addressFor(note<&s_rearm>)}, {131, addressFor(note<&s_empty>)}, {132, addressFor(note<&s_hasRound>)}, {135, addressFor(noteLoose)}, {137, addressFor(note<&s_load>)}, {138, addressFor(note<&s_apply>)}};
    static const u32 node = addressFor(noteNode), kind = addressFor(noteKind);
    for (u32* t : {w.table, w.partTable, w.classTable}) for (int i = 0; i < (t == w.table ? 160 : 16); ++i) t[i] = unknown;
    for (const auto& [slot, f] : entity) w.table[slot] = f;
    w.partTable[14] = node;
    w.classTable[2] = kind;
    const std::pair<u32, x32::Fn> replaced[] = {
        {::game::exe::fn::entity::refreshWorld, noteRefresh}, {::game::exe::fn::entity::forgetWorld, note<&s_forget>}, {::game::exe::fn::message::construct, noteBase}, {::game::exe::fn::message::sendToHost, noteRoute}, {::game::exe::fn::unit::sendToOthers, noteBroadcast}, {::game::exe::fn::rack::reloadMessage, noteMade<0xA1>},
        {::game::exe::fn::rack::fireMessage, noteFireMessage}, {::game::exe::fn::rack::gunFireMessage, noteMade<0xA2>}, {::game::exe::fn::rack::planeAddedMessage, noteMade<0xA3>}, {::game::exe::fn::rack::takeOffMessage, noteMade<0xA4>}, {::game::exe::fn::gun::init, note<&s_initGun>},
        {::game::exe::fn::gun::baseCanFire, note<&s_gunCanFire>}, {::game::exe::fn::gun::fires, note<&s_gunFires>}, {::game::exe::fn::gun::handleMessage, note<&s_gunMessage>}, {::game::exe::fn::gun::fixedStep, noteStep<1>}, {::game::exe::fn::rack::step, noteStep<2>}, {::game::exe::fn::rack::loadoutOf, noteLoadout},
        {::game::exe::fn::rack::hasRound, note<&s_hasRound2>}, {::game::exe::fn::rack::loadedClass, noteLoadedClass}, {::game::exe::fn::rack::makeRounds, note<&s_makeRounds>}, {::game::exe::fn::rack::bombClass, noteBombClass}, {::game::exe::fn::entity::ofHandle, noteHandle}, {::game::exe::fn::entity::remove, note<&s_kill>},
        {::game::exe::fn::entity::enterWorld, note<&s_enter>}, {::game::exe::fn::entity::leaveWorld, note<&s_leave>}, {::game::exe::fn::list::append, note<&s_append>}, {::game::exe::fn::list::erase, note<&s_erase>}, {::game::exe::fn::gun::setUp, note<&s_setUp>}, {::game::exe::fn::gun::setReload, note<&s_barrel>},
        {::game::exe::fn::launch::heading, noteHeading}, {::game::exe::fn::plane::classOf, notePlaneClass}, {::game::exe::fn::squadron::create, noteSquadron}, {::game::exe::fn::bag::make, noteBag}, {::game::exe::fn::bag::addInt, noteAddInt}, {::game::exe::fn::bag::addFloat, noteAddFloat}, {::game::exe::fn::bag::end, noteEndBag},
        {::game::exe::fn::bag::keep, noteKeep}, {::game::exe::fn::session::gameMode, note<&s_mode>}, {::game::exe::fn::mission::supportPoints, notePoints}, {::game::exe::fn::entity::watchEnds, note<&s_stopWatching>}, {::game::exe::fn::entity::watch, noteWatch}};
    static bool isReady = false;
    if (!isReady) for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    isReady = true;
}
void makeGun(u8* gun, Random& r) {
    World& w = *world;
    at<u32>(gun, 0) = addressOf(w.table);
    at<Matrix>(gun, 0x74) = anyAxes(r); at<Matrix>(gun, 0xCC) = anyAxes(r); gun[0xC8] = r.chance(50);
    at<u32>(gun, 0x3F0) = addressOf(w.unit); at<u32>(gun, 0x3F4) = addressOf(w.gunClass); at<u32>(gun, 0x3CC) = addressOf(w.node);
    if (r.chance(80)) at<u32>(gun, 0x3F8) = addressOf(&w.ammunition);
    at<s32>(gun, 0x38C) = r.below(2);
    at<u32>(gun, 0x414) = addressOf(w.reload);
    gun[0x3B8] = r.chance(20);
}
void makeWorld(Random& r) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 plane = addressOf(std::strcpy(fresh<char>(16), "Petrel"));
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    makeTables(w);
    for (u8* e : {w.unit, w.squadron, w.plane, w.bomb, w.other}) at<u32>(e, 0) = addressOf(w.table);
    makeGun(w.gun, r);
    for (auto& g : w.guns) makeGun(g, r);
    at<u32>(w.gunClass, 0x6C) = 7;
    for (u32 o : {0x88u, 0x8Cu}) at<float>(w.gunClass, o) = r.chance(80) ? r.number(0.1f, 1.5f) : 0.0f;
    at<float>(w.gunClass, 0xDC) = r.number(-0.5f, 0.5f); at<float>(w.gunClass, 0xE0) = r.number(1, 30); at<float>(w.gunClass, 0xE4) = r.number(-5, 2);
    if (r.chance(80)) at<u32>(&w.ammunition, 0x34) = addressOf(w.bombClass);
    at<u32>(w.bombClass, 0) = addressOf(w.classTable);
    at<u32>(w.node, 0) = addressOf(w.partTable);
    // the unit: plane or ship
    at<u32>(w.unit, 0x538) = addressOf(w.unitClass); at<s32>(w.unit, 0xC54) = r.below(3);
    for (int i = 0; i < 2; ++i) { w.mounts[i].frame = anyAxes(r); at<float>(&w.mounts[i], 0x48) = r.number(-9, 9); w.mountList[i].address = addressOf(&w.mounts[i]); }
    at<u32>(w.unitClass, 0x94) = addressOf(w.mountList); at<u32>(w.unitClass, 0x98) = at<u32>(w.unitClass, 0x9C) = 2;
    for (u32 o = 0xC0; o < 0xD0; o += 4) at<s32>(w.unitClass, o) = r.below(6);
    for (u32 i = 0; i < 10; ++i) at<u32>(w.unit, 0x550 + 0x18 * i) = r.chance(20);
    for (u32 o : {0x530u, 0x534u}) at<s32>(w.unit, o) = r.below(6) - 2;
    at<s32>(w.unit, 0x54) = 1; at<s32>(w.unit, 0x58) = 2; at<s32>(w.unit, 0x188) = 3; at<s32>(w.unit, 0x174) = 0x12345;
    at<s32>(w.unit, 0x638) = r.below(3);
    w.unit[0x1279] = r.chance(80);
    const int guns = r.below(4);
    for (int i = 0; i < guns; ++i) { at<u32>(i ? w.guns[i - 1] : w.unit, i ? 0x44 : 0x48) = addressOf(w.guns[i]); at<s32>(w.guns[i], 0x490) = r.below(3) - 1; }
    for (int i = 0; i < 3; ++i) {
        w.loadoutItems[i][1] = r.chance(60) ? 7 : 8; w.loadoutItems[i][2] = static_cast<u32>(r.below(4)); w.loadoutItems[i][3] = std::bit_cast<u32>(r.number(1, 9));
        w.loadoutNodes[i][1] = i < 2 ? addressOf(w.loadoutNodes[i + 1]) : 0; w.loadoutNodes[i][2] = addressOf(w.loadoutItems[i]);
    }
    if (r.chance(90)) w.loadout[1] = addressOf(w.loadoutNodes[r.below(3)]);
    if (r.chance(50)) { at<u32>(w.gun, 0xC0) = addressOf(w.origin); at<s32>(w.origin, 4) = 2 + r.below(2); }
    for (int i = 0; i < 2; ++i) w.reload[i] = r.number(-1, 1);
    at<s32>(w.planeClass, 0x124) = r.below(100);
    at<u32>(w.planeClass, 0x13C) = plane;
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    w.game[0x1FE4 / 4] = static_cast<u32>(r.below(3)); w.game[0x18EC / 4] = static_cast<u32>(r.below(4) - 1);
    global<float>(::game::exe::var::reloadSpeed) = r.number(0.5f, 2);
    global<s32>(::game::exe::var::stepNumber) = 1000;
    w.a = anyAxes(r).place; w.b = anyAxes(r).place;
}
void makeRack(Random& r) {
    World& w = *world;
    RackState& s = stateOf(reinterpret_cast<Gun*>(w.gun));
    at<s32>(w.gun, 0xC4) = r.below(0x30);
    s.ammo = r.below(4); s.fullAmmo = r.below(8); s.reloadTime = r.number(1, 9); s.reloadLeft = r.number(0, 1); s.untilNextDrop = r.number(-1, 1); s.drops = r.chance(50); s.bomb = 77; s.player = 5;
    const int parts = r.below(kParts + 1);
    for (int i = 0; i < kParts; ++i) at<u32>(w.parts[i], 0) = addressOf(w.table);
    for (int i = 0; i < parts; ++i) at<u32>(i ? w.parts[i - 1] : w.gun, i ? 0x44 : 0x48) = addressOf(w.parts[i]);
    for (int i = 0; i < kPlaces; ++i) { s.reloads[i] = r.chance(80) ? -99.0f : r.chance(20) ? 0.0f : r.number(0, 3); s.isOrdered[i] = r.chance(20); }
    for (int i = 0; i < kRounds; ++i) {
        at<u32>(w.rounds[i], 0) = addressOf(w.table); at<u32>(w.rounds[i], 0x188) = 0x100u + static_cast<u32>(i);
        if (r.chance(50)) { const int place = r.below(r.chance(50) ? 8 : kPlaces); if (!s.rounds[place]) { s.rounds[place].address = addressOf(w.rounds[i]); ++s.hanging; } }
    }
    s.untilOrder = r.chance(50) ? r.number(0, 0.1f) : 999.0f;
    s.rackAmmo = r.below(8);
}
void makeCatapult(Random& r) {
    CatapultState& c = catapultOf(reinterpret_cast<Gun*>(world->gun));
    c = {};
    c.stock = r.below(3); c.isOrdered = r.chance(50); c.isAnnounced = r.chance(40); c.orderedYaw = r.number(-3, 3); c.launchStep = r.chance(85) ? 1000 - r.below(180) : -1;
    if (r.chance(70)) c.squadron.target.address = addressOf(world->squadron);
    if (r.chance(80)) at<u32>(world->squadron, 0x3D0) = addressOf(world->plane);
    at<Matrix>(world->plane, 0x74) = anyAxes(r);
    const auto angle = [&] { return r.number(-3.1f, 3.1f); };
    c.rest = {angle(), r.number(-0.5f, 0.5f)}; c.now = {angle() * 2, angle()}; c.settled = {angle(), angle()}; c.wanted = r.chance(20) ? c.settled : Angles{angle() * 3, angle()};
    const float start = classOf(reinterpret_cast<Gun*>(world->gun))->sledgeStart;
    c.settledSledge = r.number(-5, 5); c.sledge = r.chance(50) ? start : r.number(-5, 5); c.sledgeSpeed = r.number(-9, 9);
}
std::string sayRack() {
    World& w = *world;
    Gun* gun = reinterpret_cast<Gun*>(w.gun);
    const RackState& s = stateOf(gun);
    std::string text = say("ammo %d %d reload %.2f %.2f drop %.2f %d target %d ", s.ammo, s.fullAmmo, s.reloadTime, s.reloadLeft, s.untilNextDrop, s.drops, s.hasTarget) + sayVec(s.target) + sayVec(s.target2) + say("hang %d %.2f %d: ", s.hanging, s.untilOrder, s.rackAmmo);
    for (int i = 0; i < kPlaces; ++i) if (s.rounds[i] || s.isOrdered[i] || s.reloads[i] != -99.0f) text += say("%d %s %d %.2f, ", i, nameOf(s.rounds[i].address).c_str(), s.isOrdered[i], s.reloads[i]);
    return text + say("fresh %d %d ", w.gun[0xC8], w.gun[0x10C]) + sayMatrix(localOf(gun));
}
std::string sayAngle(float a) { return say("%.3f ", std::fabs(a) > 3.1414f ? 3.1416f : a + 0.00013f); }
std::string sayCatapult() {
    World& w = *world;
    const CatapultState& c = catapultOf(reinterpret_cast<Gun*>(w.gun));
    std::string text = say("stock %d of ship %d ordered %d %.2f announced %d step %d plane %s ", c.stock, at<s32>(w.unit, 0x638), c.isOrdered, c.orderedYaw, c.isAnnounced, c.launchStep, nameOf(c.squadron.target.address).c_str());
    for (const Angles& a : {c.rest, c.now, c.settled, c.wanted}) text += sayAngle(a.yaw) + sayAngle(a.pitch);
    for (auto& g : w.guns) text += say("%d %.2f ", g[0x488], at<float>(g, 0x48C));
    return text + say("sledge %.3f %.3f %.2f bag %X ", c.sledge, c.settledSledge, c.sledgeSpeed, at<u32>(w.squadron, 0xC0) ? x32::m32(at<u32>(w.squadron, 0xC0)) : 0);
}
using Call = std::function<std::string(Run&, Random&, World&)>;
void test1(const char* name, u32 address, void (*make)(Random&), std::string (*tell)(), const Call& f) {
    compare(name, address, 4000, [&](Run& run, Random& r) { makeWorld(r); make(r); std::string text = f(run, r, *world); return text + tell() + notes; });
}
enum Shown { kNothing, kEax, kBool, kFloat };
std::string shown(const Run& run, Shown how, u32 eax) { return how == kNothing ? "" : how == kEax ? "= " + nameOf(eax) + " " : how == kBool ? say("= %d ", eax & 0xFF) : say("= %.4g ", run.number); }
struct Simple { const char* name; u32 address; Shown result; };
void testRacks() {
    const auto rack = [](const char* name, u32 address, const Call& f) { test1(name, address, makeRack, sayRack, f); };
    for (const Simple& f : {Simple{"init", 0x6E3350, kNothing}, {"rearm", 0x6E3410, kNothing}, {"roundsLeft", 0x6E3500, kEax}, {"isEmpty", 0x6E3570, kBool}, {"reloadLeft", 0x6E3590, kFloat}, {"isReloading", 0x6E35C0, kBool},
             {"nextReload", 0x6E35F0, kFloat}, {"rackFraction", 0x6E3700, kFloat}, {"dropsNow", 0x6E3CD0, kBool}, {"loadedClass", 0x6E40F0, kEax}, {"fractionLeft", 0x6E4130, kFloat}, {"secondsToEmpty", 0x6E4170, kFloat},
             {"askForRounds", 0x6E4410, kNothing}, {"matchRounds", 0x6E4690, kNothing}, {"fireIfReady", 0x6E4C10, kBool}, {"setUpRack", 0x803330, kNothing}})
        rack(f.name, f.address, [f](Run& run, Random&, World& w) { if (f.address == 0x6E3700 && at<s32>(w.gun, 0x488) == 0) at<s32>(w.gun, 0x488) = 1; const u32 n = run(f.address, w.gun); return shown(run, f.result, n); });
    for (const Simple& f : {Simple{"canFire", 0x6E3460, kBool}, {"firstOfKind", 0x6E3490, kEax}, {"countOfKind", 0x6E34D0, kEax}, {"setAmmo", 0x6E3530, kNothing}, {"rackCountOfKind", 0x6E3730, kEax}, {"setRackAmmo", 0x6E3770, kNothing},
             {"isRackOfKind", 0x6E43B0, kEax}, {"rackLoadedClass", 0x6E4640, kEax}})
        rack(f.name, f.address, [f](Run& run, Random& r, World& w) { const u32 n = run(f.address, w.gun, {r.below(0x30)}); return shown(run, f.result, n); });
    for (const Simple& f : {Simple{"takeRound", 0x6E3790, kNothing}, {"startReload", 0x6E37F0, kNothing}})
        rack(f.name, f.address, [f](Run& run, Random& r, World& w) { run(f.address, w.gun, {r.chance(50) ? -1 : r.below(kPlaces)}); return std::string(); });
    for (const Simple& f : {Simple{"drop", 0x6E3550, kNothing}, {"setReloadTime", 0x6E3A20, kNothing}, {"reload", 0x6E41C0, kNothing}, {"reloadRack", 0x6E44C0, kNothing}})
        rack(f.name, f.address, [f](Run& run, Random& r, World& w) { run(f.address, w.gun, {r.number(0, 2)}); return std::string(); });
    rack("forgetRound", 0x6E3840, [](Run& run, Random& r, World& w) { run(0x6E3840, w.gun + 0x10, {w.rounds[r.below(kRounds)]}); return std::string(); });
    rack("aimAt", 0x6E3F90, [](Run& run, Random&, World& w) { run(0x6E3F90, w.gun, {&w.a, &w.b}); return std::string(); });
    rack("rackHasRound", 0x6E45E0, [](Run& run, Random& r, World& w) { const u32 n = run(0x6E45E0, w.gun, {r.below(0x30), r.below(2)}); return shown(run, kBool, n); });
    rack("stepRack", 0x6E5900, [](Run& run, Random& r, World& w) { run(0x6E5900, w.gun + 0x310, {r.chance(20) ? 0.0f : 0.05f}); return std::string(); });
    for (const Simple& f : {Simple{"handleMessage", 0x6E4290, kBool}, {"rackHandlesMessage", 0x6E5F10, kNothing}})
        rack(f.name, f.address, [f](Run& run, Random& r, World& w) {
            w.message[0x10] = static_cast<u8>(0xAC + r.below(10)); at<s32>(w.message, 0x1C) = r.below(9); at<s32>(w.message, 0x20) = 0x50000 + r.below(9); at<s32>(w.bomb, 0x460) = 12;
            const u32 n = run(f.address, w.gun, {w.message}); return shown(run, f.result, n); });
    for (const Simple& f : {Simple{"enterWorld", 0x6E2990, kNothing}, {"leaveWorld", 0x6E29C0, kNothing}})
        rack(f.name, f.address, [f](Run& run, Random& r, World& w) {
            at<u32>(w.bomb, 0x30) = addressOf(w.descriptor);
            for (int list = 0; list < 2; ++list) {
                u32* link = &w.descriptor[(list ? 0x210 : 0x30) / 4 + 1];
                for (int i = 0; i < r.below(4); ++i) { u32* node = w.bombNodes[list * 3 + i]; *link = addressOf(node); node[2] = r.chance(40) ? addressOf(w.bomb) : addressOf(w.other); link = &node[1]; }
            }
            run(f.address, w.bomb); return std::string(); });
}
void testCatapult() {
    const auto catapult = [](const char* name, u32 address, const Call& f) { test1(name, address, makeCatapult, sayCatapult, f); };
    catapult("order", 0x6EB680, [](Run& run, Random& r, World& w) { run(0x6EB680, w.gun, {r.number(-3, 3)}); return std::string(); });
    catapult("settle", 0x6EBCC0, [](Run& run, Random&, World& w) { run(0x6EBCC0, w.gun + 0x310); return std::string(); });
    catapult("canFire", 0x6EBD30, [](Run& run, Random&, World& w) { const u32 n = run(0x6EBD30, w.gun, {1}); return shown(run, kBool, n); });
    catapult("turn", 0x6EBD90, [](Run& run, Random& r, World& w) { run(0x6EBD90, w.gun + 0x310, {r.number(0, 1)}); return std::string(); });
    catapult("beginLaunch", 0x6EC070, [](Run& run, Random& r, World& w) { run(0x6EC070, w.gun, {950 + r.below(50)}); return std::string(); });
    catapult("createPlane", 0x6EC8E0, [](Run& run, Random&, World& w) { run(0x6EC8E0, w.gun, {1, 2, 3}); return std::string(); });
    catapult("stepCatapult", 0x6ED1C0, [](Run& run, Random& r, World& w) { run(0x6ED1C0, w.gun + 0x310, {r.chance(20) ? 0.0f : 0.05f}); return std::string(); });
    catapult("launchTowards", 0x8141E0, [](Run& run, Random& r, World& w) { run(0x8141E0, w.unit, {r.number(-3, 3), r.below(4) - 1}); return std::string(); });
    catapult("submarineMustStayUp", 0x8522C0, [](Run& run, Random&, World& w) { const u32 n = run(0x8522C0, w.unit); return shown(run, kBool, n); });
    catapult("planesOut", 0x953920, [](Run& run, Random&, World& w) { const u32 n = run(0x953920, w.unit); return shown(run, kEax, n); });
    catapult("setStock", 0x9539A0, [](Run& run, Random& r, World& w) { run(0x9539A0, w.unit, {r.below(9) - 2}); return std::string(); });
}
void run() { testRacks(); testCatapult(); }
Group group("racks", run);
}  // namespace
}  // namespace weapons::racks
