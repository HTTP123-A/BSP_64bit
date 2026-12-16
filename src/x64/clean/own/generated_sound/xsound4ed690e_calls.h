// xsound4ed690e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound4ed690e_types.h"

namespace game::xsound4ed690e {
constexpr u32 kText_Action = game::exe::var::text::Action;   // "Action"
constexpr u32 kText_Air = game::exe::var::text::Air;   // "Air"
constexpr u32 kText_Ambient = game::exe::var::text::Ambient;   // "Ambient"
constexpr u32 kText_Calm = game::exe::var::text::Calm;   // "Calm"
constexpr u32 kText_Custom1 = game::exe::var::text::Custom1;   // "Custom1"
constexpr u32 kText_Custom2 = game::exe::var::text::Custom2;   // "Custom2"
constexpr u32 kText_Custom3 = game::exe::var::text::Custom3;   // "Custom3"
constexpr u32 kText_Default = game::exe::var::text::Default;   // "Default"
constexpr u32 kText_Defeat = game::exe::var::text::Defeat;   // "Defeat"
constexpr u32 kText_Music = game::exe::var::text::Music;   // "Music"
constexpr u32 kText_Ocean = game::exe::var::text::Ocean;   // "Ocean"
constexpr u32 kText_Party0 = game::exe::var::text::Party0;   // "Party0"
constexpr u32 kText_Party1 = game::exe::var::text::Party1;   // "Party1"
constexpr u32 kText_Tension = game::exe::var::text::Tension;   // "Tension"
constexpr u32 kText_Underwater = game::exe::var::text::Underwater;   // "Underwater"
constexpr u32 kText_Victory = game::exe::var::text::Victory;   // "Victory"
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(game::exe::var::menus::main);
inline s32& g_F889A8 = global<s32>(game::exe::var::data::data_F889A8);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, game::exe::fn::files::BSP_SoundStream_RequestFadeIn, self); }
inline s32 SoundStream_SetGain(Word self, Word a1) { return callVia<s32>(k3_00A864F0, game::exe::fn::files::BSP_SoundStream_SetGain, self, {a1}); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, game::exe::fn::files::BSP_SoundStream_Start, self, {a1}); }
inline SoundStream* SoundStream_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SoundStream*>(k3_00A877D0, game::exe::fn::files::BSP_SoundStream_Construct, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 SceneMusicTrack_Read(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004ED2D0, game::exe::fn::sound::BSP_SceneMusicTrack_Read, self, edx_, {a1, a2}); }
inline s32 SceneEnvironmentSound_Read(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::sound::BSP_SceneEnvironmentSound_Read, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool FrontEnd_IsIntroMovieActive() { return callVia<bool>(k3_00584A30, game::exe::fn::other::BSP_FrontEnd_IsIntroMovieActive, 0); }
inline SceneEnvironmentSound* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneEnvironmentSound*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
