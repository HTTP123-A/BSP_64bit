// xscene925180e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene925180e_types.h"

namespace game::xscene925180e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D190C8;   // table of functions
constexpr u32 kTable_EntityRegistry = game::exe::var::rdata::rdata_D190C0;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_PendingEntityLock = game::exe::var::rdata::rdata_D190C4;   // table of functions
constexpr u32 kTable_WeakOwner = game::exe::var::rdata::rdata_D190F4;   // table of functions
constexpr u32 kTable_WeakOwnerMutex = game::exe::var::rdata::rdata_D190B4;   // table of functions
constexpr u32 kTable_WeakOwner_ = game::exe::var::rdata::rdata_D190B8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F899E4 = global<s32>(game::exe::var::entityRegistry::at);
inline s32& g_F899E8 = global<s32>(game::exe::var::pendingEntityLock::at);
inline s32& g_F899EC = global<s32>(game::exe::var::singleton::keptAt4);
inline s32& g_109CE90 = global<s32>(game::exe::var::singleton::keptAt3);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 function_BFAE6B(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFAE6B, game::exe::fn::other::fn_BFAE6B, 0, {a1, a2, a3}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline Object_7* SceneNodeList_ChildAt(Word self, Word a1) { return callVia<Object_7*>(k3_00467F30, game::exe::fn::other::BSP_SceneNodeList_ChildAt, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 function_781260(Word self, Word a1) { return callVia<s32>(k3_00781260, game::exe::fn::scene::fn_781260, self, {a1}); }
inline s32 ThinkRecordCopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00923ED0, game::exe::fn::other::BSP_ThinkRecordCopyConstruct, self, {a1}); }
inline Object_15* WeakHandlePool_AllocateSlot(Word self) { return callVia<Object_15*>(k3_009242F0, game::exe::fn::other::BSP_WeakHandlePool_AllocateSlot, self); }
inline s32 WeakHandlePool_ReturnSlot(Word self, Word a1) { return callVia<s32>(k3_00924420, game::exe::fn::other::BSP_WeakHandlePool_ReturnSlot, self, {a1}); }
inline Object_13* WeakOwner_GetMutex(Word self) { return callVia<Object_13*>(k3_00924480, game::exe::fn::other::BSP_WeakOwner_GetMutex, self); }
inline Object_19* PendingEntityLock_Get(Word self) { return callVia<Object_19*>(k3_009248D0, game::exe::fn::other::BSP_PendingEntityLock_Get, self); }
inline Object_7* SceneNode_FindByQualifiedName(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_009251F0, game::exe::fn::other::BSP_SceneNode_FindByQualifiedName, self, {a1, a2}); }
}
}
