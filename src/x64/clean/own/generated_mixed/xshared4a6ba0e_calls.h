// xshared4a6ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4a6ba0e_types.h"

namespace game::xshared4a6ba0e {
constexpr u32 kTable_PtrVectorOwner00CE6F68 = game::exe::var::rdata::rdata_CE6F68;   // table of functions
constexpr u32 kTable_ShipExplosion = game::exe::var::rdata::rdata_CE6DD4;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_E187BC = global<s32>(game::exe::var::data::data_E187BC);
inline s32& g_E187F0 = global<s32>(game::exe::var::data::data_E187F0);
inline s32& g_F8A71C = global<s32>(game::exe::var::data::data_F8A71C);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 PlanePart_Destruct(Word self) { return callVia<s32>(k3_004A82C0, game::exe::fn::planes::BSP_PlanePart_Destruct, self); }
inline s32 ShipPart_Destruct(Word self) { return callVia<s32>(k3_004ACFA0, game::exe::fn::ships::BSP_ShipPart_Destruct, self); }
inline u8 InputConfiguration_SetDeviceFlags(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u8>(k3_00699B80, game::exe::fn::camera::BSP_InputConfiguration_SetDeviceFlags, self, {a1, a2, a3, a4}); }
}
}
