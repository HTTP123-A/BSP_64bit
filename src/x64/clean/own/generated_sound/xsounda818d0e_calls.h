// xsounda818d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda818d0e_types.h"

namespace game::xsounda818d0e {
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
constexpr u32 kText_SOUND_EVENT_s_mem_d = game::exe::var::text::SOUND_EVENT_s_mem_d;   // "+SOUND EVENT <%s> mem %d"
inline Ref<Object_5>& g_F8BBD8 = global<Ref<Object_5>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 STL_SoundSampleTree_IncrementCheckedIterator(Word self) { return callVia<s32>(k3_00A81AD0, game::exe::fn::sound::STL_SoundSampleTree_IncrementCheckedIterator, self); }
inline s32 function_C2DDEE(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DDEE, 0, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 SoundSampleParameters_Assign(Word self, Word a1) { return callVia<s32>(k3_0093FD00, game::exe::fn::sound::BSP_SoundSampleParameters_Assign, self, {a1}); }
}
}
