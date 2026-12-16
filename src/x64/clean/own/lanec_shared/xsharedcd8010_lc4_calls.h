// xsharedcd8010_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8010_lc4_types.h"

namespace game::xsharedcd8010_lc4 {
constexpr u32 kText_cAmbientLight = 0xD62F04;   // "cAmbientLight"
inline u8& g_109010C = global<u8>(0x109010C);
inline s32& g_1090110 = global<s32>(0x1090110);
inline s32& g_1090114 = global<s32>(0x1090114);
inline s32& g_1090118 = global<s32>(0x1090118);
inline s32& g_109DB84 = global<s32>(0x109DB84);
namespace exe {
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, 0x6FAC20, self); }
}
}
