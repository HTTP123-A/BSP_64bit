// physics_test.cpp - the engine on small made-up worlds of balls and bricks: each function for itself, then whole steps.
#include "physics_world.h"
#include "../../own/physics/physics_calls.h"
#include "../../own/physics/convex.h"
#include "../../own/physics/node.h"
#include <algorithm>
using namespace test;

namespace test {
double numberIn(const std::string& line, int index) {
    const char* p = line.c_str();
    for (; *p; ++p) if (*p == '~' && index-- == 0) return std::strtod(p + 1, nullptr);
    return 0.0;
}
std::string describe(const World& w, bool isShort) {
    std::string t;
    std::vector<u32> bodies;                                              // a body is called by its number in the lists: addresses have no meaning
    for (const Pool<Body>* pool : {&w.fixed, &w.movable}) for (const Body& b : *pool) bodies.push_back(addressOf(&b));
    const auto number = [&bodies](u32 body) { return static_cast<int>(std::find(bodies.begin(), bodies.end(), body) - bodies.begin()); };
    for (const Pool<Body>* pool : {&w.fixed, &w.movable})
        for (const Body& b : *pool) {
            t += say("body %d flags %X %d mark %d contacts %d ", number(addressOf(&b)), b.flags, b.stepsToSleep, b.groupMark, b.manifolds.count) + about(b.pose.place) + about(b.motion->speed) + about(b.motion->spin);
            if (!isShort) t += about(b.pose.turn.right) + about(b.box.low) + about(b.box.high) + about(b.motion->push) + about(b.motion->pushSpin);
            if (b.proxy) t += "box " + about(b.proxy->box.low) + about(b.proxy->box.high);
        }
    std::vector<std::string> contacts;                                    // their order depends on which of two boxes was entered first: no meaning
    for (const Manifold& m : *w.collisions->manifolds.get()) {
        std::string c = say("\n contact %d %d n%d ", number(m.a.address), number(m.b.address), m.count) + about(m.friction) + about(m.restitution);
        std::vector<std::string> points;
        for (s32 i = 0; i < m.count; ++i) points.push_back(about(m.points[i].localA) + about(m.points[i].normal) + about(m.points[i].localB) + about(m.points[i].impulse) + about(m.points[i].pushImpulse) + about(m.points[i].depth));
        std::sort(points.begin(), points.end(), [](const std::string& a, const std::string& b) { return numberIn(a, 0) + 0.7 * numberIn(a, 1) < numberIn(b, 0) + 0.7 * numberIn(b, 1); });
        for (const std::string& point : points) c += point;
        contacts.push_back(c);
    }
    std::sort(contacts.begin(), contacts.end());
    for (const std::string& c : contacts) t += c;
    std::vector<std::string> pairs;
    for (const Pair& p : w.collisions->broadPhase->pairs) pairs.push_back(say(" %d-%d", number(p.a->body.address), number(p.b->body.address)));
    std::sort(pairs.begin(), pairs.end());
    t += "\n pairs";
    for (const std::string& p : pairs) t += p;
    return t;
}
}  // namespace test

