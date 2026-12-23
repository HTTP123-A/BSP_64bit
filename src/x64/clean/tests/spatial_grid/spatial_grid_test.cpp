// spatial_grid_test.cpp - offline test of the spatial grid's cell size (game_world gw_world.h grid_follow_border / cell_coord / grid_rebin, 22.12).
// The exe's grid (150 x 150 cell lists at index + 84h) and its register / unregister (98A310 / 98A3D0, copied here from
// generated_scene/xscene972f00e_01.cpp) run on a mock memory; the mock register REFUSES a cell outside the grid (the B20.51 IJN12 STOP).
// A query (cells of the box, clamped as 98B130 does, every list walked, exact box test) must find exactly what a brute force finds.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>
#include "own/exe/addresses.h"
#include "gw_world.h"
using namespace gw;

static int g_fail = 0, g_cases = 0;
#define CHECK(c, ...) do { ++g_cases; if (!(c)) { ++g_fail; std::printf("FAIL: " __VA_ARGS__); std::printf("\n"); } } while (0)

constexpr u32 kGlob = 0xE00000, kGlobSize = 0x20000, kHeap = 0x10000000, kHeapSize = 0x2000000, kLocal = 0x0F000000;
static std::vector<u8> glob(kGlobSize), heap(kHeapSize), locals(0x10000);
static u32 heapTop = kHeap, gridBase = 0, badWrites = 0;
struct Mock {
    u32 next = kLocal;
    u8* at(u32 a) {
        if (a >= kGlob && a < kGlob + kGlobSize) return &glob[a - kGlob];
        if (a >= kHeap && a < kHeap + kHeapSize) return &heap[a - kHeap];
        if (a >= kLocal && a < kLocal + 0x10000) return &locals[a - kLocal];
        std::printf("FAIL: memory outside the mock %08X\n", a); std::exit(2);
    }
    u32 r32(u32 a) { u32 v; std::memcpy(&v, at(a), 4); return v; }
    u8 r8(u32 a) { return *at(a); }
    float rf(u32 a) { return fbits(r32(a)); }
    void w32(u32 a, u32 v) { std::memcpy(at(a), &v, 4); }
    void wf(u32 a, float v) { w32(a, bitsf(v)); }
    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) { const u32 a = next; next += (n + 15u) & ~15u; return a; }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0, u32 edi = 0);
};
static Mock M;
static u32 alloc(u32 n) { const u32 a = heapTop; heapTop += (n + 15u) & ~15u; if (heapTop > kHeap + kHeapSize) { std::printf("FAIL: mock heap full\n"); std::exit(2); } return a; }
static u32 cellHead(i32 x, i32 z) { return gridBase + 0x84 + 4u * static_cast<u32>(x * 150 + z); }
// 98A310 (generated_scene/xscene972f00e_01.cpp), with the mock's guard: a cell outside the grid is the game's STOP
static void registerCells(u32 node, u32 lo, u32 hi) {
    const i32 x0 = static_cast<i32>(M.r32(lo)), z0 = static_cast<i32>(M.r32(lo + 4)), x1 = static_cast<i32>(M.r32(hi)), z1 = static_cast<i32>(M.r32(hi + 4));
    i32 n = 0;
    for (i32 x = x0; x <= x1; ++x)
        for (i32 z = z0; z <= z1; ++z) {
            if (x < 0 || z < 0 || x >= 150 || z >= 150) { ++badWrites; continue; }
            const u32 rec = node + 0xC + 12u * static_cast<u32>(n), head = cellHead(x, z), old = M.r32(head);
            M.w32(rec + 4, old); M.w32(rec, 0);
            if (old) M.w32(old, rec);
            M.w32(head, rec); ++n;
        }
    M.w32(node + 0x40, static_cast<u32>(n));
    M.w32(node + 0x3C, ((((static_cast<u32>(z1) << 8) + static_cast<u32>(x1)) << 8) + static_cast<u32>(z0)) * 256u + static_cast<u32>(x0));
}
// 98A3D0
static void unregisterCells(u32 node) {
    const u32 key = M.r32(node + 0x3C);
    const i32 z0 = static_cast<u8>(key >> 8), z1 = static_cast<i32>(key >> 24), x0 = static_cast<u8>(key), x1 = static_cast<u8>(key >> 16);
    const i32 n = static_cast<i32>(M.r32(node + 0x40));
    for (i32 i = 0; i < n; ++i) {
        const u32 rec = node + 0xC + 12u * static_cast<u32>(i), prev = M.r32(rec), next = M.r32(rec + 4);
        if (prev) M.w32(prev + 4, next);
        if (next) M.w32(next, prev);
    }
    i32 i = 0;
    for (i32 x = x0; x <= x1; ++x)
        for (i32 z = z0; z <= z1; ++z, ++i) {
            const u32 head = cellHead(x, z), rec = node + 0xC + 12u * static_cast<u32>(i);
            if (M.r32(head) == rec) M.w32(head, M.r32(rec + 4));
        }
    M.w32(node + 0x40, 0);
}
CallRet Mock::call(u32 target, u32 ecx, const u32* args, int, int, u32 edx, u32) {
    if (target == ::game::exe::fn::hit::space) return {gridBase, 0.0};
    if (target == ::game::exe::fn::other::BSP_SpatialIndex_UnregisterNodeCells) { (void)ecx; unregisterCells(edx); return {0, 0.0}; }
    if (target == ::game::exe::fn::other::BSP_SpatialIndex_RegisterNodeCells) { registerCells(edx, args[0], args[1]); return {0, 0.0}; }
    std::printf("FAIL: unexpected call %08X\n", target); std::exit(2);
}
// the node: records {prev, next, node} at +C, +18, +24, +30 (0x4E6480 writes the node at +14 +20 +2C +38), box +13C / +148
struct Node { u32 a; float x, z, h; bool loose; };
static std::vector<Node> g_nodes;
static void cellsOf(float x, float z, u32 out) { const u32 mk = M.local_mark(), p = M.local(12); M.wf(p, x); M.wf(p + 4, 0); M.wf(p + 8, z); spatial_cell_of_point_98ad60(M, out, p); M.local_release(mk); }
static void attach(float x, float z, float h) {           // 98BA10: a node over more than 2 cells goes to the loose list
    const u32 a = alloc(0x160);
    for (u32 k = 0; k < 4; ++k) M.w32(a + 0x14 + 12 * k, a);
    M.wf(a + 0x13C, x - h); M.wf(a + 0x140, -5); M.wf(a + 0x144, z - h); M.wf(a + 0x148, x + h); M.wf(a + 0x14C, 5); M.wf(a + 0x150, z + h);
    const u32 mk = M.local_mark(), lo = M.local(8), hi = M.local(8);
    cellsOf(x - h, z - h, lo); cellsOf(x + h, z + h, hi);
    const bool loose = static_cast<i32>(M.r32(hi)) - static_cast<i32>(M.r32(lo)) > 1 || static_cast<i32>(M.r32(hi + 4)) - static_cast<i32>(M.r32(lo + 4)) > 1;
    if (!loose) { M.call(::game::exe::fn::other::BSP_SpatialIndex_RegisterNodeCells, gridBase, std::vector<u32>{lo, hi}.data(), 2, RET_VOID, a); }
    M.local_release(mk);
    g_nodes.push_back({a, x, z, h, loose});
}
// a query as 98B130: cells of the box, min clamped >= 0, max <= 149, every list, exact box test; loose g_nodes are always tested
static std::vector<u32> query(float x, float z, float r) {
    const u32 mk = M.local_mark(), lo = M.local(8), hi = M.local(8);
    cellsOf(x - r, z - r, lo); cellsOf(x + r, z + r, hi);
    i32 x0 = std::max<i32>(0, static_cast<i32>(M.r32(lo))), z0 = std::max<i32>(0, static_cast<i32>(M.r32(lo + 4)));
    i32 x1 = std::min<i32>(149, static_cast<i32>(M.r32(hi))), z1 = std::min<i32>(149, static_cast<i32>(M.r32(hi + 4)));
    M.local_release(mk);
    std::vector<u32> got;
    for (i32 cx = x0; cx <= x1; ++cx)
        for (i32 cz = z0; cz <= z1; ++cz)
            for (u32 rec = M.r32(cellHead(cx, cz)); rec; rec = M.r32(rec + 4)) {
                const u32 n = M.r32(rec + 8);
                if (M.rf(n + 0x13C) <= x + r && M.rf(n + 0x148) >= x - r && M.rf(n + 0x144) <= z + r && M.rf(n + 0x150) >= z - r) got.push_back(n);
            }
    for (const Node& n : g_nodes) if (n.loose && n.x - n.h <= x + r && n.x + n.h >= x - r && n.z - n.h <= z + r && n.z + n.h >= z - r) got.push_back(n.a);
    std::sort(got.begin(), got.end()); got.erase(std::unique(got.begin(), got.end()), got.end());
    return got;
}
static std::vector<u32> brute(float x, float z, float r) {
    std::vector<u32> w;
    for (const Node& n : g_nodes) if (n.x - n.h <= x + r && n.x + n.h >= x - r && n.z - n.h <= z + r && n.z + n.h >= z - r) w.push_back(n.a);
    std::sort(w.begin(), w.end()); return w;
}
static void border(float bx, float by) { M.wf(::game::exe::var::data::data_E0826C, bx); M.wf(::game::exe::var::data::data_E08270, by); }
static void fresh() {
    std::fill(heap.begin(), heap.end(), 0); heapTop = kHeap; g_nodes.clear(); badWrites = 0;
    gridBase = alloc(0x84 + 4 * 150 * 150); g_grid = GridState{};
}
static int queriesWrong(std::mt19937& rng, float half, int n) {
    std::uniform_real_distribution<float> p(-half, half), r(50.0f, 3000.0f);
    int wrong = 0;
    for (int i = 0; i < n; ++i) { const float x = p(rng), z = p(rng), rr = r(rng); if (query(x, z, rr) != brute(x, z, rr)) ++wrong; }
    return wrong;
}
static u32 exeCell(float p) {                               // 0x98AD60 for one coordinate: fdiv double 400, fstp float, floor, _ftol, + 4Bh
    const float q = static_cast<float>(static_cast<double>(p) / 400.0);
    return static_cast<u32>(static_cast<int64_t>(std::floor(static_cast<double>(q)))) + 0x4Bu;
}
int main() {
    std::mt19937 rng(22122026);
    // 1 a stock map (IJN12 of the game: 12000 x 21000): cell 400, every cell as the exe's inside +-30 km
    fresh(); border(12000, 21000);
    { int diff = 0; std::uniform_real_distribution<float> p(-29999.0f, 29999.0f);
      for (int i = 0; i < 20000; ++i) { const float x = p(rng), z = p(rng); const u32 mk = M.local_mark(), o = M.local(8); cellsOf(x, z, o); if (M.r32(o) != exeCell(x) || M.r32(o + 4) != exeCell(z)) ++diff; M.local_release(mk); }
      CHECK(g_grid.cell == 400.0f && diff == 0, "stock border: cell %.0f, %d cells differ from the exe's", g_grid.cell, diff); }
    { const u32 o = M.local(8); const u32 nan = 0x7FC00000u; const u32 p = M.local(12); M.w32(p, nan); M.w32(p + 8, nan); spatial_cell_of_point_98ad60(M, o, p); CHECK(M.r32(o) == 0x4Bu && M.r32(o + 4) == 0x4Bu, "NaN: cell %u", M.r32(o)); M.local_release(kLocal); }
    // 2 IJN12 of the scale layer (80000 x 99000), its I-400 at (-31482, -47542): in the grid, no write outside it
    fresh(); border(80000, 99000); attach(-31482.5f, -47542.4f, 70.0f); attach(38150.3f, -41688.7f, 70.0f);
    CHECK(badWrites == 0, "IJN12 scale: %u cell writes outside the grid (the B20.51 STOP)", badWrites);
    CHECK(g_grid.cell >= 99000.0f * 1.1f / 150.0f, "IJN12 scale: cell %.0f m does not cover the border", g_grid.cell);
    CHECK(query(-31482.5f, -47542.4f, 200.0f).size() == 1, "IJN12 scale: the I-400 is not found by a query at its place");
    // 2b the other B20.51 STOPs at the same place: USN13 (Truk, 100000 x 100000, unit at -48464 -47073) and JM05 (Port Moresby, 99000 x 97000, 49082 -30513)
    fresh(); border(100000, 100000); attach(-48464.4f, -47073.0f, 60.0f);
    CHECK(badWrites == 0 && query(-48464.4f, -47073.0f, 100.0f).size() == 1, "USN13 scale: %u writes outside the grid", badWrites);
    fresh(); border(99000, 97000); attach(49081.5f, -30513.2f, 60.0f);
    CHECK(badWrites == 0 && query(49081.5f, -30513.2f, 100.0f).size() == 1, "JM05 scale: %u writes outside the grid", badWrites);
    // 3 a 200 km carrier map: 3000 units out to the border and 10 % beyond; every query as the brute force
    fresh(); border(200000, 200000);
    { std::uniform_real_distribution<float> p(-110000.0f, 110000.0f), h(5.0f, 150.0f); for (int i = 0; i < 3000; ++i) attach(p(rng), p(rng), h(rng)); }
    CHECK(badWrites == 0, "200 km: %u cell writes outside the grid", badWrites);
    CHECK(g_grid.outside == 0, "200 km: %u points beyond the grid of the scene's own border", g_grid.outside);
    { const int w = queriesWrong(rng, 115000.0f, 600); CHECK(w == 0, "200 km: %d of 600 queries differ from the brute force", w); }
    { int most = 0; for (i32 c = 0; c < 150 * 150; ++c) { int k = 0; for (u32 r = M.r32(gridBase + 0x84 + 4u * static_cast<u32>(c)); r; r = M.r32(r + 4)) ++k; most = std::max(most, k); }
      CHECK(most <= 12, "200 km: %d g_nodes in one cell (units piled into the edge cells?)", most); }
    // 4 g_nodes registered before the border was read (cell 400) move when it changes; queries stay exact
    fresh(); border(12000, 21000);
    { std::uniform_real_distribution<float> p(-29000.0f, 29000.0f); for (int i = 0; i < 800; ++i) attach(p(rng), p(rng), 30.0f); }
    border(200000, 200000);
    { const int w = queriesWrong(rng, 30000.0f, 400); CHECK(w == 0 && g_grid.moved == 800, "border change: %d of 400 queries wrong, %u of 800 g_nodes moved", w, g_grid.moved); }
    // 5 the safety: a point far beyond the grid of its border is put in the edge cell and counted, never written outside
    fresh(); border(200000, 200000); attach(500000.0f, -480000.0f, 20.0f);
    CHECK(badWrites == 0 && g_grid.outside > 0, "beyond the grid: %u writes outside, %u counted", badWrites, g_grid.outside);
    CHECK(query(500000.0f, -480000.0f, 100.0f).size() == 1, "beyond the grid: the node in the edge cell is not found");
    std::printf("spatial_grid: %d checks, %s\n", g_cases, g_fail ? "FAILED" : "all hold");
    return g_fail ? 1 : 0;
}
