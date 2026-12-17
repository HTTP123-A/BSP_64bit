// xmenu4648f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4648f0e_types.h"

namespace game::xmenu4648f0e {
constexpr u32 kText_Auto = game::exe::var::text::Auto;   // "Auto"
constexpr u32 kText_Binocular = game::exe::var::text::Binocular;   // "Binocular"
constexpr u32 kText_CameraAndLookAt = game::exe::var::text::CameraAndLookAt;   // "CameraAndLookAt"
constexpr u32 kText_CameraPos = game::exe::var::text::CameraPos;   // "CameraPos"
constexpr u32 kText_Down = game::exe::var::text::Down;   // "Down"
constexpr u32 kText_Enable = game::exe::var::text::Enable;   // "Enable"
constexpr u32 kText_Hide = game::exe::var::text::Hide;   // "Hide"
constexpr u32 kText_LookAtPos = game::exe::var::text::LookAtPos;   // "LookAtPos"
constexpr u32 kText_OFF = game::exe::var::text::OFF;   // "OFF"
constexpr u32 kText_Out = game::exe::var::text::Out;   // "Out"
constexpr u32 kText_Periscope = game::exe::var::text::Periscope;   // "Periscope"
constexpr u32 kText_Stay = game::exe::var::text::Stay;   // "Stay"
constexpr u32 kText_Up = game::exe::var::text::Up;   // "Up"
inline Ref<MovieCameraTrack>& g_E188A8 = global<Ref<MovieCameraTrack>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline MovieCameraTrack* MovieCameraTrack_AddShake(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<MovieCameraTrack*>(k3_0045AF70, game::exe::fn::camera::BSP_MovieCameraTrack_AddShake, self, {a1, a2, a3, a4, a5, a6}); }
inline MovieCameraTrack* EngineMovie_FindCameraTrack(Word self) { return callVia<MovieCameraTrack*>(k3_0045DCA0, game::exe::fn::planes::BSP_EngineMovie_FindCameraTrack, self); }
inline s32 HudEngineMovieScreen_ShowBlackBars(Word self) { return callVia<s32>(k3_005CB0F0, game::exe::fn::hudEngineMovieScreen::showBlackBars, self); }
inline s32 HudEngineMovieScreen_HideBlackBars(Word self) { return callVia<s32>(k3_005CB130, game::exe::fn::hudEngineMovieScreen::hideBlackBars, self); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline s32 Plane_SetGearMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B8CE0, game::exe::fn::plane::setGearMode, self, {a1, a2}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
}
}
