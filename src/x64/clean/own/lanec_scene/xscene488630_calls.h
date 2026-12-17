// xscene488630_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene488630_types.h"

namespace game::xscene488630 {
constexpr u32 kFunction_48CEC0 = game::exe::fn::other::fn_48CEC0;
constexpr u32 kFunction_48F1D0 = game::exe::fn::other::fn_48F1D0;
constexpr u32 kFunction_NamedBuffer_Clear = game::exe::fn::other::BSP_NamedBuffer_Clear;
constexpr u32 kTable_Unknown = game::exe::var::rdata::rdata_CE67AC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline Object_59* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_59*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline Object_12* free(Word a1) { return call<Object_12*>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Object_56* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_56*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool function_420750(Word self, Word a1) { return callVia<bool>(k3_00420750, game::exe::fn::ships::fn_420750, self, {a1}); }
inline s32 function_47BF40(Word self) { return callVia<s32>(k3_0047BF40, game::exe::fn::other::fn_47BF40, self); }
inline s32 STL_Vector_Size(Word self) { return callVia<s32>(k3_0047C4D0, game::exe::fn::other::STL_Vector_Size_0047c4d0, self); }
inline s32 Record4C_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D2E0, game::exe::fn::other::BSP_Record4C_Copy, self, {a1}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_0047E970, game::exe::fn::other::STL_allocator_allocate_0047e970, self); }
inline Object_45* function_47EA00(Word self) { return callVia<Object_45*>(k3_0047EA00, game::exe::fn::scene::fn_47EA00, self); }
inline Object_29* function_47EAC0(Word self) { return callVia<Object_29*>(k3_0047EAC0, game::exe::fn::ships::fn_47EAC0, self); }
inline s32 function_47EB80(Word self) { return callVia<s32>(k3_0047EB80, game::exe::fn::mission::fn_47EB80, self); }
inline Object_45* function_47F6E0(Word a1, Word a2, Word a3) { return callVia<Object_45*>(k3_0047F6E0, game::exe::fn::scene::fn_47F6E0, 0, {a1, a2, a3}); }
inline s32 SceneEntityLayer_ResetChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00481430, game::exe::fn::other::BSP_SceneEntityLayer_ResetChild, self, {a1, a2}); }
inline s32 SceneEntityLayers_ResetAll(Word self) { return callVia<s32>(k3_004814C0, game::exe::fn::other::BSP_SceneEntityLayers_ResetAll, self); }
inline s32 STL_Pod18Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004841A0, game::exe::fn::app::STL_Pod18Range_UninitializedCopy_004841a0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_484230(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00484230, game::exe::fn::mission::fn_484230, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_486500(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486500, game::exe::fn::ships::fn_486500, 0, {a1, a2, a3}); }
inline s32 function_486540(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486540, game::exe::fn::other::fn_486540, 0, {a1, a2, a3}); }
inline s32 function_4867C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004867C0, game::exe::fn::ships::fn_4867C0, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486850, game::exe::fn::other::STL_TagDispatch_00486850, 0, {a1, a2, a3}); }
inline s32 function_486980(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486980, game::exe::fn::mission::fn_486980, 0, {a1, a2, a3}); }
inline s32 STL_Pod18Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00486BE0, game::exe::fn::app::STL_Pod18Range_UninitializedFillN_00486be0, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointerVector_CopyRange(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486F80, game::exe::fn::other::BSP_PointerVector_CopyRange_00486F80, 0, {a1, a2, a3}); }
inline Object_56* TrafficGroup_FlushPendingVisibility(Word self) { return callVia<Object_56*>(k3_00487940, game::exe::fn::other::BSP_TrafficGroup_FlushPendingVisibility, self); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00488BF0, game::exe::fn::other::STL_inst_00488bf0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_489460(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00489460, game::exe::fn::other::fn_489460, 0, {a1, a2, a3}); }
inline s32 function_4894C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004894C0, game::exe::fn::other::fn_4894C0, 0, {a1, a2, a3}); }
inline s32 function_489AF0(Word self) { return callVia<s32>(k3_00489AF0, game::exe::fn::ships::fn_489AF0, self); }
inline Object_20* function_489C40(Word self, Word a1) { return callVia<Object_20*>(k3_00489C40, game::exe::fn::border::exitAt, self, {a1}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, game::exe::fn::other::BSP_ListNode_Destruct, self); }
inline Object_18* LayeredEntity_GetLayerMember(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_0048C6A0, game::exe::fn::other::BSP_LayeredEntity_GetLayerMember, self, {a1, a2}); }
inline s32 function_48D010(Word self) { return callVia<s32>(k3_0048D010, game::exe::fn::ships::fn_48D010, self); }
inline s32 STL_inst_48D2F0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048D2F0, game::exe::fn::other::STL_inst_0048d2f0, self, {a1, a2, a3}); }
inline s32 function_48D370(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048D370, game::exe::fn::mission::fn_48D370, self, {a1, a2, a3}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 function_48E670(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048E670, game::exe::fn::other::fn_48E670, self, {a1, a2, a3}); }
inline s32 function_48E6D0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048E6D0, game::exe::fn::other::fn_48E6D0, self, {a1, a2, a3}); }
inline bool function_48F230(Word self) { return callVia<bool>(k3_0048F230, game::exe::fn::other::fn_48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline s32 function_490130(Word self, Word a1) { return callVia<s32>(k3_00490130, game::exe::fn::other::fn_490130, self, {a1}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00490240, game::exe::fn::other::STL_xlen_throw_00490240, 0); }
inline s32 function_4902B0() { return callVia<s32>(k3_004902B0, game::exe::fn::scene::fn_4902B0, 0); }
inline s32 function_490390() { return callVia<s32>(k3_00490390, game::exe::fn::ships::fn_490390, 0); }
inline s32 function_490470() { return callVia<s32>(k3_00490470, game::exe::fn::mission::fn_490470, 0); }
inline Object_43* function_4907A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_43*>(k3_004907A0, game::exe::fn::other::fn_4907A0, self, {a1, a2, a3, a4}); }
inline s32 function_4914A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004914A0, game::exe::fn::scene::fn_4914A0, self, edx_, {a1, a2}); }
inline Object_56* ShipIdleActor_Instantiate(Word self, Word a1) { return callVia<Object_56*>(k3_00491950, game::exe::fn::ships::BSP_ShipIdleActor_Instantiate, self, {a1}); }
inline bool STL_DwordVector_Buy(Word self, Word a1) { return callVia<bool>(k3_004924C0, game::exe::fn::other::STL_DwordVector_Buy_004924C0, self, {a1}); }
inline s32 function_4942E0(Word self, Word a1) { return callVia<s32>(k3_004942E0, game::exe::fn::ships::fn_4942E0, self, {a1}); }
inline Object_56* ShipIdleActors_Update(Word self) { return callVia<Object_56*>(k3_00494F30, game::exe::fn::ships::BSP_ShipIdleActors_Update, self); }
inline s32 function_499CE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00499CE0, game::exe::fn::ships::fn_499CE0, 0, {a1, a2, a3}); }
inline s32 STL_List_Splice(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<s32>(k3_00499D10, game::exe::fn::other::STL_List_Splice_00499D10, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline Object_29* STL_UninitializedCopy_Vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_29*>(k3_0049A100, game::exe::fn::app::STL_UninitializedCopy_Vectors_0049A100, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_49A1E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0049A1E0, game::exe::fn::ships::fn_49A1E0, 0, {a1, a2, a3}); }
inline s32 function_49E3E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0049E3E0, game::exe::fn::ships::fn_49E3E0, self, {a1, a2, a3}); }
inline Object_29* function_49E420(Word self, Word a1, Word a2, Word a3) { return callVia<Object_29*>(k3_0049E420, game::exe::fn::other::fn_49E420, self, {a1, a2, a3}); }
inline s32 STL_UninitializedCopy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0049E450, game::exe::fn::app::STL_UninitializedCopy_0049E450, 0, {a1, a2, a3}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B0F80, game::exe::fn::soldier::plays, self, {a1, a2, a3}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return callVia<bool>(k3_004B48E0, game::exe::fn::scene::gameSees, self, {a1}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline s32 Party_RelativeToLocalPlayer(Word self) { return callVia<s32>(k3_00803BE0, game::exe::fn::other::BSP_Party_RelativeToLocalPlayer, self); }
inline Object_56* MissionEntity_Kill(Word self, Word a1) { return callVia<Object_56*>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
