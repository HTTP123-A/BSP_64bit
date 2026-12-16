// xscene8d8f40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8d8f40e_types.h"

namespace game::xscene8d8f40e {
constexpr u32 kTable_SceneTokenizer = 0xD15FE4;   // table of functions
constexpr u32 kText_d = 0xCE3A34;   // "%d"
constexpr u32 kText_f = 0xCE4334;   // "%f"
inline Ref<Object_8>& g_E0C944 = global<Ref<Object_8>>(0xE0C944);
inline Ref<Object_18>& g_E188A8 = global<Ref<Object_18>>(0xE188A8);
inline s32& g_F88BC0 = global<s32>(0xF88BC0);
inline Ref<Object_22>& g_109CEEC = global<Ref<Object_22>>(0x109CEEC);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
template <class... A> u32 FID_conflict__sscanf(A... a) { return call<u32>(0xBF7533, 0, {Word(a)...}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline CString* CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<CString*>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 MarkerGroupVector_Clear(Word self, Word a1) { return callVia<s32>(k3_006D6010, 0x6D6010, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 Shipyard_CollectLiveHangarObjects(Word self, Word a1) { return callVia<s32>(k3_00848410, 0x848410, self, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_PeekBool(Word self, Word a1) { return callVia<bool>(k3_008D8E50, 0x8D8E50, self, {a1}); }
inline u8 SceneTokenizer_RecoverWhitespace(Word self, Word eax_) { return callWith<u8>(0x8D8F70, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SessionMessage57_Destroy(Word self) { return callVia<s32>(k3_008DC980, 0x8DC980, self); }
inline s32 SessionMessage57_ConstructObjAddEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DD780, 0x8DD780, self, {a1, a2}); }
inline s32 ObjectiveSet_AddUnitToNamedObjective(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DF2B0, 0x8DF2B0, self, {a1, a2}); }
}
}
