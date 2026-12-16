// xships6f8e70_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6f8e70_types.h"

namespace game::xships6f8e70 {
constexpr u32 kTable_CommandClass = game::exe::var::rdata::rdata_CFB378;   // table of functions
inline Ref<Object_3>& g_E19A70 = global<Ref<Object_3>>(game::exe::var::data::data_E19A70);
inline float& g_E19A7C = global<float>(game::exe::var::data::data_E19A7C);
inline float& g_E19A80 = global<float>(game::exe::var::data::data_E19A80);
inline float& g_E19A84 = global<float>(game::exe::var::data::data_E19A84);
inline float& g_E19A88 = global<float>(game::exe::var::data::data_E19A88);
inline u8& g_E19A8C = global<u8>(game::exe::var::data::data_E19A8C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TMPL_DList_EraseNode(Word self, Word a1) { return callVia<s32>(k3_00522B70, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, self, {a1}); }
}
}
