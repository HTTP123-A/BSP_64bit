// xscene943ec0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene943ec0e_types.h"

namespace game::xscene943ec0e {
constexpr u32 kTable_SceneTextChunkList = game::exe::var::rdata::rdata_D19B74;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = game::exe::var::rdata::rdata_D24F84;   // table of functions
constexpr u32 kTable___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet = game::exe::var::rdata::rdata_D2505C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_OwnerPlayer = game::exe::var::planes::nameOwnerPlayer;   // "OwnerPlayer"
constexpr u32 kText_ResourceUsage = game::exe::var::text::ResourceUsage;   // "ResourceUsage"
constexpr u32 kText_item = game::exe::var::text::item;   // "item"
constexpr u32 kText_path = game::exe::var::text::path;   // "path"
constexpr u32 kText_properties = game::exe::var::text::properties;   // "properties"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_25>& g_E188A8 = global<Ref<Object_25>>(game::exe::var::theGame);
inline Ref<Object_5>& g_F89B3C = global<Ref<Object_5>>(game::exe::var::units::spawnManager);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TrafficRecord_ApplyProperties(Word self, Word a1) { return callVia<s32>(k3_0049CF80, game::exe::fn::other::BSP_TrafficRecord_ApplyProperties, self, {a1}); }
inline s32 TrafficRecord_Construct(Word self) { return callVia<s32>(k3_0049F9B0, game::exe::fn::other::BSP_TrafficRecord_Construct, self); }
inline TrafficRecord* Entity_PathInterfaceForKind(Word self) { return callVia<TrafficRecord*>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline u8* SceneTokenizer_ReadToken(Word self) { return callVia<u8*>(k3_008D9980, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, self); }
inline Object_10* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_10*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, game::exe::fn::bag::end, self); }
inline s32 ScenePropertyBag_Parse(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F5A00, game::exe::fn::other::BSP_ScenePropertyBag_Parse, self, {a1, a2, a3}); }
inline Entity* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Entity*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline s32 function_9439B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009439B0, game::exe::fn::scene::fn_9439B0, self, {a1, a2, a3}); }
inline Object_6* function_943B90() { return callVia<Object_6*>(k3_00943B90, game::exe::fn::other::fn_943B90, 0); }
inline s32 function_9442A0(Word self) { return callVia<s32>(k3_009442A0, game::exe::fn::script::fn_9442A0, self); }
inline float members_resource_usage(Word self) { return callFloatVia(k3_009467B0, game::exe::fn::scene::members_resource_usage_009467b0, self); }
inline s32 spawn_request_destroy(Word self) { return callVia<s32>(k3_00948BB0, game::exe::fn::other::spawn_request_destroy_00948bb0, self); }
inline s32 ordered_map_delete_subtree(Word self, Word a1) { return callVia<s32>(k3_0094CA10, game::exe::fn::other::ordered_map_delete_subtree_0094ca10, self, {a1}); }
inline s32 function_950FC0(Word self, Word a1) { return callVia<s32>(k3_00950FC0, game::exe::fn::other::fn_950FC0, self, {a1}); }
inline TrafficRecord* TrafficRecordVector_CreateRecord(Word self, Word a1, Word a2) { return callVia<TrafficRecord*>(k3_00951220, game::exe::fn::other::BSP_TrafficRecordVector_CreateRecord, self, {a1, a2}); }
}
}
