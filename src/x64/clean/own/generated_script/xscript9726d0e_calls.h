// xscript9726d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9726d0e_types.h"

namespace game::xscript9726d0e {
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_duration = game::exe::var::text::duration;   // "duration"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_exited = game::exe::var::text::exited;   // "exited"
constexpr u32 kText_failureType = game::exe::var::text::failureType;   // "failureType"
namespace exe {
inline s32 Subscription_LoadMinMax(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096AAD0, game::exe::fn::script::BSP_Subscription_LoadMinMax, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00970FF0, game::exe::fn::files::BSP_ArchiveReader_LoadStringSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00972390, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet, self, edx_, {a1, a2}); }
}
}
