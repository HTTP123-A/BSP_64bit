// xmenu4648f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4648f0e_types.h"

namespace game::xmenu4648f0e {
constexpr u32 kText_Auto = 0xCE53E4;   // "Auto"
constexpr u32 kText_Binocular = 0xCE5424;   // "Binocular"
constexpr u32 kText_CameraAndLookAt = 0xCE53F8;   // "CameraAndLookAt"
constexpr u32 kText_CameraPos = 0xCE5408;   // "CameraPos"
constexpr u32 kText_Down = 0xCE53DC;   // "Down"
constexpr u32 kText_Enable = 0xCE5434;   // "Enable"
constexpr u32 kText_Hide = 0xCE543C;   // "Hide"
constexpr u32 kText_LookAtPos = 0xCE53EC;   // "LookAtPos"
constexpr u32 kText_OFF = 0xCE5414;   // "OFF"
constexpr u32 kText_Out = 0xCE53CC;   // "Out"
constexpr u32 kText_Periscope = 0xCE5418;   // "Periscope"
constexpr u32 kText_Stay = 0xCE53D0;   // "Stay"
constexpr u32 kText_Up = 0xCE53D8;   // "Up"
inline Ref<MovieCameraTrack>& g_E188A8 = global<Ref<MovieCameraTrack>>(0xE188A8);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline u16& g_F876B8 = global<u16>(0xF876B8);
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline MovieCameraTrack* MovieCameraTrack_AddShake(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<MovieCameraTrack*>(0x45AF70, self, {a1, a2, a3, a4, a5, a6}); }
inline MovieCameraTrack* EngineMovie_FindCameraTrack(Word self) { return callVia<MovieCameraTrack*>(k3_0045DCA0, 0x45DCA0, self); }
inline s32 HudEngineMovieScreen_ShowBlackBars(Word self) { return call<s32>(0x5CB0F0, self); }
inline s32 HudEngineMovieScreen_HideBlackBars(Word self) { return call<s32>(0x5CB130, self); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline s32 Plane_SetGearMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B8CE0, 0x7B8CE0, self, {a1, a2}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
}
}
