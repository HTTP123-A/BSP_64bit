// xsceneb1b890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb1b890e_types.h"

namespace game::xsceneb1b890e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_BuildingInstanceGenerator = game::exe::var::rdata::rdata_D61C1C;   // table of functions
constexpr u32 kTable_InstanceGenerator = game::exe::var::rdata::rdata_D62190;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_uf44uf44uf44uf44uf44uf44uf44uf44uf44_mvf = game::exe::var::text::uf44uf44uf44uf44uf44uf44uf44uf44uf44_mvf;   // "uf44uf44uf44uf44uf44uf44uf44uf44uf44.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(game::exe::var::mission::renderer);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline u8 HardwareLayoutKey_Less(Word self, Word a1) { return callVia<u8>(k3_00B20BF0, game::exe::fn::other::BSP_HardwareLayoutKey_Less, self, {a1}); }
inline s32 HardwareLayoutTree_DecrementIterator(Word self) { return callVia<s32>(k3_00B20D30, game::exe::fn::other::BSP_HardwareLayoutTree_DecrementIterator, self); }
inline HardwareLayoutTree* HardwareLayoutTree_InitializeNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<HardwareLayoutTree*>(k3_00B28370, game::exe::fn::app::BSP_HardwareLayoutTree_InitializeNode, self, {a1, a2, a3, a4, a5}); }
inline Object_14* HardwareLayoutTree_LinkNode(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00B2F1B0, game::exe::fn::other::BSP_HardwareLayoutTree_LinkNode, self, {a1, a2, a3, a4}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline bool PointerArray_RemoveSwapLast(Word self, Word a1) { return callVia<bool>(k3_00B4B2E0, game::exe::fn::other::BSP_PointerArray_RemoveSwapLast, self, {a1}); }
inline InstanceGenerator* InstanceGenerator_ConstructDeclarations(Word self, Word a1, Word a2, Word a3) { return callVia<InstanceGenerator*>(k3_00B55B20, game::exe::fn::other::BSP_InstanceGenerator_ConstructDeclarations, self, {a1, a2, a3}); }
inline s32 LuaObject_SetNumericElement(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B66580, game::exe::fn::mission::setNumberAtIndex, self, {a1, a2}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return callVia<s32>(k3_00B67580, game::exe::fn::mission::setTableAtName, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline Object_34* function_CE1C00(Word self, Word a1, Word a2) { return call<Object_34*>(game::exe::var::rdata::rdata_CE1C00, self, {a1, a2}); }
}
}
