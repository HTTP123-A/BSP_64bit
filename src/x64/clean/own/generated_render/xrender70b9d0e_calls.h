// xrender70b9d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender70b9d0e_types.h"

namespace game::xrender70b9d0e {
constexpr u32 kText_cShadowFactor = 0xCFF638;   // "cShadowFactor"
constexpr u32 kText_flag_mshd = 0xCFD4F0;   // "flag.mshd"
constexpr u32 kText_num = 0xCFD774;   // "num_"
constexpr u32 kText_num_0 = 0xCFD7A8;   // "num_0"
constexpr u32 kText_num_0_tga = 0xCFD77C;   // "num_0.tga"
constexpr u32 kText_pf43nf43uf44cc_mvfm = 0xCFD788;   // "pf43nf43uf44cc.mvfm"
constexpr u32 kText_shipnumber = 0xCFD79C;   // "shipnumber"
constexpr u32 kText_tga = 0xCE9C1C;   // ".tga"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
inline u8& g_E1AE94 = global<u8>(0xE1AE94);
inline u8& g_E1AE95 = global<u8>(0xE1AE95);
inline u8& g_E1AE96 = global<u8>(0xE1AE96);
inline u8& g_E1AE97 = global<u8>(0xE1AE97);
inline u8& g_E1AE98 = global<u8>(0xE1AE98);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F875A8 = global<float>(0xF875A8);
inline float& g_F875AC = global<float>(0xF875AC);
inline float& g_F875B0 = global<float>(0xF875B0);
inline float& g_F875B4 = global<float>(0xF875B4);
inline u8& g_F875B8 = global<u8>(0xF875B8);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Object_43>& g_F8D394 = global<Ref<Object_43>>(0xF8D394);
inline Ref<Object_44>& g_1090AB0 = global<Ref<Object_44>>(0x1090AB0);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
inline Ref<Object_23>& g_109CF04 = global<Ref<Object_23>>(0x109CF04);
inline s32& g_109D014 = global<s32>(0x109D014);
namespace exe {
inline Object_14* TextureAtlas_FindItem(Word self, Word a1) { return call<Object_14*>(0xAEFB20, self, {a1}); }
inline Object_27* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_27*>(0xB179F0, self, {a1}); }
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, 0xB18900, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline Object_10* LogicalTextureBase_GetNameAddress(Word self) { return call<Object_10*>(0xB33E40, self); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(0xB72B40, self); }
inline Object_26* MeshObject_GetElement(Word self, Word a1) { return call<Object_26*>(0xB732C0, self, {a1}); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return call<s32>(0xB73C10, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return call<s32>(0xB74650, self); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_TickProviders(Word self) { return call<s32>(0xBDB0B0, self); }
inline s32 Profiler_EndFrame(Word self) { return call<s32>(0xBE34D0, self); }
inline s32 Profiler_BeginCounter(Word self, Word a1) { return call<s32>(0xBE3640, self, {a1}); }
inline s32 Profiler_EndCounter(Word self, Word a1) { return call<s32>(0xBE3660, self, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(0x42B260, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32* LogicalVertexStream_ReadColour(Word self, Word a1, Word a2) { return call<s32*>(0x476180, self, {a1, a2}); }
inline Vec3* LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return call<Vec3*>(0x4768D0, self, {a1, a2}); }
inline Profiler* Profiler_GetInstance(Word self) { return call<Profiler*>(0x4C1DD0, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 Game_OnMove(Word self, Word a1) { return call<s32>(0x4E4A40, self, {a1}); }
inline LoadingQueue* LoadingQueue_GetInstance(Word self) { return call<LoadingQueue*>(0x4FDE20, self); }
inline s32 LoadingQueue_Update(Word self) { return call<s32>(0x509190, self); }
inline Vec3* LogicalVertexStream_ReadNormal(Word self, Word a1, Word a2) { return call<Vec3*>(0x70FDB0, self, {a1, a2}); }
inline Object_17* LogicalVertexStream_ReadUV(Word self, Word a1, Word a2) { return call<Object_17*>(0x7100A0, self, {a1, a2}); }
inline s32 RefPtr_Release(Word self) { return call<s32>(0x710630, self); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return call<String*>(0x711370, self, {a1}); }
inline s32 GeneratedModel_RegisterShadowFactor(Word self, Word edx_) { return callRegistersVia<s32>(k3_00747560, 0x747560, self, edx_); }
inline s32 NoseArt_GetTexturePath(Word self, Word edx_) { return callRegistersVia<s32>(k3_007F9CB0, 0x7F9CB0, self, edx_); }
inline UnitWake* UnitWake_CopySample24_Provisional(Word self, Word a1) { return call<UnitWake*>(0x810160, self, {a1}); }
inline s32 UnitWake_SampleAtDistance(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x810630, self, {a1, a2, a3, a4}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x860710, self, edx_, {a1}); }
}
}
