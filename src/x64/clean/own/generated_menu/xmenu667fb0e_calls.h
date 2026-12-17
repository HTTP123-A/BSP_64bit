// xmenu667fb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu667fb0e_types.h"

namespace game::xmenu667fb0e {
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
constexpr u32 kText_InferiorFailure = game::exe::var::text::InferiorFailure;   // "InferiorFailure"
inline Ref<Object_36>& g_E188A8 = global<Ref<Object_36>>(game::exe::var::theGame);
inline Ref<UnitInstance>& g_E188D8 = global<Ref<UnitInstance>>(game::exe::var::playerObject);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline s32 function_654F20(Word self) { return callVia<s32>(k3_00654F20, game::exe::fn::other::fn_654F20, self); }
inline s32 function_659400(Word self, Word a1) { return callVia<s32>(k3_00659400, game::exe::fn::other::fn_659400, self, {a1}); }
inline Object_39* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_39*>(k3_00659AA0, game::exe::fn::other::STL_List_BuyNode_00659AA0, 0, {a1, a2, a3}); }
inline Object_46* STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<Object_46*>(k3_0065B160, game::exe::fn::other::STL_Tree_Find_0065B160, self, {a1, a2}); }
inline s32 function_65CE20(Word self, Word a1) { return callVia<s32>(k3_0065CE20, game::exe::fn::other::fn_65CE20, self, {a1}); }
inline s32 function_662A70(Word self, Word a1) { return callVia<s32>(k3_00662A70, game::exe::fn::other::fn_662A70, self, {a1}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6649D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_006649D0, game::exe::fn::other::fn_6649D0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664AF0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00664AF0, game::exe::fn::other::fn_664AF0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664C10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00664C10, game::exe::fn::other::fn_664C10, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664D30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00664D30, game::exe::fn::other::fn_664D30, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00664E50, game::exe::fn::other::fn_664E50, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_4* function_665AE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_4*>(k3_00665AE0, game::exe::fn::other::fn_665AE0, self, {a1, a2, a3, a4}); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, game::exe::fn::menu::fn_665D20, self, {a1, a2, a3, a4, a5}); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0084D560, game::exe::fn::supportSite::buildSupplyClassList, self, {a1, a2, a3}); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
}
}
