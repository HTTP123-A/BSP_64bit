// xrender410630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender410630e_types.h"

namespace game::xrender410630e {
constexpr u32 kFunction_RenderEntry_Initialize = 0xBEBF00;
constexpr u32 kTable_ArchiveReaderRef = 0xCE3768;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE374C;   // table of functions
constexpr u32 kTable_RenderEntryCache = 0xD68CC0;   // table of functions
inline Ref<Object_10>& g_109CF04 = global<Ref<Object_10>>(0x109CF04);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 RenderEntryCacheBase_RegisterSingleton(Word self) { return call<s32>(0xBEC590, self); }
inline s32 RenderEntryCacheBase_UnregisterSingleton(Word self) { return call<s32>(0xBEC630, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, 0x403560, 0, {a1, a2, a3, a4}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
