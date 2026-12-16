// xships6acb40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6acb40e_types.h"

namespace game::xships6acb40e {
constexpr u32 kTable_LandingPoint = 0xCE90E0;   // table of functions
constexpr u32 kTable_LandingPoint_ = 0xCE90C4;   // table of functions
constexpr u32 kTable_LandingPoint__ = 0xCE90BC;   // table of functions
constexpr u32 kTable_LandingPoint___ = 0xCE90B8;   // table of functions
constexpr u32 kTable_LandingSlotMessage = 0xCF8610;   // table of functions
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kText_Path = 0xCEA738;   // "Path"
constexpr u32 kText_PathEndZ = 0xCF821C;   // "PathEndZ"
constexpr u32 kText_PathEnemy = 0xCF8210;   // "PathEnemy"
constexpr u32 kText_PathEnemyEndZ = 0xCF8200;   // "PathEnemyEndZ"
constexpr u32 kText_Paths = 0xCF8228;   // "Paths"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 STL_List_PushBack(Word self, Word a1) { return call<s32>(0x6ACD80, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline Object_12* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Object_12*>(k3_00925A90, 0x925A90, self, {a1}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SEntity_DefaultInitSlotA4(Word self) { return call<s32>(0x9295B0, self); }
inline s32 VehicleClass_GetRegistryId(Word self) { return call<s32>(0x95B9C0, self); }
}
}
