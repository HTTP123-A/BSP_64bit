// xeffectsbc0350e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbc0350e_types.h"

namespace game::xeffectsbc0350e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_WaterdropsResource = 0xD647D0;   // table of functions
constexpr u32 kText_Effects_Lightning_villam_00 = 0xD646E8;   // "Effects\Lightning\villam_00"
constexpr u32 kText_MMOD = 0xD64704;   // ".MMOD"
constexpr u32 kText__3dLightning_mshd = 0xD6472C;   // "3dLightning.mshd"
constexpr u32 kText_cLifetime = 0xD6470C;   // "cLifetime"
constexpr u32 kText_lightning_002_dds = 0xD64718;   // "lightning_002.dds"
constexpr u32 kText_simplecolor_mvfm = 0xCFADA4;   // "simplecolor.mvfm"
constexpr u32 kText_waterdrops_mshd = 0xD64844;   // "waterdrops.mshd"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_F8C280 = global<s32>(0xF8C280);
inline Ref<Object_28>& g_F8D394 = global<Ref<Object_28>>(0xF8D394);
namespace exe {
inline s32 NativeParticleResources_GetIndexStream(Word self) { return call<s32>(0xAF10A0, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(0xB72650, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 NativeModelPool_ReturnCanonicalSlot(Word self) { return call<s32>(0xB748C0, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline Object_9* NativeResourceManager_LoadDefaultFactory(Word self, Word a1) { return callVia<Object_9*>(k3_00B80D70, 0xB80D70, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 WaterdropVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BC1860, 0xBC1860, self, {a1}); }
inline s32 Waterdrops_DestructBody(Word self) { return call<s32>(0xBC1F30, self); }
inline s32 Waterdrops_Construct(Word self) { return callVia<s32>(k3_00BC2030, 0xBC2030, self); }
inline s32 WaterdropsPool_Free(Word self, Word a1) { return call<s32>(0xBC2880, self, {a1}); }
inline Waterdrops* WaterdropsPool_Allocate(Word self) { return call<Waterdrops*>(0xBC2BB0, self); }
inline CloudPlaneModel* CloudPlaneModelPool_AllocateThunk() { return callVia<CloudPlaneModel*>(k3_00BC6050, 0xBC6050, 0); }
inline s32 CloudPlaneModel_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BC6060, 0xBC6060, self, {a1, a2, a3, a4}); }
inline LightningModel* LightningModelPool_AllocateThunk() { return callVia<LightningModel*>(k3_00BC7450, 0xBC7450, 0); }
inline s32 LightningModel_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BC7460, 0xBC7460, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline float Vector3f_LengthSquared(Word self) { return callFloat(0x4193E0, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ResourceManager_GetSingleton(Word self) { return call<s32>(0x4C1400, self); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
