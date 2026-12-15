// xsharedbd5da0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbd5da0_types.h"

namespace game::xsharedbd5da0 {
constexpr u32 kTable_PlayerProfile = 0xCE3784;   // table of functions
constexpr u32 kTable_StdioFileStream = 0xD68340;   // table of functions
namespace exe {
inline s32 LuaObjectVector_PopBack(Word self) { return call<s32>(0xBD7130, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
}
}
