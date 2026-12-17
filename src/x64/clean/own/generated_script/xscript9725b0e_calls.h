// xscript9725b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9725b0e_types.h"

namespace game::xscript9725b0e {
constexpr u32 kText_attackType = game::exe::var::text::attackType;   // "attackType"
constexpr u32 kText_attacker = game::exe::var::text::attacker;   // "attacker"
constexpr u32 kText_attackerPlayerIndex = game::exe::var::text::attackerPlayerIndex;   // "attackerPlayerIndex"
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_damageCaused = game::exe::var::text::damageCaused;   // "damageCaused"
constexpr u32 kText_fireCaused = game::exe::var::text::fireCaused;   // "fireCaused"
constexpr u32 kText_leakCaused = game::exe::var::text::leakCaused;   // "leakCaused"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_targetDevice = game::exe::var::text::targetDevice;   // "targetDevice"
namespace exe {
inline s32 Subscription_LoadMinMax(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096AAD0, game::exe::fn::script::BSP_Subscription_LoadMinMax, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00970FF0, game::exe::fn::files::BSP_ArchiveReader_LoadStringSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009722D0, game::exe::fn::saved::loadNumbers, self, edx_, {a1, a2}); }
}
}
