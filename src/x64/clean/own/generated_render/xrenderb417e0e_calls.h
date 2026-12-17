// xrenderb417e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb417e0e_types.h"

namespace game::xrenderb417e0e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RenderTextureSurfaceOwner = game::exe::var::rdata::rdata_D61EB8;   // table of functions
constexpr u32 kTable_ShaderDescriptor = game::exe::var::rdata::rdata_D61A44;   // table of functions
constexpr u32 kText_Default = game::exe::var::text::Default;   // "Default"
constexpr u32 kText_Samplers = game::exe::var::text::Samplers;   // "Samplers"
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<RendererLua>& g_F8D434 = global<Ref<RendererLua>>(game::exe::var::data::data_F8D434);
inline Ref<ShaderStateDefinitions>& g_108FE90 = global<Ref<ShaderStateDefinitions>>(game::exe::var::data::data_108FE90);
namespace exe {
inline s32 RendererLua_ResolveStringOverride(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::render::BSP_RendererLua_ResolveStringOverride, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline Object_20* D3D9Renderer_CreateRegisteredRenderTarget(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_00B2A7C0, game::exe::fn::render::BSP_D3D9Renderer_CreateRegisteredRenderTarget, self, {a1, a2, a3, a4}); }
inline s32 PointerArray_ReserveMinimumSix(Word self, Word a1) { return callVia<s32>(k3_00B34620, game::exe::fn::other::BSP_PointerArray_ReserveMinimumSix, self, {a1}); }
inline s32 PointerArray_ReserveMinimumTen(Word self, Word a1) { return callVia<s32>(k3_00B34680, game::exe::fn::other::BSP_PointerArray_ReserveMinimumTen, self, {a1}); }
inline s32 ShaderDescriptor_ReadCombinerEntry(Word a1, Word a2) { return callVia<s32>(k3_00B437F0, game::exe::fn::render::BSP_ShaderDescriptor_ReadCombinerEntry, 0, {a1, a2}); }
inline s32 MaterialPass_BindGeometryAndDraw(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::materialPass::bindGeometryAndDraw, self, {a1, a2}); }
inline s32 ShaderField_FromLuaTable(Word a1) { return callVia<s32>(k3_00B573F0, game::exe::fn::render::BSP_ShaderField_FromLuaTable, 0, {a1}); }
inline s32 ShaderStateDefinitions_ReadSampler(Word self, Word a1) { return callVia<s32>(k3_00B57B50, game::exe::fn::render::BSP_ShaderStateDefinitions_ReadSampler, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline Object_15* operator_new(Word a1) { return call<Object_15*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
