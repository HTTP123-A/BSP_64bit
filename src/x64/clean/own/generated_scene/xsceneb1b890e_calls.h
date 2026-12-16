// xsceneb1b890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb1b890e_types.h"

namespace game::xsceneb1b890e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_BuildingInstanceGenerator = 0xD61C1C;   // table of functions
constexpr u32 kTable_InstanceGenerator = 0xD62190;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_uf44uf44uf44uf44uf44uf44uf44uf44uf44_mvf = 0xD61C28;   // "uf44uf44uf44uf44uf44uf44uf44uf44uf44.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline u8 HardwareLayoutKey_Less(Word self, Word a1) { return call<u8>(0xB20BF0, self, {a1}); }
inline s32 HardwareLayoutTree_DecrementIterator(Word self) { return call<s32>(0xB20D30, self); }
inline HardwareLayoutTree* HardwareLayoutTree_InitializeNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<HardwareLayoutTree*>(k3_00B28370, 0xB28370, self, {a1, a2, a3, a4, a5}); }
inline Object_14* HardwareLayoutTree_LinkNode(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_14*>(0xB2F1B0, self, {a1, a2, a3, a4}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline bool PointerArray_RemoveSwapLast(Word self, Word a1) { return call<bool>(0xB4B2E0, self, {a1}); }
inline InstanceGenerator* InstanceGenerator_ConstructDeclarations(Word self, Word a1, Word a2, Word a3) { return callVia<InstanceGenerator*>(k3_00B55B20, 0xB55B20, self, {a1, a2, a3}); }
inline s32 LuaObject_SetNumericElement(Word self, Word a1, Word a2) { return call<s32>(0xB66580, self, {a1, a2}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return call<s32>(0xB67580, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline Object_34* function_CE1C00(Word self, Word a1, Word a2) { return call<Object_34*>(0xCE1C00, self, {a1, a2}); }
}
}
