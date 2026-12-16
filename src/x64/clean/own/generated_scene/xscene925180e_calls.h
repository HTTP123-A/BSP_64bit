// xscene925180e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene925180e_types.h"

namespace game::xscene925180e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_BSP = 0xD190C8;   // table of functions
constexpr u32 kTable_EntityRegistry = 0xD190C0;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_PendingEntityLock = 0xD190C4;   // table of functions
constexpr u32 kTable_WeakOwner = 0xD190F4;   // table of functions
constexpr u32 kTable_WeakOwnerMutex = 0xD190B4;   // table of functions
constexpr u32 kTable_WeakOwner_ = 0xD190B8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F899E4 = global<s32>(0xF899E4);
inline s32& g_F899E8 = global<s32>(0xF899E8);
inline s32& g_F899EC = global<s32>(0xF899EC);
inline s32& g_109CE90 = global<s32>(0x109CE90);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 function_BFAE6B(Word a1, Word a2, Word a3) { return call<s32>(0xBFAE6B, 0, {a1, a2, a3}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline Object_7* SceneNodeList_ChildAt(Word self, Word a1) { return callVia<Object_7*>(k3_00467F30, 0x467F30, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 function_781260(Word self, Word a1) { return call<s32>(0x781260, self, {a1}); }
inline s32 ThinkRecordCopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00923ED0, 0x923ED0, self, {a1}); }
inline Object_15* WeakHandlePool_AllocateSlot(Word self) { return callVia<Object_15*>(k3_009242F0, 0x9242F0, self); }
inline s32 WeakHandlePool_ReturnSlot(Word self, Word a1) { return callVia<s32>(k3_00924420, 0x924420, self, {a1}); }
inline Object_13* WeakOwner_GetMutex(Word self) { return call<Object_13*>(0x924480, self); }
inline Object_19* PendingEntityLock_Get(Word self) { return call<Object_19*>(0x9248D0, self); }
inline Object_7* SceneNode_FindByQualifiedName(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_009251F0, 0x9251F0, self, {a1, a2}); }
}
}
