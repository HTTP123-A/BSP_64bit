// guns_test.cpp - own/weapons/guns against the exe on a made-up world: one unit of a class with four mounts, six guns of all kinds, a target.
#include "notes.h"
#include "../../own/weapons/guns/guns_types.h"
using namespace test;
using namespace weapons::guns;
using test::s32; using test::u32; using test::u8;

namespace {
constexpr int kGuns = 6, kMounts = 4;
constexpr u32 kHeapUsed = 0x0D000000;                                     // ora/int.h HEAP: the test heap only grows, this word is its end
struct World {
    Unit unit;
    Entity target;
    Gun guns[kGuns];
    float reload[kGuns][8], reloadTime[kGuns][8];
    Node nodes[kGuns][4];
    GunClass classes[3];
    Ammunition ammunition[3][2];
    Shot shots[6];
    UnitClass unitClass;
    Counted<Mount> mountList[kMounts];
    Mount mounts[kMounts];
    Vector<s32> groups[3];
    s32 members[3][4];
    u32 object[16], settings[0x100];
    Effect effects[kGuns];
    SavedState saved;
    u8 savedData[0x130], descriptor[0x4B0], failures[0x180];
    GunNode nodesOfLists[2 * kGuns];
    Vec3 muzzles[4];
    Vec3 in, axis, out;
    float yaw, pitch;
    Sector sector;
    s32 walk[2];
    float results[60];
    u32 sent[0x10];
};
World* world = nullptr;
u32 tableOfGuns, tableOfObjects, tableOfCounted;

// ---- what the functions call
STUB(setUpGun, 0, kAny, 0, 0); STUB(localPlayer, 1, kYesNo, 0, 0); STUB(forgetTarget, 0, kAny, 0, 0); STUB(rearm, 2, kAny, 1 << 2, 0);
STUB(stopEffect, 0, kAny, 0, 0); STUB(stopLooped, 1, kAny, 0, 0); STUB(isActive, 0, kAny, 0, 0); STUB(removeGun, 1, kAny, 0, 0);
STUB(findNear, 7, kAny, 0, 0); STUB(deleted, 1, kAny, 0, 0); STUB(shownAs, 1, kAny, 0, 0); STUB(slot55, 2, kAny, 0, 0); STUB(slot7A, 1, kAny, 0, 0);
STUB(isMessage, 1, kYesNo, 0, 0); STUB(setFlags, 1, kAny, 0, 0); STUB(clearFlags, 1, kAny, 0, 0); STUB(order, 2, kYesNo, 0, 6); STUB(armourBelow, 0, kNumber, 0, 0);
STUB(endCounted, 0, kAny, 0, 0);
void noteKind(Cpu& c) {                                                   // all made-up parts are guns, some are no turrets
    const u32 kind = argument(c, 1);
    const bool yes = kind == kGunKind ? x32::m8(c.ecx + 0x150) != 1 : x32::m8(c.ecx + 0x150) == 0;
    leaveStub(c, 1, 0xABCDEF00 | yes);
}
void noteRefresh(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }
void noteInvert(Cpu& c) { leaveStub(c, 0, 0); }
void noteTurnModel(Cpu& c) { answer(say("turn model %s", nameOf(c.ecx).c_str())); leaveStub(c, 0, 0); }
void noteRandom(Cpu& c) {
    const float low = floatArgument(c, 1), high = floatArgument(c, 2);
    leaveStubFloat(c, 2, low + (high - low) * static_cast<float>(answer(say("random %g %g", low, high)) % 1000) * 0.001f);
}
void noteReload(Cpu& c) {
    answer(say("reload %s %d %g %d", nameOf(c.ecx).c_str(), argument(c, 1), floatArgument(c, 2), argument(c, 3)));
    x32::gp<Gun>(c.ecx)->reloadLeft.get()[argument(c, 1)] = floatArgument(c, 2);
    leaveStub(c, 3, 0);
}
void noteLoaded(Cpu& c) {
    u32 loaded = 0;
    for (const GunNode* n = world->unit.guns[kTorpedoTube].first.get(); n; n = n->next.get())
        for (int i = 0; i < n->item->barrelCount; ++i) loaded += n->item->reloadLeft.get()[i] < kNever;
    leaveStub(c, 0, loaded);
}
void noteDamage(Cpu& c) {                                                 // the question must come over whole
    const float* q = x32::gp<float>(argument(c, 1));
    leaveStubFloat(c, 1, static_cast<float>(answer(say("damage %g %g %.2f %g", q[0], q[1], q[5], q[6])) % 4000) * 0.25f);
}
void noteSettings(Cpu& c) { leaveStub(c, 0, addressOf(world->settings)); }

void makeTables() {
    const u32 other = addressFor(note<&s_deleted>);
    const auto table = [other] { u32* t = fresh<u32>(140); std::fill(t, t + 140, other); return t; };
    u32* guns = table(); u32* objects = table(); u32* counted = table();
    guns[23] = addressFor(noteKind); guns[0x55] = addressFor(note<&s_slot55>); guns[0x7A] = addressFor(note<&s_slot7A>); guns[0x6D] = addressFor(note<&s_shownAs>);
    objects[3] = addressFor(note<&s_isMessage>); objects[9] = addressFor(note<&s_armourBelow>);
    counted[0] = addressFor(note<&s_endCounted>);
    tableOfGuns = addressOf(guns); tableOfObjects = addressOf(objects); tableOfCounted = addressOf(counted);
    const std::pair<u32, x32::Fn> replaced[] = {
        {::game::exe::fn::entity::refreshWorld, noteRefresh}, {::game::exe::fn::math::invertAffine, noteInvert}, {::game::exe::fn::node::setFlags, note<&s_setFlags>}, {::game::exe::fn::node::clearFlags, note<&s_clearFlags>},
        {::game::exe::fn::gun::setUp, note<&s_setUpGun>}, {::game::exe::fn::turningGun::orderAngles, note<&s_order>}, {::game::exe::fn::turningGun::turnModel, noteTurnModel}, {::game::exe::fn::unit::isLocalPlayersRole, note<&s_localPlayer>},
        {::game::exe::fn::gun::forgetTarget, note<&s_forgetTarget>}, {::game::exe::fn::gun::setReload, noteReload}, {::game::exe::fn::gun::rearmBarrel, note<&s_rearm>}, {::game::exe::fn::pointEffect::stopAllParts, note<&s_stopEffect>},
        {::game::exe::fn::gun::stopLoopedEffect, note<&s_stopLooped>}, {::game::exe::fn::device::isActive, note<&s_isActive>}, {::game::exe::fn::unit::removeGun, note<&s_removeGun>}, {::game::exe::fn::unit::loadedTubes, noteLoaded},
        {::game::exe::fn::unit::expectedDamage, noteDamage}, {::game::exe::fn::plane::findTarget, note<&s_findNear>}, {::game::exe::fn::random::between, noteRandom}, {::game::exe::fn::settings::get, noteSettings},
        {::game::exe::fn::counted::end, note<&s_endCounted>}};
    for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
}

// ---- the world
float anyAngle(Random& r) { return static_cast<float>(r.below(64) - 32) * 0.1f + 0.033f; }
Matrix anyAxes(Random& r) {
    const float a = r.number(-3, 3), s = std::sin(a), c = std::cos(a);
    Matrix m{{c, 0, -s}, 0, {0, 1, 0}, 0, {s, 0, c}, 0, {r.number(-500, 500), r.number(-20, 60), r.number(-500, 500)}, 1};
    if (r.chance(50)) std::swap(m.up, m.forward);
    return m;
}
void makeMount(Mount& m, Random& r) {                                     // a ring of one to five sectors
    static const float cuts[] = {-2.5f, -1.0f, 0.5f, 1.9f};
    m.restYaw = r.chance(50) ? kNever : anyAngle(r);
    m.restPitch = r.number(-1, 1);
    m.sectors = {};
    float from = -kAlmostPi;
    for (int i = 0; i <= 4; ++i) {
        if (i < 4 && r.chance(50)) continue;
        const float to = i < 4 ? cuts[i] : kAlmostPi;
        m.sectors.append({static_cast<u8>(r.below(4) | r.below(2)), {}, from, to, -0.2f * static_cast<float>(r.below(3)), 0.3f * static_cast<float>(1 + r.below(4))});
        from = to;
    }
    bool mayFire = false;
    for (const Sector& s : m.sectors) mayFire |= (s.allows & kMayFire) != 0;
    if (!mayFire) m.sectors[m.sectors.count - 1].allows = kMayTurn | kMayFire;                                                    // the game looks for ever for a sector to fire in
}
template <class T> void fillVector(Vector<T>& v, T* items, int count) { setRef(v.first, items); setRef(v.last, items + count); setRef(v.limit, items + count); }
void makeWorld(Random& r) {
    if (!world) { world = fresh<World>(); worldFirst = addressOf(world); worldEnd = addressOf(world + 1); makeTables(); }
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;                                       // forget what the case before asked for
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    const int kinds[] = {r.below(8), r.chance(60) ? 7 : r.below(8), r.chance(50) ? 6 : r.below(8)};
    for (int i = 0; i < 6; ++i) {
        Shot& s = w.shots[i];
        s.kind = 8 + r.below(5); s.speed = r.number(100, 900); s.range = r.number(5, 3000);
        s.damageMin = r.number(0, 50); s.damageMax = r.number(50, 90); s.armourMin = r.number(0, 50); s.armourMax = r.number(50, 90); s.splash = r.number(0, 30);
    }
    for (int i = 0; i < 3; ++i) {
        GunClass& g = w.classes[i];
        g.category = kinds[i];
        g.unknown38 = r.below(2);
        g.ammunitionCount = kinds[i] == kDualPurpose ? 2 : r.below(8) > 0;
        setRef(g.ammunition, w.ammunition[i]);
        for (int k = 0; k < 2; ++k) setRef(w.ammunition[i][k].shot, &w.shots[2 * i + k]);
        g.nodeFlag4 = r.chance(50); g.nodeFlag2 = r.chance(50); g.leadsTarget = r.chance(50);
        if (r.chance(70)) fillVector(g.muzzles, w.muzzles, r.below(5));
    }
    for (int i = 0; i < kMounts; ++i) { makeMount(w.mounts[i], r); w.mountList[i].address = addressOf(&w.mounts[i]); }
    setRef(w.unitClass.mounts.items, w.mountList);
    w.unitClass.mounts.count = w.unitClass.mounts.capacity = kMounts;
    w.unitClass.table = tableOfObjects;
    w.unitClass.armour = r.number(0, 90);
    for (int i = 0; i < 3; ++i) { for (s32& m : w.members[i]) m = r.below(kMounts + 1); fillVector(w.groups[i], w.members[i], r.below(5)); }
    fillVector(w.unitClass.fireGroups, w.groups, r.below(4));

    for (Entity* e : {static_cast<Entity*>(&w.unit), &w.target}) { e->table = tableOfGuns; e->world = anyAxes(r); e->inverse = anyAxes(r); e->worldIsFresh = r.chance(50); e->inverseIsFresh = r.chance(50); }
    w.unit.health = r.number(-5, 300); w.unit.isDead = r.chance(15); w.unit.isDying = r.chance(15); w.unit.gunsAreOut = r.chance(10);
    setRef(w.unit.cls, &w.unitClass);
    if (r.chance(50)) setRef(w.unit.neighbours, static_cast<void*>(w.object));
    const int guns = r.below(kGuns + 1);
    if (guns > 0) setRef(w.unit.firstChild, static_cast<Entity*>(&w.guns[0]));
    for (float& f : w.unit.rangeOf) f = static_cast<float>(r.below(5));
    for (int i = 0; i < kGuns; ++i) {
        Gun& g = w.guns[i];
        const int c = r.below(3);
        g.table = tableOfGuns;
        g.unknown150[0] = static_cast<u8>(r.chance(70) ? 0 : 1 + r.below(2));
        g.world = anyAxes(r); g.inverse = anyAxes(r); g.worldIsFresh = r.chance(50); g.inverseIsFresh = r.chance(50);
        if (i + 1 < guns) setRef(g.next, static_cast<Entity*>(&w.guns[i + 1]));
        setRef(g.parent, static_cast<Entity*>(&w.unit)); setRef(g.unit, &w.unit); setRef(g.cls, &w.classes[c]);
        if (r.chance(80)) setRef(g.cls354, &w.classes[c]);
        setRef(g.ammunition, w.ammunition[c]);
        setRef(g.descriptor, w.descriptor);
        g.isDead = r.chance(10); g.isDestroyed = r.chance(15);
        g.mountIndex = r.below(kMounts);
        g.barrelCount = 1 + r.below(7);
        setRef(g.reloadLeft, w.reload[i]); setRef(g.reloadTime, w.reloadTime[i]);
        for (float& t : w.reload[i]) t = r.chance(30) ? kNever : r.chance(40) ? 0.0f : static_cast<float>(r.below(9)) - 1.0f;
        for (int k = 0; k < 4; ++k) { Node& n = w.nodes[i][k]; n.state = 2; n.world = anyAxes(r); n.local = anyAxes(r); n.flags = r.next() & 0xF; if (k == 1) setRef(n.next, &w.nodes[i][2]); }
        if (r.chance(70)) setRef(w.nodes[i][0].firstChild, &w.nodes[i][1]);
        setRef(g.yawNode, &w.nodes[i][0]); setRef(g.muzzleNode, &w.nodes[i][3]);
        w.effects[i].table = tableOfCounted; w.effects[i].users = 1 + r.below(2);
        if (r.chance(50)) g.steadyFire.address = addressOf(&w.effects[i]);
        g.hasLoopedEffect = r.chance(50);
        if (r.chance(50)) setRef(g.shotOrder, static_cast<void*>(w.object));
        if (r.chance(50)) setRef(g.failures, w.failures);
        g.now = {anyAngle(r), r.number(-1, 1)}; g.settled = g.now; g.wanted = {anyAngle(r), 0};
        g.sentNow = {anyAngle(r), r.number(-1, 1)}; g.sentWanted = {anyAngle(r), r.number(-1, 1)};
        g.sentStep = r.below(4) - 1;
        if (r.chance(30)) x32::m32(addressOf(&g) + 0xC0) = addressOf(&w.saved);
    }
    fillVector(*reinterpret_cast<Vector<Vector<u32>>*>(w.failures + 0x168), reinterpret_cast<Vector<u32>*>(w.object), r.below(4));
    w.object[0] = tableOfObjects;
    w.saved = {0, r.chance(80) ? 2 : 1, {addressOf(w.savedData)}};
    *reinterpret_cast<Angles*>(w.savedData + 0x118) = {anyAngle(r), r.number(-1, 1)};
    w.descriptor[0x4A4] = r.chance(60);
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(w.settings) + 0x3B0) = r.number(0, 2);
    // the lists as the game would have them
    int node = 0;
    const auto append = [&](GunList& list, Gun& g) {
        GunNode& n = w.nodesOfLists[node++];
        n = {list.last, {0}, {addressOf(&g)}};
        if (list.last) setRef(list.last->next, &n); else setRef(list.first, &n);
        setRef(list.last, &n);
        ++list.count;
    };
    for (int i = 0; i < guns; ++i) append(w.unit.guns[w.guns[i].cls->category], w.guns[i]);

