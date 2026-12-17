#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb32410_types.h"

namespace game::hb32410 {
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kTable_D3D9Renderer = game::exe::var::rdata::rdata_D5F0A8;   // table of functions
constexpr u32 kTable_D3D9Renderer_ = game::exe::var::rdata::rdata_D5F0A4;   // table of functions
constexpr u32 kTable_D3D9Renderer__ = game::exe::var::rdata::rdata_D5F060;   // table of functions
constexpr u32 kTable_D3D9Renderer___ = game::exe::vtable::D3D9Renderer;   // table of functions
constexpr u32 kTable_MaterialEffectRegistry = game::exe::var::rdata::rdata_D5F074;   // table of functions
constexpr u32 kText_NVIDIA = game::exe::var::text::NVIDIA;   // "NVIDIA"
inline u8& g_108D4B8 = global<u8>(game::exe::var::data::data_108D4B8);
inline u8& g_108D4B9 = global<u8>(game::exe::var::render::wasHung);
namespace exe {
inline s32 RenderFrameCounters_Construct(Word self) { return callVia<s32>(k3_00B0CCE0, game::exe::fn::render::BSP_RenderFrameCounters_Construct, self); }
inline s32 RendererLuaOwner_Construct(Word self) { return callVia<s32>(k3_00B1BB90, game::exe::fn::render::BSP_RendererLuaOwner_Construct, self); }
inline s32 D3D9Renderer_EnumerateResolutionPairs(Word self) { return callVia<s32>(k3_00B27D80, game::exe::fn::render::BSP_D3D9Renderer_EnumerateResolutionPairs, self); }
inline s32 RendererBase_Construct(Word self) { return callVia<s32>(k3_00B283F0, game::exe::fn::render::BSP_RendererBase_Construct, self); }
inline s32 RenderCache_Construct(Word self) { return callVia<s32>(k3_00B29430, game::exe::fn::render::BSP_RenderCache_Construct, self); }
inline s32 D3D9Renderer_GatherCapabilities(Word self) { return callVia<s32>(k3_00B2C8E0, game::exe::fn::render::BSP_D3D9Renderer_GatherCapabilities, self); }
inline s32 RendererControlWorker_Construct(Word self) { return callVia<s32>(k3_00B33DA0, game::exe::fn::render::BSP_RendererControlWorker_Construct, self); }
inline s32 ShaderStateDefinitions_Initialize(Word self) { return callVia<s32>(k3_00B585A0, game::exe::fn::render::BSP_ShaderStateDefinitions_Initialize, self); }
inline s32 SystemConstants_ConstructRegistry(Word self) { return callVia<s32>(k3_00B5BF70, game::exe::fn::other::BSP_SystemConstants_ConstructRegistry, self); }
inline s32 RendererWorkerRecord_Construct(Word self) { return callVia<s32>(k3_00B5E270, game::exe::fn::render::BSP_RendererWorkerRecord_Construct, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline Object_6* function_CE18C0(Word self, Word a1) { return call<Object_6*>(game::exe::var::rdata::rdata_CE18C0, self, {a1}); }
}
}
