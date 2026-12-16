// xscene488630_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene488630_types.h"

namespace game::xscene488630 {
constexpr u32 kFunction_48CEC0 = 0x48CEC0;
constexpr u32 kFunction_48F1D0 = 0x48F1D0;
constexpr u32 kFunction_NamedBuffer_Clear = 0x48E0A0;
constexpr u32 kTable_Unknown = 0xCE67AC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline Object_59* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_59*>(0xB62D10, self, {a1, a2}); }
inline Object_12* free(Word a1) { return call<Object_12*>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Object_56* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_56*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool function_420750(Word self, Word a1) { return callVia<bool>(k3_00420750, 0x420750, self, {a1}); }
inline s32 function_47BF40(Word self) { return call<s32>(0x47BF40, self); }
inline s32 STL_Vector_Size(Word self) { return call<s32>(0x47C4D0, self); }
inline s32 Record4C_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D2E0, 0x47D2E0, self, {a1}); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x47E970, self); }
inline Object_45* function_47EA00(Word self) { return callVia<Object_45*>(k3_0047EA00, 0x47EA00, self); }
inline Object_29* function_47EAC0(Word self) { return call<Object_29*>(0x47EAC0, self); }
inline s32 function_47EB80(Word self) { return callVia<s32>(k3_0047EB80, 0x47EB80, self); }
inline Object_45* function_47F6E0(Word a1, Word a2, Word a3) { return callVia<Object_45*>(k3_0047F6E0, 0x47F6E0, 0, {a1, a2, a3}); }
inline s32 SceneEntityLayer_ResetChild(Word self, Word a1, Word a2) { return call<s32>(0x481430, self, {a1, a2}); }
inline s32 SceneEntityLayers_ResetAll(Word self) { return callVia<s32>(k3_004814C0, 0x4814C0, self); }
inline s32 STL_Pod18Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x4841A0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_484230(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00484230, 0x484230, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_486500(Word a1, Word a2, Word a3) { return call<s32>(0x486500, 0, {a1, a2, a3}); }
inline s32 function_486540(Word a1, Word a2, Word a3) { return call<s32>(0x486540, 0, {a1, a2, a3}); }
inline s32 function_4867C0(Word a1, Word a2, Word a3) { return call<s32>(0x4867C0, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word a1, Word a2, Word a3) { return call<s32>(0x486850, 0, {a1, a2, a3}); }
inline s32 function_486980(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486980, 0x486980, 0, {a1, a2, a3}); }
inline s32 STL_Pod18Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x486BE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointerVector_CopyRange(Word a1, Word a2, Word a3) { return call<s32>(0x486F80, 0, {a1, a2, a3}); }
inline Object_56* TrafficGroup_FlushPendingVisibility(Word self) { return callVia<Object_56*>(k3_00487940, 0x487940, self); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x488BF0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_489460(Word a1, Word a2, Word a3) { return call<s32>(0x489460, 0, {a1, a2, a3}); }
inline s32 function_4894C0(Word a1, Word a2, Word a3) { return call<s32>(0x4894C0, 0, {a1, a2, a3}); }
inline s32 function_489AF0(Word self) { return callVia<s32>(k3_00489AF0, 0x489AF0, self); }
inline Object_20* function_489C40(Word self, Word a1) { return callVia<Object_20*>(k3_00489C40, 0x489C40, self, {a1}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, 0x489DD0, self); }
inline Object_18* LayeredEntity_GetLayerMember(Word self, Word a1, Word a2) { return call<Object_18*>(0x48C6A0, self, {a1, a2}); }
inline s32 function_48D010(Word self) { return call<s32>(0x48D010, self); }
inline s32 STL_inst_48D2F0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x48D2F0, self, {a1, a2, a3}); }
inline s32 function_48D370(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048D370, 0x48D370, self, {a1, a2, a3}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 function_48E670(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x48E670, self, {a1, a2, a3}); }
inline s32 function_48E6D0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x48E6D0, self, {a1, a2, a3}); }
inline bool function_48F230(Word self) { return call<bool>(0x48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline s32 function_490130(Word self, Word a1) { return call<s32>(0x490130, self, {a1}); }
inline s32 STL_xlen_throw() { return call<s32>(0x490240, 0); }
inline s32 function_4902B0() { return callVia<s32>(k3_004902B0, 0x4902B0, 0); }
inline s32 function_490390() { return callVia<s32>(k3_00490390, 0x490390, 0); }
inline s32 function_490470() { return callVia<s32>(k3_00490470, 0x490470, 0); }
inline Object_43* function_4907A0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_43*>(0x4907A0, self, {a1, a2, a3, a4}); }
inline s32 function_4914A0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4914A0, self, edx_, {a1, a2}); }
inline Object_56* ShipIdleActor_Instantiate(Word self, Word a1) { return call<Object_56*>(0x491950, self, {a1}); }
inline bool STL_DwordVector_Buy(Word self, Word a1) { return call<bool>(0x4924C0, self, {a1}); }
inline s32 function_4942E0(Word self, Word a1) { return callVia<s32>(k3_004942E0, 0x4942E0, self, {a1}); }
inline Object_56* ShipIdleActors_Update(Word self) { return call<Object_56*>(0x494F30, self); }
inline s32 function_499CE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00499CE0, 0x499CE0, 0, {a1, a2, a3}); }
inline s32 STL_List_Splice(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<s32>(0x499D10, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline Object_29* STL_UninitializedCopy_Vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_29*>(0x49A100, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_49A1E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0049A1E0, 0x49A1E0, 0, {a1, a2, a3}); }
inline s32 function_49E3E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0049E3E0, 0x49E3E0, self, {a1, a2, a3}); }
inline Object_29* function_49E420(Word self, Word a1, Word a2, Word a3) { return call<Object_29*>(0x49E420, self, {a1, a2, a3}); }
inline s32 STL_UninitializedCopy(Word a1, Word a2, Word a3) { return call<s32>(0x49E450, 0, {a1, a2, a3}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4B0F80, self, {a1, a2, a3}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return call<bool>(0x4B48E0, self, {a1}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline s32 Party_RelativeToLocalPlayer(Word self) { return call<s32>(0x803BE0, self); }
inline Object_56* MissionEntity_Kill(Word self, Word a1) { return callVia<Object_56*>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
