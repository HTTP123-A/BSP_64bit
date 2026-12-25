#pragma once
#include "../lanec_shared_layouts/xlayout42ed80_calls.h"

namespace game::xlayout42ed80::exe {
inline s32 STL_TreeIter_Dec(Word self) { return callVia<s32>(k3_00AD4040, game::exe::fn::other::STL_TreeIter_Dec_00ad4040, self); }
inline Object_47* STL_Tree_InsertAndRebalance(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_47*>(k3_00AD4600, game::exe::fn::other::STL_Tree_InsertAndRebalance_00ad4600, self, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_allocate_20B(Word self) { return callVia<s32>(k3_00413270, game::exe::fn::other::STL_allocate_20B_00413270, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_420250() { return callVia<s32>(k3_00420250, game::exe::fn::script::fn_420250, 0); }
inline s32 function_421470(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00421470, game::exe::fn::mission::fn_421470, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline Object_33* STL_IntScalarTree_AllocateHead_N18() { return callVia<Object_33*>(k3_00554EC0, game::exe::fn::other::STL_IntScalarTree_AllocateHead_N18_00554EC0, 0); }
inline s32 STL_IntScalarTree_EraseRange_N18(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005572F0, game::exe::fn::other::STL_IntScalarTree_EraseRange_N18_005572F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5578C0(Word self, Word a1) { return callVia<s32>(k3_005578C0, game::exe::fn::script::fn_5578C0, self, {a1}); }
inline s32 STL_IntScalarTree_CopyConstruct_N18(Word self, Word a1) { return callVia<s32>(k3_00558570, game::exe::fn::other::STL_IntScalarTree_CopyConstruct_N18_00558570, self, {a1}); }
inline s32 function_64A5B0(Word self) { return callVia<s32>(k3_0064A5B0, game::exe::fn::other::fn_64A5B0, self); }
inline s32 STL_Tree_Lbound_StrKeyCI_N28(Word self, Word a1) { return callVia<s32>(k3_0069CCF0, game::exe::fn::other::STL_Tree_Lbound_StrKeyCI_N28_0069ccf0, self, {a1}); }
inline Object_24* STL_Tree_InsertHint_IntKey_N18A(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_006A0E90, game::exe::fn::other::STL_Tree_InsertHint_IntKey_N18A_006a0e90, self, {a1, a2, a3, a4}); }
inline s32 STL_StringDescriptorVectorPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006A19A0, game::exe::fn::script::STL_StringDescriptorVectorPair_Construct_006A19A, self, {a1, a2}); }
inline Object_28* STL_DescriptorVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_28*>(k3_006A3AB0, game::exe::fn::script::STL_DescriptorVectorMap_InsertHint_006A3AB0, self, {a1, a2, a3, a4}); }
inline Object_34* STL_IntScalarTreeMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_34*>(k3_006A4DC0, game::exe::fn::other::STL_IntScalarTreeMap_InsertHint_006A4DC0, self, {a1, a2, a3, a4}); }
inline Object_13* function_6AC2F0(Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_006AC2F0, game::exe::fn::ships::fn_6AC2F0, 0, {a1, a2, a3}); }
inline s32 function_6ACCA0(Word self, Word a1) { return callVia<s32>(k3_006ACCA0, game::exe::fn::other::fn_6ACCA0, self, {a1}); }
inline s32 SettingsKeyedString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008397A0, game::exe::fn::other::BSP_SettingsKeyedString_CopyConstruct, self, {a1}); }
inline s32 STL_FillSettingsKeyedStrings(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008399B0, game::exe::fn::other::STL_FillSettingsKeyedStrings_008399B0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopySettingsKeyedStrings(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00839DF0, game::exe::fn::app::STL_UninitializedCopySettingsKeyedStrings_00839D, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_839F70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839F70, game::exe::fn::other::fn_839F70, 0, {a1, a2, a3}); }
inline s32 function_83A7A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083A7A0, game::exe::fn::script::fn_83A7A0, self, {a1, a2, a3}); }
inline s32 function_83AA60(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083AA60, game::exe::fn::other::fn_83AA60, self, {a1, a2, a3}); }
inline Object_35* function_84FC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_35*>(k3_0084FC50, game::exe::fn::text::constructNumberNode, self, {a1, a2, a3, a4, a5}); }
}
