// xrenderb417e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb417e0e_types.h"

namespace game::xrenderb417e0e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RenderTextureSurfaceOwner = 0xD61EB8;   // table of functions
constexpr u32 kTable_ShaderDescriptor = 0xD61A44;   // table of functions
constexpr u32 kText_Default = 0xCE3C5C;   // "Default"
constexpr u32 kText_Samplers = 0xD61A20;   // "Samplers"
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<RendererLua>& g_F8D434 = global<Ref<RendererLua>>(0xF8D434);
inline Ref<ShaderStateDefinitions>& g_108FE90 = global<Ref<ShaderStateDefinitions>>(0x108FE90);
namespace exe {
inline s32 RendererLua_ResolveStringOverride(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xB1BC70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline Object_20* D3D9Renderer_CreateRegisteredRenderTarget(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_20*>(0xB2A7C0, self, {a1, a2, a3, a4}); }
inline s32 PointerArray_ReserveMinimumSix(Word self, Word a1) { return call<s32>(0xB34620, self, {a1}); }
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return call<s32>(0xB34680, self, {a1}); }
inline s32 ShaderDescriptor_ReadCombinerEntry(Word a1, Word a2) { return call<s32>(0xB437F0, 0, {a1, a2}); }
inline s32 MaterialPass_BindGeometryAndDraw(Word self, Word a1, Word a2) { return call<s32>(0xB44750, self, {a1, a2}); }
inline s32 ShaderField_FromLuaTable(Word a1) { return callVia<s32>(k3_00B573F0, 0xB573F0, 0, {a1}); }
inline s32 ShaderStateDefinitions_ReadSampler(Word self, Word a1) { return call<s32>(0xB57B50, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB68100, self, {a1, a2}); }
inline Object_15* operator_new(Word a1) { return call<Object_15*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
