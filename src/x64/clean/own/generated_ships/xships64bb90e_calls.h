// xships64bb90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships64bb90e_types.h"

namespace game::xships64bb90e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_environment_environment_unavailable_fsb = 0xCF5E68;   // "environment/environment_unavailable.fsb"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline Ref<Object_10>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_10>*>(0xA83FD0, self, {a1, a2}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Ref<Object_7>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_7>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
}
}
