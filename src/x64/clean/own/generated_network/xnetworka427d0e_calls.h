// xnetworka427d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka427d0e_types.h"

namespace game::xnetworka427d0e {

namespace exe {
inline s32 XLiveVoice_RemoveRemoteTalker(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A49680, game::exe::fn::sound::BSP_XLiveVoice_RemoveRemoteTalker, self, {a1, a2}); }
inline s32 XLiveVoice_SetTalkerMuteListFlag(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::sound::BSP_XLiveVoice_SetTalkerMuteListFlag, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 XLiveVoice_IsRemoteTalking(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49840, game::exe::fn::sound::BSP_XLiveVoice_IsRemoteTalking, self, {a1, a2, a3}); }
}
}