namespace {
constexpr int kRounds = 150, kConvexRounds = 1000;
// A ball whose middle is inside a brick: ours takes the nearest way out, see CHANGES.md. Such worlds cannot be compared
bool isInside(const Body& brick, const Body& ball) {
    for (const Shape* s = brick.firstShape.get(); s; s = s->next.get())
        for (const Shape* k = ball.firstShape.get(); k; k = k->next.get()) {
            if (s->kind != ShapeKind::box || k->kind != ShapeKind::ball) continue;
            const Vec3 size = magnitude(s->local.toLocal(brick.pose.toLocal(ball.pose.toWorld(k->local.place)))), half = static_cast<const Brick*>(s)->half;
            if (size.x <= half.x + 1e-3f && size.y <= half.y + 1e-3f && size.z <= half.z + 1e-3f) return true;
        }
    return false;
}
bool hasInside(const World& w) {
    std::vector<const Body*> all;
    for (const Pool<Body>* pool : {&w.fixed, &w.movable}) for (const Body& b : *pool) all.push_back(&b);
    for (const Body* a : all) for (const Body* b : all) if (a != b && isInside(*a, *b)) return true;
    return false;
}
World* makeCrowd(Run& go, Random& r, s32 count, float reach, int bricks, bool isPrepared = false) {
    World* w = makeWorld();
    for (s32 i = 0; i < count; ++i) {
        BodyDescription* d = describeBody(r, reach, i == 0 || r.chance(10));
        for (int k = r.chance(20) ? 2 : 1; k > 0; --k) addShape(d, r.chance(bricks) ? describeBrick(r) : describeBall(r));
        if (isPrepared) go.prepare(0xC5D580, w, {d});
        else go(0xC5D580, w, {d});
    }
    return w;
}
Manifold* makeManifold(Random& r, s32 count, float error = 0.05f) {
    Manifold* m = fresh<Manifold>();
    for (Ref<Body>* place : {&m->a, &m->b}) {
        Body* body = fresh<Body>();
        body->pose = randomPose(r, 3.0f);
        setRef(*place, body);
    }
    m->count = count;
    for (ContactPoint& p : m->points) {
        const Vec3 at = randomVector(r, 3.0f), off = randomVector(r, error);
        p.normal = unit(randomVector(r, 1.0f));
        p.localA = m->a->pose.toLocal(at + off);
        p.localB = m->b->pose.toLocal(at);
        p.impulse = r.number(0, 2);
    }
    return m;
}
std::string sayManifold(const Manifold& m) {
    std::string t = say("%d ", m.count);
    for (s32 i = 0; i < m.count; ++i) t += about(m.points[i].normal) + about(m.points[i].localA) + about(m.points[i].localB) + about(m.points[i].depth) + about(m.points[i].impulse);
    return t;
}
void contacts() {
    compare("insert point", 0xC3F760, kRounds, [](Run& go, Random& r) {
        Manifold* m = makeManifold(r, r.below(5));
        auto* t = fresh<Touch>();
        *t = {randomVector(r, 3), randomVector(r, 3), unit(randomVector(r, 1))};
        if (r.chance(30) && m->count) t->localA = m->points[r.below(m->count)].localA + randomVector(r, 0.03f);
        if (r.chance(10)) t->normal = t->normal * 0.9f;
        go.eax = addressOf(t);
        go(0xC3F760, m);
        return sayManifold(*m); });
    compare("refresh", 0xC4B9B0, kRounds, [](Run& go, Random& r) {
        Manifold* m = makeManifold(r, r.below(5));
        go(0xC4B9B0, 0, {}, m);
        return sayManifold(*m); });
    compare("same point", 0xC3F650, kRounds, [](Run& go, Random& r) {
        Manifold* m = makeManifold(r, r.below(5));
        auto* t = fresh<Touch>();
        *t = {randomVector(r, 3), randomVector(r, 3), {}};
        if (m->count) (r.chance(50) ? t->localA : t->localB) = m->points[r.below(m->count)].localB + randomVector(r, 0.04f);
        go.eax = addressOf(m); go.edi = addressOf(t);
        return say("%d", go(0xC3F650, 0)); });
}
void shapes() {
    compare("make shapes", 0xC5C940, kRounds, [](Run& go, Random& r) {
        World* w = makeWorld();
        go.prepare(0x407C70, 0);
        BodyDescription* d = describeBody(r, 4, false);
        auto* body = x32::gp<Body>(go(0xC5D580, w, {d}));
        for (int i = 0; i < 3; ++i) {
            ShapeDescription* s;
            if (r.chance(30)) s = describeBall(r);
            else if (r.chance(40)) s = describeBrick(r);
            else if (r.chance(50)) {
                auto* c = describeShape<CylinderDescription>(r, ShapeKind::cylinder);
                c->middle = randomVector(r, 1); c->axis = randomVector(r, 2); c->halfHeight = r.number(0.1f, 2); c->radius = r.number(0.1f, 2);
                s = c;
            } else if (r.chance(50)) {
                auto* t = describeShape<TerrainDescription>(r, ShapeKind::terrain);
                t->columns = 2 + r.below(5); t->rows = 2 + r.below(5); t->stepX = r.number(1, 5); t->stepZ = r.number(1, 5); t->lowest = r.number(-9, 9); t->parts = r.number(2000, 9000);
                t->cellKind = r.chance(50) ? Terrain::Cells::number : Terrain::Cells::packed;
                auto* cells = fresh<u32>(40);
                for (int k = 0; k < 40; ++k) cells[k] = t->cellKind == Terrain::Cells::number ? word(r.number(-5, 5)) : r.chance(5) ? 0xFFFF1234 : r.next();
                setRef(t->cells, static_cast<void*>(cells)); t->pose = randomPose(r, 1);
                s = t;
            } else {
                auto* h = describeShape<HullDescription>(r, ShapeKind::hull);
                Hull* hull = fresh<Hull>();
                hull->box = {randomVector(r, 1), randomVector(r, 1)};
                hull->box = {least(hull->box.low, hull->box.high), most(hull->box.low, hull->box.high)};
                auto* place = fresh<Ref<Hull>>();
                setRef(*place, hull); setRef(h->hull, place); h->pose = randomPose(r, 1);
                global<u32>(0xE17438 - 0x10000) = 0;
                s = h;
            }
            go(0xC5C940, s, {}, body);
        }
        std::string t = describe(*w);
        for (Shape* s = body->firstShape.get(); s; s = s->next.get()) t += say("\n shape %X %X kind %d %X %X before %X ", addressOf(s), s->table.address, s->kind, s->group, s->mask, s->previous.address) + about(s->box.low) + about(s->box.high) + about(s->friction) + about(s->restitution) + about(s->local.turn.right) + about(s->local.turn.up) + about(s->local.turn.front) + about(s->local.place);
        return t; });
}
// the shortest way out, by trying: many directions, then small changes of the best ones
double overlapAlong(const Convex& a, const Convex& b, Vec3 n) { return dot(a.furthest(exact(n)) - b.furthest(-exact(n)), exact(n)); }
double leastOverlap(const Convex& a, const Convex& b) {
    constexpr int kDirections = 1500;
    std::vector<std::pair<double, Vec3>> tries;
    for (int i = 0; i < kDirections; ++i) {
        const float y = 1.0f - 2.0f * (static_cast<float>(i) + 0.5f) / kDirections, w = std::sqrt(1.0f - y * y), angle = 2.39996323f * static_cast<float>(i);
        const Vec3 n{w * std::cos(angle), y, w * std::sin(angle)};
        tries.push_back({overlapAlong(a, b, n), n});
    }
    std::sort(tries.begin(), tries.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
    double least = tries[0].first;
    for (int k = 0; k < 12; ++k) {
        auto [depth, n] = tries[static_cast<size_t>(k)];
        for (float size = 0.08f; size > 1e-4f;) {
            bool isBetter = false;
            for (const Vec3 d : {Vec3{1, 0, 0}, Vec3{-1, 0, 0}, Vec3{0, 1, 0}, Vec3{0, -1, 0}, Vec3{0, 0, 1}, Vec3{0, 0, -1}, Vec3{1, 1, 0}, Vec3{1, -1, 0}, Vec3{0, 1, 1}, Vec3{0, 1, -1}, Vec3{1, 0, 1}, Vec3{1, 0, -1}}) {
                const Vec3 m = unit(n + d * size);
                const double now = overlapAlong(a, b, m);
                if (now < depth) { depth = now; n = m; isBetter = true; break; }
            }
            if (!isBetter) size *= 0.5f;
        }
        least = std::min(least, depth);
    }
    return least;
}
ShapeDescription* describeKind(Random& r, int kind) {
    switch (kind) {
    case 0: return describeBall(r);
    case 1: return describeBrick(r);
    case 2: return describeCylinder(r);
    case 5: return describeTerrain(r);
    default: return describeHull(r);
    }
}
void rays() {
    const auto run = [](u32 function, int kind) {
        return [=](Run& go, Random& r) -> std::string {
            World* w = makeWorld();
            go.prepare(0x407C70, 0);                                      // the pool of hull shapes
            BodyDescription* d = describeBody(r, 3.0f, false);
            addShape(d, describeKind(r, kind));
            auto* body = x32::gp<Body>(go.prepare(0xC5D580, w, {d}));
            auto* hit = fresh<RayHit>();
            auto* line = fresh<Vec3>(2);
            line[0] = randomVector(r, 7.0f);
            line[1] = r.chance(70) ? d->pose.place + randomVector(r, 1.5f) : randomVector(r, 7.0f);
            if (!(go(function, fresh<u32>(0x100), {hit, body->firstShape, &line[0], &line[1]}) & 0xFF)) return "no hit";
            if (kind != 2 && kind != 4) return "hit " + about(hit->place) + about(hit->normal);
            // a search that comes closer step by step: the solid must lie behind the plane of the hit, and reach it
            const Convex solid(*body->firstShape.get(), body->firstShape->local.then(body->pose));
            const double gap = dot(exact(hit->place) - solid.furthest(exact(hit->normal)), exact(hit->normal));
            return "hit " + about(hit->place) + (lengthSquared(hit->normal) == 0.0f || std::fabs(gap) < 0.005 || hit->place.x == line[0].x ? "" : say("wrong plane %g", gap));
        };
    };
    compare("ray - ball", 0xC50740, kRounds, run(0xC50740, 0));
    compare("ray - brick", 0xC50DD0, kRounds, run(0xC50DD0, 1));
    closeness = 0.005f;
    compare("ray - cylinder", 0xC44780, kRounds, run(0xC44780, 2));
    compare("ray - hull", 0xC44780, kRounds, run(0xC44780, 4));
    closeness = 1e-4f;
}
void touches() {
    const auto run = [](u32 function, int kindA, int kindB) {
        return [=](Run& go, Random& r) -> std::string {
            World* w = makeWorld();
            go.prepare(0x407C70, 0);
            Body* bodies[2];
            for (int i = 0; i < 2; ++i) {
                BodyDescription* d = describeBody(r, 1.2f, false);
                if (kindA == 5 || kindB == 5) d->pose = (i ? kindB : kindA) == 5 ? Pose{randomPose(r, 1).turn, {}} : Pose{d->pose.turn, {r.number(3, 5), r.number(-1, 2), r.number(3, 5)}};
                addShape(d, describeKind(r, i ? kindB : kindA));
                bodies[i] = x32::gp<Body>(go(0xC5D580, w, {d}));
            }
            static const bool isMade = (go.prepare(0xC48FD0, 0), true);   // the 26 directions of the game's test
            (void)isMade;
            auto* found = fresh<Touches>();
            const bool isHit = (go(function, 0x109EA48, {found, bodies[0]->firstShape, &bodies[0]->pose, bodies[1]->firstShape, &bodies[1]->pose}) & 0xFF) != 0;
            for (int i = 0; kindA + kindB == 1 && i < 2; ++i)             // a ball whose middle is inside: ours takes the nearest side, see CHANGES.md
                if (isInside(*bodies[i], *bodies[1 - i])) return std::string("inside");
            if (function == 0xC535E0) {                                   // several ways out may be equally short: the depth counts, and that it is true
                const Convex a(*bodies[0]->firstShape.get(), bodies[0]->firstShape->local.then(bodies[0]->pose)), b(*bodies[1]->firstShape.get(), bodies[1]->firstShape->local.then(bodies[1]->pose));
                const double least = leastOverlap(a, b);
                if (!isHit) return least > 0.03 ? say("misses %.3f", least) : std::string("apart");
                const Vec3 normal = found->points[0].normal, onA = bodies[0]->pose.toWorld(found->points[0].localA), onB = bodies[1]->pose.toWorld(found->points[0].localB);
                const double depth = dot(onA - onB, normal);
                return (least < 0.03 && depth < 0.03 ? std::string("apart") : say("%d ", found->count) + about(static_cast<float>(depth))) + (std::fabs(depth - least) < 0.03 ? "" : say("not true %.3f", least));
            }
            std::vector<std::string> lines;                               // the order of the points has no meaning
            for (s32 i = 0; isHit && i < found->count; ++i) lines.push_back("\n  " + about(found->points[i].normal) + about(found->points[i].localA) + about(found->points[i].localB));
            std::sort(lines.begin(), lines.end(), [](const std::string& a, const std::string& b) { return numberIn(a, 6) < numberIn(b, 6); });
            std::string t = say("%d %d ", isHit, isHit ? found->count : 0);
            for (const std::string& line : lines) t += line;
            return t;
        };
    };
    compare("ball - ball", 0xC518D0, kRounds, run(0xC518D0, 0, 0));
    compare("brick - ball", 0xC48330, kRounds, run(0xC48330, 1, 0));
    compare("ball - brick", 0xC48330, kRounds, run(0xC48330, 0, 1));
    compare("brick - brick", 0xC49A30, kRounds, run(0xC49A30, 1, 1));
    closeness = 0.03f;                                                    // the game moves A by 0.01 before this test
    compare("hull - hull", 0xC535E0, kConvexRounds, run(0xC535E0, 4, 4));
    compare("hull - brick", 0xC535E0, kConvexRounds, run(0xC535E0, 4, 1));
    compare("ball - cylinder", 0xC535E0, kConvexRounds, run(0xC535E0, 0, 2));
    closeness = 1e-4f;
    compare("terrain - hull", 0xC53630, kRounds, run(0xC53630, 5, 4));
    compare("hull - terrain", 0xC53630, kRounds, run(0xC53630, 4, 5));
}
void creation() {
    compare("create, use and end a world", 0xC420E0, 60, [](Run& go, Random& r) -> std::string {
        makeWorld();                                                      // sets up the engine without worlds
        auto* e = x32::gp<Engine>(global<u32>(::game::exe::var::physics::engine));
        e->scheduler->threads = 2 + r.below(2);
        auto* d = fresh<float>(16);
        for (int i = 0; i < 16; ++i) d[i] = r.number(0.1f, 0.9f);
        for (int i : {4, 7, 8, 9}) d[i] = std::bit_cast<float>(i == 8 ? 0 : i == 4 ? 2 : 10);
        d[0] = r.number(0.02f, 0.07f);
        World* w = x32::gp<World>(go(0xC420E0, e, {d}));
        std::string t = say("%d worlds, solver %d, still %d ", e->worlds.count, w->solver, w->motions.count);
        t += say("%d %d %d ", w->mostSteps, w->iterations, w->stepsToSleep) + about(w->step) + about(w->gravity) + about(w->pushPart) + about(w->keptImpulse) + about(w->deepest) + about(w->sleepSpeed) + about(w->sleepSpin) + about(w->unused14) + about(w->unused1C);
        for (const Ref<void>& ray : w->collisions->rays) t += say("%X ", ray.address);
        for (int i = 0; i < 6; ++i) {
            BodyDescription* b = describeBody(r, 2.0f, false);                            // which of two bodies is A goes by address: with one page for all it is the same
            addShape(b, describeBall(r));
            go(0xC5D580, w, {b});
        }
        for (int i = 0; i < 3; ++i) go(0xC5C540, w, {0.1f});
        t += describe(*w, true);
        go.esi = addressOf(e);
        go(0xC55DF0, 0, {}, w);
        return t + say("\n%d worlds left", e->worlds.count); });
}
void steps() {
    compare("create and remove", 0xC5D580, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 3 + r.below(8), 3.0f, 40);
        for (int i = 0; i < 2; ++i) {
            Body* b = w->movable.head.next.get();
            if (b != &w->movable.tail) go(0xC34F70, w, {b});
            go(0xC4D980, w);
        }
        std::string t = describe(*w) + say(" %d %d %d", w->motions.count, w->movable.count, w->leaving.count);
        if (r.chance(50)) { go.ebx = addressOf(w); go(0xC4DAA0, 0); t += describe(*w) + say(" %d %d %d", w->motions.count, w->movable.count, w->collisions->broadPhase->pairs.count); }
        return t; });
    compare("collide", 0xC57070, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 4 + r.below(12), 3.0f, 30);
        if (hasInside(*w)) return "inside";
        go(0xC57070, 0, {w->collisions});
        for (Body& b : w->movable) b.pose.place += randomVector(r, 0.2f);
        if (hasInside(*w)) return "inside";
        go(0xC57070, 0, {w->collisions});
        return describe(*w); });
    compare("collide, many", 0xC57070, 12, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 70, 9.0f, 30);
        if (hasInside(*w)) return "inside";
        go(0xC57070, 0, {w->collisions});
        for (Body& b : w->movable) b.pose.place += randomVector(r, 0.2f);
        if (hasInside(*w)) return "inside";
        go(0xC57070, 0, {w->collisions});
        std::string t;
        for (const Pair& p : w->collisions->broadPhase->pairs) t += say(" %d-%d", p.a->body.address & 0xFFFFFF, p.b->body.address & 0xFFFFFF);
        return say("%d pairs %d contacts", w->collisions->broadPhase->pairs.count, w->collisions->manifolds->count); });
    compare("groups", 0xC4B610, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 4 + r.below(12), 3.0f, 30, true);
        if (hasInside(*w)) return "inside";
        go.prepare(0xC57070, 0, {w->collisions});
        for (Body& b : w->movable) if (r.chance(60)) b.flags |= r.chance(50) ? kResting | kAsleep : kResting;
        go(0xC4B610, 0, {&w->groups});
        std::string t = describe(*w, true) + say("\n %d groups", w->groups.count);
        for (const ContactGroup& g : w->groups.items) { t += "\n  "; for (const Ref<Manifold>& m : g) t += say("%X ", m.address & 0xFFFFFF); }
        go(0xC4B550, 0, {&w->groups});
        return t + describe(*w, true); });
    compare("solver", 0x403720, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 3 + r.below(12), 2.5f, 30, true);
        if (hasInside(*w)) return "inside";
        go.prepare(0xC57070, 0, {w->collisions});
        go.prepare(0xC4B610, 0, {&w->groups});
        SolveTask& task = w->tasks[0];
        task.slot = 0; task.first = 0; task.last = w->groups.count - 1; task.step = 0.05f;
        go(0x403720, &task);
        return describe(*w); });
    compare("one step, two bodies", 0xC5BB30, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 2, 1.5f, 50);
        if (hasInside(*w)) return "inside";
        go(0xC5BB30, 0, {w, 0.05f});
        return describe(*w); });
    compare("40 steps, two bodies", 0xC5BB30, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 2, 1.0f, 50);
        for (int i = 0; i < 40 && !hasInside(*w); ++i) go(0xC5BB30, 0, {w, 0.05f});
        if (hasInside(*w)) return "inside";
        return describe(*w, true); });
    compare("one step", 0xC5BB30, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 3 + r.below(6), 2.5f, 30);
        if (hasInside(*w)) return "inside";
        go(0xC5BB30, 0, {w, 0.05f});
        return describe(*w); });
    compare("simulate", 0xC5C540, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeCrowd(go, r, 2 + r.below(4), 2.0f, 0);
        for (int i = 0; i < 4; ++i) go(0xC5C540, w, {r.number(0.02f, 0.07f)});
        return describe(*w, true); });
}
Group a("contacts", contacts), b("shapes", shapes), c("touches", touches), d("steps", steps), e("rays", rays), f("creation", creation);
}  // namespace

