// xaia216a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia216a0e_types.h"

namespace game::xaia216a0e {
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
namespace exe {
inline s32 function_A025A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A025A0, 0xA025A0, 0, {a1, a2, a3}); }
inline bool function_A05480(Word self, Word a1) { return callVia<bool>(k3_00A05480, 0xA05480, self, {a1}); }
inline s32 function_A16B60(Word self) { return call<s32>(0xA16B60, self); }
inline s32 function_A19200(Word self, Word a1) { return call<s32>(0xA19200, self, {a1}); }
inline s32 function_A19410(Word self, Word a1) { return call<s32>(0xA19410, self, {a1}); }
inline Object_3* function_A19780(Word self) { return call<Object_3*>(0xA19780, self); }
inline Object_3* function_A197A0(Word self) { return call<Object_3*>(0xA197A0, self); }
inline Object_3* function_A19880(Word self) { return call<Object_3*>(0xA19880, self); }
inline Object_3* function_A198A0(Word self) { return call<Object_3*>(0xA198A0, self); }
inline s32 function_A1B0D0(Word self, Word a1) { return call<s32>(0xA1B0D0, self, {a1}); }
inline s32 function_A1B130(Word self) { return call<s32>(0xA1B130, self); }
inline s32 function_A1B2E0(Word self, Word a1) { return call<s32>(0xA1B2E0, self, {a1}); }
inline s32 function_A1B360(Word self) { return call<s32>(0xA1B360, self); }
inline s32 function_A1DAC0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA1DAC0, self, {a1, a2, a3}); }
inline s32 function_A1F9C0(Word self) { return callVia<s32>(k3_00A1F9C0, 0xA1F9C0, self); }
inline s32 function_A214F0(Word self, Word a1) { return callVia<s32>(k3_00A214F0, 0xA214F0, self, {a1}); }
inline s32 function_A21C20(Word self, Word a1) { return callVia<s32>(k3_00A21C20, 0xA21C20, self, {a1}); }
inline Object_12* function_A21D90(Word self, Word a1) { return callVia<Object_12*>(k3_00A21D90, 0xA21D90, self, {a1}); }
inline Object_16* function_A21FB0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_16*>(0xA21FB0, self, {a1, a2, a3, a4}); }
inline Object_20* function_A223E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_20*>(0xA223E0, self, {a1, a2, a3, a4}); }
inline Object_22* function_A23360(Word self, Word a1) { return callVia<Object_22*>(k3_00A23360, 0xA23360, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_3* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_3*>(k3_00411700, 0x411700, self, {a1}); }
}
}
