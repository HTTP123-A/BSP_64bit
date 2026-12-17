// xnetwork419930_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork419930_types.h"

namespace game::xnetwork419930 {
constexpr u32 kTable_UnitMessage = game::exe::var::rdata::rdata_D034C8;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_3>& g_F89A54 = global<Ref<Object_3>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_2>& g_F89AA8 = global<Ref<Object_2>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline Object_27* function_9F5860(Word self) { return callVia<Object_27*>(k3_009F5860, game::exe::fn::AI::fn_9F5860, self); }
inline bool AutoTarget_OwnerCanEngageKind(Word a1, Word a2) { return callVia<bool>(k3_009F59F0, game::exe::fn::ai::BSP_AutoTarget_OwnerCanEngageKind, 0, {a1, a2}); }
inline s32 function_A32930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A32930, game::exe::fn::AI::fn_A32930, self, edx_, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 function_43F640(Word self) { return callVia<s32>(k3_0043F640, game::exe::fn::other::fn_43F640, self); }
inline s32 function_4413D0() { return callVia<s32>(k3_004413D0, game::exe::fn::script::fn_4413D0, 0); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0044ADA0, game::exe::fn::other::STL_inst_0044ada0, self, edx_, {a1, a2, a3, a4}); }
inline Object_39* STL_ParticipantPairList_AllocateNode(Word a1, Word a2, Word a3) { return callVia<Object_39*>(k3_004C3700, game::exe::fn::other::STL_ParticipantPairList_AllocateNode, 0, {a1, a2, a3}); }
inline s32 STL_ParticipantPairList_GrowCountChecked(Word self, Word a1) { return callVia<s32>(k3_004CE990, game::exe::fn::other::STL_ParticipantPairList_GrowCountChecked, self, {a1}); }
inline s32 STL_ParticipantPairList_InsertCopiesBefore(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D0D50, game::exe::fn::other::STL_ParticipantPairList_InsertCopiesBefore, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 function_5735B0(Word self, Word a1) { return callVia<s32>(k3_005735B0, game::exe::fn::other::fn_5735B0, self, {a1}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline bool Unit_CommandBlocksAutoAction(Word self, Word a1) { return callVia<bool>(k3_00811F50, game::exe::fn::border::leavesOnItsOwn, self, {a1}); }
}
}
