// xscript96e850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript96e850e_types.h"

namespace game::xscript96e850e {
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_exited = 0xD0E344;   // "exited"
constexpr u32 kText_lastAttacker = 0xD1B0B8;   // "lastAttacker"
constexpr u32 kText_lastAttackerPlayerIndex = 0xD1B0A0;   // "lastAttackerPlayerIndex"
namespace exe {
inline s32 ArchiveWriter_SaveEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E3A0, 0x96E3A0, self, edx_, {a1, a2}); }
inline s32 ArchiveWriter_SaveIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E460, 0x96E460, self, edx_, {a1, a2}); }
inline s32 ArchiveWriter_SaveBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096E520, 0x96E520, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadIntSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9722D0, self, edx_, {a1, a2}); }
}
}
