// ship_test.cpp - the captain of the computer's ships (path_nodes, ship_steering, ship_neighbours) against the exe
#include "stage.h"
#include "../../own/ai/ship_navigation.h"
#include "../../own/ai/neighbour.h"
#include "../../own/scene/map_edge.h"
using namespace stage;

namespace {
constexpr int kRounds = 400;
u32 argument(Cpu& c, int i) { return x32::m32(c.esp + 4 * i); }
float real(Cpu& c, int i) { return x32::mf(c.esp + 4 * i); }
void leave(Cpu& c, int words, u32 eax = 0) { c.eax = eax; c.esp += 4 + 4 * words; }
std::string floating(const Run& go) { return " = " + number(static_cast<float>(go.number)); }
std::string yes(const Run& go) { return say(" = %d", (go.result & 0xFF) != 0); }
std::string point(const Point& p) { return "(" + number(p.x) + " " + number(p.y) + ")"; }

struct Sea : Stage {
    std::vector<PathNodeShell*> nodes;
    explicit Sea(Random& r) : Stage((prepare(), r)) { map::edgeOf(game) = {-8000, 0, 8000, 9000, 0, -7000}; }
    static void prepare() {
        moreStubs = {
            {0x417610, [](Cpu& c) { leave(c, 1, c.ecx + 16 * argument(c, 1)); }},
            {0x423190, [](Cpu& c) { written += now->name(c.ecx) + say(" scale %X\n", argument(c, 1) - c.ecx); leave(c, 1); }},
            {0x423520, [](Cpu& c) { auto* out = reinterpret_cast<Point*>(static_cast<uintptr_t>(argument(c, 1))); *out = {100.0f * static_cast<s32>(argument(c, 2)), real(c, 3)}; leave(c, 3, argument(c, 1)); }},
            {0x778890, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F14) & 1); }},
            {0x9D66B0, [](Cpu& c) { std::memset(reinterpret_cast<void*>(static_cast<uintptr_t>(c.ecx)), 0, 0x40); written += "pass side " + now->name(argument(c, 1)) + say(" %d\n", argument(c, 2)); leave(c, 2, c.ecx); }},
            {0x92D730, [](Cpu& c) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = x32::mf(c.ecx); leave(c, 0); }},
            {0x80E160, [](Cpu& c) { leave(c, 0, c.ecx + 0x1800); }},
            {0x977690, [](Cpu& c) { written += "torpedo! " + now->name(argument(c, 1)) + "\n"; leave(c, 1); }},
            {0x977820, [](Cpu& c) { written += "collision! " + now->name(argument(c, 1)) + "\n"; leave(c, 1); }},
            {0x419FA0, [](Cpu& c) { written += say("depth %d\n", argument(c, 1)); leave(c, 1); }},
            {0x4224C0, [](Cpu& c) { const u32 b = argument(c, 1); written += say("fill %.5g %.5g %.5g %.5g\n", x32::mf(b), x32::mf(b + 4), x32::mf(b + 8), x32::mf(b + 12)); leave(c, 1); }},
            {0x415970, [](Cpu& c) { written += say("arc %g %g %X\n", real(c, 2), real(c, 3), argument(c, 4)); leave(c, 4, static_cast<u32>(real(c, 2)) % 3); }},
        };
    }
    ~Sea() { moreStubs.clear(); }
    Ship* ship() {
        auto* s = static_cast<Ship*>(unit(6, random.below(2)));
        auto* controller = fresh<float>(4);
        *controller = random.chance(30) ? random.number(-0.6f, 0.6f) : random.number(-12, 20);
        s->controller.address = addressOf(controller);
        s->type->turnAngle = random.number(0.1f, 1.5f);
        x32::m32(addressOf(s) + 0x1F14) = random.next();
        reinterpret_cast<u8*>(s)[0x1800 + 0x240] = static_cast<u8>(random.below(2));
        return s;
    }
    Point spot(float reach) { return {random.number(-reach, reach), random.number(-reach, reach)}; }
    PathNodeShell* node(const Point& at) {
        static const x32::Fn gone = [](Cpu& c) { written += "delete " + now->name(c.ecx) + "\n"; x32::m32(c.ecx + 0x15) = 1; leave(c, 1); };
        static constexpr u32 kCode = 0x0FF13000;
        auto* table = fresh<u32>();
        *table = kCode;
        ori_put(kCode, gone);
        auto* n = fresh<PathNodeShell>();
        n->table = addressOf(table);
        n->place = at;
        n->corner = static_cast<s16>(random.below(5) - 1);
        n->side = static_cast<s8>(random.below(3) - 1);
        if (random.chance(80)) n->zone.address = 0x0E000000;
        n->costBehind = random.number(0, 900); n->nextPenalty = random.number(0, 90); n->otherPenalty = random.number(0, 90);
        n->isNextDone = random.chance(70); n->isOtherDone = random.chance(70);
        nodes.push_back(n);
        names.push_back({addressOf(n), say("n%d", static_cast<int>(nodes.size()))});
        return n;
    }
    void link(PathNodeShell* a, PathNodeShell* b, bool isOther) {
        (isOther ? a->other : a->next).address = addressOf(b);
        (isOther ? b->beforeOther : b->before).address = addressOf(a);
        (isOther ? a->otherLength : a->nextLength) = std::hypot(a->place.x - b->place.x, a->place.y - b->place.y);
    }
    PathNodeShell* tree(int depth, Point at, int forks) {                         // a way to the east with forks, sometimes two points on one place
        PathNodeShell* n = node(at);
        if (depth <= 0) return n;
        const Point ahead = random.chance(15) ? at : Point{at.x + random.number(1, 400), at.y + random.number(-60, 60)};
        const bool other = random.chance(forks), next = !other || random.chance(80);
        if (next) link(n, tree(depth - 1, ahead, forks), false);
        if (other) link(n, tree(depth - 1, {ahead.x, ahead.y + 200}, forks), true);
        return n;
    }
    std::string show() const {
        std::string t = written;
        for (const PathNodeShell* n : nodes) {
            if (n->unknown15[0]) continue;                                   // deleted
            t += name(addressOf(n)) + say(" %d %X %d ", n->choice, n->cornerRecord.address, n->side) + point(n->place) + " > " + name(n->next.address) + "/" + name(n->other.address) + " < " + name(n->before.address) + "/" +
                 name(n->beforeOther.address) + say(" %d%d ", n->isNextDone, n->isOtherDone) + number(n->nextLength) + " " + number(n->otherLength) + " " + number(n->nextPenalty) + " " + number(n->otherPenalty) + say(" %d\n", n->wasMoved);
        }
        return t;
    }
    Navigation* navigation() {
        auto* n = fresh<Navigation>();
        n->place = spot(3000);
        steeringOf(n).mode = random.below(5); steeringOf(n).goal = spot(60); steeringOf(n).plannedGoal = spot(90); steeringOf(n).throttleMode = 7; steeringOf(n).throttle = 0.5f;
        n->gear = random.below(4);
        for (PathPlanShell& p : n->shellPlans) { if (random.chance(50)) setRef(p.first, node(spot(9))); p.state = 2; p.slack = 5; p.best = 3; }
        auto* reached = fresh<PathPlanShell>(); reached->goal = spot(60); setRef(n->shellPlan, reached);
        n->isAtGoal = static_cast<u8>(random.below(2)); n->isAtNode = static_cast<u8>(random.below(2)); n->isReplanning = 1; n->untilGoalLook = 4; n->unknown360 = 5; n->reversePause = 6;
        n->avoidsTorpedoes = random.chance(70);
        setRef(n->ship, ship());
        return n;
    }
};
std::string show(const Navigation* n) {
    const Steering& s = steeringOf(n);
    std::string t = written + say("mode %d %d %d ", s.mode, s.throttleMode, s.requestedGear) + number(s.throttle) + " " + number(s.heading) + " " + point(s.goal) + say(" %d ", s.stopsThere) + point(s.plannedGoal) + " " + number(s.plannedLength);
    for (const PathPlanShell& p : n->shellPlans) t += say(" | %d %d %d %g %g %d %d", p.state, p.first.address, p.last.address, p.best, p.slack, p.depth, p.layer);
    return t + say(" | %d%d%d %g %g %g", n->isReplanning, n->isAtGoal, n->isAtNode, n->untilGoalLook, n->unknown360, n->reversePause);
}
std::string bytes(const void* p, size_t count) { std::string t; for (size_t i = 0; i < count; ++i) t += say("%02X", static_cast<const u8*>(p)[i]); return t; }

