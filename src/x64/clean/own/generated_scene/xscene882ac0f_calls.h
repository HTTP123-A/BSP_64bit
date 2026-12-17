// xscene882ac0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene882ac0f_types.h"

namespace game::xscene882ac0f {
constexpr u32 kText_NULL = game::exe::var::text::NULL_;   // "NULL"
constexpr u32 kText_colormap_dds = game::exe::var::text::colormap_dds;   // "_colormap.dds"
constexpr u32 kText_heightmap_tdt = game::exe::var::text::heightmap_tdt;   // "_heightmap.tdt"
constexpr u32 kText_mmod = game::exe::var::text::mmod;   // ".mmod"
constexpr u32 kText_models_terrain = game::exe::var::text::models_terrain;   // "models/terrain/"
constexpr u32 kText_terrain = game::exe::var::text::terrain;   // "terrain/"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_ADAC30(Word self) { return callVia<s32>(k3_00ADAC30, game::exe::fn::other::fn_ADAC30, self); }
inline s32 function_ADAC40(Word self) { return callVia<s32>(k3_00ADAC40, game::exe::fn::other::fn_ADAC40, self); }
inline s32 TerrainRenderObject_LoadFoliageDefault(Word self, Word a1) { return callVia<s32>(k3_00ADAC90, game::exe::fn::render::BSP_TerrainRenderObject_LoadFoliageDefault, self, {a1}); }
inline TerrainHeightField* TerrainHeightField_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<TerrainHeightField*>(k3_00ADD290, game::exe::fn::ocean::BSP_TerrainHeightField_Construct, self, {a1, a2, a3}); }
inline bool TerrainHeightField_LoadTdt(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<bool>(k3_00ADDA60, game::exe::fn::ocean::BSP_TerrainHeightField_LoadTdt, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TerrainHeightField_AttachModel(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00ADE820, game::exe::fn::models::BSP_TerrainHeightField_AttachModel, self, {a1, a2, a3, a4, a5}); }
inline Object_15* function_ADEA70(Word self) { return callVia<Object_15*>(k3_00ADEA70, game::exe::fn::scene::fn_ADEA70, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 OceanWaveField_AddTerrainCoverage(Word self, Word a1) { return callVia<s32>(k3_00BA1370, game::exe::fn::ocean::BSP_OceanWaveField_AddTerrainCoverage, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, game::exe::fn::planes::makePhysicsPose, self, {a1}); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return callVia<s32>(k3_00C5D580, game::exe::fn::other::Dyn_World_CreateBody, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_420830(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00420830, game::exe::fn::other::fn_420830, self, {a1, a2, a3, a4}); }
inline s32 function_4216B0(Word self, Word a1) { return callVia<s32>(k3_004216B0, game::exe::fn::other::fn_4216B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline Object_8* Resource_LoadWithGameFactory(Word self) { return callVia<Object_8*>(k3_007188A0, game::exe::fn::effect::load, self); }
inline s32 Landscape_BindTerrainMaterialParams(Word self) { return callVia<s32>(k3_00881600, game::exe::fn::render::BSP_Landscape_BindTerrainMaterialParams, self); }
inline s32 Landscape_ApplyOceanWaveDamp(Word self) { return callVia<s32>(k3_00882420, game::exe::fn::ocean::BSP_Landscape_ApplyOceanWaveDamp, self); }
inline s32 Landscape_ReleaseTerrain(Word self) { return callVia<s32>(k3_008826F0, game::exe::fn::ocean::BSP_Landscape_ReleaseTerrain, self); }
}
}
