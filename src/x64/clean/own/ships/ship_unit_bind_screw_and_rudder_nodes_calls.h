#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_unit_bind_screw_and_rudder_nodes_types.h"

namespace game::ships_ship_unit_bind_screw_and_rudder_nodes {
inline Ref<RadarEntry>& g_radars = global<Ref<RadarEntry>>(game::exe::var::data::data_109FF90);          // of our mod: 2048 entries, the place comes from the address of the ship
inline float& g_radarAngleStep = global<float>(game::exe::var::rdata::rdata_CE1FCC);
namespace exe {
inline u32 Model_FindNoteNode(Word self, Word a1) { return callVia<u32>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
}
}