    w.in = {r.number(-500, 500), r.number(-500, 500), r.number(-500, 500)};
    w.axis = unitOf({r.number(-1, 1), r.number(-1, 1), r.number(-1, 1)});
    w.sector = {static_cast<u8>(r.below(4)), {}, anyAngle(r), r.chance(20) ? 0 : anyAngle(r), r.number(-1, 0), r.number(0, 1)};
    if (r.chance(15)) w.sector.yawMax = w.sector.yawMin;
    if (r.chance(5)) w.sector = {};
    for (u32& s : w.sent) s = r.next();
    w.sent[3] = static_cast<u32>(r.below(4));
    for (int i = 8; i < 12; ++i) w.sent[i] = std::bit_cast<u32>(anyAngle(r));
    for (int i = 0; i < 4; ++i) reinterpret_cast<u8*>(w.sent)[0x34 + i] = r.chance(60);
    reinterpret_cast<u8*>(w.sent)[0x1D] = r.chance(85);
    const u32 lists[4] = {::game::exe::var::categories::artillery, ::game::exe::var::categories::antiAir, ::game::exe::var::categories::torpedoes, ::game::exe::var::categories::depthCharges};
    const s32 categories[4][5] = {{2, 3, 4, 6, 12}, {1, 5, 6, 12, 12}, {7, 12}, {8, 12}};
    for (int i = 0; i < 4; ++i) for (int k = 0; k < (i < 2 ? 5 : 2); ++k) x32::m32(lists[i] + 4 * static_cast<u32>(k)) = static_cast<u32>(i < 2 && k == 4 ? 12 : categories[i][k]);
    if (r.chance(50)) x32::m32(::game::exe::var::categories::depthCharges) = 0;
}

