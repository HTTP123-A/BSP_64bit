#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8f31a0_types.h"

namespace game::h8f31a0 {
constexpr u32 kText_CloseBrace = game::exe::var::rdata::rdata_CE4CD4;   // "}"
constexpr u32 kText_Equals = game::exe::var::rdata::rdata_CE55BC;   // "="
constexpr u32 kText_Semicolon = game::exe::var::rdata::rdata_CE5698;   // ";"
inline char (&g_symbolName)[256] = global<char[256]>(game::exe::var::data::data_F89758);
namespace exe {
inline char* SceneTokenizer_PeekToken(Word self) { return callVia<char*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline void SceneTokenizer_ConsumeToken(Word self) { callVia<u32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return callVia<bool>(k3_008D9930, game::exe::fn::other::BSP_SceneTokenizer_ExpectToken, self, {a1}); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return callVia<s32>(k3_008D9AD0, game::exe::fn::other::BSP_SceneTokenizer_ReadInt, self, {a1}); }
inline s32 CString_CompareInsensitive(Word first, Word second) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, first, second); }
inline s32 SceneEnum_InsertID(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F2E40, game::exe::fn::other::BSP_SceneEnum_InsertID, self, {a1, a2}); }
}
}
