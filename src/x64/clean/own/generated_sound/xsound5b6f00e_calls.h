// xsound5b6f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5b6f00e_types.h"

namespace game::xsound5b6f00e {
constexpr u32 kTable_VoiceLine = game::exe::vtable::Clip;   // table of functions
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
namespace exe {
inline Object_8* Transform_RefreshWorldMatrix(Word self) { return callVia<Object_8*>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline u32 function_5B5DF0(Word self) { return callVia<u32>(k3_005B5DF0, game::exe::fn::other::fn_5B5DF0, self); }
inline s32 function_5B6F00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B6F00, game::exe::fn::sound::fn_5B6F00, 0, {a1, a2, a3}); }
inline s32 function_5B7A20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005B7A20, game::exe::fn::menu::fn_5B7A20, self, edx_, {a1, a2, a3, a4}); }
inline s32 VoiceSlot_SetVolume(Word self, Word a1) { return callVia<s32>(k3_00702130, game::exe::fn::sound::BSP_VoiceSlot_SetVolume, self, {a1}); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, game::exe::fn::voice::stop, self); }
inline s32 VoiceSlot_PollState(Word self) { return callVia<s32>(k3_007027B0, game::exe::fn::voice::state, self); }
}
}
