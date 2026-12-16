#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h98f900_types.h"

namespace game::h98f900 {
constexpr u32 kTable_vtable_D1D46C = game::exe::var::rdata::rdata_D1D46C;   // table of functions
namespace exe {
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
