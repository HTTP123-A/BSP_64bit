#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb32410_types.h"

namespace game::hb32410 {
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kTable_D3D9Renderer = 0xD5F0A8;   // table of functions
constexpr u32 kTable_D3D9Renderer_ = 0xD5F0A4;   // table of functions
constexpr u32 kTable_D3D9Renderer__ = 0xD5F060;   // table of functions
constexpr u32 kTable_D3D9Renderer___ = 0xD5F088;   // table of functions
constexpr u32 kTable_MaterialEffectRegistry = 0xD5F074;   // table of functions
constexpr u32 kText_NVIDIA = 0xD5F09C;   // "NVIDIA"
inline u8& g_108D4B8 = global<u8>(0x108D4B8);
inline u8& g_108D4B9 = global<u8>(0x108D4B9);
namespace exe {
inline s32 RenderFrameCounters_Construct(Word self) { return callVia<s32>(k3_00B0CCE0, 0xB0CCE0, self); }
inline s32 RendererLuaOwner_Construct(Word self) { return callVia<s32>(k3_00B1BB90, 0xB1BB90, self); }
inline s32 D3D9Renderer_EnumerateResolutionPairs(Word self) { return call<s32>(0xB27D80, self); }
inline s32 RendererBase_Construct(Word self) { return callVia<s32>(k3_00B283F0, 0xB283F0, self); }
inline s32 RenderCache_Construct(Word self) { return callVia<s32>(k3_00B29430, 0xB29430, self); }
inline s32 D3D9Renderer_GatherCapabilities(Word self) { return call<s32>(0xB2C8E0, self); }
inline s32 RendererControlWorker_Construct(Word self) { return call<s32>(0xB33DA0, self); }
inline s32 ShaderStateDefinitions_Initialize(Word self) { return call<s32>(0xB585A0, self); }
inline s32 SystemConstants_ConstructRegistry(Word self) { return call<s32>(0xB5BF70, self); }
inline s32 RendererWorkerRecord_Construct(Word self) { return callVia<s32>(k3_00B5E270, 0xB5E270, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline Object_6* function_CE18C0(Word self, Word a1) { return call<Object_6*>(0xCE18C0, self, {a1}); }
}
}
