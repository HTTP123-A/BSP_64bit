// large_bodies_test.cpp - more than 30 islands and long runways in the hit grid (xscene98a500e 98BA10 / 98A500, gw_world2.h 98ADD0, xscene418140e 42D450).
#include "guest_env.h"
#include "../../../../game/world/game_world/src/gw_world2.h"
#include "../../own/generated_scene/xscene98a500e_01.cpp"
#include "../../own/generated_scene/xscene418140e_01.cpp"
#include "../../own/generated_scene/xscene972f00e_01.cpp"
namespace fn = ::game::exe::fn; namespace s = game::xscene98a500e;
static std::vector<u32> seen;
static u32 body() { const u32 n = block(0x200), pose = block(0x200); word(n + 0x4C) = pose; return n; }
static void shootThrough(u32 grid) {
    seen.clear(); GuestEnv<gw::CallRet> e; stub(fn::hit::traceInTree, [](Cpu& c) { seen.push_back(c.ecx); answer(c, 0); }); stub(fn::other::BSP_Geometry_SegmentOverlapsAabb, [](Cpu& c) { answer(c, 1); });
    gw::spatial_query_segment_98add0(e, grid, block(12), block(12), 0, block(0x54), 0);
}
TEST("forty islands in one scene") {
    guest_test::lenient = true; static int wide = 0; stub(fn::other::BSP_SpatialIndex_CellOfPoint, [](Cpu& c) { word(c.ecx) = wide ? (wide = 3 - wide, wide == 2 ? 0 : 9) : 0; word(c.ecx + 4) = 0; answer(c, c.ecx); });
    const u32 grid = block(0x16018), other = block(0x16018); auto* g = ::game::pointer<s::SpatialIndex>(grid); auto* o = ::game::pointer<s::SpatialIndex>(other); std::vector<u32> bodies;
    game::xscene418140e::SpatialIndex_Construct(::game::pointer<game::xscene418140e::SpatialIndex>(grid)); game::xscene418140e::SpatialIndex_Construct(::game::pointer<game::xscene418140e::SpatialIndex>(other));
    for (int i = 0; i < 40; ++i) { bodies.push_back(body()); wide = 1; s::SpatialIndex_AttachNode(g, ::game::pointer<s::SpatialNode>(bodies.back()), nullptr, 0, 0); }
    CHECK(word(grid + 0x80) == 30); wide = 0; shootThrough(grid); CHECK(seen == bodies); shootThrough(other); CHECK(seen.empty());
    for (const int i : {35, 3, 39}) { s::SpatialIndex_DetachNode(g, ::game::pointer<s::SpatialNode>(bodies[i])); bodies[i] = 0; }
    shootThrough(grid); std::sort(seen.begin(), seen.end()); std::sort(bodies.begin(), bodies.end()); CHECK(seen == std::vector<u32>(bodies.begin() + 3, bodies.end()));
    game::xscene418140e::SpatialIndex_Construct(::game::pointer<game::xscene418140e::SpatialIndex>(grid)); shootThrough(grid); CHECK(seen.empty());   // the next mission
}
