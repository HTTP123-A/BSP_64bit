// xrenderbbcba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderbbcba0e_types.h"

namespace game::xrenderbbcba0e {
constexpr u32 kFunction_439750 = game::exe::fn::shared::fn_439750;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_Profiler = game::exe::var::rdata::rdata_D6867C;   // table of functions
constexpr u32 kTable_SkyBox = game::exe::var::rdata::rdata_D64618;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_A_tga = game::exe::var::text::A_tga;   // "_A.tga"
constexpr u32 kText_B_tga = game::exe::var::text::B_tga;   // "_B.tga"
constexpr u32 kText_C_tga = game::exe::var::text::C_tga;   // "_C.tga"
constexpr u32 kText_cLuminance = game::exe::var::text::cLuminance;   // "cLuminance"
constexpr u32 kText_cOffset0 = game::exe::var::text::cOffset0;   // "cOffset0"
constexpr u32 kText_cOffset1 = game::exe::var::text::cOffset1;   // "cOffset1"
constexpr u32 kText_cOffset2 = game::exe::var::text::cOffset2;   // "cOffset2"
constexpr u32 kText_cOffset3 = game::exe::var::text::cOffset3;   // "cOffset3"
constexpr u32 kText_cTextureSize = game::exe::var::text::cTextureSize;   // "cTextureSize"
constexpr u32 kText_sky_skybox_mmod = game::exe::var::text::sky_skybox_mmod;   // "sky\skybox.mmod"
constexpr u32 kText_skyboxdummy_a = game::exe::var::text::skyboxdummy_a;   // "skyboxdummy_a"
constexpr u32 kText_skyboxdummy_b = game::exe::var::text::skyboxdummy_b;   // "skyboxdummy_b"
constexpr u32 kText_skyboxdummy_c = game::exe::var::text::skyboxdummy_c;   // "skyboxdummy_c"
inline s32& g_0 = global<s32>(0x0);
inline s32& g_E15118 = global<s32>(game::exe::var::data::data_E15118);
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(game::exe::var::mission::renderer);
inline s32& g_109DB50 = global<s32>(game::exe::var::data::data_109DB50);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 LogicalTextureBase_GetNameAddress(Word self) { return callVia<s32>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B72650, game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {a1}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline s32 RenderableBounds_Reset_Provisional(Word self) { return callVia<s32>(k3_00B72B50, game::exe::fn::render::BSP_RenderableBounds_Reset_Provisional, self); }
inline Object_23* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_23*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline RenderableBounds* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<RenderableBounds*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline Object_16* NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<Object_16*>(k3_00B80D70, game::exe::fn::effects::loadDefaultResource, self, {a1}); }
inline s32 RandomState_NextU32(Word self) { return callVia<s32>(k3_00BA2C20, game::exe::fn::ocean::random, self); }
inline SkyBox* SkyBox_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SkyBox*>(k3_00BBF8A0, game::exe::fn::ocean::BSP_SkyBox_Construct, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline RandomState* RandomThreads_GetState(Word self) { return callVia<RandomState*>(k3_00BD2ED0, game::exe::fn::other::BSP_RandomThreads_GetState, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 vector_constructor_iterator(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00403560, game::exe::fn::shared::vector_constructor_iterator, 0, {a1, a2, a3, a4}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 ResourceManager_GetSingleton(Word self) { return callVia<s32>(k3_004C1400, game::exe::fn::effects::resources, self); }
}
}
