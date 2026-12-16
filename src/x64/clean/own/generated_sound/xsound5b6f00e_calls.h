// xsound5b6f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5b6f00e_types.h"

namespace game::xsound5b6f00e {
constexpr u32 kTable_VoiceLine = 0xCF0DD0;   // table of functions
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
namespace exe {
inline Object_8* Transform_RefreshWorldMatrix(Word self) { return call<Object_8*>(0xB6DB70, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline u32 function_5B5DF0(Word self) { return call<u32>(0x5B5DF0, self); }
inline s32 function_5B6F00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B6F00, 0x5B6F00, 0, {a1, a2, a3}); }
inline s32 function_5B7A20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005B7A20, 0x5B7A20, self, edx_, {a1, a2, a3, a4}); }
inline s32 VoiceSlot_SetVolume(Word self, Word a1) { return callVia<s32>(k3_00702130, 0x702130, self, {a1}); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, 0x7026F0, self); }
inline s32 VoiceSlot_PollState(Word self) { return call<s32>(0x7027B0, self); }
}
}