// ---- what came out
std::string angle(float a) { a = std::fabs(a) > 1e30f ? a : wrapped(a); return std::fabs(a) > 1e30f ? "never" : say("%.2f", std::fabs(std::fabs(a) - kPi) < 0.02f ? kPi : a + 0.0003f); }                 // pi and -pi are the same
std::string sayMount(const Mount& m) {
    std::string text = say("%d sectors: ", m.sectors.count);
    for (const Sector& s : m.sectors) text += say("%d ", s.allows) + angle(s.yawMin) + ".." + angle(s.yawMax) + say(" %.2f..%.2f, ", s.pitchMin, s.pitchMax);
    return text;
}
std::string sayGun(const Gun& g) {
    std::string text = say("gun destroyed %d flags %X ", g.isDestroyed, g.yawNode->flags);
    for (const Angles& a : {g.now, g.settled, g.wanted, g.sentNow, g.sentWanted}) text += angle(a.yaw) + "/" + angle(a.pitch) + " ";
    return text + say("49C %X step %d order %s effect %s %d loop %d ", g.unknown49C, g.sentStep, nameOf(g.shotOrder.address).c_str(), nameOf(g.steadyFire.address).c_str(), g.steadyFire ? g.steadyFire->users : 0, g.hasLoopedEffect);
}
std::string sayLists() {
    const Unit& u = world->unit;
    std::string text = say("tubes %d ranges %.1f %.1f aa %.1f %.0f %d spare %d ", u.hasTorpedoTubes, u.artilleryRange, u.longestRange, u.aaShotSpeed, u.aaRangeSquared, u.aaLeadsTarget, u.spareTorpedoes);
    for (int i = 0; i < 13; ++i) {
        const GunList& list = u.guns[i];                                  // 12 = all guns
        text += say("%d:", list.count);
        for (const GunNode* n = list.first.get(); n; n = n->next.get()) text += nameOf(n->item.address) + (n->previous ? "" : "^") + " ";
        if (i < 12) text += say("(%.1f %.1f) ", u.rangeOf[i], u.damageOf[i]);
    }
    for (const Gun& g : world->guns) text += say("group %d/%d ", g.groupPlace, g.groupSize);
    return text;
}
enum Shown { kEax, kBool, kFloat, kNothing };
std::string result(const Run& run, Shown shown, u32 eax) {
    return shown == kEax ? "= " + nameOf(eax) + " " : shown == kBool ? say("= %d ", eax & 0xFF) : shown == kFloat ? say("= %.4g ", run.number) : "";
}

