// xeffectsb01350y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb01350y_types.h"

namespace game::xeffectsb01350y {
constexpr u32 kText_detail_dds = 0xD5E7F0;   // "detail.dds"
constexpr u32 kText_interface_textures_gui_units = 0xD5E7C8;   // "interface/textures/gui/units"
constexpr u32 kText_noseart = 0xD5E7E8;   // "noseart"
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline Ref<Object_18>& g_109CEEC = global<Ref<Object_18>>(0x109CEEC);
namespace exe {
inline Object_6* TextureAtlas_FindItem(Word self, Word a1) { return call<Object_6*>(0xAEFB20, self, {a1}); }
inline s32 ParticleTexture_CountFrames(Word self, Word ebx_) { return callWith<s32>(0xAF3A20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ParticleTexture_ConstructFrameName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AF3B50, 0xAF3B50, self, edx_, {a1}); }
inline ParticleUvRecord* ParticleUvRecord_Construct(Word self, Word a1, Word a2) { return callVia<ParticleUvRecord*>(k3_00B00880, 0xB00880, self, {a1, a2}); }
inline s32 ParticleTypeRecords_Reserve(Word self, Word a1) { return call<s32>(0xB00C20, self, {a1}); }
inline s32 ParticleTypeRecords_Append(Word self, Word a1) { return callVia<s32>(k3_00B00EE0, 0xB00EE0, self, {a1}); }
inline s32 ParticleTypeRecords_Clear(Word self) { return callVia<s32>(k3_00B00F30, 0xB00F30, self); }
inline s32 ReferenceSlot_Assign(Word self, Word edx_) { return callRegisters<s32>(0xB23640, self, edx_); }
inline s32 D3D9Renderer_RecreateDevice(Word self) { return callVia<s32>(k3_00B29670, 0xB29670, self); }
inline bool Renderer_EnterOptionalGuard(Word self) { return callVia<bool>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline Object_13* CubeTexture_ConstructNamed(Word self, Word a1, Word a2, Word a3) { return call<Object_13*>(0xB3CED0, self, {a1, a2, a3}); }
inline Object_13* VolumeTexture_ConstructNamed(Word self, Word a1, Word a2, Word a3) { return call<Object_13*>(0xB3CFA0, self, {a1, a2, a3}); }
inline D3D9Texture* D3D9Texture2DPool_AllocateCanonicalSlot() { return call<D3D9Texture*>(0xB3F2B0, 0); }
inline CubeTexture* CubeTexturePool_Allocate() { return call<CubeTexture*>(0xB3F2C0, 0); }
inline VolumeTexture* NativeVolumeTexture_AllocateActualPoolSlot() { return call<VolumeTexture*>(0xB3F2D0, 0); }
inline Object_13* D3D9Texture_ConstructFromLoaded2D(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_13*>(0xB3F930, self, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, 0xBEF610, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, 0xBEF750, self); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 function_C2DFCE(Word a1, Word a2, Word a3) { return call<s32>(0xC2DFCE, 0, {a1, a2, a3}); }
inline s32 function_C2DFDA(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2DFDA, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2DFE0, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE6(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0xC2DFE6, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 function_C2DFEC(Word a1, Word a2, Word a3) { return call<s32>(0xC2DFEC, 0, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
}
}
