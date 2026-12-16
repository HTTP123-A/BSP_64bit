// xai9bafc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bafc0e_types.h"

namespace game::xai9bafc0e {
constexpr u32 kTable_BotTaskLeaveAlone = 0xD20658;   // table of functions
constexpr u32 kTable_BotTaskPullUp = 0xD20568;   // table of functions
constexpr u32 kTable_BotTaskTightTurn = 0xD205E0;   // table of functions
constexpr u32 kText_leavealone = 0xD206C0;   // "leavealone"
constexpr u32 kText_left = 0xD20368;   // "left"
constexpr u32 kText_pullup = 0xD205D4;   // "pullup"
constexpr u32 kText_refPitch = 0xD20350;   // "refPitch"
constexpr u32 kText_safePitch = 0xD2035C;   // "safePitch"
constexpr u32 kText_started = 0xD20348;   // "started"
constexpr u32 kText_tightturn = 0xD2064C;   // "tightturn"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline s32 BotTaskConditioned_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BA830, 0x9BA830, self, {a1, a2}); }
inline s32 BotTaskConditioned_DestructBody(Word self) { return callVia<s32>(k3_009BAF60, 0x9BAF60, self); }
inline BotTaskPullUp* BotTaskPullUp_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskPullUp*>(k3_009BB180, 0x9BB180, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
