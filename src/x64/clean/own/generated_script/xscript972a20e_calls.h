// xscript972a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript972a20e_types.h"

namespace game::xscript972a20e {
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_enter = game::exe::var::text::enter;   // "enter"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_entityName = game::exe::var::text::entityName;   // "entityName"
constexpr u32 kText_entityType = game::exe::var::text::entityType;   // "entityType"
constexpr u32 kText_event = game::exe::var::text::event;   // "event"
constexpr u32 kText_message = game::exe::var::text::message;   // "message"
constexpr u32 kText_messageType = game::exe::var::text::messageType;   // "messageType"
constexpr u32 kText_playerIndex = game::exe::var::text::playerIndex;   // "playerIndex"
constexpr u32 kText_stock = game::exe::var::text::stock;   // "stock"
constexpr u32 kText_vehicleClass = game::exe::var::text::vehicleClass;   // "vehicleClass"
constexpr u32 kText_zoneName = game::exe::var::text::zoneName;   // "zoneName"
namespace exe {
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::files::BSP_ArchiveReader_LoadStringSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::saved::loadNumbers, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet, self, edx_, {a1, a2}); }
}
}
