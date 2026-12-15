// xmission6f8830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmission6f8830e_types.h"

namespace game::xmission6f8830e {
constexpr u32 kFunction_CommandClass_CompareFourthConstant = 0x6F7B30;
constexpr u32 kTable_CommandClass = 0xCFB378;   // table of functions
constexpr u32 kTable_CommandClass_ = 0xCFB570;   // table of functions
constexpr u32 kText_Leave = 0xCFB674;   // "Leave"
constexpr u32 kText_cruise = 0xCFB568;   // "cruise"
constexpr u32 kText_disband = 0xCFB690;   // "disband"
constexpr u32 kText_follow = 0xCFB52C;   // "follow"
constexpr u32 kText_land = 0xCFB614;   // "land"
constexpr u32 kText_moveto = 0xCFB54C;   // "moveto"
constexpr u32 kText_retreat = 0xCFB5D4;   // "retreat"
constexpr u32 kText_returntobase = 0xCFB5F0;   // "returntobase"
constexpr u32 kText_stop = 0xCFB5B8;   // "stop"
constexpr u32 kText_tutorial = 0xCFB584;   // "tutorial"
inline s32& g_E19A68 = global<s32>(0xE19A68);
inline Ref<Object_4>& g_E19A70 = global<Ref<Object_4>>(0xE19A70);
namespace exe {
inline s32 TMPL_NodeList_Clear(Word self) { return call<s32>(0x5234F0, self); }
inline s32 CommandRegistry_CollectMatching(Word self, Word a1) { return call<s32>(0x6F7C20, self, {a1}); }
inline s32 CommandList_Append(Word self, Word a1) { return call<s32>(0x6F7D40, self, {a1}); }
}
}
