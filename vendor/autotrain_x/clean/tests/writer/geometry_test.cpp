// geometry_test.cpp - sums with matrices, lines and angles.
#include "physics_world.h"
#include "../../own/shared/geometry.h"
using namespace test;

namespace {
constexpr int kRounds = 120;
Matrix* randomMatrix(Random& r, bool isScaled) {
    auto* m = fresh<Matrix>();
    *m = Matrix::of(randomPose(r, 50.0f));
    if (isScaled) for (auto* row : {&m->right, &m->up, &m->front}) row->v = row->v * r.number(0.3f, 3.0f);
    return m;
}
std::string say(const Matrix& m) { return about(m.right.v) + about(m.up.v) + about(m.front.v) + about(m.place.v) + about(m.right.w) + about(m.place.w); }
Vec3* randomPoint(Random& r, float size) {
    auto* v = fresh<Vec3>();
    *v = randomVector(r, size);
    return v;
}
void matrices() {
    for (u32 f : {0xB63D50u, 0xB63B30u})
        compare("inverse", f, kRounds, [f](Run& go, Random& r) {
            Matrix *m = randomMatrix(r, true), *out = fresh<Matrix>();
            go(f, out, {}, m);
            return say(*out); });
    compare("turn about front", 0xB64780, kRounds, [](Run& go, Random& r) {
        auto* angle = fresh<float>();
        *angle = r.number(-7, 7);
        Matrix* out = fresh<Matrix>();
        go(0xB64780, out, {}, angle);
        return say(*out); });
    compare("matrix of a pose", 0xC33650, kRounds, [](Run& go, Random& r) {
        auto* m = fresh<float>(12);
        auto* out = fresh<float>(16);
        for (int i = 0; i < 12; ++i) m[i] = r.number(-9, 9);
        go(0xC33650, m, {out});
        std::string t;
        for (int i = 0; i < 16; ++i) t += about(out[i]);
        return t; });
    compare("view", 0xB63F10, kRounds, [](Run& go, Random& r) {
        Vec3 *eye = randomPoint(r, 20), *target = randomPoint(r, 20), up = randomVector(r, 2);
        if (r.chance(30)) up = (*target - *eye) * r.number(-2, 2);
        if (r.chance(20)) { target->x = eye->x; target->z = eye->z; up = {0, 1, 0}; }
        Matrix* out = fresh<Matrix>();
        go(0xB63F10, out, {target, up.x, up.y, up.z}, eye);
        return say(*out); });
    compare("turn from angles", 0x467050, kRounds, [](Run& go, Random& r) {
        Matrix* m = randomMatrix(r, true);
        go(0x467050, m, {r.number(-7, 7), r.number(-7, 7), r.number(-7, 7)});
        return say(*m); });
    compare("angles", 0x42D2E0, kRounds, [](Run& go, Random& r) {
        Matrix* m = randomMatrix(r, true);
        if (r.chance(10)) { m->front.v = {0, r.chance(50) ? 1.0f : -1.0f, 0}; m->up.v = {r.number(-1, 1), 0, r.number(-1, 1)}; m->right.v = cross(m->up.v, m->front.v); }
        auto* a = fresh<Vec3>();
        go(0x42D2E0, m, {&a->y, &a->z}, &a->x);
        return about(*a); });
    for (u32 f : {0x85DAD0u, 0x85DC80u})
        compare("right angles again", f, kRounds, [f](Run& go, Random& r) {
            Matrix* m = randomMatrix(r, true);
            for (auto* row : {&m->right, &m->up, &m->front}) row->v += randomVector(r, 0.3f);
            if (r.chance(10)) m->up.v = unit(m->front.v);
            go(f, m);
            return say(*m); });
}
void lines() {
    compare("distance from line", 0x46F440, kRounds, [](Run& go, Random& r) {
        Vec3 *p = randomPoint(r, 9), *a = randomPoint(r, 9), *d = randomPoint(r, 1);
        *d = unit(*d);
        go(0x46F440, p, {d}, a);
        return about(static_cast<float>(go.number)); });
    compare("nearest on line", 0x46F550, kRounds, [](Run& go, Random& r) {
        Vec3 *p = randomPoint(r, 9), *a = randomPoint(r, 9), *d = randomPoint(r, 1), *out = fresh<Vec3>(2);
        *d = unit(*d);
        go(0x46F550, out, {a, d, &out[1].x}, p);
        return about(*out) + about(out[1].x); });
    compare("is beside", 0x470150, kRounds, [](Run& go, Random& r) {
        Vec3 *p = randomPoint(r, 9), *a = randomPoint(r, 9), *b = randomPoint(r, 9);
        return test::say("%d", go(0x470150, p, {b}, a) & 0xFF); });
    compare("nearest point to line", 0x7AEEC0, kRounds, [](Run& go, Random& r) {
        auto* list = fresh<u32>(5);
        auto& points = *reinterpret_cast<Vector<Ref<Vec3>>*>(list + 1);
        for (int i = 1 + r.below(9); i > 0; --i) { Ref<Vec3> p; setRef(p, randomPoint(r, 20)); points.append(p); }
        auto* distance = fresh<float>();
        const u32 index = go(0x7AEEC0, list, {randomPoint(r, 9), randomPoint(r, 9), distance});
        return test::say("%d ", index) + about(*distance); });
    compare("boxes overlap", 0x85BF20, kRounds, [](Run& go, Random& r) {
        Vec3 *a = randomPoint(r, 2), *b = randomPoint(r, 2), *c = randomPoint(r, 2), *d = randomPoint(r, 2);
        *b = *a + magnitude(*b); *d = *c + magnitude(*d);
        return test::say("%d", go(0x85BF20, a, {c, d}, b) & 0xFF); });
    compare("enter box", 0x85CDB0, kRounds, [](Run& go, Random& r) {
        Vec3 *low = randomPoint(r, 2), *high = randomPoint(r, 3), *start = randomPoint(r, 4), *end = randomPoint(r, 4), *place = fresh<Vec3>();
        *high = *low + magnitude(*high);
        if (r.chance(20)) end->x = start->x;
        const bool isHit = (go(0x85CDB0, place, {low, start, end}, high) & 0xFF) != 0;
        return about(*low) + about(*high) + about(*start) + about(*end) + (isHit ? "hit" + about(*place) : std::string("beside")); });
    compare("touches box", 0x85CAD0, kRounds, [](Run& go, Random& r) {
        Vec3 *low = randomPoint(r, 2), *high = randomPoint(r, 3), *start = randomPoint(r, 4), *end = randomPoint(r, 4);
        *high = *low + magnitude(*high);
        return test::say("%d", go(0x85CAD0, low, {start, end}, high) & 0xFF); });
    compare("make unit", 0x42B260, kRounds, [](Run& go, Random& r) {
        Vec3* v = randomPoint(r, r.chance(20) ? 1e-6f : 9.0f);
        go(0x42B260, v);
        return about(*v); });
}
void numbers() {
    compare("step towards", 0x42AC60, kRounds, [](Run& go, Random& r) {
        auto* v = fresh<float>();
        *v = r.number(-3, 3);
        go(0x42AC60, v, {r.number(-3, 3), r.number(0, 2)});
        return about(*v); });
    compare("interpolate clamped", 0x419010, kRounds, [](Run& go, Random& r) {
        const float x0 = r.number(-3, 3), y0 = r.number(-3, 3);
        go(0x419010, 0, {x0, y0, r.chance(10) ? x0 : r.number(-3, 3), r.chance(10) ? y0 : r.number(-3, 3), r.number(-4, 4)});
        return about(static_cast<float>(go.number)); });
    compare("wrap angle", 0x605070, kRounds, [](Run& go, Random& r) {
        auto* v = fresh<float>();
        *v = r.number(-30, 30);
        go(0x605070, v);
        return about(*v); });
    compare("pick by seed", 0x480A90, kRounds, [](Run& go, Random& r) {
        auto* shares = fresh<Vector<float>>();
        for (int i = r.below(6); i > 0; --i) shares->append(r.number(0, 0.6f));
        return test::say("%d", go(0x480A90, r.below(100000), {}, shares)); });
    for (u32 f : {0xC309D0u, 0xC30D10u, 0xC31060u, 0xC313A0u})
        compare("cut polygon", f, kRounds, [f](Run& go, Random& r) {
            auto *in = fresh<float>(40), *out = fresh<float>(80);
            auto* count = fresh<u32>();
            const int n = 3 + r.below(9);
            for (int i = 0; i < 2 * n; ++i) in[i] = r.number(-5, 5);
            go.esi = addressOf(out);
            go(f, count, {in, n, r.number(-3, 3)});
            std::string t = test::say("%d ", *count);
            for (u32 i = 0; i < 2 * *count; ++i) t += about(out[i]);
            return t; });
}
Group a("matrices", matrices), b("lines", lines), c("numbers", numbers);
}  // namespace
