// xships850930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships850930e_types.h"

namespace game::xships850930e {
constexpr u32 kText_DamageLevel = 0xCFF648;   // "DamageLevel"
constexpr u32 kText_XOceanReflect = 0xD0BE60;   // "XOceanReflect"
constexpr u32 kText_XStaticShadowFactor = 0xD0BE4C;   // "XStaticShadowFactor"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
inline Ref<DecalList>& g_E1AEA0 = global<Ref<DecalList>>(0xE1AEA0);
inline Ref<Object_2>& g_F87554 = global<Ref<Object_2>>(0xF87554);
inline s32& g_F87558 = global<s32>(0xF87558);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, 0xC336C0, self, {a1}); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return call<s32>(0xC5D580, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Node_OrFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00475E60, 0x475E60, self, {a1}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ModelGroups_SelectVisibleGroup(Word self, Word a1) { return call<s32>(0x710BB0, self, {a1}); }
inline ModelGroups* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<ModelGroups*>(0x7135C0, self, {a1, a2}); }
inline s32 SceneNode_ClearFlagsRecursive(Word self, Word a1) { return callVia<s32>(k3_00728340, 0x728340, self, {a1}); }
inline s32 DecalList_RegisterOwner(Word self) { return call<s32>(0x740FE0, self); }
inline s32 GeneratedModel_RegisterShadowFactor(Word self, Word edx_) { return callRegistersVia<s32>(k3_00747560, 0x747560, self, edx_); }
inline s32 function_747CC0(Word self, Word a1) { return callVia<s32>(k3_00747CC0, 0x747CC0, self, {a1}); }
inline s32 DynShapeDescVector48_PushBack(Word self, Word a1) { return call<s32>(0x748150, self, {a1}); }
inline s32 function_84EE80(Word self) { return call<s32>(0x84EE80, self); }
inline Object_17* Stationary_GetPartScene(Word self) { return call<Object_17*>(0x84EFE0, self); }
inline s32 function_8501D0(Word self, Word a1) { return call<s32>(0x8501D0, self, {a1}); }
inline Object_11* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_11*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, 0x923840, self); }
}
}
