#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb192f0_types.h"

namespace game::hb192f0 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_Material = game::exe::var::rdata::rdata_D5E520;   // table of functions
inline s32& g_F8D408 = global<s32>(game::exe::var::data::data_F8D408);
inline Ref<Ref<Object_7>>& g_F8D40C = global<Ref<Ref<Object_7>>>(game::exe::var::data::data_F8D40C);
inline u32& g_F8D418 = global<u32>(game::exe::var::data::data_F8D418);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
}
}
