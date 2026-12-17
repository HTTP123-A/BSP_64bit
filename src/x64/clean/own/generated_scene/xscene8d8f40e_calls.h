// xscene8d8f40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8d8f40e_types.h"

namespace game::xscene8d8f40e {
constexpr u32 kTable_SceneTokenizer = game::exe::var::rdata::rdata_D15FE4;   // table of functions
constexpr u32 kText_d = game::exe::var::rdata::rdata_CE3A34;   // "%d"
constexpr u32 kText_f = game::exe::var::rdata::rdata_CE4334;   // "%f"
inline Ref<Object_8>& g_E0C944 = global<Ref<Object_8>>(game::exe::var::data::data_E0C944);
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(game::exe::var::theGame);
inline s32& g_F88BC0 = global<s32>(game::exe::var::mission::unitTableCount);
inline Ref<Object_22>& g_109CEEC = global<Ref<Object_22>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
template <class... A> u32 FID_conflict__sscanf(A... a) { return callVia<u32>(k3_00BF7533, game::exe::fn::other::FID_conflict_sscanf, 0, {Word(a)...}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline CString* CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<CString*>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 MarkerGroupVector_Clear(Word self, Word a1) { return callVia<s32>(k3_006D6010, game::exe::fn::other::BSP_MarkerGroupVector_Clear, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 Shipyard_CollectLiveHangarObjects(Word self, Word a1) { return callVia<s32>(k3_00848410, game::exe::fn::ships::BSP_Shipyard_CollectLiveHangarObjects, self, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_PeekBool(Word self, Word a1) { return callVia<bool>(k3_008D8E50, game::exe::fn::other::BSP_SceneTokenizer_PeekBool, self, {a1}); }
inline u8 SceneTokenizer_RecoverWhitespace(Word self, Word eax_) { return callWith<u8>(game::exe::fn::other::BSP_SceneTokenizer_RecoverWhitespace, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SessionMessage57_Destroy(Word self) { return callVia<s32>(k3_008DC980, game::exe::fn::network::BSP_SessionMessage57_Destroy, self); }
inline s32 SessionMessage57_ConstructObjAddEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DD780, game::exe::fn::network::BSP_SessionMessage57_ConstructObjAddEntity, self, {a1, a2}); }
inline s32 ObjectiveSet_AddUnitToNamedObjective(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DF2B0, game::exe::fn::script::BSP_ObjectiveSet_AddUnitToNamedObjective, self, {a1, a2}); }
}
}
