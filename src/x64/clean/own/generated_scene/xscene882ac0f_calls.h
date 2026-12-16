// xscene882ac0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene882ac0f_types.h"

namespace game::xscene882ac0f {
constexpr u32 kText_NULL = 0xD0E694;   // "NULL"
constexpr u32 kText_colormap_dds = 0xD0E684;   // "_colormap.dds"
constexpr u32 kText_heightmap_tdt = 0xD0E6A8;   // "_heightmap.tdt"
constexpr u32 kText_mmod = 0xD0E67C;   // ".mmod"
constexpr u32 kText_models_terrain = 0xD0E66C;   // "models/terrain/"
constexpr u32 kText_terrain = 0xD0E69C;   // "terrain/"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(0x109CEEC);
namespace exe {
inline s32 function_ADAC30(Word self) { return call<s32>(0xADAC30, self); }
inline s32 function_ADAC40(Word self) { return call<s32>(0xADAC40, self); }
inline s32 TerrainRenderObject_LoadFoliageDefault(Word self, Word a1) { return call<s32>(0xADAC90, self, {a1}); }
inline TerrainHeightField* TerrainHeightField_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<TerrainHeightField*>(k3_00ADD290, 0xADD290, self, {a1, a2, a3}); }
inline bool TerrainHeightField_LoadTdt(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<bool>(0xADDA60, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 TerrainHeightField_AttachModel(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xADE820, self, {a1, a2, a3, a4, a5}); }
inline Object_15* function_ADEA70(Word self) { return call<Object_15*>(0xADEA70, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 OceanWaveField_AddTerrainCoverage(Word self, Word a1) { return callVia<s32>(k3_00BA1370, 0xBA1370, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, 0xC336C0, self, {a1}); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return call<s32>(0xC5D580, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_420830(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x420830, self, {a1, a2, a3, a4}); }
inline s32 function_4216B0(Word self, Word a1) { return call<s32>(0x4216B0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<s32>(0x7135C0, self, {a1, a2}); }
inline Object_8* Resource_LoadWithGameFactory(Word self) { return callVia<Object_8*>(k3_007188A0, 0x7188A0, self); }
inline s32 Landscape_BindTerrainMaterialParams(Word self) { return call<s32>(0x881600, self); }
inline s32 Landscape_ApplyOceanWaveDamp(Word self) { return callVia<s32>(k3_00882420, 0x882420, self); }
inline s32 Landscape_ReleaseTerrain(Word self) { return callVia<s32>(k3_008826F0, 0x8826F0, self); }
}
}
