// xshared6f95b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6f95b0_types.h"

namespace game::xshared6f95b0 {
constexpr u32 kTable_CG = 0xCF88F8;   // table of functions
constexpr u32 kTable_CommandClass = 0xCFB378;   // table of functions
constexpr u32 kTable_SessionMessage = 0xCF9324;   // table of functions
constexpr u32 kTable_vtable_CFB978 = 0xCFB978;   // table of functions
inline Ref<Object_2>& g_E19A70 = global<Ref<Object_2>>(0xE19A70);
inline s32& g_E19A98 = global<s32>(0xE19A98);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 TMPL_DList_EraseNode(Word self, Word a1) { return call<s32>(0x522B70, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 UnitVehicleBase_Destruct(Word self) { return call<s32>(0x81F3A0, self); }
}
}
