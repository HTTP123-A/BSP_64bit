// xai9bb820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bb820e_types.h"

namespace game::xai9bb820e {
constexpr u32 kTable_BotTaskBarrelRoll = 0xD206D0;   // table of functions
constexpr u32 kTable_BotTaskFlikFlak = 0xD20748;   // table of functions
constexpr u32 kTable_BotTaskSplitS = 0xD207C0;   // table of functions
constexpr u32 kTable_BotTaskTightTurn = 0xD205E0;   // table of functions
constexpr u32 kText_barrelRollSpeed = 0xD20374;   // "barrelRollSpeed"
constexpr u32 kText_barrelroll = 0xD2073C;   // "barrelroll"
constexpr u32 kText_left = 0xD20368;   // "left"
constexpr u32 kText_sign = 0xD20830;   // "sign"
constexpr u32 kText_spd = 0xD09548;   // "spd"
constexpr u32 kText_split_s = 0xD20828;   // "split s"
constexpr u32 kText_stage = 0xD20474;   // "stage"
constexpr u32 kText_started = 0xD20348;   // "started"
constexpr u32 kText_timer = 0xD06BE4;   // "timer"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotTaskConditioned_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BA830, 0x9BA830, self, {a1, a2}); }
inline s32 BotTaskPullUp_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9BAFC0, self, {a1, a2}); }
inline s32 BotTaskPullUp_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB180, 0x9BB180, self, {a1, a2}); }
inline BotTaskFlikFlak* BotTaskFlikFlak_Construct(Word self, Word a1, Word a2) { return callVia<BotTaskFlikFlak*>(k3_009BB910, 0x9BB910, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
}
}
