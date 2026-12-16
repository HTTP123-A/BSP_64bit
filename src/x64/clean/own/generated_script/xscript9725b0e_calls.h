// xscript9725b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9725b0e_types.h"

namespace game::xscript9725b0e {
constexpr u32 kText_attackType = 0xD1B16C;   // "attackType"
constexpr u32 kText_attacker = 0xD1B178;   // "attacker"
constexpr u32 kText_attackerPlayerIndex = 0xD1B158;   // "attackerPlayerIndex"
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_damageCaused = 0xD1B148;   // "damageCaused"
constexpr u32 kText_fireCaused = 0xD1B13C;   // "fireCaused"
constexpr u32 kText_leakCaused = 0xD1B130;   // "leakCaused"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_targetDevice = 0xD1B184;   // "targetDevice"
namespace exe {
inline s32 Subscription_LoadMinMax(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096AAD0, 0x96AAD0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x970FF0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9722D0, self, edx_, {a1, a2}); }
}
}
