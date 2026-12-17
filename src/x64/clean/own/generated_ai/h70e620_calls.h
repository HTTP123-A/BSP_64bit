#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h70e620_types.h"

namespace game::h70e620 {
constexpr u32 kText_dist = game::exe::var::text::dist;   // "dist"
constexpr u32 kText_leader = game::exe::var::text::leader;   // "leader"
constexpr u32 kText_maxSpeed = game::exe::var::text::maxSpeed;   // "maxSpeed"
constexpr u32 kText_relativePosition = game::exe::var::text::relativePosition;   // "relativePosition"
constexpr u32 kText_shape = game::exe::var::text::shape;   // "shape"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_unitID = game::exe::var::text::unitID;   // "unitID"
constexpr u32 kText_unitList = game::exe::var::text::unitList;   // "unitList"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEB488;   // "x"
constexpr u32 kText_z = game::exe::var::rdata::rdata_CFD718;   // "z"
namespace exe {
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
}
}
