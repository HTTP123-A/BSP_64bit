// xoceanbb0c90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanbb0c90_types.h"

namespace game::xoceanbb0c90 {
constexpr u32 kTable_CoastMesh = 0xD640E4;   // table of functions
constexpr u32 kText_coast1_dat = 0xD640FC;   // "coast1.dat"
constexpr u32 kText_foamcoast_dds = 0xD64108;   // "foamcoast.dds"
constexpr u32 kText_foamwave_dds = 0xD64118;   // "foamwave.dds"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 WeakOwner_Construct(Word self) { return callVia<s32>(k3_00925490, 0x925490, self); }
inline s32 WeakOwner_Destroy(Word self) { return callVia<s32>(k3_00925540, 0x925540, self); }
}
}
