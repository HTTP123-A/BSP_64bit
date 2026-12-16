// xsharedbbc4e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbbc4e0e_types.h"

namespace game::xsharedbbc4e0e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_GameAllocator = 0xD68204;   // table of functions
constexpr u32 kTable_RefCountedBase = 0xD649DC;   // table of functions
constexpr u32 kTable_RefCountedRecord = 0xD64940;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline Ref<ProceduralFactoryTable>& g_1090900 = global<Ref<ProceduralFactoryTable>>(0x1090900);
inline s32& g_1090AA4 = global<s32>(0x1090AA4);
inline s32& g_1090AAC = global<s32>(0x1090AAC);
namespace exe {
inline s32 ProceduralFactoryTable_Destroy(Word self) { return callVia<s32>(k3_00BBC520, 0xBBC520, self); }
inline s32 function_BC7A50(Word self) { return callVia<s32>(k3_00BC7A50, 0xBC7A50, self); }
inline u32 PointerVector_Count(Word self) { return call<u32>(0xBCF910, self); }
inline s32 PointerVector_Append(Word self, Word a1) { return call<s32>(0xBD0BC0, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 GameAllocator_Construct(Word self) { return callVia<s32>(k3_00BD1570, 0xBD1570, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline u32 malloc(Word a1) { return call<u32>(0xBF9F1A, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
}
}
