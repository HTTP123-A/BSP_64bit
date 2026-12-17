// xsharedbbc4e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbbc4e0e_types.h"

namespace game::xsharedbbc4e0e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_GameAllocator = game::exe::var::rdata::rdata_D68204;   // table of functions
constexpr u32 kTable_RefCountedBase = game::exe::vtable::RefCountedBase;   // table of functions
constexpr u32 kTable_RefCountedRecord = game::exe::vtable::Puff;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline Ref<ProceduralFactoryTable>& g_1090900 = global<Ref<ProceduralFactoryTable>>(game::exe::var::ocean::factories);
inline s32& g_1090AA4 = global<s32>(game::exe::var::shared::poolIsGone);
inline s32& g_1090AAC = global<s32>(game::exe::var::data::data_1090AAC);
namespace exe {
inline s32 ProceduralFactoryTable_Destroy(Word self) { return callVia<s32>(k3_00BBC520, game::exe::fn::other::BSP_ProceduralFactoryTable_Destroy, self); }
inline s32 function_BC7A50(Word self) { return callVia<s32>(k3_00BC7A50, game::exe::fn::shared::fn_BC7A50, self); }
inline u32 PointerVector_Count(Word self) { return callVia<u32>(k3_00BCF910, game::exe::fn::other::BSP_PointerVector_Count, self); }
inline s32 PointerVector_Append(Word self, Word a1) { return callVia<s32>(k3_00BD0BC0, game::exe::fn::other::BSP_PointerVector_Append, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 GameAllocator_Construct(Word self) { return callVia<s32>(k3_00BD1570, game::exe::fn::other::BSP_GameAllocator_Construct, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline u32 malloc(Word a1) { return call<u32>(game::exe::fn::shared::malloc, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
}
}
