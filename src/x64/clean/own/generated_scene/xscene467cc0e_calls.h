// xscene467cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene467cc0e_types.h"

namespace game::xscene467cc0e {
constexpr u32 kText_GroupName = 0xCE55C0;   // "GroupName"
constexpr u32 kText_Index = 0xCE55B4;   // "Index"
constexpr u32 kText_group = 0xCE55CC;   // "group"
constexpr u32 kText_groups = 0xCE55E4;   // "groups"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 SceneNameHash_IteratorBegin(Word self) { return callVia<s32>(k3_00466BB0, 0x466BB0, self); }
inline bool SceneNameHash_IteratorNext(Word self) { return callVia<bool>(k3_00466C00, 0x466C00, self); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return call<s32>(0x4674F0, self, {a1}); }
inline s32 RawList_ClearStorage(Word self) { return callVia<s32>(k3_004683B0, 0x4683B0, self); }
inline s32 STL_MapNativeStringPtr_Find(Word self, Word a1, Word a2) { return call<s32>(0x468CD0, self, {a1, a2}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return call<s32>(0x8D9980, self); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return call<s32>(0x8D9AD0, self, {a1}); }
inline u32 SceneProperty_ArrayElementCount(Word self) { return callVia<u32>(k3_008EF7F0, 0x8EF7F0, self); }
}
}
