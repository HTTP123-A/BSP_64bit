// ciws_rules_test.cpp - own/weapons/aa/ciws_rules.h and ciws_state.h in a small world: a ship with mounts, planes on their runs, missiles. No game.
//   ciws_rules_test            the checks (built and run by ciws_rules.py, there also once per planted fault: each must fail)
//   ciws_rules_test battle     the balance: the rule of L20.13f (nearest arrival, no burst, no magazine, fires after planes that leave, 3.5 rad/s) against this one
//   ciws_rules_test cost       nanoseconds per mount and step with 20 planes and 8 missiles in the air
// step() below does what gunners.h ciwsStep does with the rules; the game's part of it (sectors, lead, trigger) is held by linux/crews.sh ciws.
#include "../../own/weapons/aa/ciws_state.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <vector>

namespace { long g_allocated = 0; }
void* operator new(size_t n) { ++g_allocated; if (void* p = std::malloc(n)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, size_t) noexcept { std::free(p); }

namespace {
using namespace aafire;
using namespace aafire::ciws;
constexpr float kPi = 3.14159265f, kReach = 976.0f, kShotSpeed = 1100.0f, kRoundsPerSecond = 66.7f;   // bullet 175 in the one mode tables, device 675
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) { if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); } }
struct Dice { uint32_t s; float next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return static_cast<float>(s >> 8) / 16777216.0f; } float in(float a, float b) { return a + (b - a) * next(); } };
float bearing(const V3& v) { return std::atan2(v.x, v.z); }
float wrap(float a) { while (a > kPi) a -= 2 * kPi; while (a < -kPi) a += 2 * kPi; return a; }

