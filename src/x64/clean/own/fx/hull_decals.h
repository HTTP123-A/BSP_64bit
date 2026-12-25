// hull_decals.h - hull damage decals, game side (module "hull_decals", own/fx/hull_decals.cpp; the marks, the merging and the wire format:
// renderer/src/host_dx11/hull_decal_packet.h; the drawing: renderer/src/host_dx11/bsp_r4host_hulldecal.inl).
// ships/hits.cpp takeHit calls onHit() for each hit on a surface ship; the module keeps the marks in ship-local metres of the physics body and
// sends them, with each damaged ship's pose, after every game update (wrap of 0x4C40A0) to a renderer that sets kHostCapHullDecals.
// Switch: bsp_ultra.ini [damage_fx] hull_decals=1 (absent or 0: onHit returns at once, nothing is wrapped or sent). Read only: nothing of the
// game is written, the simulation does not change (the marks are a picture of the hits the game already decided).
// Video menu (own/menu/options/video_model.h of branch vmenu; bsp_ultra.ini keys, shipped value = default): one row on the Graphics page,
//   need bit kNeedHullDecals = 2048 (grey until this branch is merged; then add it to kBuilt):
//     {"hull_decals", kGraphics, kRowChoice, "Battle damage on hulls", "Shell holes, scorch and soot where hits land on a ship",
//      {{"Off", {{"damage_fx.hull_decals", "0"}}}, {"Low", {{"damage_fx.hull_decals", "1"}, {"damage_fx.quality", "1"}}},
//       {"Medium", {{"damage_fx.hull_decals", "1"}, {"damage_fx.quality", "2"}}}, {"High", {{"damage_fx.hull_decals", "1"}, {"damage_fx.quality", "3"}}}},
//      2, {1, 2, 2, 3}, nullptr, nullptr, kNeedHullDecals},
//   Takes effect after a restart of the game (the keys are read once at start). Cost on the 3080: < 0.1 ms with a few damaged ships near (estimate).
#pragma once
#include <cstdint>
#include "../shared/exe_fields.h"
#include "../../../renderer/src/host_dx11/hull_decal_packet.h"

namespace hull_decals {
constexpr uint32_t kRepairAt = offsetof(exe_fields::Ship, repair);    // unit + this: the ship's Repair; its fire is asked of the game (fn_939F70, as fx/fire_fx.cpp), never read here (ships/hits.cpp asserts the place)
const hulldecal::Settings& settings();
// a hit on a surface ship: unit = its address; place = world point (m); way = the shot's velocity (world; any length); kind = hulldecal::Kind;
// calibreMm 0 = unknown (then sized from damage); fire = the hit started a fire; beam = the class's beam (m)
void onHit(uint32_t unit, const float place[3], const float way[3], uint8_t kind, float calibreMm, float damage, bool fire, float beam);
struct Counts { unsigned hits, decals, merged, folded, ships, packets, refused; };
Counts counts();
}  // namespace hull_decals
