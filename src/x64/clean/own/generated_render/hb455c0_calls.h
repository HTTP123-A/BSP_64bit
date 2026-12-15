#pragma once
#include "hb455c0_types.h"

namespace game::hb455c0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_MaterialRenderStates = 0xD61A2C;   // table of functions
constexpr u32 kTable_MaterialSamplerStates = 0xD61A34;   // table of functions
constexpr u32 kTable_MaterialThirdStates = 0xD61A3C;   // table of functions
namespace exe {
inline void MaterialPass_SetEffectOwner(Word self, Word a1) { call(0xB172B0, self, {a1}); }
inline void MaterialRenderRows_Copy(Word self, Word a1) { call(0xB41C10, self, {a1}); }
inline void MaterialThirdRows_Copy_Provisional(Word self, Word a1) { call(0xB41CE0, self, {a1}); }
inline void MaterialSamplerRows_Copy(Word self, Word a1) { call(0xB41DD0, self, {a1}); }
inline void MaterialPassPairs_Copy(Word self, Word other) { call(0xB41E80, self, {other}); }
inline s32 MaterialPassBinding_Construct(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB44690, self, {a1, a2, a3}); }
}
}
