// xrender70b9d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender70b9d0e_types.h"

namespace game::xrender70b9d0e {
constexpr u32 kText_cShadowFactor = game::exe::var::text::cShadowFactor;   // "cShadowFactor"
constexpr u32 kText_flag_mshd = game::exe::var::text::flag_mshd;   // "flag.mshd"
constexpr u32 kText_num = game::exe::var::text::num;   // "num_"
constexpr u32 kText_num_0 = game::exe::var::text::num_0;   // "num_0"
constexpr u32 kText_num_0_tga = game::exe::var::text::num_0_tga;   // "num_0.tga"
constexpr u32 kText_pf43nf43uf44cc_mvfm = game::exe::var::text::pf43nf43uf44cc_mvfm;   // "pf43nf43uf44cc.mvfm"
constexpr u32 kText_shipnumber = game::exe::var::text::shipnumber;   // "shipnumber"
constexpr u32 kText_tga = game::exe::var::text::tga;   // ".tga"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline u8& g_E1AE75 = global<u8>(game::exe::var::menu::quitAnswerValue);
inline u8& g_E1AE94 = global<u8>(game::exe::var::data::data_E1AE94);
inline u8& g_E1AE95 = global<u8>(game::exe::var::data::data_E1AE95);
inline u8& g_E1AE96 = global<u8>(game::exe::var::data::data_E1AE96);
inline u8& g_E1AE97 = global<u8>(game::exe::var::data::data_E1AE97);
inline u8& g_E1AE98 = global<u8>(game::exe::var::data::data_E1AE98);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline float& g_F875A8 = global<float>(game::exe::var::data::data_F875A8);
inline float& g_F875AC = global<float>(game::exe::var::data::data_F875AC);
inline float& g_F875B0 = global<float>(game::exe::var::data::data_F875B0);
inline float& g_F875B4 = global<float>(game::exe::var::data::data_F875B4);
inline u8& g_F875B8 = global<u8>(game::exe::var::data::data_F875B8);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Object_43>& g_F8D394 = global<Ref<Object_43>>(game::exe::var::mission::renderer);
inline Ref<Object_44>& g_1090AB0 = global<Ref<Object_44>>(game::exe::var::timer);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
inline Ref<Object_23>& g_109CF04 = global<Ref<Object_23>>(game::exe::var::application);
inline s32& g_109D014 = global<s32>(game::exe::var::data::data_109D014);
namespace exe {
inline Object_14* TextureAtlas_FindItem(Word self, Word a1) { return call<Object_14*>(game::exe::fn::effects::findPicture, self, {a1}); }
inline Object_27* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_27*>(game::exe::fn::menu::materialColour, self, {a1}); }
inline Material* Material_AllocateRawSlot() { return call<Material*>(game::exe::fn::material::take, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline Object_10* LogicalTextureBase_GetNameAddress(Word self) { return callVia<Object_10*>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(game::exe::fn::menu::elements, self); }
inline Object_26* MeshObject_GetElement(Word self, Word a1) { return call<Object_26*>(game::exe::fn::effects::part, self, {a1}); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return call<s32>(game::exe::fn::mesh::forgetSections, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(game::exe::fn::menu::appendSection, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(game::exe::fn::effects::geometry, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return call<s32>(game::exe::fn::menu::hasGeometry, self); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(game::exe::fn::render::startSection, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(game::exe::fn::section::take, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_TickProviders(Word self) { return call<s32>(game::exe::fn::files::BSP_VFS_TickProviders, self); }
inline s32 Profiler_EndFrame(Word self) { return call<s32>(game::exe::fn::app::BSP_Profiler_EndFrame, self); }
inline s32 Profiler_BeginCounter(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_Profiler_BeginCounter, self, {a1}); }
inline s32 Profiler_EndCounter(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_Profiler_EndCounter, self, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(game::exe::fn::math::normalize, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(game::exe::fn::math::length, self); }
inline s32* LogicalVertexStream_ReadColour(Word self, Word a1, Word a2) { return call<s32*>(game::exe::fn::render::BSP_LogicalVertexStream_ReadColour, self, {a1, a2}); }
inline Vec3* LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return call<Vec3*>(game::exe::fn::render::readPosition, self, {a1, a2}); }
inline Profiler* Profiler_GetInstance(Word self) { return call<Profiler*>(game::exe::fn::other::BSP_Profiler_GetInstance, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 Game_OnMove(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_Game_OnMove, self, {a1}); }
inline LoadingQueue* LoadingQueue_GetInstance(Word self) { return call<LoadingQueue*>(game::exe::fn::other::BSP_LoadingQueue_GetInstance, self); }
inline s32 LoadingQueue_Update(Word self) { return call<s32>(game::exe::fn::other::BSP_LoadingQueue_Update, self); }
inline Vec3* LogicalVertexStream_ReadNormal(Word self, Word a1, Word a2) { return call<Vec3*>(game::exe::fn::render::BSP_LogicalVertexStream_ReadNormal, self, {a1, a2}); }
inline Object_17* LogicalVertexStream_ReadUV(Word self, Word a1, Word a2) { return call<Object_17*>(game::exe::fn::render::BSP_LogicalVertexStream_ReadUV, self, {a1, a2}); }
inline s32 RefPtr_Release(Word self) { return callVia<s32>(k3_00710630, game::exe::fn::other::BSP_RefPtr_Release_00710630, self); }
inline String* NativeString_FromUnsigned(Word self, Word a1) { return call<String*>(game::exe::fn::other::BSP_NativeString_FromUnsigned, self, {a1}); }
inline s32 GeneratedModel_RegisterShadowFactor(Word self, Word edx_) { return callRegistersVia<s32>(k3_00747560, game::exe::fn::generatedModel::registerShadowFactor, self, edx_); }
inline s32 NoseArt_GetTexturePath(Word self, Word edx_) { return callRegistersVia<s32>(k3_007F9CB0, game::exe::fn::render::BSP_NoseArt_GetTexturePath, self, edx_); }
inline UnitWake* UnitWake_CopySample24_Provisional(Word self, Word a1) { return call<UnitWake*>(game::exe::fn::ocean::BSP_UnitWake_CopySample24_Provisional, self, {a1}); }
inline s32 UnitWake_SampleAtDistance(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::ship::pointOnWake, self, {a1, a2, a3, a4}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::render::BSP_DebugDraw_Circle64, self, edx_, {a1}); }
}
}
