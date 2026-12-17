// xoceanba0c00y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanba0c00y_types.h"

namespace game::xoceanba0c00y {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_UnderwaterBeam = game::exe::var::text::UnderwaterBeam;   // "UnderwaterBeam"
constexpr u32 kText_beam_mshd = game::exe::var::text::beam_mshd;   // "beam.mshd"
constexpr u32 kText_beam_mvfm = game::exe::var::text::beam_mvfm;   // "beam.mvfm"
constexpr u32 kText_oceanwavedamp = game::exe::var::text::oceanwavedamp;   // "oceanwavedamp"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_43>& g_F8D394 = global<Ref<Object_43>>(game::exe::var::mission::renderer);
namespace exe {
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_11* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_11*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return callVia<s32>(k3_00B73C10, game::exe::fn::mesh::forgetSections, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B85B80, game::exe::fn::render::addStream, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B86650, game::exe::fn::render::setLayout, self, {a1}); }
inline s32 OceanPairVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B9D240, game::exe::fn::ocean::BSP_OceanPairVector_Reserve, self, {a1}); }
inline bool OceanCoverageRegion_ReadMaskTexture(Word a1, Word a2) { return callVia<bool>(k3_00B9E170, game::exe::fn::render::BSP_OceanCoverageRegion_ReadMaskTexture, 0, {a1, a2}); }
inline s32 OceanByteVector_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::ocean::BSP_OceanByteVector_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 OceanCoverageRegionVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B9EDA0, game::exe::fn::ocean::BSP_OceanCoverageRegionVector_Reserve, self, {a1}); }
inline s32 OceanWaveField_AddCoverageRegion(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BA0C00, game::exe::fn::ocean::BSP_OceanWaveField_AddCoverageRegion, self, {a1, a2}); }
inline s32 TaggedLeaf_ReadDword0008(Word self) { return callVia<s32>(k3_00BA7170, game::exe::fn::other::BSP_TaggedLeaf_ReadDword0008_00ba7170, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_14* operator_new(Word a1) { return call<Object_14*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return callVia<s32>(k3_004768D0, game::exe::fn::render::readPosition, self, {a1, a2}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0073EAC0, game::exe::fn::other::BSP_NativeDwordVector_Reserve_0073eac0, self, {a1}); }
}
}
