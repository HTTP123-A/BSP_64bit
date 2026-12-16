// xscene923810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene923810e_types.h"

namespace game::xscene923810e {
constexpr u32 kTable_BSP = 0xD190C8;   // table of functions
constexpr u32 kTable_EntityRegistry = 0xD190C0;   // table of functions
constexpr u32 kTable_PendingEntityLock = 0xD190C4;   // table of functions
constexpr u32 kTable_WeakOwnerMutex = 0xD190B4;   // table of functions
constexpr u32 kText_id_d_type_s_childnum_d = 0xD19098;   // "id=%d type=%s childnum=%d"
inline s32* const table_E0CD80 = &global<s32>(0xE0CD80);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline BSP* operator_new(Word a1) { return call<BSP*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
template <class... A> s32 Mit_FormatString1024(A... a) { return call<s32>(0x40CFC0, 0, {Word(a)...}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 UnitList_Remove(Word self, Word a1) { return callVia<s32>(k3_004845A0, 0x4845A0, self, {a1}); }
inline s32 entity_format_tree(Word self, Word ebx_) { return callWith<s32>(0x923AF0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
