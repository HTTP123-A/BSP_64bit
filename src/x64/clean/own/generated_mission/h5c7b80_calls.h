#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5c7b80_types.h"

namespace game::h5c7b80 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
namespace exe {
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 function_576740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00576740, game::exe::fn::other::fn_576740, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionRecordHeader_Assign(Word self, Word a1) { return callVia<s32>(k3_005C5470, game::exe::fn::script::BSP_MissionRecordHeader_Assign, self, {a1}); }
inline s32 function_5C6790(Word self, Word a1) { return callVia<s32>(k3_005C6790, game::exe::fn::other::fn_5C6790, self, {a1}); }
}
}