// ---- shots against boxes; who watches whom; order of ticks
namespace {
constexpr u32 kMeets = 0x73CB10, kMeetsWayFunction = 0x8D5B50;            // addresses that no test uses otherwise
u32 gMet;
void meets(Cpu& c) {                                                      // (middle, radius, found): as its seventh word says
    ++gMet;
    c.eax = x32::m32(c.ecx + 28);
    c.esp += 16;
}
void meetsWay(Cpu& c) {                                                   // (start, end, place): half way, when the start lies to the right
    const Vec3 a = *x32::gp<Vec3>(x32::m32(c.esp + 4)), b = *x32::gp<Vec3>(x32::m32(c.esp + 8));
    *x32::gp<Vec3>(x32::m32(c.esp + 12)) = (a + b) * 0.5f;
    c.eax = a.x > 0.0f;
    c.esp += 16;
}
void traces() {
    static const bool isSet = x32::set_fn(kMeets, &meets, "meets") && x32::set_fn(kMeetsWayFunction, &meetsWay, "meets way");
    (void)isSet;
    compare("box of node", 0x98A8E0, 20, [](Run& go, Random& r) -> std::string {
        auto* node = fresh<float>(0x60);
        for (int i = 0; i < 0x60; ++i) node[i] = r.number(-9, 9);
        auto* out = fresh<Vec3>(2);
        go(0x98A8E0, node, {&out[0], &out[1]});
        go(0x98AAB0, node, {&out[1], &out[0]});
        return about(out[0]) + about(out[1]) + about(node[1]) + about(node[4]) + about(node[6]); });
    for (const u32 f : {0x98AAE0, 0x98B9C0})
        compare(f == 0x98AAE0 ? "node meets sphere" : "node meets way", f, kRounds, [f](Run& go, Random& r) {
            auto *node = fresh<u32>(0x57), *table = fresh<u32>(0x10), *thing = fresh<u32>(0x60);
            go.prepare(0x4E6480, node);
            table[1] = kMeets;
            table[2] = table[3] = kMeets;
            node[0x4C / 4] = addressOf(thing);
            Box& box = *reinterpret_cast<Box*>(node + 0x13C / 4);
            box.low = randomVector(r, 3);
            box.high = box.low + magnitude(randomVector(r, 4));
            gMet = 0;
            const int parts = r.below(4);
            for (int i = 0; i < parts; ++i) {
                auto* part = fresh<u32>(8);
                part[0] = addressOf(table);
                part[7] = r.below(2);
                node[0xD0 / 4 + i] = addressOf(part);
            }
            node[0xF8 / 4] = static_cast<u32>(parts);
            auto* way = fresh<Vec3>(2);
            way[0] = randomVector(r, 6);
            way[1] = randomVector(r, 6);
            if (f == 0x98AAE0) return say("%d met %d", go(f, node, {&way[0], r.number(0.1f, 3), 0, 0x1234}) & 0xFF, gMet);
            auto* hit = fresh<u32>(0x15);
            return say("%d", go(f, node, {&way[0], &way[1], hit, 0}) & 0xFF) + say(" met %d", gMet); });
    for (const u32 f : {0x87FEC0, 0x87FF80})
        compare(f == 0x87FEC0 ? "thing meets shot" : "part meets way", f, kRounds, [f](Run& go, Random& r) {
            auto *table = fresh<u32>(0x10), *drawn = fresh<u32>(8), *thing = fresh<u32>(0x200), *hit = fresh<u32>(0x15);
            table[0x3C / 4] = kMeetsWayFunction;
            drawn[0] = addressOf(table);
            auto* way = fresh<float>(7);
            for (int i = 0; i < 7; ++i) way[i] = r.number(-5, 5);
            u32 isHit;
            if (f == 0x87FEC0) {
                thing[0x3D0 / 4] = addressOf(drawn);
                isHit = go(f, thing, {way, hit});
            } else {
                thing[(0x344 + 0x8C) / 4] = r.chance(80) ? addressOf(drawn) : 0;
                isHit = go(f, thing + 0x344 / 4, {way, way + 3, hit});
            }
            if (!(isHit & 0xFF)) return std::string("beside");
            return say("%d %d %d ", hit[0] == addressOf(thing), hit[12], hit[13]) + about(*reinterpret_cast<Vec3*>(hit + 2)); });
    compare("fallen part meets way", 0x929B80, kRounds, [](Run& go, Random& r) -> std::string {
        auto* thing = fresh<u8>(0x400);
        u8* part = thing + 0x1A4;
        const Pose pose = randomPose(r, 5);
        *reinterpret_cast<Matrix*>(part + 0x70) = Matrix::of(pose);
        const Vec3 back = pose.turn.applyInverse(-pose.place);
        const Turn& t = pose.turn;
        *reinterpret_cast<Matrix*>(part + 0xB0) = Matrix::of({{{t.right.x, t.up.x, t.front.x}, {t.right.y, t.up.y, t.front.y}, {t.right.z, t.up.z, t.front.z}}, back});
        Body* body = fresh<Body>();
        body->box.low = randomVector(r, 2);
        body->box.high = body->box.low + magnitude(randomVector(r, 4));
        setRef(*reinterpret_cast<Ref<Body>*>(part + 0x1B0), body);
        auto* way = fresh<Vec3>(2);
        way[0] = randomVector(r, 12);
        way[1] = pose.toWorld(body->box.middle()) + randomVector(r, 2);
        auto* hit = fresh<u32>(20);
        if (!(go(0x929B80, part, {&way[0], &way[1], hit}) & 0xFF)) return "beside";
        return say("%X %d %d ", hit[0] & 0xFFFFFF, hit[12], hit[13]) + about(*reinterpret_cast<Vec3*>(hit + 2)); });
}
constexpr u32 kBoxFunction = 0x73D410;                                    // the start of the game: not used by any test
Box gPartBox;
void boxOfPart(Cpu& c) {
    Box* room = x32::gp<Box>(x32::m32(c.esp + 4));
    *room = gPartBox;
    c.eax = addressOf(room);
    c.esp += 8;
}
void fragments() {
    static const bool isSet = x32::set_fn(kBoxFunction, &boxOfPart, "box of a part");
    (void)isSet;
    compare("add and remove fragments", 0x447510, kRounds, [](Run& go, Random& r) -> std::string {
        World* w = makeWorld();
        go.prepare(0x407C70, 0);
        auto* battle = fresh<u32>(8);
        battle[6] = addressOf(w);
        global<u32>(::game::exe::var::theGame) = addressOf(battle);
        auto* table = fresh<u32>(0x20);
        table[calls::kBoxOfPart] = kBoxFunction;
        auto* list = fresh<u32>(8);
        std::string t;
        for (int i = 0; i < 4; ++i) {
            auto* part = fresh<u32>(0x60);
            part[0] = addressOf(table);
            part[0x5C / 4] = 2;
            *reinterpret_cast<Matrix*>(part + 0xF0 / 4) = Matrix::of(randomPose(r, 5));
            gPartBox.low = randomVector(r, 2);
            gPartBox.high = gPartBox.low + magnitude(randomVector(r, 6)) + Vec3{0.1f, 0.1f, 0.1f};
            auto* f = fresh<u32>(0x58 / 4);
            for (int k : {1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 21}) f[k] = std::bit_cast<u32>(r.number(-3, 3));
            f[0] = addressOf(part);
            f[8] = r.chance(50) ? addressOf(describeHull(r)) : 0;
            f[13] = 0x1234;
            go(0x447510, list, {f, r.below(2)});
        }
        t += describe(*w) + say(" list %d %d: ", list[2] - list[1], list[6] - list[5]);
        for (int word : {1, 5}) for (u32 at = list[word]; at < list[word + 1]; at += 4) {
            const u32 v = x32::m32(at);
            t += (at - list[word]) % 32 == 0 || (at - list[word]) % 32 == 12 ? say("%d ", v != 0) : about(std::bit_cast<float>(v));
        }
        go(0x447060, list);
        go(0xC4D980, w);
        return t + say(" left %d, %d %d", w->movable.count, list[2] - list[1], list[6] - list[5]); });
}
struct LinkOfTest { u32 table; u32 watched, watcher; };
struct EndOfTest { u32 table; Array<Ref<LinkOfTest>> links; };
constexpr u32 kDeleteFunction = 0x73DC70;
void deleteNothing(Cpu& c) {                                              // the tests give their memory back all at once
    c.eax = c.ecx;
    c.esp += 8;
}
void observers() {
    static const bool isSet = x32::set_fn(kDeleteFunction, &deleteNothing, "delete a link");
    (void)isSet;
    const auto run = [](u32 function, int which) {
        return [=](Run& go, Random& r) -> std::string {
            auto* ends = fresh<EndOfTest>(6);                             // 0 - 2 are watched, 3 - 5 watch
            auto* telling = fresh<Vector<Ref<LinkOfTest>>>();
            global<u32>(0xE198E4) = addressOf(telling);
            auto* lock = fresh<u32>(8);
            call(global<u32>(0xCE2154), 0, {lock, 100});
            auto* owner = fresh<u32>(2);
            owner[1] = addressOf(lock);
            global<u32>(0xE198E0) = addressOf(owner);
            auto* table = fresh<u32>(1);
            table[0] = kDeleteFunction;
            for (int i = r.below(8); i > 0; --i) {
                auto* link = static_cast<LinkOfTest*>(allocate(sizeof(LinkOfTest)));
                const int a = r.below(3), b = 3 + r.below(3);
                bool isThere = false;
                for (const Ref<LinkOfTest>& old : ends[a].links) isThere |= old->watcher == addressOf(&ends[b]);
                if (isThere) continue;
                *link = {addressOf(table), addressOf(&ends[a]), addressOf(&ends[b])};
                Ref<LinkOfTest> ref;
                setRef(ref, link);
                appendPacked(ends[a].links, ref);
                appendPacked(ends[b].links, ref);
                if (r.chance(40)) telling->append(ref);
            }
            u32 answer = 0;
            const int a = r.below(3), b = 3 + r.below(3);
            if (which == 0) answer = go(function, &ends[a], {}, &ends[b]) & 0xFF;
            else go(function, &ends[which == 1 ? a : b]);
            std::string t = say("%d ", answer);
            for (int i = 0; i < 6; ++i) t += say("%d ", ends[i].links.count);
            for (const Ref<LinkOfTest>& link : *telling) t += link ? "x" : "-";
            return t;
        };
    };
    compare("is watched by", 0x694AF0, kRounds, run(0x694AF0, 0));
    compare("detach watched", 0x6953C0, kRounds, run(0x6953C0, 1));
    compare("detach watcher", 0x695530, kRounds, run(0x695530, 2));
    compare("end watched", 0x695760, kRounds, run(0x695760, 1));
    compare("end watcher", 0x695870, kRounds, run(0x695870, 2));
}
void ticks() {
    compare("order of ticks", 0x876020, kRounds, [](Run& go, Random& r) -> std::string {
        auto* nodes = fresh<u32>(12 * 10);
        auto* lock = fresh<u32>(8);
        call(global<u32>(0xCE2154), 0, {lock, 100});
        auto* owner = fresh<u32>(2);
        owner[1] = addressOf(lock);
        global<u32>(0xF878CC) = addressOf(owner);
        for (int i = 0; i < 12; ++i) nodes[10 * i + 6] = r.below(4);
        for (int i = 0; i < 25; ++i) {
            u32 *parent = nodes + 10 * r.below(2), *child = nodes + 10 * (2 + r.below(10));
            if (r.chance(20) && child[1]) go(0x875960, reinterpret_cast<void*>(static_cast<uintptr_t>(child[1])), {child});
            else go(0x876020, parent, {child});
        }
        std::string t;
        for (int i = 0; i < 120; ++i) t += say("%X ", nodes[i] & 0xFFFFFF);
        return t; });
}
Group g("traces", traces), j("fragments", fragments), h("observers", observers), i("ticks", ticks);
}  // namespace

