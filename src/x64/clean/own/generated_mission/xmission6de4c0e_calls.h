// xmission6de4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission6de4c0e_types.h"

namespace game::xmission6de4c0e {
constexpr u32 kTable_CommandClass = 0xCFB378;   // table of functions
constexpr u32 kTable_ObserverMember9348 = 0xCF9348;   // table of functions
constexpr u32 kText_clearorders = 0xCF8AF4;   // "clearorders"
constexpr u32 kText_cleartarget = 0xCF8B00;   // "cleartarget"
constexpr u32 kText_dogfight = 0xCFB50C;   // "dogfight"
constexpr u32 kText_settarget = 0xCF8B0C;   // "settarget"
constexpr u32 kText_strafe = 0xCFB4D0;   // "strafe"
constexpr u32 kText_undefined_command_name = 0xCFB38C;   // "undefined command name"
inline Ref<Object_9>& g_E19A70 = global<Ref<Object_9>>(0xE19A70);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 TMPL_DList_EraseNode(Word self, Word a1) { return call<s32>(0x522B70, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Ref<Object_3>* function_6DBD40(Word self, Word a1) { return call<Ref<Object_3>*>(0x6DBD40, self, {a1}); }
inline s32 function_6DE150(Word self, Word a1) { return callVia<s32>(k3_006DE150, 0x6DE150, self, {a1}); }
}
}
