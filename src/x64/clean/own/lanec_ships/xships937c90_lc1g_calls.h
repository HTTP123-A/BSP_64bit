// xships937c90_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships937c90_lc1g_types.h"

namespace game::xships937c90_lc1g {
constexpr u32 kText_Hajodarabnak_nincs_utkozoje_fizika__d_kb = game::exe::var::text::Hajodarabnak_nincs_utkozoje_fizika_d_kb;   // "Hajodarabnak nincs utkozoje:fizika_%d, kb %d. db"
constexpr u32 kText_back = game::exe::var::text::back;   // "back"
constexpr u32 kText_ep_fizika = game::exe::var::text::ep_fizika;   // "ep_fizika"
constexpr u32 kText_firstnode = game::exe::var::text::firstnode;   // "firstnode"
constexpr u32 kText_fizika__02d = game::exe::var::text::fizika_02d;   // "fizika_%02d"
constexpr u32 kText_front = game::exe::var::text::front;   // "front"
constexpr u32 kText_hajobelso = game::exe::var::text::hajobelso;   // "hajobelso"
constexpr u32 kText_periszkop = game::exe::var::text::periszkop;   // "periszkop"
constexpr u32 kText_roncs_fizika = game::exe::var::text::roncs_fizika;   // "roncs_fizika"
constexpr u32 kText_rope = game::exe::var::text::rope;   // "rope"
inline Ref<Object_30>& g_E188A8 = global<Ref<Object_30>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline Object_20* Node_GetNameHeader(Word self) { return callVia<Object_20*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Node_GetLocalMatrix(Word self) { return callVia<s32>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline Vec3* Node_CopyLocalPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00B6E0A0, game::exe::fn::planes::placeOfPart, self, {a1}); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6F9A0, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, self, {a1, a2}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 function_C31F90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C31F90, game::exe::fn::ship::sprayAbove, self, {a1, a2}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, game::exe::fn::planes::makePhysicsPose, self, {a1}); }
inline s32 Dyn_Body_SetInertia(Word self, Word a1) { return callVia<s32>(k3_00C37E70, game::exe::fn::other::Dyn_Body_SetInertia, self, {a1}); }
inline Dyn* Dyn_World_CreateBody(Word self, Word a1) { return callVia<Dyn*>(k3_00C5D580, game::exe::fn::other::Dyn_World_CreateBody, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_12* GameSettings_GetSingleton(Word self) { return callVia<Object_12*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A8F10, game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, self, {a1, a2}); }
template <class... A> s32 FormatString256(A... a) { return callVia<s32>(k3_004B8490, game::exe::fn::other::BSP_FormatString256, 0, {Word(a)...}); }
template <class... A> s32 FormatString128(A... a) { return callVia<s32>(k3_004F9A80, game::exe::fn::other::BSP_FormatString128, 0, {Word(a)...}); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00505D50, game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, self, {a1, a2, a3, a4}); }
inline s32 Model_FindNoteNode(Word self, Word a1) { return callVia<s32>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 GameResource_Type54List_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0071B2C0, game::exe::fn::files::BSP_GameResource_Type54List_InsertOne, self, {a1, a2, a3, a4}); }
inline s32 Node_CollectChildrenByNamePrefix(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071BA20, game::exe::fn::other::BSP_Node_CollectChildrenByNamePrefix, self, {a1, a2}); }
inline s32 UnitController_NodePtrVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00931300, game::exe::fn::other::BSP_UnitController_NodePtrVector_Resize, self, {a1, a2}); }
inline s32 UnitController_NodePtrVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009313C0, game::exe::fn::other::BSP_UnitController_NodePtrVector_InsertOne, self, {a1, a2, a3, a4}); }
inline s32 UnitController_PartNodeEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00931450, game::exe::fn::other::BSP_UnitController_PartNodeEntryVector_Resize, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 UnitController_DebrisNodeEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00931530, game::exe::fn::other::BSP_UnitController_DebrisNodeEntryVector_Resize, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 DynShapeDescVector_ResizeWithDefault(Word self, Word a1) { return callVia<s32>(k3_00931A10, game::exe::fn::other::BSP_DynShapeDescVector_ResizeWithDefault, self, {a1}); }
inline s32 UnitController_PartGroupVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00937B70, game::exe::fn::other::BSP_UnitController_PartGroupVector_PushBack, self, {a1}); }
inline s32 UnitController_DebrisGroupVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00937C00, game::exe::fn::other::BSP_UnitController_DebrisGroupVector_PushBack, self, {a1}); }
}
}
