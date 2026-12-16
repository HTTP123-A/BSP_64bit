// xscene95ba30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene95ba30e_types.h"

namespace game::xscene95ba30e {
constexpr u32 kText_camera = 0xD04EC8;   // "camera"
constexpr u32 kText_slot = 0xCEB728;   // "slot"
inline Ref<Object_30>& g_E188A8 = global<Ref<Object_30>>(0xE188A8);
inline Ref<Object_11>& g_F8A0A0 = global<Ref<Object_11>>(0xF8A0A0);
inline Ref<Object_11>& g_F8A0A4 = global<Ref<Object_11>>(0xF8A0A4);
inline s32& g_F8A0A8 = global<s32>(0xF8A0A8);
inline Ref<Object_7>& g_F8A0B0 = global<Ref<Object_7>>(0xF8A0B0);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, 0x4359E0, self, {a1}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return call<s32>(0x437BD0, self, {a1}); }
inline Object_2* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_2*>(0x437F50, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline Object_8* function_4857F0(Word a1, Word a2, Word a3) { return call<Object_8*>(0x4857F0, 0, {a1, a2, a3}); }
inline s32 function_48FC80(Word self, Word a1) { return call<s32>(0x48FC80, self, {a1}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<s32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, 0x5471B0, self, {a1}); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline Object_26* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return call<Object_26*>(0x718000, self, {a1, a2}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 DamageableClass_BindModelPoints(Word self) { return call<s32>(0x879AD0, self); }
inline s32 function_95B130(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0095B130, 0x95B130, self, {a1, a2, a3, a4}); }
inline s32 function_95BE70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18) { return callVia<s32>(k3_0095BE70, 0x95BE70, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18}); }
inline s32 VehicleClass_RegisterPreload(Word self, Word ebx_) { return callWith<s32>(0x95C640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_95D2C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x95D2C0, self, {a1, a2, a3, a4, a5}); }
inline s32 VehicleClassModelData_Destruct(Word self, Word ebx_) { return callWith<s32>(0x95DB40, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Warning_Destruct(Word self) { return callVia<s32>(k3_0096F170, 0x96F170, self); }
}
}
