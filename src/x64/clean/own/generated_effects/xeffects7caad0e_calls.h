// xeffects7caad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects7caad0e_types.h"

namespace game::xeffects7caad0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_EffectVector = 0xD05AB8;   // table of functions
constexpr u32 kText_Sound = 0xCEA3FC;   // "Sound"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline s32 function_440580(Word self, Word a1) { return callVia<s32>(k3_00440580, 0x440580, self, {a1}); }
inline s32 GameDynamicsList_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00447510, 0x447510, self, {a1, a2}); }
inline Object_9* Entity_GetVisualClassField160(Word self) { return callVia<Object_9*>(k3_00476B90, 0x476B90, self); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline s32 TMPL_RefPtr_Reset(Word self, Word a1) { return call<s32>(0x4C2C40, self, {a1}); }
inline s32 RetainedReference_AssignFromSlot(Word self, Word a1) { return call<s32>(0x6FBEB0, self, {a1}); }
inline s32 PlaneEngineEffectRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_007C34B0, 0x7C34B0, self, {a1}); }
inline s32 PlaneEngineEffectVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_007C9170, 0x7C9170, self, {a1}); }
inline s32 PlaneEngineEffectVector_DestroyRecords(Word self) { return callVia<s32>(k3_007CCD30, 0x7CCD30, self); }
inline s32 function_7DDF80(Word self, Word a1) { return call<s32>(0x7DDF80, self, {a1}); }
inline s32 PlaneSoundSet_ForEachSlot18(Word self, Word a1, Word a2) { return call<s32>(0x7DE760, self, {a1, a2}); }
inline s32 EffectHolder_StopEffectC(Word self) { return callVia<s32>(k3_007E1B30, 0x7E1B30, self); }
inline s32 EffectSlot_SetDefinition(Word self, Word a1) { return callVia<s32>(k3_007E2600, 0x7E2600, self, {a1}); }
inline s32 EffectHandle_RequestStop(Word self) { return call<s32>(0x866B70, self); }
inline s32 PointEffect_FindOrCreateNamedChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866CD0, 0x866CD0, self, {a1, a2}); }
inline u32 PointEffect_StopChildren(Word self) { return call<u32>(0x867B10, self); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<Ref<PointEffect>*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
}
}
