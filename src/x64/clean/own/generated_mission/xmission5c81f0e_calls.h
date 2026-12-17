// xmission5c81f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission5c81f0e_types.h"

namespace game::xmission5c81f0e {
constexpr u32 kFunction_MissionSideBlock_Construct = game::exe::fn::script::BSP_MissionSideBlock_Construct;
constexpr u32 kFunction_MissionSideBlock_CopyConstruct = game::exe::fn::script::BSP_MissionSideBlock_CopyConstruct;
constexpr u32 kFunction_MissionSideBlock_Destruct = game::exe::fn::script::BSP_MissionSideBlock_Destruct;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_14>& g_E198C4 = global<Ref<Object_14>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_BF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline CommandTarget* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<CommandTarget*>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline Object_7* function_56A710() { return callVia<Object_7*>(k3_0056A710, game::exe::fn::other::fn_56A710, 0); }
inline s32 function_576740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00576740, game::exe::fn::other::fn_576740, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5C69A0(Word self, Word a1) { return callVia<s32>(k3_005C69A0, game::exe::fn::other::fn_5C69A0, self, {a1}); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_Session_PostSystemChatLine, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 HudPauseScreen_Resume(Word self) { return callVia<s32>(k3_005FD440, game::exe::fn::mission::closePauseMenu, self); }
inline s32 STL_allocator_construct(Word self, Word edx_) { return callRegistersVia<s32>(k3_00669660, game::exe::fn::other::STL_allocator_construct_00669660, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
}
}
