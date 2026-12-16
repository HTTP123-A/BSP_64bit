// xshared74dd60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared74dd60e_types.h"

namespace game::xshared74dd60e {
constexpr u32 kTable_MetricStringData = 0xD01290;   // table of functions
constexpr u32 kTable_UnitLeakManager = 0xD00514;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = 0xD24F84;   // table of functions
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 function_A4D670(Word ebx_, Word a1, Word a2) { return callWith<s32>(0xA4D670, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline bool function_A53210(Word self) { return call<bool>(0xA53210, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LiveEffectReferences_Resize(Word self, Word a1) { return callVia<s32>(k3_004C9550, 0x4C9550, self, {a1}); }
inline s32 LandVehicle_DestructBody(Word self, Word ebx_) { return callWith<s32>(0x74DEB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return call<s32>(0x750820, self, {a1}); }
inline bool function_8DDF00(Word self, Word a1) { return callVia<bool>(k3_008DDF00, 0x8DDF00, self, {a1}); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, 0x959940, self); }
}
}
