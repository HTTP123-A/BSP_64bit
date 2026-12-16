// xeffects476440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects476440e_types.h"

namespace game::xeffects476440e {
constexpr u32 kTable_CloudClass = 0xCE5FB4;   // table of functions
constexpr u32 kTable_CloudClassRegistry = 0xCE60FC;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_CloudClass = 0xCE6100;   // "CloudClass"
constexpr u32 kText_cloudclass = 0xCE5FC4;   // "cloudclass"
inline s32& g_E186A0 = global<s32>(0xE186A0);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline CloudInstance* CloudManager_CreateInstance(Word self, Word a1) { return callVia<CloudInstance*>(k3_00BBD770, 0xBBD770, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline s32 CloudInstance_InvalidateLighting(Word self, Word a1) { return callVia<s32>(k3_00BBE760, 0xBBE760, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Node_OrFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00475E60, 0x475E60, self, {a1}); }
inline s32 CloudParticleArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00476550, 0x476550, self, {a1}); }
inline s32 function_476770(Word self) { return call<s32>(0x476770, self); }
inline Object_26* function_476FA0() { return call<Object_26*>(0x476FA0, 0); }
inline s32 function_478F50(Word self, Word a1) { return call<s32>(0x478F50, self, {a1}); }
inline s32 function_4792F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4792F0, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* CloudClassRegistry_Index(Word self, Word a1) { return call<Ref<NamedClassBase>*>(0x479600, self, {a1}); }
inline Object_29* CloudClassRegistry_GetSingleton(Word self) { return call<Object_29*>(0x4798A0, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline s32 NamedClassBase_Destroy(Word self) { return callVia<s32>(k3_00489E80, 0x489E80, self); }
inline Object_9* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<Object_9*>(0x7135C0, self, {a1, a2}); }
inline s32 EntityWriteArchive(Word self, Word a1) { return call<s32>(0x924D90, self, {a1}); }
}
}
