// xscene8f4c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f4c50e_types.h"

namespace game::xscene8f4c50e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CEnum = game::exe::var::rdata::rdata_D16508;   // table of functions
constexpr u32 kTable_CEnum_ = game::exe::vtable::CEnum;   // table of functions
inline s32& g_E17564 = global<s32>(game::exe::var::data::data_E17564);
inline Ref<Ref<Object_5>>& g_E17568 = global<Ref<Ref<Object_5>>>(game::exe::var::data::data_E17568);
inline u32& g_E17574 = global<u32>(game::exe::var::data::data_E17574);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 EnumSymbolMap_Clear(Word self) { return callVia<s32>(k3_008F4B60, game::exe::fn::enumSymbolMap::clear, self); }
}
}
