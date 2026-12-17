// xrender410630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender410630e_types.h"

namespace game::xrender410630e {
constexpr u32 kFunction_RenderEntry_Initialize = game::exe::fn::render::BSP_RenderEntry_Initialize_00bebf00;
constexpr u32 kTable_ArchiveReaderRef = game::exe::vtable::ReadPart;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kTable_RenderEntryCache = game::exe::var::rdata::rdata_D68CC0;   // table of functions
inline Ref<Object_10>& g_109CF04 = global<Ref<Object_10>>(game::exe::var::application);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 RenderEntryCacheBase_RegisterSingleton(Word self) { return callVia<s32>(k3_00BEC590, game::exe::fn::render::BSP_RenderEntryCacheBase_RegisterSingleton, self); }
inline s32 RenderEntryCacheBase_UnregisterSingleton(Word self) { return callVia<s32>(k3_00BEC630, game::exe::fn::render::BSP_RenderEntryCacheBase_UnregisterSingleton, self); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, game::exe::fn::shared::vector_constructor_iterator, 0, {a1, a2, a3, a4}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
