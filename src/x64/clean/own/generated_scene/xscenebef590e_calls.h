// xscenebef590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebef590e_types.h"

namespace game::xscenebef590e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_MemoryStream = 0xD642C0;   // table of functions
constexpr u32 kTable_PhysicalStream = 0xD5C104;   // table of functions
inline s32& g_109DBA0 = global<s32>(0x109DBA0);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline Object_5* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_5*>(k3_00BEF6D0, 0xBEF6D0, self); }
inline MemoryStream* MemoryBacking_Construct(Word self, Word a1) { return callVia<MemoryStream*>(k3_008D43C0, 0x8D43C0, self, {a1}); }
}
}
