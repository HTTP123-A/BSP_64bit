// xships747ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships747ba0e_types.h"

namespace game::xships747ba0e {
constexpr u32 kTable_StationaryProp = 0xCFF678;   // table of functions
constexpr u32 kTable_StationaryProp_ = 0xCFF65C;   // table of functions
constexpr u32 kTable_StationaryProp__ = 0xCFF654;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_DamageLevel = 0xCFF648;   // "DamageLevel"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline s32& g_F87560 = global<s32>(0xF87560);
inline s32& g_F87564 = global<s32>(0xF87564);
namespace exe {
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, 0xC336C0, self, {a1}); }
inline s32 Dyn_World_CreateBody(Word self, Word a1) { return call<s32>(0xC5D580, self, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_19* Entity_GetVisualClassField160(Word self) { return callVia<Object_19*>(k3_00476B90, 0x476B90, self); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 ModelGroups_SelectVisibleGroup(Word self, Word a1) { return call<s32>(0x710BB0, self, {a1}); }
inline u32 function_7443D0(Word self) { return callVia<u32>(k3_007443D0, 0x7443D0, self); }
inline s32 function_745100(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00745100, 0x745100, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_747890() { return callVia<s32>(k3_00747890, 0x747890, 0); }
inline s32 function_747CC0(Word self, Word a1) { return callVia<s32>(k3_00747CC0, 0x747CC0, self, {a1}); }
inline s32 DynShapeDescVector48_PushBack(Word self, Word a1) { return call<s32>(0x748150, self, {a1}); }
inline s32 function_748990(Word self, Word a1) { return call<s32>(0x748990, self, {a1}); }
inline s32 StationaryProp_Destruct(Word self, Word ebx_) { return callWith<s32>(0x748B70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_14* UnitGunneryAi_Construct(Word self) { return callVia<Object_14*>(k3_00864580, 0x864580, self); }
inline Object_9* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_9*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SceneNode_Construct(Word self) { return call<s32>(0x925CE0, self); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, 0x926BE0, self); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, 0x927A80, self); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return call<s32>(0x955420, self); }
}
}
