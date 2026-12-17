#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8346e0_types.h"

namespace game::h8346e0 {
inline Ref<RadarEntry>& g_radars = global<Ref<RadarEntry>>(game::exe::var::data::data_109FF90);          // of our mod: 2048 entries, the place comes from the address of the ship
inline float& g_radarAngleStep = global<float>(game::exe::var::rdata::rdata_CE1FCC);
constexpr u32 kText_csavar_1 = game::exe::var::text::csavar_1;   // "csavar_1" = screw
constexpr u32 kText_csavar_2 = game::exe::var::text::csavar_2;   // "csavar_2"
constexpr u32 kText_csavar_3 = game::exe::var::text::csavar_3;   // "csavar_3"
constexpr u32 kText_csavar_4 = game::exe::var::text::csavar_4;   // "csavar_4"
constexpr u32 kText_rudder = game::exe::var::text::rudder;   // "rudder"
constexpr u32 kText_rudder_1 = game::exe::var::text::rudder_1;   // "rudder_1"
constexpr u32 kText_rudder_2 = game::exe::var::text::rudder_2;   // "rudder_2"
constexpr u32 kText_radar_1 = game::exe::var::text::radar_1;   // "radar_1"
constexpr u32 kText_radar_2 = game::exe::var::text::radar_2;   // "radar_2"
constexpr u32 kText_radar_3 = game::exe::var::text::radar_3;   // "radar_3"
namespace exe {
inline u32 Model_FindNoteNode(Word self, Word a1) { return callVia<u32>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
}
}
