// director_test.cpp - own/weapons/director against the exe on a small made-up world: one director with its ship, three other entities, ten paths.
// Everything the director calls is replaced by a note taker for both sides: it writes down who was called with what and answers something made from that.
#include "harness.h"
#include "own/native64/marshal.h"
#include "../../own/weapons/director/director_types.h"
using namespace test;
using namespace weapons;

namespace {
// ---- the world lies at the same place for both sides, so that addresses can be compared
struct Object { u32 table; u32 rest[63]; };
struct MapPlace { float x, z; };
struct World {
    Director director;
    Entity ship, others[3];
    Formation formations[2];
    NavigatorState navigator;
    UserPath paths[11];
    Vector<Vec3> points[11];
    Vec3 corners[12];
    Object finder, visitor;
    u32 game[0x900], party[0x60];
    PartyUnit partyUnits[3];
    OrderTarget target;
    Vec3 place, out[2];
    FollowMode mode;
    u32 message[16];
    Director from;
    StepOwner owner;
};
World* world = nullptr;
std::string notes, lastNote;
u32 seed;

std::string nameOf(u32 value) {                                           // stack addresses differ between the two sides
    const u32 first = addressOf(world);
    if (value >= first && value < first + sizeof(World)) return say("+%X", value - first);
    return value < 0x08000000 ? say("%X", value) : "elsewhere";           // stack, heap, texts of this program
}
u32 answer(const std::string& note) {
    u32 hash = seed;
    for (char c : note) hash = (hash ^ static_cast<u8>(c)) * 0x01000193;
    hash ^= hash >> 15; hash *= 0x2C1B3CE5; hash ^= hash >> 12;
    if (note != lastNote) notes += note + "; ";                           // asking the same twice in a row is no difference
    lastNote = note;
    return hash;
}
u32 argument(const Cpu& c, int i) { return x32::m32(c.esp + 4 * static_cast<u32>(i)); }
void leaveStub(Cpu& c, int words, u32 eax) {
    c.esp += 4 + 4 * static_cast<u32>(words);
    c.eax = eax;
    c.ecx = c.edx = 0xDEAD0000;
}
// An order can be lent to a callback or returned in the shared result buffer.
std::string targetValue(u32 address) {
    std::string text = "target";
    for (size_t i = 0; i < sizeof(OrderTarget); i += 4) text += say(" %X", x32::m32(address + i));
    return text;
}
std::string noteArguments(const char* name, const Cpu& c, int words, u32 bytes) {        // bit i of bytes: only the lowest byte of argument i counts
    std::string note = say("%s(%s", name, nameOf(c.ecx).c_str());
    for (int i = 1; i <= words; ++i) {
        const auto value = argument(c, i);
        if (i == 1 && !std::strcmp(name, "d28")) note += " " + targetValue(value);
        else note += " " + (bytes >> i & 1 ? say("%X", value & 0xFF) : nameOf(value));
    }
    return note + ")";
}

// ---- note takers: in the place of game functions, and in the tables of the made-up objects
enum Result { kAny, kYesNo, kNumber, kAnEntity, kOccupant, kOwner, kPathPoints, kPoints };
struct Stub { const char* name; int words; Result result; u32 bytes; };
template <const Stub* STUB> void note(Cpu& c) {
    const u32 hash = answer(noteArguments(STUB->name, c, STUB->words, STUB->bytes));
    u32 eax = hash;
    if (STUB->result == kYesNo) eax = (hash & 0xFFFFFF00) | (hash >> 8 & 1);
    if (STUB->result == kAnEntity) eax = hash % 4 == 3 ? 0 : addressOf(&world->others[hash % 4]);
    // The caller immediately invokes a method on the occupant.
    if (STUB->result == kOccupant) eax = addressOf(&world->others[hash % 3]);
    if (STUB->result == kOwner) eax = addressOf(&world->owner);
    if (STUB->result == kPathPoints) eax = addressOf(&world->points[hash % 11]);
    if (STUB->result == kPoints) eax = hash % 5 == 0 ? 0 : addressOf(&world->points[hash % 11]);
    if (STUB->result == kNumber) { c.top = (c.top - 1) & 7; c.st[c.top] = static_cast<float>(hash % 4000) * 0.25f; }
    leaveStub(c, STUB->words, eax);
}
#define STUB(NAME, WORDS, RESULT, BYTES) static constexpr Stub s_##NAME{#NAME, WORDS, RESULT, BYTES}
STUB(reportTarget, 2, kAny, 0); STUB(startPath, 4, kAny, 0); STUB(addPoint, 3, kAny, 1 << 2); STUB(clearPoints, 0, kAny, 0);
STUB(lastPoint, 1, kAny, 0); STUB(forward, 2, kAny, 0); STUB(turnRadius, 0, kNumber, 0); STUB(resetNavigator, 1, kAny, 1 << 1); STUB(pathOf, 0, kPoints, 0);
STUB(computer, 1, kYesNo, 0); STUB(clearQueued, 1, kAny, 0); STUB(stillValid, 2, kYesNo, 1 << 2); STUB(move, 1, kAny, 0); STUB(observerEnd, 0, kAny, 0);
STUB(cleanup, 0, kAny, 0); STUB(copyPath, 1, kAny, 0); STUB(autoTarget, 1, kAny, 0); STUB(destructWatcher, 0, kAny, 0); STUB(aliveAndVisible, 0, kYesNo, 0); STUB(hostile, 1, kYesNo, 0);
STUB(occupantOwner, 0, kYesNo, 0); STUB(follows, 6, kYesNo, 1 << 3 | 1 << 6); STUB(releaseSource, 0, kAny, 0);
STUB(slot0, 1, kAny, 0);
STUB(speed, 0, kNumber, 0); STUB(isKindOf, 1, kYesNo, 0); STUB(gameUnit, 0, kOwner, 0); STUB(occupant, 0, kOccupant, 0); STUB(compare, 1, kYesNo, 0); STUB(leaderUnit, 0, kAnEntity, 0);
STUB(subKind, 0, kAny, 0);
STUB(d5, 2, kYesNo, 0); STUB(d9, 1, kYesNo, 0); STUB(d10, 1, kYesNo, 0); STUB(d11, 0, kAnEntity, 0); STUB(d12, 2, kYesNo, 0); STUB(d13, 1, kYesNo, 0); STUB(d16, 1, kAny, 2); STUB(d17, 1, kAny, 2);
STUB(d18, 1, kYesNo, 0); STUB(d24, 2, kYesNo, 0); STUB(d25, 1, kAny, 2); STUB(d26, 1, kAny, 2); STUB(d27, 1, kAny, 2); STUB(d28, 2, kYesNo, 4); STUB(d29, 2, kYesNo, 0);
STUB(isUserMade, 0, kYesNo, 0); STUB(pathPoints, 0, kPathPoints, 0); STUB(isClosed, 0, kYesNo, 0); STUB(isBlocked, 1, kYesNo, 0); STUB(visitEnd, 0, kAny, 0);

void noteObserverEnd(Cpu& c) {
    // Capture released paths before the destructor drops the order owner.
    game::native64::exportEverything();
    note<&s_observerEnd>(c);
}
void noteWatch(Cpu& c) { answer(say("watch %X by %X", c.ecx, c.edx)); leaveStub(c, 0, 1); }
void noteStopWatching(Cpu& c) { answer(say("unwatch %X by %X", c.ecx, c.edx)); leaveStub(c, 0, 1); }
void noteKind(Cpu& c) { leaveStub(c, 0, answer(say("kindOrFaked %X %d", c.ecx, c.edx)) & 0x101); }
void noteSource(Cpu& c) { x32::m32(c.ecx) = answer(say("source of %X", c.edx)); leaveStub(c, 0, c.ecx); }
void noteReport(Cpu& c) {
    const auto* target = x32::gp<OrderTarget>(argument(c, 2));
    const auto* text = x32::gp<String>(argument(c, 4));
    answer(say("report %X %X %s entity %d %X", argument(c, 1), argument(c, 3), text->text(), target->isEntity, target->entity.address));
    leaveStub(c, 4, 0);
}
void noteMessage(Cpu& c) {                                                // what the message says, not its unused bytes
    const u8* m = x32::gp<u8>(argument(c, 1));
    const auto word = [m](int at) { u32 v; std::memcpy(&v, m + at, 4); return v; };
    const u8 opcode = m[0x10];
    std::string text = say("message %X table %X to %X, %X %X %d: ", opcode, word(0), c.ecx, argument(c, 2), argument(c, 3), word(4));
    if (opcode == 0x5A) text += say("%X=%X", word(0x20), word(0x24));
    else if (opcode == 0x5D) text += say("%X %X", m[0x20], word(0x24));
    else if (opcode == 0x5E) text += say("%X", word(0x20));
    else for (int i = 0x20; i < 0x3C; i += 4) text += say("%X ", opcode == 0x5C && i == 0x20 ? m[i] : word(i));
    answer(text + say(" %X %X %X", word(0x18) & 0xFFFFFF, m[0x1C], word(0x14)));
    leaveStub(c, 3, 0);
}
void noteVisitBegin(Cpu& c) { answer(say("visit all of %d %s", argument(c, 1), x32::gp<char>(argument(c, 2)))); leaveStub(c, 2, 0); }
void noteVisit(Cpu& c) {                                                  // a reader: gives every value something
    const u32 type = argument(c, 3), at = argument(c, 4);
    const char* name = x32::gp<char>(argument(c, 2));
    // The fire target outputs are uninitialized until the reader writes them.
    const bool output = !std::strcmp(name, "fireTargetID") || !std::strcmp(name, "fireTargetIsPrimary");
    const u32 hash = answer(output ? say("visit %s %d output", name, type)
                                  : say("visit %s %d %X", name, type, type == 3 ? x32::m8(at) : x32::m32(at)));
    if (type == 3) x32::m8(at) = hash & 1;
    if (type == 2) x32::m32(at) = hash;
    if (type == 4) x32::m32(at) = hash % 4 == 3 ? 0 : addressOf(&world->others[hash % 4]);
    leaveStub(c, 4, 0);
}
void noteCursor(Cpu& c) {                                                 // the place the unit goes to
    auto* out = x32::gp<Vec3>(argument(c, 1));
    const u32 hash = answer(say("next of %X %X", c.ecx, argument(c, 2)));
    *out = {static_cast<float>(hash % 1000), 1.0f, static_cast<float>(hash >> 12 & 1023)};
    leaveStub(c, 2, argument(c, 1));
}
void noteFollow(Cpu& c) {
    const auto* place = x32::gp<MapPlace>(argument(c, 1));
    const u32 hash = answer(say("follow %X %g %g reach %X closed %X %X %X blocked %X", c.ecx, place->x, place->z, argument(c, 2), argument(c, 3) & 0xFF, argument(c, 4), argument(c, 5), argument(c, 6) & 0xFF));
    leaveStub(c, 6, hash & 1);
}

// ---- tables of functions: any function of the exe that nothing here calls gives its address to a note taker
u32 nextFree = 0xA40000;
u32 addressFor(x32::Fn f) {
    while (!x32::core_fn(nextFree)) ++nextFree;
    x32::set_fn(nextFree, f, "note");
    return nextFree++;
}
struct Tables { u32 entity[128], director[40], path[8], cursor[4], finder[24], visitor[8], sub[2]; };
Tables* tables = nullptr;
void makeTables() {
    const u32 other = addressFor(note<&s_slot0>);
    for (u32* t = tables->entity; t < tables->entity + sizeof(Tables) / 4; ++t) *t = other;
    tables->entity[19] = addressFor(note<&s_compare>); tables->entity[20] = addressFor(note<&s_speed>); tables->entity[23] = addressFor(note<&s_isKindOf>);
    tables->entity[24] = addressFor(note<&s_gameUnit>); tables->entity[69] = addressFor(note<&s_occupant>); tables->entity[80] = addressFor(note<&s_leaderUnit>);
    u32* d = tables->director;
    d[5] = addressFor(note<&s_d5>); d[9] = addressFor(note<&s_d9>); d[10] = addressFor(note<&s_d10>); d[11] = addressFor(note<&s_d11>); d[12] = addressFor(note<&s_d12>);
    d[13] = addressFor(note<&s_d13>); d[16] = addressFor(note<&s_d16>); d[17] = addressFor(note<&s_d17>); d[18] = addressFor(note<&s_d18>); d[24] = addressFor(note<&s_d24>);
    d[25] = addressFor(note<&s_d25>); d[26] = addressFor(note<&s_d26>); d[27] = addressFor(note<&s_d27>); d[28] = addressFor(note<&s_d28>); d[29] = addressFor(note<&s_d29>);
    tables->path[1] = addressFor(note<&s_isUserMade>); tables->path[2] = addressFor(note<&s_pathPoints>); tables->path[3] = addressFor(note<&s_isClosed>);
    tables->cursor[1] = addressFor(noteCursor);
    tables->finder[18] = addressFor(note<&s_isBlocked>);
    tables->visitor[1] = addressFor(noteVisitBegin); tables->visitor[2] = addressFor(note<&s_visitEnd>); tables->visitor[4] = addressFor(noteVisit);
    tables->sub[0] = addressFor(note<&s_subKind>);
    const std::pair<u32, x32::Fn> calls[] = {
        {::game::exe::fn::entity::watch, noteWatch}, {::game::exe::fn::entity::watchEnds, noteStopWatching}, {::game::exe::fn::entity::kindOrFakedKind, noteKind}, {::game::exe::fn::path::sourceFromEntity, noteSource},
        {::game::exe::fn::path::sourceFromPoints, noteSource}, {::game::exe::fn::missionScript::reportOrder, noteReport}, {::game::exe::fn::message::sendToHost, noteMessage}, {::game::exe::fn::path::follow, noteFollow},
        {::game::exe::fn::missionScript::reportTarget, note<&s_reportTarget>}, {::game::exe::fn::path::start, note<&s_startPath>}, {::game::exe::fn::path::addPoint, note<&s_addPoint>}, {::game::exe::fn::path::clearPoints, note<&s_clearPoints>},
        {::game::exe::fn::path::lastPoint, note<&s_lastPoint>}, {::game::exe::fn::group::forwardOrder, note<&s_forward>}, {::game::exe::fn::ship::turnRadius, note<&s_turnRadius>},
        {::game::exe::fn::ship::resetNavigator, note<&s_resetNavigator>}, {::game::exe::fn::entity::pathOf, note<&s_pathOf>}, {::game::exe::fn::entity::computerHolds, note<&s_computer>}, {::game::exe::fn::director::clearQueued, note<&s_clearQueued>},
        {::game::exe::fn::director::stillValid, note<&s_stillValid>}, {::game::exe::fn::step::move, note<&s_move>}, {::game::exe::fn::observer::end, noteObserverEnd},
        {::game::exe::fn::other::BSP_TickSubnode_BaseCleanup, note<&s_cleanup>}, {::game::exe::fn::scene::DirectorPathObject_CopyFrom, note<&s_copyPath>},
        {::game::exe::fn::director::constructAutoTarget, note<&s_autoTarget>}, {::game::exe::fn::director::destructTargetWatcher, note<&s_destructWatcher>}, {::game::exe::fn::entity::isAliveAndVisible, note<&s_aliveAndVisible>},
        {::game::exe::fn::entity::isHostileTo, note<&s_hostile>}, {::game::exe::fn::entity::isOccupantOwner, note<&s_occupantOwner>}, {::game::exe::fn::path::releaseSource, note<&s_releaseSource>}};
    for (const auto& [address, f] : calls) x32::set_fn(address, f, "note");
}

// ---- making the world
Entity* anyEntity(Random& r) { return r.chance(20) ? nullptr : r.chance(15) ? &world->ship : &world->others[r.below(3)]; }
void makeEntity(Entity& e, Random& r, u16 id) {
    e.table = addressOf(tables->entity);
    e.side = r.below(3);
    e.isActive = r.chance(90); e.isDead = r.chance(10); e.isLeaving = r.chance(10); e.isHidden = r.chance(10);
    reinterpret_cast<u8*>(&e)[0xC8] = 1;                                  // the world position is up to date
    e.worldPosition = {r.number(-3000, 3000), r.number(-5, 5), r.number(-3000, 3000)};
    e.id = id;
    x32::m32(addressOf(&e) + 0x170) = addressOf(tables->sub);
    e.isSteeredByHand = r.chance(30);
    test::setGroup(&e, r.chance(60) ? &world->formations[r.below(2)] : nullptr);
    setRef(e.navigator, &world->navigator);
    setRef(e.pathFinder, reinterpret_cast<void*>(&world->finder));
    setRef(e.unitClass, reinterpret_cast<void*>(&world->finder));
    e.cruiseThrust = r.number(-1, 1); e.cruiseSteer = r.chance(50) ? 0.0f : r.number(-1, 1); e.length = r.number(20, 300);
}
OrderTarget anyTarget(Random& r) {
    OrderTarget t{};
    Entity* e = r.chance(60) ? anyEntity(r) : nullptr;
    if (e) { t.isEntity = 1; t.id = e->id; setRef(t.entity, e); }
    t.isPlace = !e && r.chance(80);
    t.place = {static_cast<float>(r.below(3)), 0.5f, static_cast<float>(r.below(2))};
    return t;
}
OrderObject* anyOrder(Random& r) {
    static const Order usual[] = {Order::moveOnPath, Order::attackMove, Order::stop, Order::cruise, Order::follow, Order::moveTo, Order::torpedo, Order::land, Order::artillery};
    return orderOf(r.chance(85) ? usual[r.below(9)] : static_cast<Order>(r.below(26)));
}
void makeDirector(Director& d, Random& r) {
    d.table = addressOf(tables->director);
    director::endDirector(&d);                                            // the exe reads the shell written here; our owners take it at their first use
    d.oldActive = r.below(3);
    setRef(d.unit, &world->ship);
    setRef(d.ship, &world->ship);
    d.oldMayFire = r.chance(50); d.oldMayMove = r.chance(50);
    d.oldOverrideLock = static_cast<float>(r.below(3) - 1);
    d.oldQueueStage = r.below(3); d.oldDirectStage = r.below(3);
    const int n = r.chance(10) ? 10 : r.below(5);
    for (int i = 0; i < n; ++i) { setRef(d.oldSlots[i].order, anyOrder(r)); d.oldSlots[i].target = anyTarget(r); }
    for (int i = 0; i < 10; ++i) if (i == 0 || r.chance(90)) setRef(d.oldPaths[i], &world->paths[i]);
    if (r.chance(60)) { setRef(d.oldOverride.order, anyOrder(r)); d.oldOverride.target = anyTarget(r); }
    setRef(d.fireTarget.entity, anyEntity(r));
    d.oldIsPrimary = r.chance(50);
}
void makeOrders() {                                                       // what the exe's start-up code does
    static const u32 table[] = {0xCFB3A4, 0xCFB3B8, 0xCFB3CC, 0xCFB3E0, 0xCFB400, 0xCFB41C, 0xCFB43C, 0xCFB45C, 0xCFB480, 0xCFB4BC, 0xCFB4A0, 0xCFB4D8, 0xCFB4F8,
                                0xCFB518, 0xCFB534, 0xCFB554, 0xCFB590, 0xCFB63C, 0xCFB5A4, 0xCFB5C0, 0xCFB5DC, 0xCFB600, 0xCFB61C, 0xCFB660, 0xCFB67C, 0xCFB570};
    for (int i = 0; i < 26; ++i) orderOf(static_cast<Order>(i))->table = table[i];
}
void makeWorld(Random& r) {
    world = fresh<World>();
    tables = fresh<Tables>();
    static const Tables saved = [] { makeTables(); return *tables; }();
    *tables = saved;
    makeOrders();
    notes.clear();
    lastNote.clear();
    seed = r.next();
    World& w = *world;
    makeEntity(w.ship, r, 7);
    setRef(w.owner.entity, &w.ship);
    for (int i = 0; i < 3; ++i) makeEntity(w.others[i], r, static_cast<u16>(20 + i));
    for (Formation& f : w.formations) setRef(f.leader, r.chance(60) ? &w.ship : &w.others[0]);
    w.navigator.stopTime = r.chance(50) ? -1.0f : r.number(0, 90);
    global<float>(::game::exe::var::gameTime) = r.number(0, 100);
    for (Vec3& c : w.corners) c = {r.number(-9, 9), 0, r.number(-9, 9)};
    for (int i = 0; i < 11; ++i) {
        w.paths[i].table = addressOf(tables->path);
        w.paths[i].cursor[0] = addressOf(tables->cursor);
        if (r.chance(80)) { setRef(w.points[i].first, w.corners); setRef(w.points[i].last, w.corners + r.below(12)); }
    }
    w.finder.table = addressOf(tables->finder);
    w.visitor.table = addressOf(tables->visitor);
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    w.game[0x18EC / 4] = ~0u;
    w.game[0x1FE4 / 4] = static_cast<u32>(r.below(3));
    w.game[0x5D4 / 4] = r.chance(80) ? 12 : 11;
    w.game[0x19CC / 4] = addressOf(w.party);
    for (int i = 0; i < 3; ++i) { setRef(w.partyUnits[i].item, &w.others[i]); if (i < 2) setRef(w.partyUnits[i].next, &w.partyUnits[i + 1]); }
    if (r.chance(80)) w.party[0x16C / 4] = addressOf(w.partyUnits);
    global<u32>(::game::exe::var::missionEvents) = 0x1234560;
    makeDirector(w.director, r);
    makeDirector(w.from, r);
    if (!w.director.oldOverride.order && r.chance(30)) global<u32>(::game::exe::var::missionEvents) = 0;                                   // the game does not check it for overrides
    w.target = r.chance(30) ? w.director.oldSlots[0].target : anyTarget(r);
    w.place = {r.number(-3000, 3000), 0, r.number(-3000, 3000)};
    w.mode = {r.below(4), r.below(9)};
    for (u32& m : w.message) m = r.next();
    w.message[8] = static_cast<u32>(r.below(11));
    w.message[9] = r.chance(40) ? 0 : r.next() << r.below(24);
}

// ---- every function with its arguments: o order, t target, q yes or no, i small number, e entity, p place, r room for a result, m mode, s setting message, v visitor, c other director
struct Function { const char* name; u32 address; const char* arguments; char self; char result; };  // self: d director, w watcher, t target, p place, m message, - nothing; result: b bool, x value, - none
const Function functions[] = {
    {"userPathOfSlot", 0x71BDE0, "i", 'd', 'x'}, {"currentOrder", 0x71BE40, "", 'd', 'x'}, {"filled", 0x71BE60, "", 'd', 'x'}, {"holdFire", 0x71BED0, "", 'd', '-'},
    {"freeFire", 0x71BF20, "", 'd', '-'}, {"freeAttack", 0x71BF70, "", 'd', '-'}, {"pathOfSlot", 0x71BFC0, "i", 'd', 'x'}, {"setFlags", 0x71C0A0, "i", 'd', '-'},
    {"hasFreeSlot", 0x71C0C0, "o", 'd', 'b'}, {"restartStage", 0x71C130, "q", 'd', '-'}, {"isSameOccupant", 0x71C150, "e", 'd', 'b'}, {"setFollowMode", 0x71C1B0, "m", 'd', '-'},
    {"applySetting", 0x71C1E0, "s", 'd', '-'}, {"firesInStance", 0x71D560, "i", 'd', 'b'}, {"movesInStance", 0x71D580, "i", 'd', 'b'}, {"keepMayMove", 0x71D5E0, "q", 'd', '-'},
    {"acceptsTarget", 0x71D6D0, "ot", 'd', 'b'}, {"ordersWithPoints", 0x71D780, "", 'd', 'x'}, {"finishQueued", 0x71D810, "i", 'd', '-'}, {"sendRemoveAll", 0x71D880, "", 'd', '-'},
    {"sendRemove", 0x71D900, "i", 'd', '-'}, {"sendOverride", 0x71D980, "ot", 'd', '-'}, {"finishOverride", 0x71D9E0, "i", 'd', '-'}, {"sendMayFire", 0x71DA50, "q", 'd', '-'},
    {"sendMayMove", 0x71DAD0, "q", 'd', '-'}, {"nearestPartyUnit", 0x71DB90, "", 'p', 'x'}, {"needsNewPath", 0x71DC80, "", 'd', 'b'}, {"sendFlags", 0x71DD30, "i", 'd', '-'},
    {"targetIsGone", 0x71DDB0, "e", 'w', '-'}, {"attackMayBeRemoved", 0x71DEB0, "oi", 'd', 'b'}, {"hasWork", 0x71DEE0, "i", 'd', 'b'}, {"acceptsNewTarget", 0x71DF70, "", 'd', 'b'},
    {"sendDepthCharges", 0x71E150, "q", 'd', '-'}, {"sameTarget", 0x71E200, "t", '0', 'b'}, {"endOverride", 0x71E2E0, "", 'd', '-'}, {"endOrder", 0x71E430, "oq", 'd', '-'},
    {"placeOfCurrent", 0x71E4C0, "r", 'd', 'x'}, {"makeRoomForAttack", 0x71E550, "ot", 'd', 'b'}, {"clearOverride", 0x71E610, "", 'd', '-'}, {"pushOrder", 0x71E6C0, "ot", 'd', 'b'},
    {"setOverride", 0x71E7F0, "ot", 'd', '-'}, {"newestAttackTarget", 0x71EBF0, "", 'd', 'n'}, {"issue", 0x71ECF0, "ot", 'd', '-'}, {"clearPathPoints", 0x71F5D0, "", 'd', '-'},
    {"startOrderOfAny", 0x71F600, "q", 'd', 'b'}, {"addPathPoint", 0x7207C0, "p", 'd', '-'}, {"followOnly", 0x720CD0, "e", 'd', '-'}, {"mayFireAndMove", 0x80DC70, "", 'd', 'b'},
    {"applySettingOfShip", 0x835640, "s", 'd', '-'}, {"setFireTarget", 0x835860, "eq", 'd', '-'}, {"putOrder", 0x8358D0, "ot", 'd', 'b'}, {"giveNewTarget", 0x835B40, "tq", 'd', 'b'},
    {"restartOfShip", 0x835BF0, "q", 'd', '-'}, {"startOrder", 0x835C70, "q", 'd', 'b'}, {"acceptsNewOrder", 0x835E90, "o", 'd', 'b'}, {"destruct", 0x835F10, "", 'd', '-'},
    {"dropInvalidFireTarget", 0x835F60, "", 'd', '-'}, {"cancelSelfTarget", 0x836040, "ot", 'd', 'b'}, {"storeMayFire", 0x836210, "q", 'd', '-'}, {"storeFireTarget", 0x836240, "eq", 'd', '-'},
    {"constructBase", 0x8363E0, "Oq", 'd', 'x'}, {"isCopiedCategory", 0x8364B0, "i", 'd', 'b'}, {"fireTarget", 0x8364E0, "", 'd', 'x'}, {"visitSettings", 0x836510, "v", 'd', '-'},
    {"copyFrom", 0x836680, "c", 'd', '-'}, {"construct", 0x8366D0, "E", 'd', 'x'}, {"isCopiedCategoryOfShip", 0x836790, "i", 'd', 'b'}, {"visitSettingsOfShip", 0x8367F0, "v", 'd', '-'},
    {"step", 0x836920, "", 'd', '-'}, {"copyTarget", 0x71DB50, "t", 't', 'x'}, {"applySettingToo", 0x835610, "s", 'd', '-'}, {"makeFireTargetMessage", 0x835740, "eq", 'm', 'x'}};
Word makeArgument(char kind, Random& r) {
    World& w = *world;
    switch (kind) {
    case 'o': return anyOrder(r);
    case 't': return &w.target;
    case 'q': return (r.next() << 8) | static_cast<u32>(r.below(2));
    case 'i': return r.chance(80) ? r.below(5) : r.below(10);
    case 'e': return anyEntity(r);
    case 'E': return &w.ship;
    case 'O': return &w.owner;
    case 'p': return &w.place;
    case 'r': return w.out;
    case 'm': return &w.mode;
    case 's': return w.message;
    case 'v': return &w.visitor;
    default: return &w.from;
    }
}
std::string oneCase(const Function& f, Run& run, Random& r) {
    makeWorld(r);
    World& w = *world;
    Word arguments[2] = {0, 0};
    const size_t count = std::strlen(f.arguments);
    for (size_t i = 0; i < count; ++i) arguments[i] = makeArgument(f.arguments[i], r);
    const Word self = f.self == 'w' ? Word(&w.director.watcher) : f.self == 't' || f.self == '0' ? Word(&w.director.oldSlots[0].target) : f.self == 'p' ? Word(&w.place) : f.self == 'm' ? Word(w.message) : Word(&w.director);

    if (f.address == 0x836920) global<u32>(::game::exe::var::missionEvents) = 0x1234560;
    // A path edit needs an existing order or space for a new one.
    if (f.address == 0x71F5D0 || f.address == 0x71C1B0) {
        if (!w.director.oldSlots[0].order) setRef(w.director.oldSlots[0].order, orderOf(Order::moveOnPath));
        for (int i = 0; i < 10; ++i) if (w.director.oldSlots[i].order) setRef(w.director.oldPaths[i], &w.paths[i]);
    }
    if (f.address == 0x7207C0 && w.director.oldSlots[9].order) w.director.oldSlots[9].order.address = 0;
    const std::initializer_list<Word> none{}, one{arguments[0]}, two{arguments[0], arguments[1]};
    const u32 eax = run(f.address, self, count == 0 ? none : count == 1 ? one : two);
    u32 sum = 0;
    std::string changed;
    const auto* words = reinterpret_cast<const u32*>(world);
    for (size_t i = 0; i < sizeof(World) / 4; ++i) sum = (sum ^ words[i]) * 0x01000193;
    for (int i = 0; i < 11; ++i) changed += say("%X:%X ", w.director.oldSlots[i].order.address & 0xFFF, w.director.oldSlots[i].target.entity.address & 0xFFFF);
    std::string text = f.result == 'b' ? say("= %d ", eax & 0xFF) : f.result == 'x' ? say("= %X ", eax) : "";
    if (f.result == 'n') text = "= " + targetValue(eax) + " ";
    return text + notes + say("| %08X active %d stages %d%d runs %d%d override %X fire %X | ", sum, w.director.oldActive, w.director.oldQueueStage, w.director.oldDirectStage, w.director.oldQueueRuns,
                              w.director.oldDirectRuns, w.director.oldOverride.order.address, w.director.fireTarget.entity.address) + changed;
}
void run() {
    for (const Function& f : functions) compare(f.name, f.address, 3000, [&f](Run& go, Random& r) { return oneCase(f, go, r); });
}
Group group("director", run);
}  // namespace
