// xeffectsb01350y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb01350y_types.h"

namespace game::xeffectsb01350y {
constexpr u32 kText_detail_dds = game::exe::var::text::detail_dds;   // "detail.dds"
constexpr u32 kText_interface_textures_gui_units = game::exe::var::text::interface_textures_gui_units;   // "interface/textures/gui/units"
constexpr u32 kText_noseart = game::exe::var::text::noseart;   // "noseart"
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(game::exe::var::mission::renderer);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(game::exe::var::mission::fileSystem);
namespace exe {
inline Object_6* TextureAtlas_FindItem(Word self, Word a1) { return callVia<Object_6*>(k3_00AEFB20, game::exe::fn::effects::findPicture, self, {a1}); }
inline s32 ParticleTexture_CountFrames(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_ParticleTexture_CountFrames, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ParticleTexture_ConstructFrameName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AF3B50, game::exe::fn::render::BSP_ParticleTexture_ConstructFrameName, self, edx_, {a1}); }
inline ParticleUvRecord* ParticleUvRecord_Construct(Word self, Word a1, Word a2) { return callVia<ParticleUvRecord*>(k3_00B00880, game::exe::fn::effects::BSP_ParticleUvRecord_Construct, self, {a1, a2}); }
inline s32 ParticleTypeRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B00C20, game::exe::fn::effects::BSP_ParticleTypeRecords_Reserve, self, {a1}); }
inline s32 ParticleTypeRecords_Append(Word self, Word a1) { return callVia<s32>(k3_00B00EE0, game::exe::fn::effects::BSP_ParticleTypeRecords_Append, self, {a1}); }
inline s32 ParticleTypeRecords_Clear(Word self) { return callVia<s32>(k3_00B00F30, game::exe::fn::effects::BSP_ParticleTypeRecords_Clear, self); }
inline s32 ReferenceSlot_Assign(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B23640, game::exe::fn::other::BSP_ReferenceSlot_Assign, self, edx_); }
inline s32 D3D9Renderer_RecreateDevice(Word self) { return callVia<s32>(k3_00B29670, game::exe::fn::render::recreate, self); }
inline bool Renderer_EnterOptionalGuard(Word self) { return callVia<bool>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline Object_13* CubeTexture_ConstructNamed(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00B3CED0, game::exe::fn::scene::cubeLoaded, self, {a1, a2, a3}); }
inline Object_13* VolumeTexture_ConstructNamed(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00B3CFA0, game::exe::fn::scene::volumeLoaded, self, {a1, a2, a3}); }
inline D3D9Texture* D3D9Texture2DPool_AllocateCanonicalSlot() { return callVia<D3D9Texture*>(k3_00B3F2B0, game::exe::fn::scene::flatMemory, 0); }
inline CubeTexture* CubeTexturePool_Allocate() { return callVia<CubeTexture*>(k3_00B3F2C0, game::exe::fn::scene::cubeMemory, 0); }
inline VolumeTexture* NativeVolumeTexture_AllocateActualPoolSlot() { return callVia<VolumeTexture*>(k3_00B3F2D0, game::exe::fn::scene::volumeMemory, 0); }
inline Object_13* D3D9Texture_ConstructFromLoaded2D(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_13*>(k3_00B3F930, game::exe::fn::scene::flatLoaded, self, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, game::exe::fn::scene::content, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 function_C2DFCE(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::effects::toHalf, 0, {a1, a2, a3}); }
inline s32 function_C2DFDA(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::scene::makeVolume, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::scene::makeCube, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE6(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(game::exe::fn::scene::makeFlat, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 function_C2DFEC(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::scene::pictureInfo, 0, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
}
}
