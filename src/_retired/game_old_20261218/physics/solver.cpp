// solver.cpp - takes the bodies of a group apart and stops what would go through each other.
//
// Every contact point gives two rows: one along its normal (push only) and one along the sliding direction (friction, limited by the push). Each row is solved
// for itself, many times in turn (Gauss-Seidel), starting with the push of the step before. Next to the speeds runs a second set of "push" speeds: they
// take overlapping bodies apart within this step and are forgotten afterwards, so that an overlap never becomes a kick.
#include "physics.h"
#include "physics_entry.h"
#include <vector>

namespace game::physics {
namespace {
constexpr float kQuietRebound = 0.05f;                                    // approach slower than this does not bounce
constexpr float kNoSliding = 1e-6f;                                       // squared speed

struct Change { Vec3 speed, spin, push, pushSpin; };                      // what the solver adds to a body

struct Row {
    Vec3 direction, armA, armB;                                           // B is pushed along direction, A against it; arm = the turn that comes with it
    Vec3 moveA, turnA, moveB, turnB;                                      // change of the bodies per unit of impulse
    float share;                                                          // impulse per unit of missing speed
    float wanted, impulse;
    float wantedPush, pushImpulse;
    float friction;
    s32 a, b;

    void prepare(const Motion& motionA, const Motion& motionB, Vec3 along, Vec3 fromA, Vec3 fromB) {
        direction = along;
        armA = -cross(fromA, along);
        armB = cross(fromB, along);
        moveA = -along * motionA.inverseMass;
        moveB = along * motionB.inverseMass;
        turnA = motionA.inverseInertiaWorld.apply(armA);
        turnB = motionB.inverseInertiaWorld.apply(armB);
        const float ease = -dot(along, moveA) + dot(armA, turnA) + dot(along, moveB) + dot(armB, turnB);
        share = ease > 0.0f ? 1.0f / ease : 0.0f;                         // two bodies that cannot move
    }
    float speedAlong(Vec3 speedA, Vec3 spinA, Vec3 speedB, Vec3 spinB) const { return dot(direction, speedB - speedA) + dot(armA, spinA) + dot(armB, spinB); }
    void change(Change& ca, Change& cb, float by) const {
        ca.speed += moveA * by;
        ca.spin += turnA * by;
        cb.speed += moveB * by;
        cb.spin += turnB * by;
    }
    void changePush(Change& ca, Change& cb, float by) const {
        ca.push += moveA * by;
        ca.pushSpin += turnA * by;
        cb.push += moveB * by;
        cb.pushSpin += turnB * by;
    }
};

Vec3 anyAcross(Vec3 normal) {                                             // the largest part changes places with its neighbour
    const Vec3 size = magnitude(normal);
    int largest = size.x < size.y ? 1 : 0;
    if (axisOf(size, largest) < size.z) largest = 2;
    const int other = largest == 0 ? 1 : largest == 1 ? 2 : 0;
    Vec3 across{0.0f, 0.0f, 0.0f};
    axisOf(across, other) = axisOf(normal, largest);
    axisOf(across, largest) = -axisOf(normal, other);
    return unit(across);
}

class GroupSolver {
public:
    GroupSolver(World& world, const ContactGroup& group, float step) : world_(world), group_(group), step_(step) {}
    void solve() {
        bodies_.push_back(nullptr);                                       // place 0: all fixed bodies; nothing moves them
        for (const Ref<Manifold>& m : group_) if (m->count > 0) addContacts(*m.get());
        changes_.assign(bodies_.size(), Change{});
        for (const Row& row : normals_) {
            row.change(changes_[static_cast<size_t>(row.a)], changes_[static_cast<size_t>(row.b)], row.impulse);
            row.changePush(changes_[static_cast<size_t>(row.a)], changes_[static_cast<size_t>(row.b)], row.pushImpulse);
        }
        for (s32 i = 0; i < world_.iterations; ++i) {
            for (Row& row : normals_) solveNormal(row);
            for (size_t k = 0; k < slides_.size(); ++k) solveFriction(slides_[k], normals_[k].impulse);
        }
        moveBodies();
        keepImpulses();
    }
private:
    s32 placeOf(Body* body) {
        if (body->is(kFixed)) return 0;
        if (body->solverStep != world_.stepNumber) {
            body->solverStep = world_.stepNumber;
            body->solverIndex = static_cast<s32>(bodies_.size());
            bodies_.push_back(body);
        }
        return body->solverIndex;
    }
    void addContacts(const Manifold& m) {
        const s32 a = placeOf(m.a.get()), b = placeOf(m.b.get());
        for (s32 i = 0; i < m.count; ++i) {
            const ContactPoint& p = m.points[i];
            const Motion &ma = *m.a->motion.get(), &mb = *m.b->motion.get();
            const Vec3 fromA = m.a->pose.turn.apply(p.localA), fromB = m.b->pose.turn.apply(p.localB);
            const Vec3 speed = mb.speed + cross(mb.spin, fromB) - ma.speed - cross(ma.spin, fromA);                          // of B against A
            Row row{};
            row.a = a;
            row.b = b;
            row.prepare(ma, mb, p.normal, fromA, fromB);
            const float rebound = std::min(dot(speed, p.normal) * m.restitution + kQuietRebound, 0.0f);
            row.wanted = -rebound - row.speedAlong(ma.speed, ma.spin, mb.speed, mb.spin);
            row.impulse = world_.keptImpulse * p.impulse;
            row.wantedPush = world_.pushPart * std::clamp(p.depth, 0.0f, world_.deepest) / step_;
            row.pushImpulse = p.pushImpulse;
            normals_.push_back(row);

            const Vec3 across = anyAcross(p.normal), second = cross(across, p.normal);
            const Vec3 sliding = across * dot(across, speed) + second * dot(second, speed);
            row.prepare(ma, mb, lengthSquared(sliding) > kNoSliding ? unit(sliding) : across, fromA, fromB);
            row.wanted = -row.speedAlong(ma.speed, ma.spin, mb.speed, mb.spin);
            row.impulse = 0.0f;
            row.friction = m.friction;
            slides_.push_back(row);
        }
    }
    void solveNormal(Row& row) {
        Change &a = changes_[static_cast<size_t>(row.a)], &b = changes_[static_cast<size_t>(row.b)];
        const float impulse = std::max(row.impulse + (row.wanted - row.speedAlong(a.speed, a.spin, b.speed, b.spin)) * row.share, 0.0f);
        row.change(a, b, impulse - row.impulse);
        row.impulse = impulse;
        const float push = std::max(row.pushImpulse + (row.wantedPush - row.speedAlong(a.push, a.pushSpin, b.push, b.pushSpin)) * row.share, 0.0f);
        row.changePush(a, b, push - row.pushImpulse);
        row.pushImpulse = push;
    }
    void solveFriction(Row& row, float normalImpulse) {
        Change &a = changes_[static_cast<size_t>(row.a)], &b = changes_[static_cast<size_t>(row.b)];
        const float most = row.friction * normalImpulse;
        const float impulse = std::clamp(row.impulse + (row.wanted - row.speedAlong(a.speed, a.spin, b.speed, b.spin)) * row.share, -std::fabs(most), std::fabs(most));
        row.change(a, b, impulse - row.impulse);
        row.impulse = impulse;
    }
    void moveBodies() {
        for (size_t i = 1; i < bodies_.size(); ++i) {
            Motion& motion = *bodies_[i]->motion.get();
            motion.speed += changes_[i].speed;
            motion.spin += changes_[i].spin;
            motion.push += changes_[i].push;
            motion.pushSpin += changes_[i].pushSpin;
            bodies_[i]->solverStep = -1;
        }
    }
    void keepImpulses() {
        size_t k = 0;
        for (const Ref<Manifold>& m : group_)
            for (s32 i = 0; i < m->count; ++i, ++k) {
                m->points[i].impulse = normals_[k].impulse;
                m->points[i].pushImpulse = normals_[k].pushImpulse;
            }
    }
    World& world_;
    const ContactGroup& group_;
    float step_;
    std::vector<Body*> bodies_;
    std::vector<Change> changes_;
    std::vector<Row> normals_, slides_;                                   // the same contact at the same place
};
}  // namespace

void solveGroup(World& world, const ContactGroup& group, float step) { GroupSolver(world, group, step).solve(); }

static void solveTask(SolveTask* task) {
    for (s32 i = task->first; i <= task->last; ++i) solveGroup(*task->world.get(), task->world->groups.items[i], task->step);
}
static x32::Rep rows[] = {{0x403720, "physics", "solve_task", GAME_MEMBER(solveTask)}};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_solver() { return registered; }
}  // namespace game::physics