// ---- models read from a file, halves of a ship, places in the tree of the battle
namespace {
Random* gFile;                                                            // what the file says next
u32 gNumbers;
void readNumber(Cpu& c) {
    x32::m32(x32::m32(c.esp + 4)) = gNumbers++ == 0 ? 3 + gFile->below(4) : 1 + gFile->below(5);
    c.eax = c.ecx;
    c.esp += 8;
}
void readFloat(Cpu& c) {
    x32::m32(x32::m32(c.esp + 4)) = std::bit_cast<u32>(gFile->number(-9, 9));
    c.eax = c.ecx;
    c.esp += 8;
}
std::string shorts(u32 list, u32 count) {
    std::string t = say("[%d", count);
    for (u32 i = 0; i < count; ++i) t += say(" %d", reinterpret_cast<u16*>(static_cast<uintptr_t>(list))[i]);
    return t + "]";
}
void files() {
    static const bool isSet = x32::set_fn(0xBE9A80, &readNumber, "a number of a file") && x32::set_fn(0xBE9A60, &readFloat, "a float of a file");
    (void)isSet;
    for (const u32 f : {0x6FA7F0, 0x6FA910})
        compare(f == 0x6FA7F0 ? "corners of a file" : "sides of a file", f, kRounds, [f](Run& go, Random& r) {
            gFile = &r;
            gNumbers = 0;
            auto* out = fresh<u32>(2);
            go(f, fresh<u32>(), {&out[1]}, &out[0]);
            std::string t = say("%d: ", out[1]);
            for (u32 i = 0; i < out[1]; ++i) {
                const u32* e = x32::gp<u32>(out[0] + 32 * i);
                t += say("%X ", e[0]) + about(*reinterpret_cast<const Vec3*>(e + 1)) + shorts(e[f == 0x6FA7F0 ? 4 : 5], e[7] & 0xFFFF);
            }
            t += say(" in front %d ", x32::m32(out[0] - 4));
            const u32 gone = f == 0x6FA7F0 ? 0x6FAAA0 : 0x6FAB30;
            return t + say("%d", out[0] - go(gone, x32::gp<void>(out[0]), {3})); });
    compare("vectors of a file", 0x6FAA20, kRounds, [](Run& go, Random& r) {
        gFile = &r;
        gNumbers = 0;
        auto* out = fresh<u32>(2);
        go(0x6FAA20, fresh<u32>(), {&out[1]}, &out[0]);
        std::string t = say("%d: ", out[1]);
        for (u32 i = 0; i < out[1]; ++i) t += about(x32::gp<Vec3>(out[0])[i]);
        return t; });
    compare("edges of a file", 0x6FACE0, kRounds, [](Run& go, Random& r) {
        gFile = &r;
        gNumbers = 0;
        auto* out = fresh<u32>(2);
        go(0x6FACE0, fresh<u32>(), {&out[1]}, &out[0]);
        std::string t = say("%d: ", out[1]);
        for (u32 i = 0; i < out[1]; ++i) t += shorts(out[0] + 20 * i, 4);
        return t; });
    compare("measure a solid", 0x6F9EE0, kRounds, [](Run& go, Random& r) {
        const int count = 1 + r.below(12);
        auto* points = fresh<Vec3>(count);
        for (int i = 0; i < count; ++i) points[i] = randomVector(r, 20);
        auto* solid = fresh<float>(11);
        go(0x6F9EE0, solid, {points, count});
        std::string t;
        for (int i = 5; i < 11; ++i) t += about(solid[i]);
        return t; });
    compare("kind of a solid", 0x6F9D40, kRounds, [](Run& go, Random& r) { return say("%d", go(0x6F9D40, fresh<u32>(), {r.chance(50) ? global<u32>(0xE19A98 + 4 * r.below(3)) : r.below(99)}) & 0xFF); });
    compare("new node", 0x4E6480, 20, [](Run& go, Random& r) {
        auto* node = fresh<u32>(0x57);
        for (int i = 0; i < 0x57; ++i) node[i] = i == 2 || i == 15 ? 0 : r.below(1000);                                                 // two words that the game leaves as they are
        go(0x4E6480, node);
        std::string t;
        for (int i = 0; i < 0x56; ++i) if (i < 0x14 || i >= 0x3E) t += i == 0x3F ? std::string("list ") : say("%X:%X ", 4 * i, node[i]);
        t += say("%d", node[0x56] & 0xFF);
        go(0x4E6570, node);
        return t + say(" %X", node[0]); });
}
constexpr u32 kSpeedFunction = 0x737F30;                                  // not used by any test
Vec3 gUnitSpeed;
void speedOfUnit(Cpu& c) {
    c.eax = x32::m32(c.esp + 4);
    *x32::gp<Vec3>(c.eax) = gUnitSpeed;
    c.esp += 8;
}
void halves() {
    static const bool isSet = x32::set_fn(kSpeedFunction, &speedOfUnit, "speed of a unit");
    (void)isSet;
    compare("half of a ship", 0x92AAE0, kRounds, [](Run& go, Random& r) {
        World* w = makeWorld();
        go.prepare(0x407C70, 0);
        auto* battle = fresh<u32>(8);
        battle[6] = addressOf(w);
        global<u32>(::game::exe::var::theGame) = addressOf(battle);
        auto* settings = fresh<float>(0x1DB);
        settings[6] = r.number(0.1f, 2);
        global<u32>(0xF8753C) = addressOf(settings);
        auto* tree = fresh<u32>(0x5806);
        global<u32>(0xF8A0D8) = addressOf(tree);
        auto* table = fresh<u32>(0x20);
        table[0x34 / 4] = kSpeedFunction;
        auto *unit = fresh<u32>(0x150), *holder = fresh<u32>(0x60), *model = fresh<u32>(0x18), *solids = fresh<u32>(8), *type = fresh<u32>(0x30);
        unit[0] = addressOf(table);
        unit[0xC4 / 4] = 77;
        unit[0x360 / 4] = addressOf(holder);
        unit[0x538 / 4] = addressOf(type);
        holder[0x160 / 4] = addressOf(model);
        reinterpret_cast<float*>(type)[0xB0 / 4] = r.number(10, 90);
        model[0x50 / 4] = addressOf(solids);
        model[0x54 / 4] = model[0x58 / 4] = addressOf(solids + 4);
        auto* part = fresh<u32>(0x60);
        part[0x5C / 4] = 8;
        *reinterpret_cast<Matrix*>(part + 0x60 / 4) = Matrix::of(randomPose(r, 5));
        auto* solid = fresh<u32>(11);
        const auto* hull = static_cast<HullDescription*>(describeHull(r));
        solid[3] = x32::m32(hull->hull.address);
        *reinterpret_cast<Vec3*>(solid + 5) = randomVector(r, 8);
        const int place = r.below(2);
        solids[2 * place] = addressOf(solid);
        solids[2 * place + 1] = addressOf(part);
        auto* thing = fresh<u32>(0xE6);
        thing[0xC8 / 4] = 1;
        thing[0x10C / 4] = 1;
        *reinterpret_cast<Matrix*>(thing + 0xCC / 4) = Matrix::of(randomPose(r, 50));
        thing[(0x1C4 + 0x4C) / 4] = addressOf(thing);
        auto* b = fresh<u32>(7);
        b[0] = addressOf(unit);
        b[1] = addressOf(part);
        *reinterpret_cast<Vec3*>(b + 2) = randomVector(r, 9);
        b[5] = std::bit_cast<u32>(r.number(0.2f, 2));
        b[6] = 4711;
        gUnitSpeed = randomVector(r, 7);
        go(0x92AAE0, thing, {b});
        std::string t = describe(*w) + "\n ";
        for (int i = 0x348 / 4; i < 0xE6; ++i) {
            const float v = std::bit_cast<float>(thing[i]);
            t += i == 0x354 / 4 ? say("body %d ", thing[i] != 0) : i == 0x348 / 4 ? say("%d ", thing[i] == unit[0x538 / 4]) : std::fabs(v) > 1e-9f && std::fabs(v) < 1e6f ? about(v) : say("%X:%X ", 4 * i, thing[i]);
        }
        const auto* node = reinterpret_cast<const Node*>(thing + 0x1C4 / 4);
        const Body* body = x32::gp<Body>(thing[0x354 / 4]);
        t += say("\n parts %d %d tree %d %d ", node->partCount, node->parts[0].address == addressOf(thing + 0x1A4 / 4), node->isInTree, tree[0x80 / 4]) + about(node->local.low) + about(node->box.high) + about(body->motion->inverseMass) + about(body->motion->inverseInertia);
        return t + say(" %d %d", body->owner.address == addressOf(thing), body->firstShape ? body->firstShape->mask : 0); });
}
Group k("files", files), l("halves", halves);
}  // namespace
