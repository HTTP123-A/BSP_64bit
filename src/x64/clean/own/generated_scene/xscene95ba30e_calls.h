// xscene95ba30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene95ba30e_types.h"

namespace game::xscene95ba30e {
constexpr u32 kText_camera = game::exe::var::text::camera;   // "camera"
constexpr u32 kText_slot = game::exe::var::text::slot;   // "slot"
inline Ref<Object_30>& g_E188A8 = global<Ref<Object_30>>(game::exe::var::theGame);
inline Ref<Object_11>& g_F8A0A0 = global<Ref<Object_11>>(game::exe::var::data::data_F8A0A0);
inline Ref<Object_11>& g_F8A0A4 = global<Ref<Object_11>>(game::exe::var::data::data_F8A0A4);
inline s32& g_F8A0A8 = global<s32>(game::exe::var::data::data_F8A0A8);
inline Ref<Object_7>& g_F8A0B0 = global<Ref<Object_7>>(game::exe::var::data::data_F8A0B0);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, game::exe::fn::other::BSP_VehicleClassPartyRows_Resize, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return callVia<s32>(k3_00437BD0, game::exe::fn::vehicleClassRegistry::resizeCache, self, {a1}); }
inline Object_2* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_2*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline Object_8* function_4857F0(Word a1, Word a2, Word a3) { return callVia<Object_8*>(k3_004857F0, game::exe::fn::shared::makeValueNode, 0, {a1, a2, a3}); }
inline s32 function_48FC80(Word self, Word a1) { return callVia<s32>(k3_0048FC80, game::exe::fn::other::valueListGrow, self, {a1}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline Object_26* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_26*>(k3_00718000, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, self, {a1, a2}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 DamageableClass_BindModelPoints(Word self) { return callVia<s32>(k3_00879AD0, game::exe::fn::models::BSP_DamageableClass_BindModelPoints_00879ad0, self); }
inline s32 function_95B130(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0095B130, game::exe::fn::effects::ElementVector_InsertCopies, self, {a1, a2, a3, a4}); }
inline s32 function_95BE70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18) { return callVia<s32>(k3_0095BE70, game::exe::fn::effects::fn_95BE70, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18}); }
inline s32 VehicleClass_RegisterPreload(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_VehicleClass_RegisterPreload, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_95D2C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0095D2C0, game::exe::fn::other::fn_95D2C0, self, {a1, a2, a3, a4, a5}); }
inline s32 VehicleClassModelData_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::models::BSP_VehicleClassModelData_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Warning_Destruct(Word self) { return callVia<s32>(k3_0096F170, game::exe::fn::other::BSP_Warning_Destruct, self); }
}
}
