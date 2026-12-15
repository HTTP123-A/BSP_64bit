// xnetworka3e510e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetworka3e510e_types.h"

namespace game::xnetworka3e510e {
constexpr u32 kImport_ShellExecuteExA = 0xCE22F4;   // import
constexpr u32 kText_open = 0xD05210;   // "open"
namespace exe {
inline s32 XUserGetSigninInfo(Word a1, Word a2, Word a3) { return call<s32>(0xA4D560, 0, {a1, a2, a3}); }
inline s32 function_A4D566(Word a1, Word a2, Word a3) { return call<s32>(0xA4D566, 0, {a1, a2, a3}); }
inline s32 strcmp(Word a1, Word a2) { return call<s32>(0xC05920, 0, {a1, a2}); }
}
}