using Call = std::function<std::string(Run&, Random&, World&, Gun&)>;
void test1(const char* name, u32 address, const Call& f) {
    compare(name, address, 3000, [&f](Run& run, Random& r) { makeWorld(r); Gun& gun = world->guns[r.below(kGuns)]; std::string text = f(run, r, *world, gun); return text + notes; });
}
void run() {
    // mounts
    test1("holdsYaw", 0x7F5960, [](Run& run, Random& r, World& w, Gun&) { const float a = anyAngle(r); return angle(a) + result(run, kBool, run(0x7F5960, &w.mounts[0].sectors[0], {a})); });
    for (const u32 address : {0x7F5A10u, 0x7F6B10u}) test1(address == 0x7F5A10 ? "cutSector" : "addSector", address, [address](Run& run, Random& r, World& w, Gun&) -> std::string {
        if (address == 0x7F5A10) {
            bool inside = false;
            if (w.sector.yawMax < w.sector.yawMin) std::swap(w.sector.yawMax, w.sector.yawMin);
            for (const Sector& s : w.mounts[0].sectors) inside |= s.holdsYaw(w.sector.yawMin) && s.holdsYaw(w.sector.yawMax);
            if (!inside) return "the game writes to address 0";
            run(address, &w.mounts[0], {&w.sector});
        } else {
            Mount* m = x32::gp<Mount>(run(0x7F7110, &w.mounts[1]));
            run(address, m, {&w.sector});                                 // one sector into the empty ring always fits
            return sayMount(w.mounts[1]) + angle(w.sector.yawMin) + angle(w.sector.yawMax);
        }
        return sayMount(w.mounts[0]);
    });
    test1("nearestFiringYaw", 0x7F6190, [](Run& run, Random& r, World& w, Gun&) { const float a = anyAngle(r); run(0x7F6190, &w.mounts[0], {a, r.number(0, 3)}); return "= " + angle(static_cast<float>(run.number)); });
    test1("sectorFor", 0x7F6840, [](Run& run, Random& r, World& w, Gun&) {
        const u32 s = run(0x7F6840, &w.mounts[0], {anyAngle(r), r.number(-1, 1.5f)});
        return s ? say("sector %d", (s - w.mounts[0].sectors.items.address) / 20) : std::string("none"); });
    test1("construct", 0x7F7110, [](Run& run, Random&, World& w, Gun&) { w.mounts[0].sectors = {}; run(0x7F7110, &w.mounts[0]); const Mount& m = w.mounts[0];
        return sayMount(m) + say("%X %d %d %d %d %g %g ", m.table, m.users, m.unknown10.count, m.unknown1C.count, m.unknown10.head->next.address == m.unknown10.head.address, m.frame.right.x, m.frame.w3); });
    test1("destruct", 0x7F7300, [](Run& run, Random&, World& w, Gun&) { Mount& m = w.mounts[0]; game::release(m.sectors.items.get()); run(0x7F7110, &m); w.effects[0].users = 1; w.effects[1].users = 2;
        m.unknown1C.append({addressOf(&w.effects[0])}); m.unknown1C.append({addressOf(&w.effects[1])}); const std::string users = say("%d %d ", w.effects[0].users, w.effects[1].users);
        run(0x7F7300, &m); m.sectors = {}; return users + say("then %d %d, %X ", w.effects[0].users, w.effects[1].users, m.table); });
    test1("clearList", 0x7F7070, [](Run& run, Random& r, World& w, Gun&) { auto& list = w.mounts[0].unknown1C; list.construct(); const int n = r.below(4);
        for (int i = 0; i < n; ++i) list.append({addressOf(&w.effects[i])}); run(0x7F7070, &list); return say("%d %d %d left %d", w.effects[0].users, w.effects[1].users, w.effects[2].users, list.count); });
    // turrets
    test1("aimAllToRest", 0x80E290, [](Run& run, Random&, World& w, Gun&) { run(0x80E290, &w.unit); return std::string(); });
    test1("noteAim", 0x859830, [](Run& run, Random& r, World& w, Gun&) { global<float>(::game::exe::var::clockA8) = r.number(0, 9);
        run(0x859830, &w.unit, {r.number(-9, 9), r.number(-9, 9), r.number(-9, 9), anyAngle(r), anyAngle(r)}); std::string text; const float* f = reinterpret_cast<const float*>(reinterpret_cast<const u8*>(&w.unit) + 0x4A0);
        for (int i = 0; i < 7; ++i) text += say("%.3f ", f[i]); return text; });
    test1("setUp", 0x85A3D0, [](Run& run, Random&, World&, Gun& g) -> std::string {
        bool fires = g.mount()->restYaw != kNever || (x32::m32(addressOf(&g) + 0xC0) != 0 && world->saved.kind == 2);
        for (const Sector& s : g.mount()->sectors) fires |= s.allows == 3;
        if (!fires) return "the game uses what lies behind the sectors";
        run(0x85A3D0, &g); return sayGun(g) + sayMount(*g.mount()); });
    test1("reaches", 0x85A9A0, [](Run& run, Random&, World& w, Gun& g) { const u32 yes = run(0x85A9A0, &g, {&w.target, &w.out, &w.yaw, &w.pitch});
        return result(run, kBool, yes) + say("%.3f %.3f %.3f ", w.out.x, w.out.y, w.out.z) + angle(w.yaw) + " " + angle(w.pitch) + " "; });
    test1("firingYaw", 0x85AB50, [](Run& run, Random& r, World&, Gun& g) { run(0x85AB50, &g, {anyAngle(r), r.number(0, 3)}); return "= " + angle(static_cast<float>(run.number)); });
    test1("aimToRest", 0x85AD00, [](Run& run, Random&, World&, Gun& g) { run(0x85AD00, &g); return std::string(); });
    test1("setAngles", 0x85B0F0, [](Run& run, Random& r, World&, Gun& g) { run(0x85B0F0, &g, {anyAngle(r) * 2, r.number(-1, 1), anyAngle(r) * 2, r.number(-1, 1)}); return sayGun(g); });
    test1("aimAlong", 0x85B980, [](Run& run, Random&, World& w, Gun& g) { run(0x85B980, &g, {&w.in}); return std::string(); });
    test1("applySentAngles", 0x85BA30, [](Run& run, Random&, World& w, Gun& g) { run(0x85BA30, &g, {w.sent}); return sayGun(g); });
    test1("turnAround", 0x85C3F0, [](Run& run, Random& r, World& w, Gun&) { if (r.chance(20)) w.in = w.axis * 5.0f; run(0x85C3F0, &w.out, {&w.axis, anyAngle(r)}, &w.in); return say("%.1f %.1f %.1f", w.out.x + 0.01f, w.out.y + 0.01f, w.out.z + 0.01f); });
    test1("anglesTo", 0x955830, [](Run& run, Random&, World& w, Gun& g) { run(0x955830, &g, {&w.pitch, &w.yaw}, &w.in); return angle(w.yaw) + " " + angle(w.pitch); });
    // guns of a unit
    const std::pair<const char*, u32> sums[] = {{"antiAirRange", 0x7B5BE0}, {"artilleryBarrels", 0x812310}, {"antiAirBarrels", 0x8123A0}, {"torpedoBarrels", 0x812430}, {"depthChargeBarrels", 0x8124C0},
        {"workingArtilleryBarrels", 0x812550}, {"workingTorpedoBarrels", 0x812680}, {"workingDepthChargeBarrels", 0x812730}};
    for (const auto& [name, address] : sums) test1(name, address, [address](Run& run, Random&, World& w, Gun&) { run(address, &w.unit); return result(run, kFloat, 0); });
    for (const auto& [name, address] : {std::pair{"readyTorpedoTubes", 0x80DF40u}, std::pair{"allTorpedoTubes", 0x818300u}})
        test1(name, address, [address](Run& run, Random&, World& w, Gun&) { const u32 n = run(address, &w.unit); return result(run, kEax, n); });
    test1("firstShotOf", 0x814350, [](Run& run, Random& r, World& w, Gun&) { const u32 s = run(0x814350, &w.unit, {r.below(8)}); return result(run, kEax, s); });
    const auto reloads = [](const World& w) { std::string text; for (const auto& gun : w.reload) for (float t : gun) text += t > 1e30f ? "- " : say("%g ", t); return text; };
    test1("emptyOneTube", 0x81DCB0, [reloads](Run& run, Random&, World& w, Gun&) -> std::string {
        u32 loaded = 0;
        for (const GunNode* n = w.unit.guns[kTorpedoTube].first.get(); n; n = n->next.get()) for (int i = 0; i < n->item->barrelCount; ++i) loaded += n->item->reloadLeft.get()[i] < kNever;
        if (!loaded) return "the game takes one of none";
        run(0x81DCB0, &w.unit); return reloads(w); });
    test1("setTorpedoStock", 0x81F8B0, [reloads](Run& run, Random& r, World& w, Gun&) { run(0x81F8B0, &w.unit, {r.below(30) - 2}); return say("spare %d ", w.unit.spareTorpedoes) + reloads(w); });
    test1("walk", 0x952080, [](Run& run, Random& r, World& w, Gun&) {
        const u32 list = r.chance(50) ? ::game::exe::var::categories::artillery : ::game::exe::var::categories::antiAir; std::string text;
        run(0x952080, &w.unit, {list, w.walk});
        for (int i = 0; i < 20 && w.walk[1]; ++i) { text += say("%d %s ", w.walk[0], nameOf(static_cast<u32>(w.walk[1])).c_str()); run(0x9520E0, &w.unit, {list, w.walk}); }
        return text + say("end %d %d", w.walk[0], w.walk[1]); });
    test1("findAntiAirReach", 0x953B80, [](Run& run, Random&, World& w, Gun&) { for (GunClass& g : w.classes) g.ammunitionCount = std::max(g.ammunitionCount, 1); run(0x953B80, &w.unit); return sayLists(); });
    test1("rebuildGunLists", 0x956C20, [](Run& run, Random&, World& w, Gun&) { for (GunList& l : w.unit.guns) l = {}; run(0x956C20, &w.unit); run(0x956C20, &w.unit); return sayLists(); });
    test1("setFireGroups", 0x9575D0, [](Run& run, Random&, World& w, Gun&) { run(0x9575D0, &w.unit); return sayLists(); });
    test1("torpedoHitsToSink", 0x95E9A0, [](Run& run, Random& r, World& w, Gun&) { run(0x95E9A0, &w.unit, {r.chance(95) ? addressOf(&w.shots[0]) : 0, r.number(0, 50)}); return result(run, kFloat, 0); });
    test1("damageByDistance", 0x95F080, [](Run& run, Random& r, World& w, Gun&) { u32 q[19]; for (u32& v : q) v = std::bit_cast<u32>(anyAngle(r)); q[17] = addressOf(w.results); q[18] = r.next() << 8 | static_cast<u32>(r.below(2));
        run(0x95F080, &w.unit, {q[0], q[1], q[2], q[3], q[4], q[5], q[6], q[7], q[8], q[9], q[10], q[11], q[12], q[13], q[14], q[15], q[16], q[17], q[18]}); std::string text; for (float f : w.results) text += say("%g ", f); return text; });
    // one gun
    for (const auto& [name, address] : {std::pair{"isArtillery", 0x5459B0u}, std::pair{"readiestBarrel", 0x727C30u}, std::pair{"isAntiAir", 0x728A90u}})
        test1(name, address, [address](Run& run, Random&, World&, Gun& g) { const u32 n = run(address, &g); return result(run, kEax, n); });
    for (const auto& [name, address] : {std::pair{"muzzlesGiven", 0x6FDD70u}, std::pair{"muzzleCount", 0x72AB80u}})
        test1(name, address, [address](Run& run, Random&, World&, Gun& g) { const u32 n = run(address, g.cls.get()); return result(run, kEax, n); });
    test1("barrelsReadyWithin", 0x727D70, [](Run& run, Random& r, World&, Gun& g) { const u32 n = run(0x727D70, &g, {static_cast<float>(r.below(8))}); return result(run, kEax, n); });
    test1("nextReadyBarrel", 0x7298D0, [](Run& run, Random& r, World&, Gun& g) { const u32 n = run(0x7298D0, &g, {r.below(12)}); return result(run, kEax, n); });
    test1("shortestReload", 0x729920, [](Run& run, Random&, World&, Gun& g) { run(0x729920, &g); return result(run, kFloat, 0); });
    test1("hasAmmunitionLoaded", 0x729A40, [](Run& run, Random&, World&, Gun& g) { const u32 n = run(0x729A40, &g); return result(run, kBool, n); });
    for (const auto& [name, address] : {std::pair{"applyNodeFlags", 0x729700u}, std::pair{"releaseTrigger", 0x729F70u}, std::pair{"startWorking", 0x729FA0u}, std::pair{"stopFiringEffects", 0x72B4C0u}})
        test1(name, address, [address](Run& run, Random&, World& w, Gun& g) { for (GunList& l : w.unit.guns) l = {}; run(address, &g); return sayGun(g) + sayLists(); });
    test1("setShotOrder", 0x72AC20, [](Run& run, Random& r, World& w, Gun& g) { run(0x72AC20, &g, {r.chance(70) ? addressOf(w.object + 4) : 0}); return sayGun(g); });
    test1("takeFailure", 0x72B5A0, [](Run& run, Random&, World& w, Gun& g) { for (GunList& l : w.unit.guns) l = {}; run(0x72B5A0, &g, {w.object}); return sayGun(g) + sayLists(); });
    test1("findTarget", 0x7B96F0, [](Run& run, Random& r, World& w, Gun&) { const u32 n = run(0x7B96F0, &w.unit, {r.below(9), r.below(9), r.below(9), r.below(9), r.below(9), r.below(9), r.below(9)}); return result(run, kEax, n); });
}
Group group("guns", run);
}  // namespace
