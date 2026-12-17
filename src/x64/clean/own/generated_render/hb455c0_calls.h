#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb455c0_types.h"

namespace game::hb455c0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_MaterialRenderStates = game::exe::vtable::RenderStates;   // table of functions
constexpr u32 kTable_MaterialSamplerStates = game::exe::vtable::SamplerStates;   // table of functions
constexpr u32 kTable_MaterialThirdStates = game::exe::vtable::ThirdStates;   // table of functions
namespace exe {
inline void MaterialPass_SetEffectOwner(Word self, Word a1) { callVia<u32>(k3_00B172B0, game::exe::fn::render::BSP_MaterialPass_SetEffectOwner, self, {a1}); }
inline void MaterialRenderRows_Copy(Word self, Word a1) { callVia<u32>(k3_00B41C10, game::exe::fn::render::BSP_MaterialRenderRows_Copy, self, {a1}); }
inline void MaterialThirdRows_Copy_Provisional(Word self, Word a1) { callVia<u32>(k3_00B41CE0, game::exe::fn::render::BSP_MaterialThirdRows_Copy_Provisional, self, {a1}); }
inline void MaterialSamplerRows_Copy(Word self, Word a1) { callVia<u32>(k3_00B41DD0, game::exe::fn::render::BSP_MaterialSamplerRows_Copy, self, {a1}); }
inline void MaterialPassPairs_Copy(Word self, Word other) { callVia<u32>(k3_00B41E80, game::exe::fn::render::BSP_MaterialPassPairs_Copy, self, {other}); }
inline s32 MaterialPassBinding_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B44690, game::exe::fn::render::BSP_MaterialPassBinding_Construct, self, {a1, a2, a3}); }
}
}
