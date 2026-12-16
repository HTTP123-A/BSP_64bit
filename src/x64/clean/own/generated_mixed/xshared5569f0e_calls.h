// xshared5569f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared5569f0e_types.h"

namespace game::xshared5569f0e {
constexpr u32 kTable_CG = 0xCEED00;   // table of functions
constexpr u32 kTable_HudMapScreen = 0xCEFFE8;   // table of functions
constexpr u32 kTable_VoiceLine = 0xCF0DD0;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0990, 0x4D0990, self, {a1, a2, a3}); }
inline s32 function_5B5DF0(Word self) { return call<s32>(0x5B5DF0, self); }
inline VoiceLine* function_5B62D0(Word self) { return call<VoiceLine*>(0x5B62D0, self); }
inline VoiceLine* function_5B7050(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<VoiceLine*>(k3_005B7050, 0x5B7050, self, edx_, {a1, a2, a3, a4}); }
inline VoiceLine* function_5B7980(Word a1, Word a2, Word a3) { return callVia<VoiceLine*>(k3_005B7980, 0x5B7980, 0, {a1, a2, a3}); }
inline s32 function_5B7E60(Word a1, Word a2, Word a3) { return call<s32>(0x5B7E60, 0, {a1, a2, a3}); }
inline VoiceLine* function_5B8170(Word self, Word a1, Word a2, Word a3) { return callVia<VoiceLine*>(k3_005B8170, 0x5B8170, self, {a1, a2, a3}); }
inline VoiceLine* function_5B8260(Word self, Word a1, Word a2, Word a3) { return call<VoiceLine*>(0x5B8260, self, {a1, a2, a3}); }
inline s32 function_5B9C60() { return callVia<s32>(k3_005B9C60, 0x5B9C60, 0); }
}
}
