#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4a5850_types.h"

namespace game::h4a5850 {
constexpr u32 kTable_TrafficCellTree = 0xCE6860;   // table of functions
namespace exe {
inline u32 NativeStringVector_Size(Word self) { return callVia<u32>(k3_00427AC0, 0x427AC0, self); }
inline s32 BuoyClass_GetOrCreate(Word self) { return callVia<s32>(k3_00475710, 0x475710, self); }
inline s32 TrafficWeights_Normalize(Word self) { return callVia<s32>(k3_004809F0, 0x4809F0, self); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return call<s32>(0x4951A0, self, {a1}); }
inline s32 STL_Vector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x495AE0, self, {a1, a2}); }
inline s32 function_495C80(Word self, Word a1, Word a2) { return call<s32>(0x495C80, self, {a1, a2}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, 0x496920, self, {a1}); }
inline s32 function_4A48D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004A48D0, 0x4A48D0, self, {a1, a2, a3, a4, a5}); }
}
}
