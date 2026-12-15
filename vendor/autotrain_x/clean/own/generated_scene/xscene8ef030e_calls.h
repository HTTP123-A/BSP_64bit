// xscene8ef030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene8ef030e_types.h"

namespace game::xscene8ef030e {
constexpr u32 kTable_SceneTokenizer = 0xD162CC;   // table of functions
constexpr u32 kTable_Win32FileWriter = 0xCE4DFC;   // table of functions
constexpr u32 kText__0gN = 0xCE89D4;   // "0gN"
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return call<s32>(0x438E40, self); }
inline s32 SceneTextChunkList_Clear(Word self) { return call<s32>(0x950320, self); }
}
}
