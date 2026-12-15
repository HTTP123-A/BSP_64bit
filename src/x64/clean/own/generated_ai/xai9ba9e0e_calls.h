// xai9ba9e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9ba9e0e_types.h"

namespace game::xai9ba9e0e {
constexpr u32 kTable_BotTask = 0xD20500;   // table of functions
constexpr u32 kTable_BotTaskConditioned = 0xD20388;   // table of functions
constexpr u32 kTable_BotTaskGainAltitude = 0xD20480;   // table of functions
constexpr u32 kText_alt = 0xD204F8;   // "alt"
constexpr u32 kText_gainaltitude = 0xD204E8;   // "gainaltitude"
constexpr u32 kText_stage = 0xD20474;   // "stage"
constexpr u32 kText_target = 0xCFD964;   // "target"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return call<s32>(0x99C6F0, self, {a1, a2}); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return call<s32>(0x99D060, self, {a1}); }
inline s32 BotTaskImmelmann_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9BA960, self, {a1, a2}); }
inline BotTaskGainAltitude* BotTaskGainAltitude_ConstructFromStream(Word self, Word a1, Word a2) { return call<BotTaskGainAltitude*>(0x9BAAB0, self, {a1, a2}); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
}
}
