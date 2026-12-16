#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h79a260_types.h"

namespace game::h79a260 {
constexpr u32 kTable_HudMovieCamera = 0xD04750;   // table of functions
constexpr u32 kTable_HudMovieCamera_ = 0xD04738;   // table of functions
constexpr u32 kTable_HudMovieCamera__ = 0xD04730;   // table of functions
constexpr u32 kTable_HudMovieCamera___ = 0xD04718;   // table of functions
inline Ref<Object_5>& g_1090AB0 = global<Ref<Object_5>>(0x1090AB0);
namespace exe {
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, 0xBD2FD0, self, edx_); }
inline s32 CameraMover_DestructBase(Word self) { return call<s32>(0x42A830, self); }
inline s32 MovieCameraTrack_Destruct(Word self) { return callVia<s32>(k3_0079A190, 0x79A190, self); }
}
}
