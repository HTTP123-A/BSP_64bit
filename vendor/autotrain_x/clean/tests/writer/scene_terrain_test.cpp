// scene_terrain_test.cpp - own/scene/terrain_heights.cpp and terrain_tree.cpp against the exe: a made-up ground of hills with holes, in the game's own classes.
#include "scene_texture_world.h"
#include "../../own/scene/terrain.h"
using namespace test;

namespace {
constexpr u32 kField = 0xD5D350, kPacked16 = 0xD5D314, kPacked8 = 0xD5D45C;
Pose poseOf(Random& r) {
    const float a = r.chance(40) ? 0 : r.number(-3, 3), s = std::sin(a), c = std::cos(a);
    return {{{c, 0, -s}, {0, 1, 0}, {s, 0, c}}, {r.number(-900, 900), r.number(-50, 50), r.number(-900, 900)}};
}
HeightBlock* block(Random& r, bool isWide, float middle) {
    auto* b = fresh<HeightBlock>();
    b->table = isWide ? kPacked16 : kPacked8;
    b->users = 1; b->width = b->depth = b->columns = b->rows = 33;
    b->base = middle - 40; b->step = isWide ? 0.01f : 0.4f; b->valuesPerMetre = 1 / b->step;
    auto* bytes = fresh<u8>(33 * 33 * 2);
    b->values = addressOf(bytes);
    const float u = r.number(0.05f, 0.4f), v = r.number(0.05f, 0.4f);
    for (int z = 0; z < 33; ++z) for (int x = 0; x < 33; ++x) {
        const int value = static_cast<int>((40 + 20 * std::sin(x * u) + 15 * std::cos(z * v)) / b->step);
        if (isWide) reinterpret_cast<u16*>(bytes)[33 * z + x] = static_cast<u16>(value); else bytes[33 * z + x] = static_cast<u8>(value);
    }
    return b;
}
struct Ground {
    Fakes fakes;
    HeightField* f;
    Ground(Random& r, int holes = 25, bool isWide = true) {
        fakeLog.clear();
        serial = 0;
        f = fresh<HeightField>();
        f->table = kField; f->users = 1; f->tileSize = 300; f->spacing = 9.375f;
        f->columns = 1 + r.below(4); f->rows = 1 + r.below(4);
        f->startX = -150.0f * f->columns; f->startZ = -150.0f * f->rows;
        auto* node = fresh<SceneNode>();
        node->worldPlace = node->place = Matrix::of(poseOf(r)); node->state = kPlaceKnown;
        if (r.chance(20)) node->state = 0;                                // has to be brought up to date first
        setRef(f->node, node);
        auto* tiles = fresh<Ref<HeightTile>>(f->columns * f->rows);
        setRef(f->tiles, tiles);
        const u32 table = addressOf(fresh<u32>(64));
        slot<2>(table, 20, FAKE { note(say("show %X: %d %d ", x32::m32(a.self() + 4), a[0], a[1])); return 0; });
        for (int i = 0; i < f->columns * f->rows; ++i) if (!r.chance(holes)) {
            auto* t = fresh<HeightTile>();
            t->users = 1; setRef(t->field, f); t->column = i % f->columns; t->row = i / f->columns;
            t->heights.address = addressOf(block(r, isWide, r.number(-30, 60)));
            t->low = t->heights.get() ? r.number(-60, 0) : 0; t->high = t->low + 120;
            auto* m = fresh<u32>(8); m[0] = table; m[1] = static_cast<u32>(i); setRef(t->model, reinterpret_cast<SceneNode*>(m));
            setRef(tiles[i], t);
        }
        f->tree.table = 0xD5D6A4;
    }
    void makeTree() {
        const float low = -80, high = 160;
        auto* a = fresh<Vec3>(); auto* b = fresh<Vec3>();
        const int depth = f->columns > 2 || f->rows > 2 ? 2 : 1, side = 300 << depth;
        *a = {0, low, 0}; *b = {static_cast<float>(side), high, static_cast<float>(side)};
        Run run{false, 0, 0.0};
        run(0xAEA900, &f->tree, {f, a, b, depth}, 0, false);
        run(0xAEA820, &f->tree, {}, 0, false);
    }
    Vec3 inside(Random& r) const { return {r.number(-20, 300.0f * f->columns + 20), r.number(-80, 200), r.number(-20, 300.0f * f->rows + 20)}; }
    Vec3 world(Vec3 p) const { p.x += f->startX; p.z += f->startZ; return f->node->place.pose().toWorld(p); }
};
std::string answer(const Run& go) { return about(static_cast<float>(go.number)); }
std::string sayTree(const HeightTree& t) {
    std::string s = say("%X %d %d %d ", t.table, t.depth, t.tilesOnSide, t.squares.count) + about(t.size) + about(t.tileSize);
    for (const TreeSquare& q : t.squares) s += about(q.low) + about(q.high) + say("%d,%d,%d ", q.firstChild, q.column, q.row);
    return s;
}

void heights() {
    static const u32 atWorld[] = {0xADA900, 0xADA990};
    for (u32 va : atWorld) compare("heightAt", va, 60, [va](Run& go, Random& r) { Ground g(r, 15, r.chance(60)); const Vec3 p = g.world(g.inside(r)); go(va, g.f, {p.x, p.z}); return answer(go); });
    compare("localHeightAt", 0xADA160, 40, [](Run& go, Random& r) { Ground g(r); const Vec3 p = g.inside(r); go(0xADA160, g.f, {p.x + g.f->startX, p.z + g.f->startZ}); return answer(go); });
    for (u32 va : {0xADB480u, 0xADB620u}) compare("between", va, 60, [va](Run& go, Random& r) { Ground g(r, 15, false); go(va, g.f, {r.number(-2, 32.0f * g.f->columns + 2), r.number(-2, 32.0f * g.f->rows + 2)}); return answer(go); });
    for (u32 va : {0xADB3A0u, 0xADB550u}) compare("sample", va, 60, [va](Run& go, Random& r) { Ground g(r); go(va, g.f, {r.below(32 * g.f->columns + 4) - 1, r.below(32 * g.f->rows + 4) - 1}); return answer(go); });
    compare("normalOfSample", 0xADAA40, 40, [](Run& go, Random& r) { Ground g(r, 10); auto* n = fresh<Vec3>(); const u32 e = go(0xADAA40, g.f, {n, r.below(32 * g.f->columns), r.below(32 * g.f->rows)}); return about(*n) + say("%d", e == addressOf(n)); });
    for (u32 va : {0xADABA0u, 0xADA1C0u}) compare("normalAt", va, 40, [va](Run& go, Random& r) { Ground g(r, 10); auto* n = fresh<Vec3>(); const Vec3 p = g.inside(r), w = va == 0xADABA0 ? g.world(p) : Vec3{p.x + g.f->startX, 0, p.z + g.f->startZ}; const u32 e = go(va, g.f, {n, w.x, w.z}); return about(*n) + say("%d", e == addressOf(n)); });
    compare("worldToSample", 0xADA810, 40, [](Run& go, Random& r) { Ground g(r); auto* n = fresh<s32>(2); const Vec3 p = g.world(g.inside(r)); go(0xADA810, g.f, {n, p.x, p.z}); return say("%d %d", n[0], n[1]); });
    compare("gridToWorld", 0xADA0D0, 20, [](Run& go, Random& r) { Ground g(r); auto* n = fresh<float>(2); const u32 e = go(0xADA0D0, g.f, {n, r.number(0, 99), r.number(0, 99)}); return about(n[0]) + about(n[1]) + say("%d", e == addressOf(n)); });
    compare("worldBounds", 0xADA720, 20, [](Run& go, Random& r) { Ground g(r); g.f->high = r.number(0, 99); auto* n = fresh<Box>(); go(0xADA720, g.f, {n}); return about(n->low) + about(n->high); });
    compare("splitSample", 0xADA890, 40, [](Run& go, Random& r) { Ground g(r); auto* n = fresh<s32>(4); go(0xADA890, g.f, {n, n + 1, n + 2, n + 3, r.below(32 * g.f->columns + 1), r.below(32 * g.f->rows + 1)}); return say("%d %d %d %d", n[0], n[1], n[2], n[3]); });
    for (u32 va : {0xADAC30u, 0xADAC40u, 0xADAC50u, 0xADAC70u}) compare("numbers", va, 10, [va](Run& go, Random& r) { Ground g(r); if (r.chance(30)) g.f->columns = g.f->rows = 0; return say("%d", go(va, g.f)); });
    for (u32 va : {0xADB280u, 0xADBD00u}) compare("findRange", va, 20, [va](Run& go, Random& r) { Ground g(r, 40); go(va, g.f); return about(g.f->low) + about(g.f->high); });
    compare("showTiles", 0xADB230, 10, [](Run& go, Random& r) { Ground g(r, 0); go(0xADB230, g.f, {r.below(2)}); return fakeLog; });
    compare("raiseAt", 0xADB6F0, 40, [](Run& go, Random& r) { Ground g(r, 20);
        for (int i = 0; i < g.f->columns * g.f->rows; ++i) if (const HeightTile* t = g.f->tiles.get()[i].get()) { auto* l = reinterpret_cast<ByteLayer*>(t->heights.get()); l->width = l->depth = 33; setRef(l->bytes, fresh<u8>(33 * 33)); }
        for (int i = 0; i < 5; ++i) go(0xADB6F0, g.f, {r.number(-30, 300.0f * g.f->columns + 30), r.number(-30, 300.0f * g.f->rows + 30), r.number(-10, 80)});
        std::string s; for (int i = 0; i < g.f->columns * g.f->rows; ++i) if (const HeightTile* t = g.f->tiles.get()[i].get()) for (int k = 0; k < 33 * 33; ++k) if (const int v = reinterpret_cast<ByteLayer*>(t->heights.get())->bytes.get()[k]) s += say("%d/%d:%d ", i, k, v);
        return s; });
    compare("layerValue", 0xADB1D0, 20, [](Run& go, Random& r) { auto* l = fresh<ByteLayer>(); l->width = l->depth = 34; auto* b = fresh<u8>(34 * 34); for (int i = 0; i < 34 * 34; ++i) b[i] = static_cast<u8>(i * 7); setRef(l->bytes, b); return say("%d", go(0xADB1D0, l, {r.below(44) - 5, r.below(44) - 5}) & 0xFF); });
}
void blocks() {
    for (const auto& [set, get, isWide] : {std::tuple{0xADC580u, 0xADC5F0u, true}, {0xADFA90u, 0xADFB80u, false}}) {
        compare("blockSet", set, 40, [set = set, get = get, isWide = isWide](Run& go, Random& r) { HeightBlock* b = block(r, isWide, 30); auto* out = fresh<float>(); const int x = r.below(33), z = r.below(33); go(set, b, {r.chance(20) ? -1000.0f : r.chance(10) ? -2000.0f : r.number(-9, 60), x, z}); Run{false, 0, 0.0}(get, b, {out, x, z}, 0, false); return about(*out); });
        compare("blockSample", get, 30, [get = get, isWide = isWide](Run& go, Random& r) { HeightBlock* b = block(r, isWide, r.number(-50, 50)); if (r.chance(20)) std::memset(x32::gp<u8>(b->values), 255, 33 * 33); auto* out = fresh<float>(); const u32 e = go(get, b, {out, r.below(33), r.below(33)}); return say("%d ", e == word(out)) + about(*out); });
    }
    for (u32 va : {0xADC6C0u, 0xADFBD0u}) compare("blockRead", va, 8, [va](Run& go, Random& r) { Fakes fakes; HeightBlock* b = block(r, va == 0xADC6C0, 3); b->columns = r.below(9); b->rows = r.below(9); static float next; static u32 value; next = 4; value = 77;
        fakes.replaceNumber<0>(0xBE99D0, [](const FakeArguments&) -> double { return next *= 0.37f; });
        fakes.replace<2>(0xBE9A20, FAKE { value = value * 31 + 5; for (u32 i = 0; i < a[1]; ++i) x32::gp<u8>(a[0])[i] = static_cast<u8>(value >> (8 * i)); return 0; });
        go(va, b, {fresh<u32>()}); std::string s = about(b->base) + about(b->valuesPerMetre) + about(b->step); for (int i = 0; i < 64; ++i) s += say("%X ", x32::gp<u8>(b->values)[i]); return s; });
    compare("blockRange", 0xAED020, 20, [](Run& go, Random& r) { HeightBlock* b = block(r, true, 3); if (r.chance(20)) b->width = 0; auto* out = fresh<float>(2); go(0xAED020, b, {r.chance(80) ? out : nullptr, r.chance(80) ? out + 1 : nullptr}); return about(out[0]) + about(out[1]); });
    compare("findTileRange", 0xADEB00, 10, [](Run& go, Random& r) { Ground g(r, 0); HeightTile* t = g.f->tile(0, 0); go(0xADEB00, t); return about(t->low) + about(t->high); });
}
void tree() {
    compare("build", 0xAEA820, 20, [](Run& go, Random& r) { Ground g(r); auto* v = fresh<Vec3>(2); v[0] = {-5, -6, -7}; v[1] = {900, 100, 800}; go(0xAEA900, &g.f->tree, {g.f, v, v + 1, 1 + r.below(3)}); go(0xAEA820, &g.f->tree); return sayTree(g.f->tree); });
    compare("tileRange", 0xAE9B50, 20, [](Run& go, Random& r) { Ground g(r); g.makeTree(); auto* out = fresh<float>(2); go(0xAE9B50, &g.f->tree, {out, r.below(5), r.below(5)}); return about(out[0]) + about(out[1]); });
    compare("life", 0xAEA8E0, 8, [](Run& go, Random& r) { Ground g(r); g.makeTree(); go(0xAEA8E0, &g.f->tree); std::string s = say("%X %d ", g.f->tree.table, g.f->tree.squares.count); auto* t = fresh<HeightTree>(); go(0xAEA8C0, t); s += sayTree(*t); go(0xAEA9D0, t, {0}); return s + say("%d", t->squares.count); });
    compare("squares", 0xAEA530, 20, [](Run& go, Random& r) { auto* a = fresh<Array<TreeSquare>>(); auto* q = fresh<TreeSquare>(); for (int i = 0; i < 12; ++i) { *q = {1.5f * i, 2, i, 4, 5}; go(0xAEA530, a, {q}); if (r.chance(20)) go(0xAEA590, a, {r.below(20)}); if (r.chance(10)) go(0xAE9AC0, a, {r.below(40)}); } std::string s = say("%d %d ", a->count, a->capacity); for (const auto& i : *a) s += say("%d,%d ", i.firstChild, i.row) + about(i.low); return s; });
    compare("firstCrossed", 0xAE9A00, 10, [](Run& go, Random& r) { const float x = r.number(0, 5); return say("%d", go(0xAE9A00, 0, {x, r.chance(20) ? x : r.number(0, 5), 4, 2})); });
    // the tile itself only says which squares are asked, and where the line enters and leaves them
    compare("walk order", 0xAEA2B0, 300, [](Run& go, Random& r) {
        Ground g(r, r.chance(50) ? 0 : 30); g.makeTree(); static int hitAfter; hitAfter = r.below(6);
        g.fakes.replace<3>(0xADF1B0, FAKE { const auto* t = x32::gp<HeightTile>(a.self()); note(say("tile %d,%d ", t->column, t->row) + about(*x32::gp<Vec3>(a[0])) + about(*x32::gp<Vec3>(a[1]))); if (hitAfter-- > 0) return 0; *x32::gp<Vec3>(a[2]) = {1, 2, 3}; return 1; });
        auto* v = fresh<Vec3>(3); v[0] = g.inside(r); v[1] = g.inside(r); if (r.chance(10)) v[1].x = v[0].x; if (r.chance(10)) v[1].z = v[0].z; if (r.chance(15)) v[0].y = v[1].y = 500;
        const bool hit = go(0xAEA2B0, &g.f->tree, {v, v + 1, v + 2}) & 0xFF;
        return fakeLog + (hit ? "hit " + about(v[2]) : "none"); });
    compare("hit the hills", 0xAEA2B0, 200, [](Run& go, Random& r) { Ground g(r, 15); for (int i = 0; i < g.f->columns * g.f->rows; ++i) if (HeightTile* t = g.f->tiles.get()[i].get()) Run{false, 0, 0.0}(0xADEB00, t, {}, 0, false);
        g.makeTree(); auto* v = fresh<Vec3>(3); v[0] = g.inside(r); v[0].y = r.number(50, 200); v[1] = g.inside(r); v[1].y = -90;
        const bool hit = go(0xAEA2B0, &g.f->tree, {v, v + 1, v + 2}) & 0xFF; return hit ? "hit " + about(v[2]) : "none"; });
    compare("hitGround", 0xADA240, 150, [](Run& go, Random& r) { Ground g(r, 15); for (int i = 0; i < g.f->columns * g.f->rows; ++i) if (HeightTile* t = g.f->tiles.get()[i].get()) Run{false, 0, 0.0}(0xADEB00, t, {}, 0, false);
        g.makeTree(); auto* v = fresh<Vec3>(3); v[0] = g.inside(r); v[0].y = 200; v[1] = g.inside(r); v[1].y = -90; if (r.chance(15)) { v[1].x = v[0].x; v[1].z = v[0].z; } v[0] = g.world(v[0]); v[1] = g.world(v[1]);
        const bool hit = go(0xADA240, g.f, {v, v + 1, v + 2}) & 0xFF; return hit ? "hit " + about(v[2]) : "none"; });
}
Group g1("terrain_heights", heights), g2("terrain_blocks", blocks), g3("terrain_tree", tree);
}  // namespace