enum class Job { torpedo, dive, circle, passes, missile, boat };
struct Thing {
    uint64_t key; Job job; V3 at, v; float hp = 150; bool dead = false, atUs = false, released = false, gone = false; float phase = 0;
    bool isMissile() const { return job == Job::missile; }
};
struct Gun {                                                                  // a mount: middle and half width of its free sector
    float middle = 0, half = kPi, yaw = 0, rest = 0, speed = 2.0f; bool old = false; const char* bullet = "CIWS";
    Mount m; uint64_t oldKey = 0; float oldSince = 0; double load = 0; int spent = 0;
    long fired = 0, wasted = 0; int changes = 0; uint64_t was = 0; bool resting = false;
};
bool bears(const Gun& g, const V3& gap) { return std::fabs(wrap(bearing(gap) - g.middle)) <= g.half; }
// the rule of L20.13f (gunners.h ciwsStep of 24.12, aa_rules.h ciwsPick): kept here only to measure against
int oldChoice(Gun& g, const std::vector<Thing>& all, float now, bool& settled) {
    int best = -1; bool bestMissile = false; float bestTime = 0;
    for (size_t i = 0; i < all.size(); ++i) {
        const Thing& t = all[i];
        if (t.dead || t.gone || !(length(t.at) < kReach)) continue;
        const float when = timeToArrive(t.at, t.v);
        if (best >= 0 && (t.isMissile() != bestMissile ? !t.isMissile() : when >= bestTime)) continue;
        best = static_cast<int>(i); bestMissile = t.isMissile(); bestTime = when;
    }
    if (best >= 0 && all[best].key != g.oldKey) { g.oldKey = all[best].key; g.oldSince = now; }
    settled = best >= 0 && now - g.oldSince >= 0.3f;
    return best;
}
struct World {
    std::vector<Thing> all; std::vector<Gun> guns; float now = 100; Dice dice{77}; float skill = 1.0f, reload = 120.0f; int hitsTaken = 0, downed = 0, downedBefore = 0;
    const Rules rules;
    void add(Thing t) { t.key = all.size() + 1; all.push_back(t); }
    void start(Gun g) { g.m.last = -1; ciws::start(g.m, weaponOf(g.bullet), now); g.yaw = g.rest; guns.push_back(g); }
    void shoot(Gun& g, Thing& t, float dt, float distance) {
        g.load += kRoundsPerSecond * dt;
        const int n = static_cast<int>(g.load); g.load -= n; g.fired += n; g.spent += n;
        if (dot(t.at, t.v) > 0.3f * length(t.at) * length(t.v)) g.wasted += n;
        const float spread = 0.006981f * distance, chance = skill * (t.isMissile() ? 0.0f : 18.0f / (kPi * spread * spread + 18.0f));   // 18 m2 of plane in the cone
        for (int i = 0; i < n && !t.dead; ++i) if (dice.next() < chance && (t.hp -= 60) <= 0) { t.dead = true; ++downed; downedBefore += !t.released; }
    }
    void step(Gun& g, size_t self, float dt) {
        const Weapon w = weaponOf(g.bullet);
        int at = -1; bool fire = false; float wanted = g.yaw, distance = 0; bool turnIt = false;
        if (g.old) {
            bool settled = false;
            at = oldChoice(g, all, now, settled);
            if (at >= 0) { const V3 p = meeting(all[at].at, all[at].v, kShotSpeed); wanted = bearing(p); distance = length(p); turnIt = bears(g, p); fire = settled && turnIt && std::fabs(wrap(wanted - g.yaw)) < 0.0524f; }
        } else {
            tick(g.m, w, rules, reload, now, g.spent); g.spent = 0;
            Track k;
            const auto looks = [&](uint64_t only, Track* tracks, int* from, int most) {
                int n = 0;
                for (size_t i = 0; i < all.size() && n < most; ++i) {
                    const Thing& t = all[i];
                    if (t.dead || t.gone || (only != 0 && t.key != only) || !bears(g, t.at) || length(t.at) >= kReach * rules.track) continue;
                    Track& c = tracks[n]; c = {}; c.key = t.key; c.missile = t.isMissile(); c.boat = t.job == Job::boat; c.atUs = t.atUs; c.gap = t.at; c.velocity = t.v;
                    c.turn = std::fabs(wrap(bearing(t.at) - g.yaw)) / g.speed;
                    for (size_t s = 0; s < guns.size() && only == 0; ++s) c.shared = c.shared || (s != self && guns[s].m.target == t.key);
                    from[n++] = static_cast<int>(i);
                }
                return n;
            };
            if (g.m.target != 0 && !isLookDue(g.m, now) && looks(g.m.target, &k, &at, 1) == 0) loseTarget(g.m, now);
            if (at < 0 && isLookDue(g.m, now)) {
                Track tracks[160]; int from[160]; const int n = looks(0, tracks, from, 160), i = choose(g.m, tracks, n, rules, w, kReach, now, [](int) { return true; });
                if (i >= 0) { k = tracks[i]; at = from[i]; }
            }
            if (at >= 0) {
                const V3 v = k.missile ? speedOf(g.m, k.gap, {k.velocity.x * 0.5f, 0, k.velocity.z * 0.5f}, now) : k.velocity;
                const V3 p = meeting(k.gap, v, kShotSpeed);
                wanted = bearing(p); distance = length(p); turnIt = bears(g, p);
                fire = fires(g.m, rules, 0.3f, now, turnIt && std::fabs(wrap(wanted - g.yaw)) < 0.0524f && !(!k.missile && fliesAway(k)) && distance < kReach);
            } else if (rests(g.m, rules, now)) { wanted = g.rest; turnIt = true; }
            g.resting = at < 0;
            if (g.m.target != g.was) { g.changes += g.m.target != 0; g.was = g.m.target; }
        }
        if (turnIt) { const float gap = wrap(wanted - g.yaw), most = g.speed * dt; g.yaw = wrap(g.yaw + (gap > most ? most : gap < -most ? -most : gap)); }
        if (fire) shoot(g, all[at], dt, distance);
    }
    void move(Thing& t, float dt) {
        if (t.job == Job::circle) { const float a = 0.12f * dt, c = std::cos(a), s = std::sin(a); t.v = {t.v.x * c + t.v.z * s, t.v.y, t.v.z * c - t.v.x * s}; }
        t.at = {t.at.x + t.v.x * dt, t.at.y + t.v.y * dt, t.at.z + t.v.z * dt};
        const float d = length(t.at);
        if (t.released || t.dead) return;
        if (t.job == Job::torpedo && d < 700) { t.released = true; hitsTaken += dice.next() < 0.35f; const float turn = t.phase; t.v = {t.v.x * std::cos(turn) + t.v.z * std::sin(turn), 3, t.v.z * std::cos(turn) - t.v.x * std::sin(turn)}; }
        if (t.job == Job::dive && t.at.y < 350) { t.released = true; hitsTaken += dice.next() < 0.30f; t.v = {t.v.x * 1.6f, 4, t.v.z * 1.6f}; }
        if (t.job == Job::missile && d < 20) { t.gone = true; ++hitsTaken; }
    }
    void run(float seconds, float dt) {
        for (const float end = now + seconds; now < end;) {
            for (Thing& t : all) if (!t.gone) move(t, dt);
            now += dt;
            for (size_t i = 0; i < guns.size(); ++i) step(guns[i], i, dt);
        }
    }
};
Thing attacker(Job j, float angle, float d, float height, float speed, float phase = 2.2f) {
    Thing t{}; t.job = j; t.at = {d * std::sin(angle), height, d * std::cos(angle)}; t.phase = phase;
    const float l = length(t.at); t.v = {-t.at.x / l * speed, j == Job::dive || j == Job::missile ? -t.at.y / l * speed : 0, -t.at.z / l * speed};
    t.atUs = j == Job::missile;
    return t;
}
Track track(uint64_t key, V3 gap, V3 v, bool missile = false, bool atUs = false) { Track t; t.key = key; t.gap = gap; t.velocity = v; t.missile = missile; t.atUs = atUs; return t; }
int first(std::vector<Track> t, const Weapon& w = weaponOf("CIWS")) {
    Mount m; start(m, w, 1);
    const int i = choose(m, t.data(), static_cast<int>(t.size()), Rules{}, w, kReach, 1, [](int) { return true; });
    return i < 0 ? 0 : static_cast<int>(t[i].key);
}

