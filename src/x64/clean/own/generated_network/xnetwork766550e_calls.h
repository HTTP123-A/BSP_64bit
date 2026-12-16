// xnetwork766550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork766550e_types.h"

namespace game::xnetwork766550e {
constexpr u32 kTable_NetEntityCreateMessage = 0xD03720;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD0370C;   // table of functions
constexpr u32 kTable_SessionMessage66 = 0xD03740;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xCFAE84;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD0189C;   // table of functions
constexpr u32 kTable_SessionMessage____ = 0xCF8EB8;   // table of functions
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
constexpr u32 kText_u = 0xD01324;   // "`,u"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_4C1F50() { return call<s32>(0x4C1F50, 0); }
inline s32 function_766790(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x766790, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766AA0, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_SHIP_CREATE_ConstructForRead(Word self) { return callVia<s32>(k3_0080E2C0, 0x80E2C0, self); }
}
}
