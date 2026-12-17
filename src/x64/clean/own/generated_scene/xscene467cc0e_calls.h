// xscene467cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene467cc0e_types.h"

namespace game::xscene467cc0e {
constexpr u32 kText_GroupName = game::exe::var::text::GroupName;   // "GroupName"
constexpr u32 kText_Index = game::exe::var::text::Index;   // "Index"
constexpr u32 kText_group = game::exe::var::text::group;   // "group"
constexpr u32 kText_groups = game::exe::var::text::groups;   // "groups"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 SceneNameHash_IteratorBegin(Word self) { return callVia<s32>(k3_00466BB0, game::exe::fn::other::BSP_SceneNameHash_IteratorBegin, self); }
inline bool SceneNameHash_IteratorNext(Word self) { return callVia<bool>(k3_00466C00, game::exe::fn::other::BSP_SceneNameHash_IteratorNext, self); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_004674F0, game::exe::fn::other::BSP_PodPointerArray_Reserve, self, {a1}); }
inline s32 RawList_ClearStorage(Word self) { return callVia<s32>(k3_004683B0, game::exe::fn::other::BSP_RawList_ClearStorage_004683B0, self); }
inline s32 STL_MapNativeStringPtr_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00468CD0, game::exe::fn::other::STL_MapNativeStringPtr_Find, self, {a1, a2}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline s32 SceneTokenizer_ReadToken(Word self) { return callVia<s32>(k3_008D9980, game::exe::fn::other::BSP_SceneTokenizer_ReadToken, self); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return callVia<s32>(k3_008D9AD0, game::exe::fn::other::BSP_SceneTokenizer_ReadInt, self, {a1}); }
inline u32 SceneProperty_ArrayElementCount(Word self) { return callVia<u32>(k3_008EF7F0, game::exe::fn::other::BSP_SceneProperty_ArrayElementCount, self); }
}
}
