// xeffectsbc0350e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc0350e_types.h"

namespace game::xeffectsbc0350e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_WaterdropsResource = game::exe::var::rdata::rdata_D647D0;   // table of functions
constexpr u32 kText_Effects_Lightning_villam_00 = game::exe::var::text::Effects_Lightning_villam_00;   // "Effects\Lightning\villam_00"
constexpr u32 kText_MMOD = game::exe::var::text::MMOD;   // ".MMOD"
constexpr u32 kText__3dLightning_mshd = game::exe::var::text::n3dLightning_mshd;   // "3dLightning.mshd"
constexpr u32 kText_cLifetime = game::exe::var::text::cLifetime;   // "cLifetime"
constexpr u32 kText_lightning_002_dds = game::exe::var::text::lightning_002_dds;   // "lightning_002.dds"
constexpr u32 kText_simplecolor_mvfm = game::exe::var::text::simplecolor_mvfm;   // "simplecolor.mvfm"
constexpr u32 kText_waterdrops_mshd = game::exe::var::text::waterdrops_mshd;   // "waterdrops.mshd"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_F8C280 = global<s32>(game::exe::var::data::data_F8C280);
inline Ref<Object_28>& g_F8D394 = global<Ref<Object_28>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 NativeParticleResources_GetIndexStream(Word self) { return callVia<s32>(k3_00AF10A0, game::exe::fn::files::BSP_NativeParticleResources_GetIndexStream, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B72650, game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return callVia<DrawSection*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return callVia<s32>(k3_00B74390, game::exe::fn::render::modelBounds, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 NativeModelPool_ReturnCanonicalSlot(Word self) { return callVia<s32>(k3_00B748C0, game::exe::fn::effects::giveNode, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline Object_9* NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<Object_9*>(k3_00B80D70, game::exe::fn::effects::loadDefaultResource, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 WaterdropVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BC1860, game::exe::fn::ocean::BSP_WaterdropVector_Reserve, self, {a1}); }
inline s32 Waterdrops_DestructBody(Word self) { return callVia<s32>(k3_00BC1F30, game::exe::fn::ocean::BSP_Waterdrops_DestructBody, self); }
inline s32 Waterdrops_Construct(Word self) { return callVia<s32>(k3_00BC2030, game::exe::fn::ocean::BSP_Waterdrops_Construct, self); }
inline s32 WaterdropsPool_Free(Word self, Word a1) { return callVia<s32>(k3_00BC2880, game::exe::fn::ocean::BSP_WaterdropsPool_Free, self, {a1}); }
inline Waterdrops* WaterdropsPool_Allocate(Word self) { return callVia<Waterdrops*>(k3_00BC2BB0, game::exe::fn::ocean::BSP_WaterdropsPool_Allocate, self); }
inline CloudPlaneModel* CloudPlaneModelPool_AllocateThunk() { return callVia<CloudPlaneModel*>(k3_00BC6050, game::exe::fn::models::BSP_CloudPlaneModelPool_AllocateThunk, 0); }
inline s32 CloudPlaneModel_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BC6060, game::exe::fn::models::BSP_CloudPlaneModel_Construct, self, {a1, a2, a3, a4}); }
inline LightningModel* LightningModelPool_AllocateThunk() { return callVia<LightningModel*>(k3_00BC7450, game::exe::fn::render::BSP_LightningModelPool_AllocateThunk, 0); }
inline s32 LightningModel_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BC7460, game::exe::fn::render::BSP_LightningModel_Construct, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline float Vector3f_LengthSquared(Word self) { return callFloatVia(k3_004193E0, game::exe::fn::other::BSP_Vector3f_LengthSquared, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ResourceManager_GetSingleton(Word self) { return callVia<s32>(k3_004C1400, game::exe::fn::effects::resources, self); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
