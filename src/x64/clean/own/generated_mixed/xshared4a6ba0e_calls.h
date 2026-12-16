// xshared4a6ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4a6ba0e_types.h"

namespace game::xshared4a6ba0e {
constexpr u32 kTable_PtrVectorOwner00CE6F68 = 0xCE6F68;   // table of functions
constexpr u32 kTable_ShipExplosion = 0xCE6DD4;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_E187BC = global<s32>(0xE187BC);
inline s32& g_E187F0 = global<s32>(0xE187F0);
inline s32& g_F8A71C = global<s32>(0xF8A71C);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 PlanePart_Destruct(Word self) { return call<s32>(0x4A82C0, self); }
inline s32 ShipPart_Destruct(Word self) { return call<s32>(0x4ACFA0, self); }
inline u8 InputConfiguration_SetDeviceFlags(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u8>(k3_00699B80, 0x699B80, self, {a1, a2, a3, a4}); }
}
}