void order() {
    const Track missile = track(1, {0, 20, 2500}, {0, 0, -250}, true, true), missileElse = track(2, {-600, 20, 600}, {200, 0, -20}, true);
    const Track torpedo = track(3, {0, 40, 1200}, {0, 0, -90}), dive = track(4, {200, 700, 600}, {-25, -90, -80}), passes = track(5, {600, 200, 200}, {0, 0, -100});
    const Track leaves = track(6, {0, 40, 300}, {0, 0, 100}), farAttack = track(7, {0, 60, 2700}, {0, 0, -90});
    expect(first({passes, dive, missile}) == 1, "order: the missile at this ship first, far as it is", first({passes, dive, missile}));
    expect(first({torpedo, passes, dive}) == 4, "order: of two attacking planes the one sooner there", first({torpedo, passes, dive}));
    const Track slowNear = track(12, {0, 40, 800}, {0, 0, -60}), fastFar = track(13, {0, 60, 1100}, {0, 0, -140});
    expect(first({slowNear, fastFar}) == 13, "order: by the time to the ship, not by the distance", first({slowNear, fastFar}));
    expect(first({passes, torpedo}) == 3, "order: a plane on its attack run before one that is nearer and only passes", first({passes, torpedo}));
    expect(first({missileElse, torpedo}) == 3, "order: a missile for another ship after an attack on this one", first({missileElse, torpedo}));
    expect(first({farAttack, passes}) == 5, "order: what is in reach before an attacker half a minute away", first({farAttack, passes}));
    expect(first({farAttack}) == 7, "order: with nothing else it watches the far attacker", first({farAttack}));
    expect(first({leaves}) == 0, "order: what flies away is no target", first({leaves}));
    expect(first({track(8, {0, 20, 1000}, {0, 0, -250}, true)}) == 8, "order: an unaimed missile that comes close");
    expect(first({track(9, {0, 100, 3200}, {0, 0, -250}, true, true)}) == 0, "order: beyond its radar");
    Track boat = track(10, {0, 0, 700}, {0, 0, -15}); boat.boat = true;
    expect(first({boat}) == 0, "boats: a Phalanx has no surface mode"); expect(first({boat}, weaponOf("CIWS 30mm")) == 10, "boats: the 30 mm has");
    expect(first({boat, leaves, passes}, weaponOf("CIWS 30mm")) == 5, "boats: planes first");
    expect(weaponOf("CIWS").magazine == 1550 && weaponOf("CIWS 30mm").magazine == 2000, "magazines");
    Track a = missile, b = missile; b.key = 11; b.gap.z += 200; a.shared = true;
    expect(first({a, b}) == 11, "two mounts, two missiles: not both on one", first({a, b})); expect(first({a}) == 1, "two mounts, one missile: both on it");
    // the line of fire: the best one is behind a friend, the next one is taken
    Mount m; start(m, weaponOf("CIWS"), 1); const Track two[] = {dive, torpedo};
    expect(choose(m, two, 2, Rules{}, weaponOf("CIWS"), kReach, 1, [](int i) { return i != 0; }) == 1, "the line of fire is not free: the next");
    m = Mount{}; start(m, weaponOf("CIWS"), 1); m.target = dive.key; m.burstFrom = 1;
    expect(choose(m, two, 2, Rules{}, weaponOf("CIWS"), kReach, 1.2f, [](int i) { return i != 0; }) == 1, "a friend flies into the line: the burst ends");
}
void sides() {                                                                // fore and aft mount, 200 degrees each
    World w; Gun fore, aft; fore.half = aft.half = 100 * kPi / 180; aft.middle = aft.rest = kPi; w.start(fore); w.start(aft);
    w.add(attacker(Job::missile, 0.1f, 2600, 20, 250)); w.add(attacker(Job::missile, 3.0f, 2600, 20, 250));
    w.run(3, 1 / 60.0f);
    expect(std::fabs(wrap(w.guns[0].yaw - 0.1f)) < 0.05f && std::fabs(wrap(w.guns[1].yaw - 3.0f)) < 0.05f, "each mount takes the side it can see", w.guns[0].yaw, w.guns[1].yaw);
    w.run(20, 1 / 60.0f);
    expect(std::fabs(wrap(w.guns[0].yaw)) < 0.01f && std::fabs(wrap(w.guns[1].yaw - kPi)) < 0.01f, "without a target: at rest", w.guns[0].yaw, w.guns[1].yaw);
    const float stands = w.guns[0].yaw; w.run(5, 1 / 60.0f); expect(w.guns[0].yaw == stands, "and it stands still");
}
void leavers() {                                                              // eight planes fly away over the ship: not a round
    World w; w.start({}); for (int i = 0; i < 8; ++i) { Thing t = attacker(Job::passes, i * 0.7f, 150, 100, 100); t.v = {-t.v.x, 0, -t.v.z}; w.add(t); }
    w.run(15, 1 / 60.0f); expect(w.guns[0].fired == 0, "not a round at planes that fly away", w.guns[0].fired);
}
struct Tale { double rounds, downed, hits, changes, wasted, before; };   // before: downed before they dropped
Tale raid(uint32_t seed, float dt, bool uneven = false, bool old = false, int mounts = 1, float skill = 0.1f, int planes = 16, float reload = 120) {
    World w; w.dice.s = seed * 2654435761u | 1; w.skill = skill; w.reload = reload;
    for (int i = 0; i < mounts; ++i) { Gun g; g.old = old; g.speed = old ? 3.5f : 1.745f;   // 200 and 100 degrees a second (ciws_layer.py)
        if (mounts > 1) { g.middle = g.rest = i * 2 * kPi / mounts; g.half = 1.9f; } w.start(g); }
    for (int i = 0; i < planes; ++i) {
        const float a = w.dice.in(-kPi, kPi), wave = static_cast<float>(i / 4) * 22.0f;
        if (i % 4 == 3) { Thing t = attacker(Job::circle, a, w.dice.in(700, 1500), 400, 100); t.v = {t.v.z, 0, -t.v.x}; w.add(t); }
        else if (i % 4 == 2) w.add(attacker(Job::dive, a, 1500 + wave * 120, 1500 + wave * 95, 130));
        else w.add(attacker(Job::torpedo, a, w.dice.in(2000, 2600) + wave * 90, 40, 90, w.dice.next() < 0.5f ? 2.2f : 0.4f));
    }
    if (uneven) for (const float end = w.now + 120; w.now < end;) w.run(0.0001f, w.dice.in(0.004f, 0.07f)); else w.run(120, dt);
    Tale t{0, static_cast<double>(w.downed), static_cast<double>(w.hitsTaken), 0, 0, static_cast<double>(w.downedBefore)};
    for (const Gun& g : w.guns) { t.rounds += g.fired; t.changes += g.changes; t.wasted += g.wasted; }
    return t;
}
Tale mean(int battles, float dt, bool uneven, bool old, int mounts, float skill, int planes = 16, float reload = 120) {
    Tale s{};
    for (int i = 1; i <= battles; ++i) { const Tale t = raid(static_cast<uint32_t>(i), dt, uneven, old, mounts, skill, planes, reload); s.rounds += t.rounds; s.downed += t.downed; s.hits += t.hits; s.changes += t.changes; s.wasted += t.wasted; s.before += t.before; }
    for (double* v : {&s.rounds, &s.downed, &s.hits, &s.changes, &s.wasted, &s.before}) *v /= battles;
    return s;
}
void steps() {                                                                // 20, 60, 144 pictures a second and uneven ones: the same battle
    const Tale base = mean(150, 1 / 60.0f, false, false, 1, 0.1f);
    for (const float dt : {1 / 20.0f, 1 / 144.0f, 0.0f}) {
        const Tale t = mean(150, dt, dt == 0, false, 1, 0.1f);
        expect(std::fabs(t.rounds / base.rounds - 1) < 0.08 && std::fabs(t.downed / base.downed - 1) < 0.08, "the length of a step changes nothing", t.rounds / base.rounds, t.downed / base.downed);
    }
    expect(base.changes < 40, "it does not swing between its targets", base.changes);
}
void burstsAndMagazine() {
    const Weapon w = weaponOf("CIWS"); const Rules r; Mount m; start(m, w, 0);
    Track t = track(1, {0, 0, 500}, {60, 0, 0});
    float now = 0, on = 0, longest = 0, run = 0, emptyAt = -1, fullAt = -1; double load = 0;
    for (int i = 0; i < 60 * 200; ++i) {
        now += 1 / 60.0f;
        const int spent = static_cast<int>(load); load -= spent;
        tick(m, w, r, 120, now, spent);
        if (isLookDue(m, now)) choose(m, &t, 1, r, w, kReach, now, [](int) { return true; });
        const bool f = fires(m, r, 0.3f, now, true);
        if (f) { load += kRoundsPerSecond / 60; on += 1 / 60.0f; run += 1 / 60.0f; if (run > longest) longest = run; } else run = 0;
        if (emptyAt < 0 && m.reloading) emptyAt = now;
        if (emptyAt > 0 && fullAt < 0 && !m.reloading) { fullAt = now; break; }
    }
    expect(longest > 1.3f && longest < 1.7f, "bursts of a second and a half", longest);
    expect(on > 22 && on < 25, "1,550 rounds = 23 seconds of fire", on); expect(emptyAt > 25 && emptyAt < 32, "then it is empty", emptyAt);
    expect(std::fabs(fullAt - emptyAt - 120) < 0.5f, "and loads for ciws_reload seconds", fullAt - emptyAt);
    start(m, w, 0); m.rounds = 400; m.lastTarget = 0; for (float s = 0; s < 60; s += 0.05f) tick(m, w, r, 120, s, 0);
    expect(m.rounds > 1000 && m.rounds < 1100, "in a lull the crew fills it up", m.rounds);
    start(m, w, 0); m.target = 1; m.since = 0; const Track gone[] = {track(2, {0, 0, 600}, {0, 0, -90})};
    loseTarget(m, 5); expect(isLookDue(m, 5) && choose(m, gone, 1, r, w, kReach, 5, [](int) { return true; }) == 0, "shot down: the next one at once");
    start(m, w, 500); m.rounds = 3; tick(m, w, r, 120, 2, 0); expect(m.rounds == 1550, "another mission: a full magazine", m.rounds);
}
void leads() {                                                                // a missile of 320 m/s whose list entry says 250
    Mount m; start(m, weaponOf("CIWS"), 0); V3 v{};
    for (int i = 0; i < 40; ++i) v = speedOf(m, {i * 0.05f * 100, 30.0f - i * 0.05f * 5, 900 - i * 0.05f * 304}, {0, 0, -250}, 1 + i * 0.05f);
    const V3 p = meeting({0, 30, 900}, v, kShotSpeed); const float t = length(p) / kShotSpeed;
    expect(std::fabs(length(v) - 320) < 2, "the speed of a missile is measured", length(v)); expect(std::fabs(p.z - (900 - 304 * t)) < 3 && std::fabs(p.x - 100 * t) < 3, "and led", p.z, 900 - 304 * t);
}
void state() {
    const Weapon w = weaponOf("CIWS"); int ship[2], gun[3];
    const auto u = [](const void* p) { return reinterpret_cast<uintptr_t>(p); };
    Slot* const a = claim(u(&gun[0]), u(&ship[0]), w, 10); Slot* const b = claim(u(&gun[1]), u(&ship[0]), w, 10); claim(u(&gun[2]), u(&ship[1]), w, 10);
    expect(a && b && a != b && claim(u(&gun[0]), u(&ship[0]), w, 11) == a, "one place per mount");
    for (int i = 0; i < 50; ++i) spend(&gun[0]);
    for (Slot* s : {a, b}) { tick(s->mount, w, Rules{}, 120, 10, s->spent.exchange(0)); publish(*s, 11); }
    expect(readyOf(&ship[0], 11).mounts == 2 && readyOf(&ship[0], 11).rounds == 3050, "the HUD's rounds of a ship", readyOf(&ship[0], 11).rounds, 3050);
    b->mount.target = 9; publish(*b, 11); uint64_t keys[4]; expect(targetsOfSisters(u(&ship[0]), u(&gun[0]), 11, keys, 4) == 1 && keys[0] == 9, "a sister's target"); expect(targetsOfSisters(u(&ship[0]), u(&gun[1]), 11, keys, 4) == 0, "not its own");
    a->mount.rounds = 0; a->mount.reloading = true; publish(*a, 11); expect(!readyOf(&ship[0], 11).reloading && readyOf(&ship[0], 11).rounds == 1550, "one empty, one not");
    expect(claim(u(&gun[0]), u(&ship[1]), w, 12)->mount.rounds == 1550, "a new gun at an old address: full"); expect(readyOf(&ship[0], 40).mounts == 0, "a ship that is gone has none");
    static char many[600]; int got = 0; for (char& c : many) got += claim(u(&c), u(&ship[1]), w, 200) != nullptr; expect(got > 460 && got <= 512, "512 mounts, then none, no crash", got);
    got = 0; for (int i = 0; i < 400; ++i) got += claim(u(&many[i]) + 100000, u(&ship[1]), w, 300) != nullptr; expect(got == 400, "a minute later their places are free", got);
}
void noAllocation() {
    World w; w.start({}); for (int i = 0; i < 20; ++i) w.add(attacker(i % 2 ? Job::torpedo : Job::dive, i * 0.3f, 1500 + i * 60, 400, 90)); for (int i = 0; i < 8; ++i) w.add(attacker(Job::missile, i * 0.8f, 2400, 20, 1));
    const long before = g_allocated; w.run(5, 1 / 60.0f); expect(g_allocated == before, "nothing is allocated", static_cast<double>(g_allocated - before));
}
void battle(float reload) {
    std::printf("ciws_reload %.0f s. ", reload);
    std::printf("120 s, 16 planes (8 torpedo, 4 dive, 4 circling) in four waves on one ship; means of 200 battles. Hit chance per round x skill; plane 150 HP, 60 per hit\n");
    std::printf("%-18s %-4s %7s %8s %13s %8s %18s\n", "", "rule", "rounds", "downed", "before drop", "hits", "at planes leaving");
    for (const int mounts : {1, 2, 4}) for (const float skill : {1.0f, 0.3f, 0.1f, 0.03f}) {
        const Tale a = mean(200, 1 / 30.0f, false, true, mounts, skill), b = mean(200, 1 / 30.0f, false, false, mounts, skill, 16, reload);
        char name[40]; std::snprintf(name, sizeof name, "%d mount(s), x%.2f", mounts, skill);
        std::printf("%-18s old  %7.0f %8.2f %13.2f %8.2f %18.0f\n%-18s new  %7.0f %8.2f %13.2f %8.2f %18.0f   downed %+.0f %%, before the drop %+.0f %%, hits %+.2f\n", name, a.rounds, a.downed, a.before, a.hits, a.wasted, "", b.rounds, b.downed, b.before, b.hits, b.wasted,
                    100 * (b.downed / a.downed - 1), 100 * (b.before / a.before - 1), b.hits - a.hits);
    }
}
void cost() {                                                                 // the world's own time (no mount) is taken off
    const auto measure = [](int mounts, bool old) {
        World w; w.skill = 0; for (int i = 0; i < mounts; ++i) { Gun g; g.old = old; w.start(g); }
        for (int i = 0; i < 20; ++i) { Thing t = attacker(Job::circle, i * 0.31f, 900, 400, 60); t.v = {t.v.z, 0, -t.v.x}; w.add(t); }
        for (int i = 0; i < 8; ++i) w.add(attacker(Job::missile, i * 0.8f, 2400, 20, 1));
        double least = 1e18;
        for (int k = 0; k < 7; ++k) { const auto from = std::chrono::steady_clock::now(); w.run(100, 1 / 60.0f); least = std::fmin(least, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / 6000); }
        return least;
    };
    for (const int mounts : {1, 5, 20}) std::printf("%2d mount(s): %.0f ns per mount and step (20 planes, 8 missiles, 60 steps a second)\n", mounts, (measure(mounts, false) - measure(0, false)) / mounts);
    std::printf("things looked at per mount and second: %d (5 looks at 28, its own target each step); the rule of L20.13f: %d, each with its lead\n", 5 * 28 + 60, 60 * 28);
}
}  // namespace
int main(int n, char** a) {
    if (n > 1 && a[1][0] == 'b') { battle(n > 2 ? static_cast<float>(std::atof(a[2])) : Settings{}.ciwsReload); return 0; }
    if (n > 1 && a[1][0] == 'c') { cost(); return 0; }
    order(); sides(); leavers(); steps(); burstsAndMagazine(); leads(); state(); noAllocation();
    std::printf("ciws_rules: %s\n", failures ? "FAILED" : "all checks passed");
    return failures != 0;
}
