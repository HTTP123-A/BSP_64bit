// xplanes90f6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes90f6c0e_types.h"

namespace game::xplanes90f6c0e {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_VehicleClass = 0xD19BF4;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD19BF0;   // table of functions
constexpr u32 kTable_VehicleClass__ = 0xD1A5A8;   // table of functions
constexpr u32 kTable_VehicleClass___ = 0xD1A5A4;   // table of functions
constexpr u32 kText_MPlaneFighter = 0xD19C5C;   // "MPlaneFighter"
constexpr u32 kText_MReconPlane = 0xD19C20;   // "MReconPlane"
constexpr u32 kText_MSmallReconPlane = 0xD1A5D4;   // "MSmallReconPlane"
constexpr u32 kText_SA_IM = 0xD187AC;   // "SA_IM"
constexpr u32 kText_SA_OC = 0xD187A4;   // "SA_OC"
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_58A3A0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x58A3A0, self, {a1, a2, a3}); }
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return call<s32>(0x65CD40, self, {a1, a2}); }
inline u32* STL_Map_U16Int_Subscript(Word self, Word a1) { return call<u32*>(0x667EB0, self, {a1}); }
inline s32 Observer_NotifySlot0C(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00696350, 0x696350, self, edx_, {a1}); }
inline s32 UnitPartInstance_AttachSpatialNode(Word self) { return callVia<s32>(k3_00710AD0, 0x710AD0, self); }
inline s32 UnitPartInstance_DetachSpatialNode(Word self) { return callVia<s32>(k3_00710B80, 0x710B80, self); }
inline s32 SessionMessage_ROLEOWNER_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007796F0, 0x7796F0, self, {a1, a2, a3, a4}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 plane_class_construct_base(Word self) { return callVia<s32>(k3_007D1E50, 0x7D1E50, self); }
inline bool ReturnByteOne() { return call<bool>(0x876180, 0); }
inline s32 MissionScoring_GrantAward(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x90EDE0, self, {a1, a2, a3, a4}); }
}
}
