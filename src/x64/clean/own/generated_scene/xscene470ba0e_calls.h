// xscene470ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene470ba0e_types.h"

namespace game::xscene470ba0e {
constexpr u32 kTable_AnimClass = 0xCE5B44;   // table of functions
constexpr u32 kTable_AnimClassRegistry = 0xCE5B60;   // table of functions
constexpr u32 kTable_AnimEntity = 0xCE5A20;   // table of functions
constexpr u32 kTable_AnimEntity_ = 0xCE5A08;   // table of functions
constexpr u32 kTable_AnimEntity__ = 0xCE5A00;   // table of functions
constexpr u32 kTable_BulletVisualEntity = 0xCE5B90;   // table of functions
constexpr u32 kTable_BulletVisualEntity_ = 0xCE5B70;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_AnimClass = 0xCE5B64;   // "AnimClass"
constexpr u32 kText_P_G = 0xCE5B78;   // "P(G"
inline s32& g_E18688 = global<s32>(0xE18688);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline float function_B6DC90(Word self, Word a1) { return callFloatVia(k3_00B6DC90, 0xB6DC90, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline ClassEntity37* operator_new(Word a1) { return call<ClassEntity37*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_470F30(Word self) { return call<s32>(0x470F30, self); }
inline Object_13* function_471210() { return call<Object_13*>(0x471210, 0); }
inline s32 function_4718B0(Word self, Word a1) { return call<s32>(0x4718B0, self, {a1}); }
inline s32 function_471C50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x471C50, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* AnimClassRegistry_Index(Word self, Word a1) { return call<Ref<NamedClassBase>*>(0x471F60, self, {a1}); }
inline Object_17* AnimClassRegistry_GetSingleton(Word self) { return call<Object_17*>(0x472200, self); }
inline s32 Node_OrFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00475E60, 0x475E60, self, {a1}); }
inline s32 ClassEntity_SetClass(Word self, Word a1) { return callVia<s32>(k3_0047B9E0, 0x47B9E0, self, {a1}); }
inline s32 SceneEntity_RefreshVisibilityFactor(Word self) { return call<s32>(0x484940, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return call<s32>(0x489F30, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, 0x48DBD0, self); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, 0x926BE0, self); }
}
}
