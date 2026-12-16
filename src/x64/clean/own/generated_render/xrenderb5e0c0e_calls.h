// xrenderb5e0c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb5e0c0e_types.h"

namespace game::xrenderb5e0c0e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kFunction_RendererSurfaceSave_ThreadEntry = 0xB5E230;
constexpr u32 kImport_CreateThread = 0xCE2238;   // import
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_SetThreadPriority = 0xCE22A0;   // import
constexpr u32 kImport_Sleep = 0xCE2230;   // import
constexpr u32 kTable_CG = 0xD62AB0;   // table of functions
constexpr u32 kTable_D3D9PixelShader = 0xD62A60;   // table of functions
constexpr u32 kTable_D3D9VertexShader = 0xD62A70;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_PixelShader = 0xD62A94;   // "PixelShader"
constexpr u32 kText_VertexShader = 0xD62AA0;   // "VertexShader"
constexpr u32 kText_main = 0xD582A0;   // "main"
constexpr u32 kText_shaderfx_debug = 0xD62B00;   // "shaderfx/debug/"
constexpr u32 kText_vsa = 0xD62B10;   // ".vsa"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline s32& g_CE2218 = global<s32>(0xCE2218);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<Object_19>& g_109CEEC = global<Ref<Object_19>>(0x109CEEC);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return call<s32>(0xB1FEF0, self); }
inline s32 register_native_vertex_shader(Word self, Word edi_, Word a1) { return callWith<s32>(0xB289A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 register_native_pixel_shader(Word self, Word edi_, Word a1) { return callWith<s32>(0xB289F0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 bsp_resource_support_get_singleton(Word self) { return call<s32>(0xB3E730, self); }
inline s32 RendererWorkerRecord_StopAndClose(Word self) { return callVia<s32>(k3_00B5E050, 0xB5E050, self); }
inline s32 RendererSurfaceSave_RunWorker(Word self) { return callVia<s32>(k3_00B5E0C0, 0xB5E0C0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_7* CriticalSection_Create() { return callVia<Object_7*>(k3_00BD1860, 0xBD1860, 0); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DFF8(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xC2DFF8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2E004(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2E004, 0, {a1, a2, a3, a4}); }
inline s32 function_C2E00A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(0xC2E00A, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
}
}
