// xscenebf1090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf1090e_types.h"

namespace game::xscenebf1090e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_PhysicalStream = game::exe::vtable::CountedObject;   // table of functions
constexpr u32 kTable_Substream = game::exe::var::rdata::rdata_D68DB0;   // table of functions
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 PhysicalDirectory_LowerBoundIndexedName(Word self, Word a1) { return callVia<s32>(k3_00BDA260, game::exe::fn::other::BSP_PhysicalDirectory_LowerBoundIndexedName, self, {a1}); }
inline s32 ErrorContextMap_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_00BF2980, game::exe::fn::hud::BSP_ErrorContextMap_EraseSubtree, self, {a1}); }
inline Object_12* PhysicalProviderBlock_InitializeMetadata(Word self, Word a1) { return callVia<Object_12*>(k3_00BF2D50, game::exe::fn::app::BSP_PhysicalProviderBlock_InitializeMetadata, self, {a1}); }
inline Ref<Object_13>* operator_new(Word a1) { return call<Ref<Object_13>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
}
}
