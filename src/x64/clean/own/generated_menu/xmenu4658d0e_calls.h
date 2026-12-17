// xmenu4658d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4658d0e_types.h"

namespace game::xmenu4658d0e {
constexpr u32 kTable_MovieAction = game::exe::var::rdata::movieActionVtable;   // table of functions
constexpr u32 kTable_MovieAction_ = game::exe::var::rdata::rdata_CE54A4;   // table of functions
constexpr u32 kTable_MovieAction__ = game::exe::var::rdata::rdata_CE54BC;   // table of functions
constexpr u32 kTable_MovieAction___ = game::exe::var::rdata::rdata_CE54D8;   // table of functions
constexpr u32 kTable_MovieAction____ = game::exe::var::rdata::rdata_CE54F0;   // table of functions
constexpr u32 kTable_MovieAction_____ = game::exe::var::rdata::rdata_CE5530;   // table of functions
constexpr u32 kText_PCF = game::exe::var::text::PCF;   // "PCF"
constexpr u32 kText_explosion_delayed = game::exe::var::text::explosion_delayed;   // "explosion_delayed"
constexpr u32 kText_pHF = game::exe::var::text::pHF;   // "pHF"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 MovieTimedItem_Construct(Word self, Word a1) { return callVia<s32>(k3_00465850, game::exe::fn::other::BSP_MovieTimedItem_Construct, self, {a1}); }
inline MovieAction* MovieAction_ConstructBase(Word self, Word a1) { return callVia<MovieAction*>(k3_00465B60, game::exe::fn::movie::newAction, self, {a1}); }
}
}
