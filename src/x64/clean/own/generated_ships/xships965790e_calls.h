// xships965790e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships965790e_types.h"

namespace game::xships965790e {
constexpr u32 kTable_EventParam = game::exe::vtable::Event;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_D1AF24;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_newLevel = game::exe::var::text::newLevel;   // "newLevel"
constexpr u32 kText_oldLevel = game::exe::var::text::oldLevel;   // "oldLevel"
constexpr u32 kText_party = game::exe::var::text::party;   // "party"
constexpr u32 kText_repairSetting = game::exe::var::text::repairSetting;   // "repairSetting"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 ArchiveWriter_SaveEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E3A0, game::exe::fn::files::BSP_ArchiveWriter_SaveEntitySet, self, edx_, {a1, a2}); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, game::exe::fn::files::BSP_ArchiveWriter_SaveIntSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009722D0, game::exe::fn::saved::loadNumbers, self, edx_, {a1, a2}); }
}
}
