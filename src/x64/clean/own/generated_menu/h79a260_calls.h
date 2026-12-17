#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h79a260_types.h"

namespace game::h79a260 {
constexpr u32 kTable_HudMovieCamera = game::exe::var::rdata::rdata_D04750;   // table of functions
constexpr u32 kTable_HudMovieCamera_ = game::exe::var::rdata::rdata_D04738;   // table of functions
constexpr u32 kTable_HudMovieCamera__ = game::exe::var::rdata::rdata_D04730;   // table of functions
constexpr u32 kTable_HudMovieCamera___ = game::exe::var::rdata::rdata_D04718;   // table of functions
inline Ref<Object_5>& g_1090AB0 = global<Ref<Object_5>>(game::exe::var::timer);
namespace exe {
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, game::exe::fn::other::BSP_RandomThreads_Seed, self, edx_); }
inline s32 CameraMover_DestructBase(Word self) { return callVia<s32>(k3_0042A830, game::exe::fn::camera::BSP_CameraMover_DestructBase, self); }
inline s32 MovieCameraTrack_Destruct(Word self) { return callVia<s32>(k3_0079A190, game::exe::fn::camera::MovieCameraTrack_Destruct, self); }
}
}
