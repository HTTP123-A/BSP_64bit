// xplanes90f6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes90f6c0e_types.h"

namespace game::xplanes90f6c0e {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D19BF4;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D19BF0;   // table of functions
constexpr u32 kTable_VehicleClass__ = game::exe::var::rdata::rdata_D1A5A8;   // table of functions
constexpr u32 kTable_VehicleClass___ = game::exe::var::rdata::rdata_D1A5A4;   // table of functions
constexpr u32 kText_MPlaneFighter = game::exe::var::text::MPlaneFighter;   // "MPlaneFighter"
constexpr u32 kText_MReconPlane = game::exe::var::text::MReconPlane;   // "MReconPlane"
constexpr u32 kText_MSmallReconPlane = game::exe::var::text::MSmallReconPlane;   // "MSmallReconPlane"
constexpr u32 kText_SA_IM = game::exe::var::text::SA_IM;   // "SA_IM"
constexpr u32 kText_SA_OC = game::exe::var::text::SA_OC;   // "SA_OC"
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_58A3A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0058A3A0, game::exe::fn::other::fn_58A3A0, self, {a1, a2, a3}); }
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_0065CD40, game::exe::fn::other::STL_Tree_Find_0065CD40, self, {a1, a2}); }
inline u32* STL_Map_U16Int_Subscript(Word self, Word a1) { return callVia<u32*>(k3_00667EB0, game::exe::fn::script::STL_Map_U16Int_Subscript_00667eb0, self, {a1}); }
inline s32 Observer_NotifySlot0C(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00696350, game::exe::fn::entity::runsOut, self, edx_, {a1}); }
inline s32 UnitPartInstance_AttachSpatialNode(Word self) { return callVia<s32>(k3_00710AD0, game::exe::fn::other::BSP_UnitPartInstance_AttachSpatialNode, self); }
inline s32 UnitPartInstance_DetachSpatialNode(Word self) { return callVia<s32>(k3_00710B80, game::exe::fn::other::BSP_UnitPartInstance_DetachSpatialNode, self); }
inline s32 SessionMessage_ROLEOWNER_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007796F0, game::exe::fn::network::BSP_SessionMessage_ROLEOWNER_Construct, self, {a1, a2, a3, a4}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 plane_class_construct_base(Word self) { return callVia<s32>(k3_007D1E50, game::exe::fn::planeClass::construct, self); }
inline bool ReturnByteOne() { return callVia<bool>(k3_00876180, game::exe::fn::other::BSP_ReturnByteOne, 0); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0090EDE0, game::exe::fn::mission::grantAward, self, {a1, a2, a3, a4}); }
}
}
