// xscene469300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene469300e_types.h"

namespace game::xscene469300e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SceneHiddenEntityRecord = game::exe::var::rdata::rdata_CE5640;   // table of functions
constexpr u32 kText_BrowserGroup = game::exe::var::text::BrowserGroup;   // "BrowserGroup"
constexpr u32 kText_GroupID = game::exe::var::text::GroupID;   // "GroupID"
constexpr u32 kText_GroupName = game::exe::var::text::GroupName;   // "GroupName"
constexpr u32 kText_Parent = game::exe::var::text::Parent;   // "Parent"
constexpr u32 kText_SceneBrowserGroups = game::exe::var::text::SceneBrowserGroups;   // "SceneBrowserGroups"
inline s32& g_E18538 = global<s32>(game::exe::var::data::data_E18538);
inline Ref<Ref<Object_29>>& g_E1853C = global<Ref<Ref<Object_29>>>(game::exe::var::data::data_E1853C);
inline u32& g_E18548 = global<u32>(game::exe::var::data::data_E18548);
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(game::exe::var::theGame);
inline Ref<Object_23>& g_E19A70 = global<Ref<Object_23>>(game::exe::var::data::data_E19A70);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 SceneNameHash_IteratorBegin(Word self) { return callVia<s32>(k3_00466BB0, game::exe::fn::other::BSP_SceneNameHash_IteratorBegin, self); }
inline bool SceneNameHash_IteratorNext(Word self) { return callVia<bool>(k3_00466C00, game::exe::fn::other::BSP_SceneNameHash_IteratorNext, self); }
inline s32 STL_TreeIter_Inc(Word self) { return callVia<s32>(k3_00467980, game::exe::fn::other::STL_TreeIter_Inc_00467980, self); }
inline Object_10* STL_MapNativeStringPtr_Find(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_00468CD0, game::exe::fn::other::STL_MapNativeStringPtr_Find, self, {a1, a2}); }
inline Object_16* SceneNameHash_FindNode(Word self, Word a1, Word a2) { return callVia<Object_16*>(k3_00468ED0, game::exe::fn::other::BSP_SceneNameHash_FindNode, self, {a1, a2}); }
inline s32 SceneRecord_DestructFields(Word self) { return callVia<s32>(k3_00469010, game::exe::fn::other::BSP_SceneRecord_DestructFields, self); }
inline s32 SceneFile_ReadBrowserGroupEntry(Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::files::BSP_SceneFile_ReadBrowserGroupEntry, {{&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SceneDatabase_ClearPendingReferences(Word self) { return callVia<s32>(k3_0046A9F0, game::exe::fn::other::BSP_SceneDatabase_ClearPendingReferences, self); }
inline s32 STL_Tree_Erase(Word self, Word a1) { return callVia<s32>(k3_0046AD10, game::exe::fn::other::STL_Tree_Erase_0046ad10, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return callVia<s32>(k3_008D9980, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, self); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return callVia<s32>(k3_008D9AD0, game::exe::fn::other::BSP_SceneTokenizer_ReadInt, self, {a1}); }
inline Object_25* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Object_25*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
}
}
