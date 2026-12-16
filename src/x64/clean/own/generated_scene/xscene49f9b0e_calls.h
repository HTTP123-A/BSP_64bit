// xscene49f9b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene49f9b0e_types.h"

namespace game::xscene49f9b0e {
constexpr u32 kTable_PathRuntime = 0xCE68D4;   // table of functions
constexpr u32 kTable_SoldierType = 0xCE691C;   // table of functions
constexpr u32 kTable_TrafficManager = 0xCE68D0;   // table of functions
constexpr u32 kText_AnimDie = 0xCE6900;   // "AnimDie"
constexpr u32 kText_AnimFire = 0xCE6908;   // "AnimFire"
constexpr u32 kText_AnimIdle = 0xCE68F4;   // "AnimIdle"
constexpr u32 kText_AnimRun = 0xCE6914;   // "AnimRun"
constexpr u32 kText_TJ = 0xCE68E4;   // "@TJ"
constexpr u32 kText__0kJ = 0xCE6A08;   // "0kJ"
inline Ref<Object_58>& g_E188A8 = global<Ref<Object_58>>(0xE188A8);
inline Ref<Object_41>& g_F8A088 = global<Ref<Object_41>>(0xF8A088);
inline Ref<Object_41>& g_F8A08C = global<Ref<Object_41>>(0xF8A08C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 Aabb3_IncludePoint(Word self, Word a1) { return call<s32>(0x427D10, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline Object_5* STL_StringFloatMap_AllocateBlankNode() { return call<Object_5*>(0x443E20, 0); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 function_485340(Word self) { return call<s32>(0x485340, self); }
inline Object_4* function_4858D0() { return call<Object_4*>(0x4858D0, 0); }
inline Object_28* STL_TrafficStringTree_Allocate() { return call<Object_28*>(0x485F50, 0); }
inline Object_24* STL_TrafficTree24_Allocate() { return call<Object_24*>(0x486070, 0); }
inline Object_25* STL_TrafficTree36_Allocate() { return call<Object_25*>(0x486100, 0); }
inline Object_26* STL_TrafficTree24_Allocate_486180() { return call<Object_26*>(0x486180, 0); }
inline Object_27* STL_TrafficTree28_Allocate() { return call<Object_27*>(0x486210, 0); }
inline s32 AwardIndexList_DestroyActualStorage(Word self) { return call<s32>(0x487110, self); }
inline s32 SceneTrafficRuntime_RemapSideTemplates(Word self) { return callVia<s32>(k3_00487470, 0x487470, self); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, 0x489DD0, self); }
inline s32 TrafficRuntime_KillAllMembers(Word self) { return callVia<s32>(k3_0048A5A0, 0x48A5A0, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 SoldierType_ConstructFromLua(Word self, Word a1, Word a2) { return call<s32>(0x48DC40, self, {a1, a2}); }
inline Object_55* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_55*>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_496580(Word self, Word a1) { return callVia<s32>(k3_00496580, 0x496580, self, {a1}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return call<s32>(0x4990B0, self, {a1}); }
inline Ref<SceneTrafficRuntime>* function_499320(Word self, Word a1) { return callVia<Ref<SceneTrafficRuntime>*>(k3_00499320, 0x499320, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return call<s32>(0x49DEC0, self, {a1}); }
inline s32 TrafficRecord_Destruct(Word self) { return callVia<s32>(k3_0049F910, 0x49F910, self); }
inline s32 PathRuntime_Destruct(Word self) { return callVia<s32>(k3_0049FB20, 0x49FB20, self); }
inline Object_48* STL_Tree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_48*>(0x4A49B0, self, {a1, a2, a3, a4}); }
inline s32 PathRuntime_Construct(Word self, Word a1, Word a2) { return call<s32>(0x4A4B70, self, {a1, a2}); }
inline SceneTrafficRuntime* SceneTrafficRuntime_Construct(Word self, Word a1, Word a2) { return call<SceneTrafficRuntime*>(0x4A50D0, self, {a1, a2}); }
inline Object_47* function_4A5750(Word self, Word a1) { return callVia<Object_47*>(k3_004A5750, 0x4A5750, self, {a1}); }
inline s32 function_4A5B30(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A5B30, 0x4A5B30, self, {a1, a2}); }
inline Vec3* ScenePath_PointToWorldCached(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF740, 0x7AF740, self, {a1, a2}); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return call<Vec3*>(0x7AF800, self, {a1, a2}); }
inline bool Aabb_Overlaps(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_0085BF20, 0x85BF20, self, edx_, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