void paths() {
    for (auto [name, va] : {std::pair{"findCornerRecord", 0x9D58F0u}, {"choose", 0x9D5930u}, {"isComplete", 0x9D5A20u}, {"passesOnNegativeSide", 0x9D5B90u}, {"passesOnPositiveSide", 0x9D5AE0u}, {"keepBestWay", 0x9D9550u}}) compare(name, va, 600, [va](Run& go, Random& r) {
        Sea s(r); go(va, s.tree(r.below(6), {0, 0}, 40)); return s.show() + (va == 0x9D5A20 || va == 0x9D5B90 || va == 0x9D5AE0 ? yes(go) : ""); });
    compare("dropNeedless", 0x9D96A0, 600, [](Run& go, Random& r) { Sea s(r); go(0x9D96A0, s.tree(r.below(7), {0, 0}, 0)); return s.show() + yes(go); });
    compare("constructNode", 0x9D9150, 50, [](Run& go, Random& r) { Sea s(r); auto* n = fresh<PathNodeShell>(); auto* p = fresh<Point>(); *p = s.spot(99); const bool same = go(0x9D9150, n, {p, r.next()}) == addressOf(n); return bytes(n, sizeof *n) + say("%d", same); });
    for (u32 va : {0x9D9230u, 0x9D92E0u}) compare(va == 0x9D9230 ? "linkNext" : "linkOther", va, 300, [va](Run& go, Random& r) { Sea s(r); PathNodeShell* a = s.node(s.spot(5)); go(va, a, {r.chance(10) ? nullptr : s.node(r.chance(50) ? a->place : s.spot(5))}); return s.show(); });
    compare("moveFromCorner", 0x9D9390, 600, [](Run& go, Random& r) {
        Sea s(r); PathNodeShell* n = s.node(s.spot(99)); if (r.chance(70)) s.link(s.node(s.spot(99)), n, false); if (r.chance(20)) s.link(s.node(s.spot(99)), n, true); if (r.chance(70)) s.link(n, s.node(s.spot(99)), false); if (r.chance(20)) s.link(n, s.node(s.spot(99)), true);
        n->wasMoved = r.chance(10); go(0x9D9390, n, {r.number(0, 50), r.number(0, 50)}); return s.show() + yes(go); });
    for (u32 va : {0x9D9D40u, 0x9D9DE0u}) compare(va == 0x9D9D40 ? "clearPlan" : "corridorChanged", va, 200, [va](Run& go, Random& r) {
        Sea s(r); PathPlanShell* p = &s.navigation()->shellPlans[0]; p->state = r.below(3) - 1; p->roomLeft = r.number(0, 60); p->roomRight = r.number(0, 60); if (va == 0x9D9D40) go(va, p); else go(va, p, {r.number(0, 60), r.number(0, 60)});
        return written + say("%g %g %d %d %d %g %d", p->roomLeft, p->roomRight, p->state, p->first.address, p->last.address, p->best, p->depth) + (va == 0x9D9D40 ? "" : yes(go)); });
}
void steering() {
    struct Prices { u8 price[65]; u8 isEmpty; };
    for (u32 va : {0x9D56F0u, 0x9D67F0u}) compare(va == 0x9D56F0 ? "addPrice" : "addUnitPrice", va, 300, [va](Run& go, Random& r) {
        auto* p = fresh<Prices>(2); p->isEmpty = 1; const float a = r.number(-3, 3), b = a + r.number(-0.3f, 3); if (va == 0x9D56F0) go(va, p, {a, b, r.below(9)}); else go(va, p, {a, b}); return bytes(p, 2 * sizeof *p); });
    compare("chooseThrottle", 0x9D6B40, 3000, [](Run& go, Random& r) {
        auto* p = fresh<Prices>(); p->isEmpty = r.chance(10); const s32 dear = 1 + r.below(4); u8 now = 0; for (u8& x : p->price) { if (r.chance(25)) now = static_cast<u8>(r.below(dear + 1)); x = now; }
        auto* t = fresh<float>(); *t = r.number(-1.2f, 1.2f); const float low = r.number(-1, 0.6f); go(0x9D6B40, p, {t, low, low + r.number(-0.1f, 1.4f)}); return say("%.5g", *t); });
    compare("refreshZones", 0x9D7050, 600, [](Run& go, Random& r) {
        Sea s(r); auto* z = fresh<float>(16); reinterpret_cast<u8*>(z)[0] = r.chance(90); z[1] = -r.number(300, 900); z[2] = -r.number(300, 900); z[3] = r.number(300, 900); z[4] = r.number(300, 900); reinterpret_cast<s32*>(z)[5] = r.below(2);
        auto* q = fresh<float>(5); q[0] = r.number(-200, 200); q[1] = r.number(-200, 200); q[2] = r.number(1, 700); q[3] = r.number(1, 700); reinterpret_cast<s32*>(q)[4] = r.below(2); go(0x9D7050, z, {q}); return written + say("%.5g %.5g %.5g %.5g %d", z[1], z[2], z[3], z[4], reinterpret_cast<s32*>(z)[5]); });
    compare("crossesZone", 0x9D57E0, 100, [](Run& go, Random& r) { Sea s(r); auto* z = fresh<u8>(64); z[0] = r.chance(80); go(0x9D57E0, z, {z, r.number(0, 9), 2.0f, 5}); return written + yes(go); });
    compare("setGoal", 0x9DE050, 800, [](Run& go, Random& r) { Sea s(r); Navigation* n = s.navigation(); auto* p = fresh<Point>(); *p = s.spot(90); go(0x9DE050, n, {p, r.below(2), r.below(2)}); return show(n); });
    for (u32 va : {0x9DA590u, 0x9DA610u}) compare(va == 0x9DA590 ? "isStillAtNode" : "isStillAtGoal", va, 400, [va](Run& go, Random& r) { Sea s(r); Navigation* n = s.navigation(); auto* p = fresh<Point>(); *p = s.spot(60); go(va, n, {p}); return show(n) + yes(go); });
    compare("clearWay", 0x9DA4E0, 100, [](Run& go, Random& r) { Sea s(r); Navigation* n = s.navigation(); go(0x9DA4E0, n); return show(n); });
    compare("rudderFor", 0x9DA250, 800, [](Run& go, Random& r) { Sea s(r); go(0x9DA250, s.navigation(), {r.number(-2, 2)}); return floating(go); });
    compare("mayAvoidTorpedoes", 0x9DA1D0, 400, [](Run& go, Random& r) { Sea s(r); Navigation* n = s.navigation(); n->ship->place.y = r.chance(20) ? -30.0f : 0.0f; if (r.chance(20)) x32::m32(n->ship.address + 0x1F00) = 0xE; go(0x9DA1D0, n); return yes(go); });
    for (u32 va : {0x9DA0D0u, 0x9DDBC0u, 0x9DA3B0u}) compare(va == 0x9DA0D0 ? "restoreSteering" : va == 0x9DDBC0 ? "saveSteering" : "setStation", va, 50, [va](Run& go, Random& r) {
        auto* n = fresh<u8>(0x400); auto* from = fresh<u8>(0x1C); for (int i = 0; i < 0x400; ++i) n[i] = static_cast<u8>(i % 97 == 0 ? r.next() & 63 : 7 + i % 50); for (int i = 0; i < 0x1C; ++i) from[i] = static_cast<u8>(i);
        if (va == 0x9DA3B0) go(va, n, {from}); else go(va, n); n[0x1E5] = n[0x1E6] = n[0x1E7] = n[0x215] = n[0x216] = n[0x217] = n[0x3A7] = n[0x3C3] = 0; return bytes(n + 0x1C0, 0x240); });
    compare("turnSpeedShare", 0x9DACD0, 400, [](Run& go, Random& r) { go(0x9DACD0, 0, {r.chance(10) ? 0.0f : r.number(-0.1f, 0.1f), r.number(-15, 15), r.number(-500, 500)}); return floating(go); });
    compare("keepInWorld", 0x9DB6C0, 400, [](Run& go, Random& r) { Sea s(r); auto* p = fresh<Point>(); *p = s.spot(12000); go(0x9DB6C0, 0, {p, r.number(0, 500)}); return point(*p); });
    compare("commandGoal", 0x9DBCC0, 400, [](Run& go, Random& r) {
        Sea s(r); auto* g = fresh<u32>(16); if (r.chance(70)) { Ship* u = s.ship(); u->axes[0][0] = 0.6f; u->axes[0][2] = 0.8f; u->axes[1][1] = 1; u->axes[1][0] = 0.1f; g[5] = addressOf(u); } *reinterpret_cast<Vec3*>(g + 6) = {r.number(-99, 99), r.number(-9, 9), r.number(-99, 99)}; auto* out = fresh<Vec3>(); go(0x9DBCC0, g, {out}); return vec(addressOf(out)) + say(" %d", go.result == addressOf(out)); });
    const auto brain = [](Sea& s, Random& r) { auto* b = fresh<ShipBrain>(); b->navigation = *s.navigation(); setRef(b->ship, s.ship()); b->goal = *s.place(); b->warningInterval = r.number(0, 5); b->warningLeft = r.number(0, 2); return b; };
    for (u32 va : {0x9DBF90u, 0x9E00A0u, 0x9DB820u}) compare(va == 0x9DBF90 ? "setThrottle" : va == 0x9E00A0 ? "holdHeadingAndStop" : "distanceToGoal", va, 400, [=](Run& go, Random& r) {
        Sea s(r); ShipBrain* b = brain(s, r); auto* t = fresh<Ref<ShipBrain>>(2); setRef(t[0], b); setRef(t[1], b); if (va == 0x9DBF90) go(va, t, {r.number(-2, 2)}); else go(va, t); return show(&b->navigation) + (va == 0x9DB820 ? floating(go) : ""); });
    compare("tickWarnings", 0x9DA8D0, 400, [=](Run& go, Random& r) { Sea s(r); auto* big = fresh<u8>(0x1000); auto* b = reinterpret_cast<ShipBrain*>(big); setRef(b->ship, s.ship()); b->warningInterval = r.number(0, 5); b->warningLeft = r.number(0, 2); big[0x3F1] = r.chance(50); big[0x3F2] = r.chance(50); go(0x9DA8D0, b, {r.number(0, 2)}); return written + number(b->warningLeft); });
}
void neighbours() {
    const auto neighbour = [](Sea& s, Random& r) { auto* n = fresh<NeighbourShell>(); if (r.chance(90)) setRef(n->ship, s.ship()); if (n->ship) n->ship->removed = r.chance(10); const float a = r.number(-3, 3); n->soon.along = n->now.along = {std::cos(a), std::sin(a)}; n->now.across = {-std::sin(a), std::cos(a)}; n->soon.across = n->now.across; n->soon.centre = s.spot(100); n->soon.halfAlong = r.number(5, 60); n->soon.halfAcross = r.number(20, 150); n->isClear = r.chance(15); n->isIgnored = r.chance(10); n->isInWindow = 1; n->agreementLeft = r.number(-1, 2); n->passSide = 1 + r.below(2); return n; };
    const auto show = [](const NeighbourShell* n) { return written + say("%d %.5g %d", n->isInWindow, n->agreementLeft, n->passSide); };
    compare("tickAgreement", 0x9D8010, 600, [=](Run& go, Random& r) { Sea s(r); NeighbourShell* n = neighbour(s, r); Ship* self = r.chance(80) ? s.ship() : nullptr; if (self && n->ship && r.chance(60)) test::setGroup(self, x32::gp<void>(x32::m32(n->ship.address + 0x284))); go(0x9D8010, n, {self, r.number(0, 0.5f)}); return show(n) + yes(go); });
    compare("isInItsBox", 0x9D8160, 600, [=](Run& go, Random& r) { Sea s(r); auto* p = fresh<Point>(); *p = s.spot(100); go(0x9D8160, neighbour(s, r), {p}); return yes(go); });
    compare("speedPast", 0x9D8B90, 600, [=](Run& go, Random& r) { Sea s(r); auto* p = fresh<Point>(); *p = s.spot(100); go(0x9D8B90, neighbour(s, r), {p, r.below(3)}); return floating(go); });
    compare("agreeOnSide", 0x9D8C60, 300, [=](Run& go, Random& r) { Sea s(r); NeighbourShell* n = neighbour(s, r); go(0x9D8C60, n, {r.chance(80) ? s.ship() : nullptr, r.below(3)}); return show(n); });
    compare("neighbourOf", 0x9DA690, 200, [=](Run& go, Random& r) { Sea s(r); auto* l = fresh<u32>(0x200); std::vector<NeighbourShell*> all; for (s32 i = r.below(6); i > 0; --i) { all.push_back(neighbour(s, r)); l[0x182 + l[0x181]++] = addressOf(all.back()); } Ship* u = !all.empty() && r.chance(70) ? all[static_cast<size_t>(r.below(static_cast<s32>(all.size())))]->ship.get() : s.ship(); if (!u) return std::string("nobody"); go(0x9DA690, l, {u}); for (size_t i = 0; i < all.size(); ++i) if (addressOf(all[i]) == go.result) return say("%d", static_cast<int>(i)); return std::string("none"); });
    compare("nearestPoint", 0x4F4B50, 600, [](Run& go, Random& r) { Sea s(r); auto* p = fresh<Point>(4); p[0] = s.spot(100); p[1] = s.spot(100); p[2] = s.spot(150); go(0x4F4B50, p, {p + 3, p + 2}); return point(p[3]) + say(" %d", go.result == addressOf(p + 3)); });
    test::gameCaller = 0x41AEA0;
    compare("wayOutOfZone, calls nearestPoint", 0x41AEA0, 600, [](Run& go, Random& r) {          // the game's own caller: it reads the answer through the result
        Sea s(r); struct Zone { u32 corners; s32 count; u32 unknown[3]; Point least, most; }; auto* zone = fresh<Zone>(); auto* corners = fresh<Point>(4); auto* list = fresh<u32>(4);
        const float x = r.number(20, 90), y = r.number(20, 90); corners[0] = {-x, -y}; corners[1] = {x, -y}; corners[2] = {x, y}; corners[3] = {-x, y};
        for (int i = 0; i < 4; ++i) list[i] = addressOf(corners + i);
        *zone = {addressOf(list), 4, {}, {-x, -y}, {x, y}}; auto* p = fresh<Point>(2); p[0] = s.spot(150); const float margin = r.number(5, 60);
        go(0x41AEA0, zone, {p, margin, p + 1}); return point(p[1]) + floating(go); });
    compare("tangentPoints", 0x9D6550, 600, [](Run& go, Random& r) { Sea s(r); auto* p = fresh<Point>(5); p[0] = s.spot(100); p[1].x = r.number(5, 90); p[2] = r.chance(5) ? p[0] : s.spot(150); go(0x9D6550, p, {p + 2, p + 3, p + 4}); return yes(go) + point(p[3]) + point(p[4]); });
    compare("passingPoint", 0x9D68B0, 800, [](Run& go, Random& r) { Sea s(r); auto* p = fresh<Point>(5); p[0] = s.spot(100); p[1].x = r.number(5, 90); p[2] = r.chance(10) ? p[0] : s.spot(150); const float least = r.chance(50) ? 0.0f : r.number(0, 300), away = std::hypot(p[0].x - p[2].x, p[0].y - p[2].y); const s32 first = r.below(2);
        go(0x9D68B0, p + 4, {p + 2, least, first}, p); if (!first && away >= 1 && (away + least < p[1].x || least > away + p[1].x)) return std::string("the exe answers what was on its stack"); return point(p[4]); });
}
const test::Group kTests[] = {{"paths", paths}, {"steering", steering}, {"neighbours", neighbours}};
}  // namespace
