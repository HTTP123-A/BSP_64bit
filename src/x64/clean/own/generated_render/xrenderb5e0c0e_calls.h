// xrenderb5e0c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb5e0c0e_types.h"

namespace game::xrenderb5e0c0e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kFunction_RendererSurfaceSave_ThreadEntry = game::exe::fn::render::BSP_RendererSurfaceSave_ThreadEntry;
constexpr u32 kImport_CreateThread = game::exe::var::import::kernel32_CreateThread;   // import
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_SetThreadPriority = game::exe::var::import::kernel32_SetThreadPriority;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
constexpr u32 kTable_CG = game::exe::vtable::QueryBase;   // table of functions
constexpr u32 kTable_D3D9PixelShader = game::exe::var::rdata::rdata_D62A60;   // table of functions
constexpr u32 kTable_D3D9VertexShader = game::exe::var::rdata::rdata_D62A70;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_PixelShader = game::exe::var::text::PixelShader;   // "PixelShader"
constexpr u32 kText_VertexShader = game::exe::var::text::VertexShader;   // "VertexShader"
constexpr u32 kText_main = game::exe::var::text::main;   // "main"
constexpr u32 kText_shaderfx_debug = game::exe::var::text::shaderfx_debug;   // "shaderfx/debug/"
constexpr u32 kText_vsa = game::exe::var::text::vsa;   // ".vsa"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline s32& g_CE2218 = global<s32>(game::exe::var::imports::enterCriticalSection);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<Object_19>& g_109CEEC = global<Ref<Object_19>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return callVia<s32>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 register_native_vertex_shader(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::render::register_native_vertex_shader_00b289a0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 register_native_pixel_shader(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::render::register_native_pixel_shader_00b289f0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 bsp_resource_support_get_singleton(Word self) { return callVia<s32>(k3_00B3E730, game::exe::fn::files::bsp_resource_support_get_singleton, self); }
inline s32 RendererWorkerRecord_StopAndClose(Word self) { return callVia<s32>(k3_00B5E050, game::exe::fn::render::BSP_RendererWorkerRecord_StopAndClose, self); }
inline s32 RendererSurfaceSave_RunWorker(Word self) { return callVia<s32>(k3_00B5E0C0, game::exe::fn::render::BSP_RendererSurfaceSave_RunWorker, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_7* CriticalSection_Create() { return callVia<Object_7*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DFF8(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::scene::saveSurface, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2E004(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_C2E004, 0, {a1, a2, a3, a4}); }
inline s32 function_C2E00A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(game::exe::fn::other::fn_C2E00A, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
}
}
