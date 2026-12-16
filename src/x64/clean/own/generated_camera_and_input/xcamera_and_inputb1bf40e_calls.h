// xcamera_and_inputb1bf40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputb1bf40e_types.h"

namespace game::xcamera_and_inputb1bf40e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_DestroyNativeInstanceGeneratorBinding = 0xD619F8;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_IN_s_IN_s_cVtxElemScale_i_s_cVtxElemOffs = 0xD5F400;   // "	IN.%s=IN.%s * cVtxElemScale[%i].%s + cVtxElemOffset[%i].%s;"
constexpr u32 kText_c3dNodeAnimator = 0xD62E50;   // "c3dNodeAnimator"
constexpr u32 kText_cCameraAnimator = 0xD62E84;   // "cCameraAnimator"
constexpr u32 kText_dcl_color = 0xD62B18;   // "dcl_color"
constexpr u32 kText_dcl_texcoord = 0xD62B24;   // "dcl_texcoord"
constexpr u32 kText_main = 0xD582A0;   // "main"
constexpr u32 kText_psa1 = 0xD62B3C;   // ".psa1"
constexpr u32 kText_psa2 = 0xD62B34;   // ".psa2"
constexpr u32 kText_shaderfx_debug = 0xD62B00;   // "shaderfx/debug/"
constexpr u32 kText_shore = 0xD62B44;   // "shore"
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline s32& g_108FD30 = global<s32>(0x108FD30);
inline u8& g_10900C5 = global<u8>(0x10900C5);
inline u8& g_10900C6 = global<u8>(0x10900C6);
inline Ref<TypeId>& g_10900E0 = global<Ref<TypeId>>(0x10900E0);
inline Ref<TypeId>& g_10900E4 = global<Ref<TypeId>>(0x10900E4);
inline s32& g_10900E8 = global<s32>(0x10900E8);
inline Ref<Object_35>& g_109CEEC = global<Ref<Object_35>>(0x109CEEC);
inline TypeInfo& g_109DB84 = global<TypeInfo>(0x109DB84);
namespace exe {
inline s32* D3D9Renderer_GetDevice(Word self) { return call<s32*>(0xB1FEF0, self); }
inline s32 Renderer_SetClipPlane(Word self, Word a1, Word a2) { return call<s32>(0xB23E50, self, {a1, a2}); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return call<s32>(0xB24460, self, {a1, a2}); }
inline s32 PlaneSet_CopyInlineRecords(Word self, Word a1) { return call<s32>(0xB250B0, self, {a1}); }
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return call<s32>(0xB34680, self, {a1}); }
inline s32 ShaderField_ConstructComponentSwizzle(Word self, Word a1) { return callVia<s32>(k3_00B34E90, 0xB34E90, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return call<s32>(0xB35110, 0, {Word(a)...}); }
inline Matrix* Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegisters<Matrix*>(0xB632D0, self, edx_); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegisters<s32>(0xB63B30, self, edx_); }
inline u32 PlaneSet_GetCount(Word self) { return call<u32>(0xB65080, self); }
inline Plane* PlaneSet_GetPlane(Word self, Word a1) { return call<Plane*>(0xB656F0, self, {a1}); }
inline u8 PlaneSet_GetFlags(Word self, Word a1) { return call<u8>(0xB65700, self, {a1}); }
inline s32 Plane_Transform(Word self, Word a1, Word a2) { return call<s32>(0xB65BA0, self, {a1, a2}); }
inline s32 Camera_GetViewMatrix(Word self) { return call<s32>(0xB6FCB0, self); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, 0xB6FCF0, self); }
inline s32 Camera_GetInverseViewProjection(Word self) { return call<s32>(0xB70510, self); }
inline Object_11* Camera_GetFrustum(Word self) { return call<Object_11*>(0xB70710, self); }
inline Object_42* ResourceInstanceTypeTree_Find_Provisional(Word self, Word a1, Word a2) { return callVia<Object_42*>(k3_00B783E0, 0xB783E0, self, {a1, a2}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return callVia<s32>(k3_00B7DE00, 0xB7DE00, self, {a1}); }
inline s32 AmbientLight_GetColor(Word self) { return call<s32>(0xB84C60, self); }
inline s32 CameraBindingItem_GetTypeDescriptor() { return callVia<s32>(k3_00B8A1C0, 0xB8A1C0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 function_C2E004(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2E004, 0, {a1, a2, a3, a4}); }
inline s32 function_C2E00A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(0xC2E00A, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32* Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return call<s32*>(0x4FB850, self, {a1}); }
inline Object_38* TypeId_GetCounterSingleton(Word self) { return callVia<Object_38*>(k3_006FAC20, 0x6FAC20, self); }
}
}
