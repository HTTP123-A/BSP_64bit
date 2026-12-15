// xsound4ed530e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsound4ed530e_types.h"

namespace game::xsound4ed530e {
constexpr u32 kText_Distance = 0xCE6988;   // "Distance"
constexpr u32 kText_Distance2 = 0xCE9AAC;   // "Distance2"
constexpr u32 kText_FileName = 0xCE9AA0;   // "FileName"
constexpr u32 kText_sound_environment = 0xCE9AB8;   // "sound/environment/"
namespace exe {
inline s32 NativeString_DestroyStorage(Word self) { return call<s32>(0x41DD20, self); }
inline String* NativeString_Assign(Word self, Word a1) { return call<String*>(0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return call<s32>(0x425F40, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline u8* SceneProperty_GetStringValue(Word self) { return call<u8*>(0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return call<SceneProperty*>(0x8F2260, self, {a1}); }
}
}
