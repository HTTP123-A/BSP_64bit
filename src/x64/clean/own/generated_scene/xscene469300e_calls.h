// xscene469300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene469300e_types.h"

namespace game::xscene469300e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SceneHiddenEntityRecord = 0xCE5640;   // table of functions
constexpr u32 kText_BrowserGroup = 0xCE5654;   // "BrowserGroup"
constexpr u32 kText_GroupID = 0xCE564C;   // "GroupID"
constexpr u32 kText_GroupName = 0xCE55C0;   // "GroupName"
constexpr u32 kText_Parent = 0xCE5644;   // "Parent"
constexpr u32 kText_SceneBrowserGroups = 0xCE56A4;   // "SceneBrowserGroups"
inline s32& g_E18538 = global<s32>(0xE18538);
inline Ref<Ref<Object_29>>& g_E1853C = global<Ref<Ref<Object_29>>>(0xE1853C);
inline u32& g_E18548 = global<u32>(0xE18548);
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(0xE188A8);
inline Ref<Object_23>& g_E19A70 = global<Ref<Object_23>>(0xE19A70);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline s32 SceneNameHash_IteratorBegin(Word self) { return callVia<s32>(k3_00466BB0, 0x466BB0, self); }
inline bool SceneNameHash_IteratorNext(Word self) { return callVia<bool>(k3_00466C00, 0x466C00, self); }
inline s32 STL_TreeIter_Inc(Word self) { return call<s32>(0x467980, self); }
inline Object_10* STL_MapNativeStringPtr_Find(Word self, Word a1, Word a2) { return call<Object_10*>(0x468CD0, self, {a1, a2}); }
inline Object_16* SceneNameHash_FindNode(Word self, Word a1, Word a2) { return call<Object_16*>(0x468ED0, self, {a1, a2}); }
inline s32 SceneRecord_DestructFields(Word self) { return call<s32>(0x469010, self); }
inline s32 SceneFile_ReadBrowserGroupEntry(Word ebx_, Word a1) { return callWith<s32>(0x4694F0, {{&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SceneDatabase_ClearPendingReferences(Word self) { return callVia<s32>(k3_0046A9F0, 0x46A9F0, self); }
inline s32 STL_Tree_Erase(Word self, Word a1) { return call<s32>(0x46AD10, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return call<s32>(0x8D9980, self); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return call<s32>(0x8D9AD0, self, {a1}); }
inline Object_25* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Object_25*>(k3_00925A90, 0x925A90, self, {a1}); }
}
}
