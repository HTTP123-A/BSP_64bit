// ring_test.cpp - the gun ring of the computer's captain (gun_ring, captain_gun_fight) against the exe
#include "captain_stage.h"
#include "../../own/ai/gun_ring.h"

namespace {
struct Fight : Bridgehead {
    GunRing& ring;
    RingSkill* skill;
    explicit Fight(Random& r) : Bridgehead(r), ring(reinterpret_cast<GunFightState*>(state)->ring) {
        skill = fresh<RingSkill>();
        *skill = {random.number(0, 3), random.number(0, 3), random.number(0, 3), random.number(1, 90), random.number(0, 3), random.number(0, 3), random.number(0.5f, 3), random.chance(15) ? random.number(0, 900) : -1.0f};
        brain->skill.address = addressOf(skill);
        setRef(ring.brain, brain);
        arm(ship);
        if (target && target->place.x == ship->place.x) target->place.x += 5;                                     // on one spot the exe answers no number
        if (target) arm(target);
        if (target && random.chance(50)) x32::m32(addressOf(target) + 0x7C4) = 300 + random.below(900);
        for (s32 i = 0; i < GunRing::kSlots; ++i) {
            RingSlot& s = ring.slots[i];
            setRef(s.ship, ship); setRef(s.ring, &ring);
            s.heading = angleBetween(static_cast<float>(i) * kPi / 30, 0); s.direction = {std::sin(s.heading), 0, std::cos(s.heading)};
            for (float* f = &s.damage; f <= &s.safety; ++f) *f = random.number(-1, 3);
            s.isBlocked = random.chance(20); s.room = random.number(0, 120); s.untilLook = random.number(-0.2f, 2);
        }
        ring.passesRight = random.chance(20); ring.passesLeft = random.chance(20); ring.unknown11D6 = 1; ring.unknown11D8 = 3;
        ring.wayHeading = random.number(0, 6.28f); ring.distance = random.number(20, 1600); ring.range = random.chance(60) ? ring.distance + random.number(-200, 400) : random.number(0, 1500);
        ring.heading = random.number(-3.1f, 3.1f); ring.slotNow = static_cast<s32>(std::fmod(ring.heading + 2 * kPi + kPi / 60, 2 * kPi) * 30 / kPi) % 60; ring.lookAhead = 100;
        ring.untilThreats = random.number(-1, 2); ring.chosen = random.number(-3.1f, 3.1f); ring.dodging = random.chance(50) ? -1 : random.number(0, 80); ring.dodgeHeading = random.chance(60) ? 60 : random.below(60);
        ring.manoeuvre = random.below(3); ring.hasLongGuns = random.chance(40); ring.unknown1209 = random.chance(25);
        ring.steer = random.number(-3.1f, 3.1f); ring.throttle = random.chance(50) ? 1e6f : random.number(-1.2f, 1.2f); ring.wander = random.number(-3.1f, 3.1f); ring.goal = *place(900);
        ring.kind = random.below(5);
        for (FireCase* f : {&ring.enemyFire, &ring.ownFire}) { f->distance = random.number(50, 900); f->unknown08 = random.number(1, 9); f->heading = random.number(0, 6); f->torpedoRange = random.number(-100, 900); f->hasTorpedoes = random.chance(50); }
        for (RangeCurve* c : {&ring.ownCurve, &ring.enemyCurve}) { c->values[0] = random.number(200, 3500); c->values[1] = random.number(1, 60); }
        ring.threats.construct();
        contacts();
    }
    void arm(Unit* unit) { auto* f = reinterpret_cast<FightingShip*>(unit); f->range = random.number(100, 1500); f->longRange = random.number(200, 1700); f->gunnery.address = addressOf(unit) + 0x1B00; if (unit->classId != 8) f->unknown1128 = random.chance(25) ? 2.0f : 0.0f; }
    void contacts() {
        u32 last = recon + 0xDE8;
        for (s32 i = random.below(5); i > 0; --i) {
            Unit* u = random.chance(10) && target ? target : unit(random.chance(80) ? 6 : 0x18, 1, 1500);
            if (u != target) arm(u);
            auto* item = fresh<u32>(3); auto* record = fresh<u32>(2); record[1] = random.chance(95) ? addressOf(u) : 0; item[2] = addressOf(record); x32::m32(last) = addressOf(item); last = addressOf(item) + 4;
            if (random.chance(50)) { Threat* t = threat(u); if (random.chance(10)) u->removed = 1; ring.threats.append(Ref<Threat>{addressOf(t)}); }
        }
    }
    Threat* threat(Unit* u) { auto* t = fresh<Threat>(); if (u) setRef(t->unit, u); t->untilUpdate = random.number(-1, 1); t->way = {random.number(-1, 1), 0, random.number(-1, 1)}; t->strength = random.number(1, 40); return t; }
    std::string numbersOf(const void* p, int count) const { std::string t; for (int i = 0; i < count; ++i) t += test::about(static_cast<const float*>(p)[i]); return t; }
    std::string showRing() const {
        std::string t = show(0) + "\n";
        for (const RingSlot& s : ring.slots) t += numbersOf(&s.damage, 10) + say(" %d", s.isBlocked) + numbersOf(&s.room, 2) + "\n";
        t += say("ring %d%d%d %g", ring.passesRight, ring.passesLeft, ring.unknown11D6, ring.unknown11D8) + numbersOf(&ring.wayHeading, 3) + numbersOf(&ring.untilThreats, 3) + say(" %d %d %d", ring.dodgeHeading, ring.manoeuvre, ring.hasLongGuns) + numbersOf(&ring.steer, 4) + "\n";
        for (const FireCase* f : {&ring.enemyFire, &ring.ownFire}) t += numbersOf(f, 14) + say(" %d %d %d\n", f->hasTorpedoes, f->usesHeading, f->unknown41);
        for (const Ref<Threat>& x : ring.threats) t += name(x->unit.address) + numbersOf(&x->untilUpdate, 7) + "\n";
        return t + numbersOf(&reinterpret_cast<const GunFightState*>(state)->untilLanding, 1);
    }
};
std::string floating(const Run& go) { return " = " + number(static_cast<float>(go.number)); }
void rings() {
    const auto plain = [](const char* name, u32 va, int words, bool isState) {
        compare(name, va, 600, [=](Run& go, Random& r) {
            Fight s(r);
            void* self = isState ? static_cast<void*>(s.state) : &s.ring;
            if (words == 0) go(va, self); else if (words == 1) go(va, self, {r.number(0, 1)}); else go(va, self, {r.chance(30) ? s.ring.slots[r.below(60)].heading : r.number(-3.1f, 3.1f), 0.5f});
            return s.showRing(); });
    };
    plain("turnTo", 0x9E5E90, 2, false); plain("scoreGuns", 0x9E7FC0, 0, false); plain("scoreDistance", 0x9E6E80, 0, false); plain("scoreThreats", 0x9E9190, 1, false); plain("scoreCourse", 0x9E74D0, 1, false); plain("chooseHeading", 0x9E76D0, 1, false);
    plain("limitThrottle", 0x9E6A90, 0, false); plain("updateRing", 0x9F3090, 1, false); plain("resetRing", 0x9F30F0, 0, false); plain("enterGunFight", 0x9F3220, 0, true); plain("leaveGunFight", 0x9E6480, 0, true);
    compare("stepGunFight", 0x9F3240, 1500, [](Run& go, Random& r) {
        Fight s(r); reinterpret_cast<GunFightState*>(s.state)->untilLanding = r.number(-0.5f, 1); if (s.target && r.chance(5)) s.target->dead = 1;
        auto* f = fresh<Formation>(); f->count = r.below(5); test::setGroup(s.ship, f);
        for (s32 i = 0; i < f->count; ++i) { Ship* u = r.chance(20) ? s.ship : s.newShip(0, 900); x32::m32(addressOf(f) + 0x18 + 0x34 * static_cast<u32>(i)) = addressOf(static_cast<Unit*>(u)); }
        go(0x9F3240, s.state, {r.number(0, 1)}); return s.showRing(); });
    for (u32 va : {0x9E5E00u, 0x9E5E30u, 0x9E6120u}) compare(va == 0x9E5E00 ? "targetBase" : va == 0x9E5E30 ? "isShipTarget" : "goalOf", va, 200, [va](Run& go, Random& r) {
        Fight s(r); if (va != 0x9E6120) { go(va, &s.ring); return va == 0x9E5E30 ? yes(go) : s.name(go.result); } auto* out = fresh<Vec3>(); go(va, &s.ring, {out}); return s.numbersOf(out, 3); });
    compare("isNear", 0x9E6170, 600, [](Run& go, Random& r) { Fight s(r); Unit* u = s.newShip(1, 900); s.arm(u); if (r.chance(10)) u->dying = 1; go(0x9E6170, s.threat(r.chance(90) ? u : nullptr), {r.number(-900, 900), 3.0f, r.number(-900, 900), r.number(0, 300)}); return yes(go); });
    compare("update", 0x9E6240, 600, [](Run& go, Random& r) { Fight s(r); Unit* u = s.newShip(1, 900); s.arm(u); if (r.chance(10)) u->removed = 1; Threat* t = s.threat(u); go(0x9E6240, t, {r.number(0, 1), r.number(-900, 900), 3.0f, r.number(-900, 900), &s.ring.enemyFire}); return s.numbersOf(&t->untilUpdate, 7) + s.showRing(); });
    compare("scoreBroadside", 0x9E6400, 600, [](Run& go, Random& r) { Fight s(r); go(0x9E6400, &s.ring.slots[4], {r.number(-3, 6)}); return s.numbersOf(&s.ring.slots[4].damage, 10); });
    compare("scoreAim", 0x9E6870, 600, [](Run& go, Random& r) { Fight s(r); auto* a = fresh<float>(4); a[0] = r.number(0, 3.14f); a[1] = r.number(0.01f, 0.5f); a[2] = r.number(0, 6); a[3] = r.number(0, 3); RingSlot& t = s.ring.slots[r.below(60)]; go(0x9E6870, &t, {a}); return s.numbersOf(&t.damage, 10); });
    compare("roomAhead", 0x9E6640, 1500, [](Run& go, Random& r) { Fight s(r); RingSlot& t = s.ring.slots[r.below(60)]; go(0x9E6640, &t, {r.number(0, 1), r.number(0, 6), r.below(2), r.below(2), r.number(50, 200)}); return floating(go) + s.numbersOf(&t.damage, 10) + say(" %d", t.isBlocked) + s.numbersOf(&t.room, 2); });
    compare("wayHeading", 0x9E46F0, 800, [](Run& go, Random& r) {
        Fight s(r); Navigation& n = s.brain->navigation; auto* p = fresh<Point>(); *p = {r.number(-99, 99), r.number(-99, 99)}; auto* sides = fresh<u8>(2); sides[0] = sides[1] = 7; setRef(n.shellPlan, &n.shellPlans[r.below(2)]); n.shellPlan->state = r.below(2);
        auto* a = fresh<PathNodeShell>(3); setRef(n.shellPlan->first, a); if (r.chance(80)) setRef(a[0].next, a + 1); if (r.chance(80)) setRef(a[1].next, a + 2); a[1].side = static_cast<s8>(r.below(3) - 1); a[0].side = static_cast<s8>(r.below(3) - 1);
        if (r.chance(90)) setRef(n.ship, s.ship); if (Director* d = directorOf(s.ship)) { auto* t = reinterpret_cast<Target*>(reinterpret_cast<u8*>(d) + 0x20); t->isPlace = r.chance(70); t->place = r.chance(10) ? s.ship->place : *s.place(900); }
        go(0x9E46F0, &n, {p, sides, sides + 1}); return floating(go) + say(" %d %d", sides[0], sides[1]); });
}
const test::Group kTests[] = {{"rings", rings}};
}  // namespace
