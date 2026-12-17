// xcamera_and_inputb1bf40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputb1bf40e_types.h"

namespace game::xcamera_and_inputb1bf40e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_DestroyNativeInstanceGeneratorBinding = game::exe::var::rdata::rdata_D619F8;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_IN_s_IN_s_cVtxElemScale_i_s_cVtxElemOffs = game::exe::var::rdata::rdata_D5F400;   // "	IN.%s=IN.%s * cVtxElemScale[%i].%s + cVtxElemOffset[%i].%s;"
constexpr u32 kText_c3dNodeAnimator = game::exe::var::text::c3dNodeAnimator;   // "c3dNodeAnimator"
constexpr u32 kText_cCameraAnimator = game::exe::var::text::cCameraAnimator;   // "cCameraAnimator"
constexpr u32 kText_dcl_color = game::exe::var::text::dcl_color;   // "dcl_color"
constexpr u32 kText_dcl_texcoord = game::exe::var::text::dcl_texcoord;   // "dcl_texcoord"
constexpr u32 kText_main = game::exe::var::text::main;   // "main"
constexpr u32 kText_psa1 = game::exe::var::text::psa1;   // ".psa1"
constexpr u32 kText_psa2 = game::exe::var::text::psa2;   // ".psa2"
constexpr u32 kText_shaderfx_debug = game::exe::var::text::shaderfx_debug;   // "shaderfx/debug/"
constexpr u32 kText_shore = game::exe::var::text::shore;   // "shore"
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline s32& g_108FD30 = global<s32>(game::exe::var::data::data_108FD30);
inline u8& g_10900C5 = global<u8>(game::exe::var::data::data_10900C5);
inline u8& g_10900C6 = global<u8>(game::exe::var::data::data_10900C6);
inline Ref<TypeId>& g_10900E0 = global<Ref<TypeId>>(game::exe::var::data::data_10900E0);
inline Ref<TypeId>& g_10900E4 = global<Ref<TypeId>>(game::exe::var::data::data_10900E4);
inline s32& g_10900E8 = global<s32>(game::exe::var::data::data_10900E8);
inline Ref<Object_35>& g_109CEEC = global<Ref<Object_35>>(game::exe::var::mission::fileSystem);
inline TypeInfo& g_109DB84 = global<TypeInfo>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32* D3D9Renderer_GetDevice(Word self) { return callVia<s32*>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 Renderer_SetClipPlane(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B23E50, game::exe::fn::render::BSP_Renderer_SetClipPlane, self, {a1, a2}); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24460, game::exe::fn::d3D9Renderer::setRenderStateCached, self, {a1, a2}); }
inline s32 PlaneSet_CopyInlineRecords(Word self, Word a1) { return callVia<s32>(k3_00B250B0, game::exe::fn::planes::BSP_PlaneSet_CopyInlineRecords, self, {a1}); }
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return callVia<s32>(k3_00B34680, game::exe::fn::other::BSP_PointerArray_ReserveMinimumTen, self, {a1}); }
inline s32 ShaderField_ConstructComponentSwizzle(Word self, Word a1) { return callVia<s32>(k3_00B34E90, game::exe::fn::render::BSP_ShaderField_ConstructComponentSwizzle, self, {a1}); }
template <class... A> s32 ShaderSource_AppendFormattedLine(A... a) { return callVia<s32>(k3_00B35110, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {Word(a)...}); }
inline Matrix* Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B632D0, game::exe::fn::cameraInput::inverse, self, edx_); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63B30, game::exe::fn::cameraInput::inverseOfPose, self, edx_); }
inline u32 PlaneSet_GetCount(Word self) { return callVia<u32>(k3_00B65080, game::exe::fn::planes::BSP_PlaneSet_GetCount, self); }
inline Plane* PlaneSet_GetPlane(Word self, Word a1) { return callVia<Plane*>(k3_00B656F0, game::exe::fn::planes::BSP_PlaneSet_GetPlane, self, {a1}); }
inline u8 PlaneSet_GetFlags(Word self, Word a1) { return callVia<u8>(k3_00B65700, game::exe::fn::planes::BSP_PlaneSet_GetFlags, self, {a1}); }
inline s32 Plane_Transform(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B65BA0, game::exe::fn::planes::BSP_Plane_Transform, self, {a1, a2}); }
inline s32 Camera_GetViewMatrix(Word self) { return callVia<s32>(k3_00B6FCB0, game::exe::fn::cameraInput::viewOfCamera, self); }
inline s32 Camera_GetProjectionMatrix(Word self) { return callVia<s32>(k3_00B6FCF0, game::exe::fn::render::projection, self); }
inline s32 Camera_GetInverseViewProjection(Word self) { return callVia<s32>(k3_00B70510, game::exe::fn::camera::BSP_Camera_GetInverseViewProjection, self); }
inline Object_11* Camera_GetFrustum(Word self) { return callVia<Object_11*>(k3_00B70710, game::exe::fn::scene::cameraPlanes, self); }
inline Object_42* ResourceInstanceTypeTree_Find_Provisional(Word self, Word a1, Word a2) { return callVia<Object_42*>(k3_00B783E0, game::exe::fn::files::BSP_ResourceInstanceTypeTree_Find_Provisional, self, {a1, a2}); }
inline s32 CG_scalar_deleting_dtor(Word self, Word a1) { return callVia<s32>(k3_00B7DE00, game::exe::fn::other::CG_scalar_deleting_dtor_00b7de00, self, {a1}); }
inline s32 AmbientLight_GetColor(Word self) { return callVia<s32>(k3_00B84C60, game::exe::fn::render::BSP_AmbientLight_GetColor, self); }
inline s32 CameraBindingItem_GetTypeDescriptor() { return callVia<s32>(k3_00B8A1C0, game::exe::fn::camera::BSP_CameraBindingItem_GetTypeDescriptor, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 function_C2E004(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_C2E004, 0, {a1, a2, a3, a4}); }
inline s32 function_C2E00A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(game::exe::fn::other::fn_C2E00A, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32* Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return callVia<s32*>(k3_004FB850, game::exe::fn::ocean::packColour, self, {a1}); }
inline Object_38* TypeId_GetCounterSingleton(Word self) { return callVia<Object_38*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
