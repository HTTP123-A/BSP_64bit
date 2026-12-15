// xscript972a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript972a20e_types.h"

namespace game::xscript972a20e {
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_enter = 0xD1B1B0;   // "enter"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_entityName = 0xD1B1E8;   // "entityName"
constexpr u32 kText_entityType = 0xD1B1DC;   // "entityType"
constexpr u32 kText_event = 0xD04D5C;   // "event"
constexpr u32 kText_message = 0xCE49A4;   // "message"
constexpr u32 kText_messageType = 0xD1B1F4;   // "messageType"
constexpr u32 kText_playerIndex = 0xCF9D28;   // "playerIndex"
constexpr u32 kText_stock = 0xCF86B8;   // "stock"
constexpr u32 kText_vehicleClass = 0xD1B1C4;   // "vehicleClass"
constexpr u32 kText_zoneName = 0xD1B1B8;   // "zoneName"
namespace exe {
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x970FF0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9722D0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x972390, self, edx_, {a1, a2}); }
}
}
