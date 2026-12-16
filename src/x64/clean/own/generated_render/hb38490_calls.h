#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb38490_types.h"

namespace game::hb38490 {

namespace exe {
inline s32 NativeShaderConstantRecord_DefaultConstruct_Provisional(Word self) { return callVia<s32>(k3_00B5BB40, game::exe::fn::render::BSP_NativeShaderConstantRecord_DefaultConstruct, self); }
inline s32 NativeSystemConstants_ReserveRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38390, game::exe::fn::render::BSP_NativeShaderConstantArray_Reserve16_Provisio, self, {a1}); }
}
}
