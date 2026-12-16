// xscene7077b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7077b0e_types.h"

namespace game::xscene7077b0e {
constexpr u32 kTable_FishSchoolDesc = 0xCFD414;   // table of functions
constexpr u32 kTable_FishSchoolModel = 0xCFD3A8;   // table of functions
constexpr u32 kText_FishSchool = 0xCFD424;   // "FishSchool"
constexpr u32 kText_Fish_01_tga = 0xCFD460;   // "Fish_01.tga"
constexpr u32 kText_Fish_02_tga = 0xCFD454;   // "Fish_02.tga"
constexpr u32 kText_Fish_03_tga = 0xCFD448;   // "Fish_03.tga"
constexpr u32 kText_Fish_04_tga = 0xCFD43C;   // "Fish_04.tga"
constexpr u32 kText_Fish_05_tga = 0xCFD430;   // "Fish_05.tga"
constexpr u32 kText_Zaszlok_tga = 0xCFD4FC;   // "Zaszlok.tga"
constexpr u32 kText_fish_mshd = 0xCFD418;   // "fish.mshd"
constexpr u32 kText_simplecolor_mvfm = 0xCFADA4;   // "simplecolor.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_31>& g_E188A8 = global<Ref<Object_31>>(0xE188A8);
inline Ref<Object_38>& g_F8D394 = global<Ref<Object_38>>(0xF8D394);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, 0xB18900, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return call<s32>(0xB72650, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 MeshElement_SetBounds(Word self, Word a1) { return call<s32>(0xB855B0, self, {a1}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(0x42B260, self); }
inline s32 FishSchoolModel_Destruct(Word self) { return callVia<s32>(k3_00707570, 0x707570, self); }
inline s32 FishSchoolPool_Free(Word self, Word a1) { return call<s32>(0x7079A0, self, {a1}); }
inline GeneratedModel* FishSchoolPool_Allocate(Word self) { return call<GeneratedModel*>(0x708920, self); }
inline FishSchoolParams* FishSchoolParams_InitDefaults(Word self, Word ebx_) { return callWith<FishSchoolParams*>(0x708B00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FishSchoolParams_Assign(Word self, Word a1) { return callVia<s32>(k3_00708C60, 0x708C60, self, {a1}); }
inline s32 FishSchoolModel_BuildGeometry(Word self, Word a1) { return call<s32>(0x708D20, self, {a1}); }
inline s32 FishSchoolModel_Init(Word self, Word a1) { return callVia<s32>(k3_00709310, 0x709310, self, {a1}); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, 0x7099C0, self, {a1}); }
inline s32 FlagPool_Free(Word self, Word a1) { return call<s32>(0x70ACB0, self, {a1}); }
inline s32 FlagModel_Destruct(Word self) { return call<s32>(0x70B2C0, self); }
inline s32 FlagModel_BuildMaterial(Word self, Word a1, Word a2) { return callVia<s32>(k3_0070B9D0, 0x70B9D0, self, {a1, a2}); }
}
}
