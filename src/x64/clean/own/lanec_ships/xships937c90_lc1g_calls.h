// xships937c90_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships937c90_lc1g_types.h"

namespace game::xships937c90_lc1g {
constexpr u32 kText_Hajodarabnak_nincs_utkozoje_fizika__d_kb = 0xD196A8;   // "Hajodarabnak nincs utkozoje:fizika_%d, kb %d. db"
constexpr u32 kText_back = 0xD19698;   // "back"
constexpr u32 kText_ep_fizika = 0xCEB900;   // "ep_fizika"
constexpr u32 kText_firstnode = 0xD1968C;   // "firstnode"
constexpr u32 kText_fizika__02d = 0xCEB90C;   // "fizika_%02d"
constexpr u32 kText_front = 0xD196A0;   // "front"
constexpr u32 kText_hajobelso = 0xCEB8F4;   // "hajobelso"
constexpr u32 kText_periszkop = 0xD0C1F0;   // "periszkop"
constexpr u32 kText_roncs_fizika = 0xD196DC;   // "roncs_fizika"
constexpr u32 kText_rope = 0xD09494;   // "rope"
inline Ref<Object_30>& g_E188A8 = global<Ref<Object_30>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline Object_20* Node_GetNameHeader(Word self) { return call<Object_20*>(0xB6D800, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_GetLocalMatrix(Word self) { return call<s32>(0xB6DB60, self); }
inline Vec3* Node_CopyLocalPosition(Word self, Word a1) { return call<Vec3*>(0xB6E0A0, self, {a1}); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return call<s32>(0xB6F9A0, self, {a1, a2}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, 0xC31F90, self, {a1, a2}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, 0xC336C0, self, {a1}); }
inline s32 Dyn_Body_SetInertia(Word self, Word a1) { return callVia<s32>(k3_00C37E70, 0xC37E70, self, {a1}); }
inline Dyn* Dyn_World_CreateBody(Word self, Word a1) { return call<Dyn*>(0xC5D580, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_12* GameSettings_GetSingleton(Word self) { return call<Object_12*>(0x424C40, self); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4A8F10, self, {a1, a2}); }
template <class... A> s32 FormatString256(A... a) { return call<s32>(0x4B8490, 0, {Word(a)...}); }
template <class... A> s32 FormatString128(A... a) { return call<s32>(0x4F9A80, 0, {Word(a)...}); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x505D50, self, {a1, a2, a3, a4}); }
inline s32 Model_FindNoteNode(Word self, Word a1) { return call<s32>(0x71AD50, self, {a1}); }
inline s32 GameResource_Type54List_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x71B2C0, self, {a1, a2, a3, a4}); }
inline s32 Node_CollectChildrenByNamePrefix(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071BA20, 0x71BA20, self, {a1, a2}); }
inline s32 UnitController_NodePtrVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x931300, self, {a1, a2}); }
inline s32 UnitController_NodePtrVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x9313C0, self, {a1, a2, a3, a4}); }
inline s32 UnitController_PartNodeEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00931450, 0x931450, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 UnitController_DebrisNodeEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x931530, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 DynShapeDescVector_ResizeWithDefault(Word self, Word a1) { return call<s32>(0x931A10, self, {a1}); }
inline s32 UnitController_PartGroupVector_PushBack(Word self, Word a1) { return call<s32>(0x937B70, self, {a1}); }
inline s32 UnitController_DebrisGroupVector_PushBack(Word self, Word a1) { return call<s32>(0x937C00, self, {a1}); }
}
}
