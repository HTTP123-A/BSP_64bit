// xsound4ed690e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound4ed690e_types.h"

namespace game::xsound4ed690e {
constexpr u32 kText_Action = 0xCE4E6C;   // "Action"
constexpr u32 kText_Air = 0xCE9B1C;   // "Air"
constexpr u32 kText_Ambient = 0xCE60DC;   // "Ambient"
constexpr u32 kText_Calm = 0xCE9AEC;   // "Calm"
constexpr u32 kText_Custom1 = 0xCE9AE4;   // "Custom1"
constexpr u32 kText_Custom2 = 0xCE9ADC;   // "Custom2"
constexpr u32 kText_Custom3 = 0xCE9AD4;   // "Custom3"
constexpr u32 kText_Default = 0xCE3C5C;   // "Default"
constexpr u32 kText_Defeat = 0xCE9AF4;   // "Defeat"
constexpr u32 kText_Music = 0xCE9B14;   // "Music"
constexpr u32 kText_Ocean = 0xCE9B20;   // "Ocean"
constexpr u32 kText_Party0 = 0xCE9B0C;   // "Party0"
constexpr u32 kText_Party1 = 0xCE9ACC;   // "Party1"
constexpr u32 kText_Tension = 0xCE9B04;   // "Tension"
constexpr u32 kText_Underwater = 0xCE5484;   // "Underwater"
constexpr u32 kText_Victory = 0xCE9AFC;   // "Victory"
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(0xE198AC);
inline s32& g_F889A8 = global<s32>(0xF889A8);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, 0xA85C20, self); }
inline s32 SoundStream_SetGain(Word self, Word a1) { return callVia<s32>(k3_00A864F0, 0xA864F0, self, {a1}); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, 0xA867B0, self, {a1}); }
inline SoundStream* SoundStream_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SoundStream*>(k3_00A877D0, 0xA877D0, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 SceneMusicTrack_Read(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004ED2D0, 0x4ED2D0, self, edx_, {a1, a2}); }
inline s32 SceneEnvironmentSound_Read(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x4ED530, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool FrontEnd_IsIntroMovieActive() { return callVia<bool>(k3_00584A30, 0x584A30, 0); }
inline SceneEnvironmentSound* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneEnvironmentSound*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
