// xscene49f9b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene49f9b0e_types.h"

namespace game::xscene49f9b0e {
constexpr u32 kTable_PathRuntime = game::exe::var::rdata::rdata_CE68D4;   // table of functions
constexpr u32 kTable_SoldierType = game::exe::var::rdata::rdata_CE691C;   // table of functions
constexpr u32 kTable_TrafficManager = game::exe::var::rdata::rdata_CE68D0;   // table of functions
constexpr u32 kText_AnimDie = game::exe::var::text::AnimDie;   // "AnimDie"
constexpr u32 kText_AnimFire = game::exe::var::text::AnimFire;   // "AnimFire"
constexpr u32 kText_AnimIdle = game::exe::var::text::AnimIdle;   // "AnimIdle"
constexpr u32 kText_AnimRun = game::exe::var::text::AnimRun;   // "AnimRun"
constexpr u32 kText_TJ = game::exe::var::text::TJ;   // "@TJ"
constexpr u32 kText__0kJ = game::exe::var::text::n0kJ;   // "0kJ"
inline Ref<Object_58>& g_E188A8 = global<Ref<Object_58>>(game::exe::var::theGame);
inline Ref<Object_41>& g_F8A088 = global<Ref<Object_41>>(game::exe::var::data::data_F8A088);
inline Ref<Object_41>& g_F8A08C = global<Ref<Object_41>>(game::exe::var::data::data_F8A08C);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 Aabb3_IncludePoint(Word self, Word a1) { return callVia<s32>(k3_00427D10, game::exe::fn::other::BSP_Aabb3_IncludePoint, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline Object_5* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_5*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 function_485340(Word self) { return callVia<s32>(k3_00485340, game::exe::fn::other::fn_485340, self); }
inline Object_4* function_4858D0() { return callVia<Object_4*>(k3_004858D0, game::exe::fn::other::fn_4858D0, 0); }
inline Object_28* STL_TrafficStringTree_Allocate() { return callVia<Object_28*>(k3_00485F50, game::exe::fn::other::STL_TrafficStringTree_Allocate_00485f50, 0); }
inline Object_24* STL_TrafficTree24_Allocate() { return callVia<Object_24*>(k3_00486070, game::exe::fn::other::STL_TrafficTree24_Allocate_00486070, 0); }
inline Object_25* STL_TrafficTree36_Allocate() { return callVia<Object_25*>(k3_00486100, game::exe::fn::other::STL_TrafficTree36_Allocate_00486100, 0); }
inline Object_26* STL_TrafficTree24_Allocate_486180() { return callVia<Object_26*>(k3_00486180, game::exe::fn::other::STL_TrafficTree24_Allocate_00486180, 0); }
inline Object_27* STL_TrafficTree28_Allocate() { return callVia<Object_27*>(k3_00486210, game::exe::fn::other::STL_TrafficTree28_Allocate_00486210, 0); }
inline s32 AwardIndexList_DestroyActualStorage(Word self) { return callVia<s32>(k3_00487110, game::exe::fn::other::BSP_AwardIndexList_DestroyActualStorage, self); }
inline s32 SceneTrafficRuntime_RemapSideTemplates(Word self) { return callVia<s32>(k3_00487470, game::exe::fn::other::BSP_SceneTrafficRuntime_RemapSideTemplates, self); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, game::exe::fn::other::BSP_ListNode_Destruct, self); }
inline s32 TrafficRuntime_KillAllMembers(Word self) { return callVia<s32>(k3_0048A5A0, game::exe::fn::other::BSP_TrafficRuntime_KillAllMembers, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 SoldierType_ConstructFromLua(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048DC40, game::exe::fn::script::BSP_SoldierType_ConstructFromLua, self, {a1, a2}); }
inline Object_55* function_48F930(Word self, Word a1, Word a2) { return callVia<Object_55*>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
inline s32 function_496580(Word self, Word a1) { return callVia<s32>(k3_00496580, game::exe::fn::scene::fn_496580, self, {a1}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004990B0, game::exe::fn::other::STL_Tree_CopyConstruct_004990B0, self, {a1}); }
inline Ref<SceneTrafficRuntime>* function_499320(Word self, Word a1) { return callVia<Ref<SceneTrafficRuntime>*>(k3_00499320, game::exe::fn::scene::fn_499320, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return callVia<s32>(k3_0049DEC0, game::exe::fn::other::STL_Tree_CopyConstruct_0049DEC0, self, {a1}); }
inline s32 TrafficRecord_Destruct(Word self) { return callVia<s32>(k3_0049F910, game::exe::fn::other::BSP_TrafficRecord_Destruct, self); }
inline s32 PathRuntime_Destruct(Word self) { return callVia<s32>(k3_0049FB20, game::exe::fn::other::BSP_PathRuntime_Destruct, self); }
inline Object_48* STL_Tree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_48*>(k3_004A49B0, game::exe::fn::other::STL_Tree_InsertHint_004A49B0, self, {a1, a2, a3, a4}); }
inline s32 PathRuntime_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A4B70, game::exe::fn::other::BSP_PathRuntime_Construct, self, {a1, a2}); }
inline SceneTrafficRuntime* SceneTrafficRuntime_Construct(Word self, Word a1, Word a2) { return callVia<SceneTrafficRuntime*>(k3_004A50D0, game::exe::fn::other::BSP_SceneTrafficRuntime_Construct, self, {a1, a2}); }
inline Object_47* function_4A5750(Word self, Word a1) { return callVia<Object_47*>(k3_004A5750, game::exe::fn::scene::fn_4A5750, self, {a1}); }
inline s32 function_4A5B30(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A5B30, game::exe::fn::scene::fn_4A5B30, self, {a1, a2}); }
inline Vec3* ScenePath_PointToWorldCached(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF740, game::exe::fn::other::BSP_ScenePath_PointToWorldCached, self, {a1, a2}); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {a1, a2}); }
inline bool Aabb_Overlaps(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_0085BF20, game::exe::fn::other::BSP_Aabb_Overlaps, self, edx_, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
