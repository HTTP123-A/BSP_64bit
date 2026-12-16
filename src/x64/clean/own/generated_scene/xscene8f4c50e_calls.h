// xscene8f4c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f4c50e_types.h"

namespace game::xscene8f4c50e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CEnum = 0xD16508;   // table of functions
constexpr u32 kTable_CEnum_ = 0xD162C0;   // table of functions
inline s32& g_E17564 = global<s32>(0xE17564);
inline Ref<Ref<Object_5>>& g_E17568 = global<Ref<Ref<Object_5>>>(0xE17568);
inline u32& g_E17574 = global<u32>(0xE17574);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 EnumSymbolMap_Clear(Word self) { return callVia<s32>(k3_008F4B60, 0x8F4B60, self); }
}
}
