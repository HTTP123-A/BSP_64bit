// scene_hits_test.cpp - own/scene/hits.cpp against the exe.
#include "fakes.h"
#include "../../own/scene/terrain.h"
using namespace test;

namespace {
Vec3 somewhere(Random& r, float size = 10) { return {r.number(-size, size), r.number(-size, size), r.number(-size, size)}; }
std::string number(const Run& go) { return about(static_cast<float>(go.number)); }
void hits() {
    for (u32 va : {0x85DF60u, 0x85E4B0u}) compare("triangleDistance", va, 400, [va](Run& go, Random& r) { auto* v = fresh<Vec3>(4); for (int i = 0; i < 4; ++i) v[i] = somewhere(r); if (va == 0x85DF60 && r.chance(20)) v[0] = v[1 + r.below(3)]; go(va, v, {v + 2, v + 3}, v + 1); return number(go); });
    compare("sharesOfCorners", 0x4F3EF0, 60, [](Run& go, Random& r) { auto* out = fresh<float>(3); const auto n = [&](float at = 0) { return at + r.number(-9, 9); }; go(0x4F3EF0, out, {n(), n(), n(30), n(), n(), n(30), n(), n(), out + 2}, out + 1); return about(out[0]) + about(out[1]) + about(out[2]); });
    compare("touchesBall", 0x723B70, 200, [](Run& go, Random& r) {
        auto* shape = fresh<u32>(32); auto* part = fresh<u32>(12);
        auto vector = [](u32* at, void* first, u32 bytes) { at[1] = addressOf(first); at[2] = at[3] = addressOf(first) + bytes; };
        auto* points = fresh<Vec3>(9); for (int i = 0; i < 9; ++i) points[i] = somewhere(r);
        auto* triangles = fresh<s16>(30); for (int i = 0; i < 30; ++i) triangles[i] = static_cast<s16>((i / 3 + i % 3 * (1 + i / 3 % 4)) % 9);
        const int n = r.below(6); auto* list = fresh<u16>(8); for (int i = 0; i < n; ++i) list[i] = static_cast<u16>(r.below(10));
        vector(shape + 6, points, 9 * 12); vector(shape + 10, triangles, 60); vector(part + 4, list, static_cast<u32>(n) * 2); part[3] = addressOf(shape);
        auto* box = fresh<Vec3>(2); box[0] = {-10, -10, -10}; box[1] = {10, 10, 10}; part[8] = addressOf(box); part[9] = addressOf(box + 1);
        auto* ball = fresh<Vec3>(); *ball = somewhere(r, 14); auto* f = fresh<float>(2); f[0] = r.number(1, 9); f[1] = -1;
        const u32 hit = go(0x723B70, part, {ball, f, f + 1}) & 0xFF; return say("%d ", hit) + about(f[1]); });
    compare("lineHitsSquare", 0xADEB80, 600, [](Run& go, Random& r) { auto* v = fresh<Vec3>(7); const float h = r.chance(50) ? 2.0f : 9.0f; v[0] = {0, r.number(-h, h), 0}; v[1] = {9, r.number(-h, h), 0}; v[2] = {9, r.number(-h, h), 9}; v[3] = {0, r.number(-h, h), 9}; v[4] = {r.number(-12, 21), r.number(-20, 20), r.number(-12, 21)}; v[5] = {r.number(-3, 12), r.number(-5, 5), r.number(-3, 12)};
        const u32 hit = go(0xADEB80, v, {v + 2, v + 3, v + 4, v + 5, v + 6}, v + 1) & 0xFF; return say("%d ", hit) + about(v[6]); });
    compare("tileHit", 0xADF1B0, 300, [](Run& go, Random& r) {
        auto* b = fresh<HeightBlock>(); b->table = 0xD5D314; b->width = b->depth = b->columns = b->rows = 33; b->step = 0.01f; b->base = 0;
        auto* values = fresh<u16>(33 * 33); const float u = r.number(0.1f, 0.6f); for (int i = 0; i < 33 * 33; ++i) values[i] = static_cast<u16>(3000 + 1500 * std::sin(i % 33 * u) + 1400 * std::cos(i / 33 * u)); b->values = addressOf(values);
        auto* t = fresh<HeightTile>(); t->column = r.below(3); t->row = r.below(3); t->heights.address = addressOf(b);
        auto* v = fresh<Vec3>(3); const auto place = [&](float y) { return Vec3{300.0f * t->column + r.number(0, 300), y, 300.0f * t->row + r.number(0, 300)}; }; v[0] = place(r.number(20, 90)); v[1] = place(r.number(-10, 40)); if (r.chance(10)) v[1].x = v[0].x + 0.01f; if (r.chance(10)) v[1].z = v[0].z - 0.01f;
        const u32 hit = go(0xADF1B0, t, {v, v + 1, v + 2}) & 0xFF; return say("%d ", hit) + about(v[2]); });
}
Group g("hits", hits);
}  // namespace
