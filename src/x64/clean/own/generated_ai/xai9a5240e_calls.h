// xai9a5240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a5240e_types.h"

namespace game::xai9a5240e {
constexpr u32 kTable_BotTaskDepthCharge = 0xD1F738;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge_ = 0xD1F734;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge__ = 0xD1F730;   // table of functions
constexpr u32 kText_DepthCharge = 0xCFA700;   // "DepthCharge"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline float PilotCommand_HeadingDiffFromLivePlane(Word self) { return callFloatVia(k3_009A19B0, 0x9A19B0, self); }
inline s32 BotApproachDepthCharge_ConstructWithStates(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A4DC0, 0x9A4DC0, self, {a1, a2}); }
inline s32 BotTaskDepthCharge_DestructBody(Word self) { return callVia<s32>(k3_009A67C0, 0x9A67C0, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
