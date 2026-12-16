// xmenu4658d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4658d0e_types.h"

namespace game::xmenu4658d0e {
constexpr u32 kTable_MovieAction = 0xCE5498;   // table of functions
constexpr u32 kTable_MovieAction_ = 0xCE54A4;   // table of functions
constexpr u32 kTable_MovieAction__ = 0xCE54BC;   // table of functions
constexpr u32 kTable_MovieAction___ = 0xCE54D8;   // table of functions
constexpr u32 kTable_MovieAction____ = 0xCE54F0;   // table of functions
constexpr u32 kTable_MovieAction_____ = 0xCE5530;   // table of functions
constexpr u32 kText_PCF = 0xCE54B4;   // "PCF"
constexpr u32 kText_explosion_delayed = 0xCE54C4;   // "explosion_delayed"
constexpr u32 kText_pHF = 0xCE54AC;   // "pHF"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 MovieTimedItem_Construct(Word self, Word a1) { return callVia<s32>(k3_00465850, 0x465850, self, {a1}); }
inline MovieAction* MovieAction_ConstructBase(Word self, Word a1) { return callVia<MovieAction*>(k3_00465B60, 0x465B60, self, {a1}); }
}
}
