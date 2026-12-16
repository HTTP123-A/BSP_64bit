// xscript9726d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9726d0e_types.h"

namespace game::xscript9726d0e {
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_duration = 0xCF7B2C;   // "duration"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_exited = 0xD0E344;   // "exited"
constexpr u32 kText_failureType = 0xD1B194;   // "failureType"
namespace exe {
inline s32 Subscription_LoadMinMax(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0096AAD0, 0x96AAD0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x970FF0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x972390, self, edx_, {a1, a2}); }
}
}
