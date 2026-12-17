// xscript96e850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript96e850e_types.h"

namespace game::xscript96e850e {
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_exited = game::exe::var::text::exited;   // "exited"
constexpr u32 kText_lastAttacker = game::exe::var::text::lastAttacker;   // "lastAttacker"
constexpr u32 kText_lastAttackerPlayerIndex = game::exe::var::text::lastAttackerPlayerIndex;   // "lastAttackerPlayerIndex"
namespace exe {
inline s32 ArchiveWriter_SaveEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E3A0, game::exe::fn::files::BSP_ArchiveWriter_SaveEntitySet, self, edx_, {a1, a2}); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, game::exe::fn::files::BSP_ArchiveWriter_SaveIntSet, self, edx_, {a1, a2}); }
inline s32 ArchiveWriter_SaveBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E520, game::exe::fn::files::BSP_ArchiveWriter_SaveBoolSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009722D0, game::exe::fn::saved::loadNumbers, self, edx_, {a1, a2}); }
}
}
