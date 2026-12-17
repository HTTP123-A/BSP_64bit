// xoceanba7530f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanba7530f_types.h"

namespace game::xoceanba7530f {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_OceanHeightScale = game::exe::var::text::OceanHeightScale;   // "OceanHeightScale"
constexpr u32 kText_OceanHeightScaleCam = game::exe::var::text::OceanHeightScaleCam;   // "OceanHeightScaleCam"
constexpr u32 kText_OceanHeightmapgen = game::exe::var::text::OceanHeightmapgen;   // "OceanHeightmapgen"
constexpr u32 kText_OceanHeigtmapGen = game::exe::var::text::OceanHeigtmapGen;   // "OceanHeigtmapGen"
constexpr u32 kText_OceanNormalGen = game::exe::var::text::OceanNormalGen;   // "OceanNormalGen"
constexpr u32 kText_OceanNormalgenCamera = game::exe::var::text::OceanNormalgenCamera;   // "OceanNormalgenCamera"
constexpr u32 kText_cCorner0 = game::exe::var::text::cCorner0;   // "cCorner0"
constexpr u32 kText_cCorner1 = game::exe::var::text::cCorner1;   // "cCorner1"
constexpr u32 kText_cCorner2 = game::exe::var::text::cCorner2;   // "cCorner2"
constexpr u32 kText_cCorner3 = game::exe::var::text::cCorner3;   // "cCorner3"
constexpr u32 kText_cEyePos = game::exe::var::text::cEyePos;   // "cEyePos"
constexpr u32 kText_cInvMapSize = game::exe::var::text::cInvMapSize;   // "cInvMapSize"
constexpr u32 kText_cLayerScale = game::exe::var::text::cLayerScale;   // "cLayerScale"
constexpr u32 kText_cWaveScale = game::exe::var::text::cWaveScale;   // "cWaveScale"
constexpr u32 kText_oceanHeightScalescene = game::exe::var::text::oceanHeightScalescene;   // "oceanHeightScalescene"
constexpr u32 kText_oceanheightmapgen_mshd = game::exe::var::text::oceanheightmapgen_mshd;   // "oceanheightmapgen.mshd"
constexpr u32 kText_oceanheightmapgen_mvfm = game::exe::var::text::oceanheightmapgen_mvfm;   // "oceanheightmapgen.mvfm"
constexpr u32 kText_oceanheightmapscene = game::exe::var::text::oceanheightmapscene;   // "oceanheightmapscene"
constexpr u32 kText_oceanheightscale_mshd = game::exe::var::text::oceanheightscale_mshd;   // "oceanheightscale.mshd"
constexpr u32 kText_oceannormalgen_mshd = game::exe::var::text::oceannormalgen_mshd;   // "oceannormalgen.mshd"
constexpr u32 kText_oceannormalgenscene = game::exe::var::text::oceannormalgenscene;   // "oceannormalgenscene"
constexpr u32 kText_oceannormalmapgen_mvfm = game::exe::var::text::oceannormalmapgen_mvfm;   // "oceannormalmapgen.mvfm"
constexpr u32 kText_wave_damp_camera = game::exe::var::text::wave_damp_camera;   // "wave_damp_camera"
constexpr u32 kText_wave_damp_scene = game::exe::var::text::wave_damp_scene;   // "wave_damp_scene"
inline s32& g_E14454 = global<s32>(game::exe::var::ocean::sharpness);
inline Ref<Object_18>& g_F8D394 = global<Ref<Object_18>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1FAB0, game::exe::fn::render::colourTarget, self, {a1, a2}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, game::exe::fn::render::startTargets, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline s32 CameraPool_AllocateStaticRawSlot() { return callVia<s32>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return callVia<Camera*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline s32 NativeScene_Construct(Word self, Word a1) { return callVia<s32>(k3_00B724E0, game::exe::fn::other::BSP_NativeScene_Construct, self, {a1}); }
inline s32 MeshObject_AllocationContextEntry() { return callVia<s32>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 NativeModelPool_AllocateCanonicalSlot() { return callVia<s32>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return callVia<GeneratedModel*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
