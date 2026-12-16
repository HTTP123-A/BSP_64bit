#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8f31a0_types.h"

namespace game::h8f31a0 {
constexpr u32 kText_CloseBrace = 0xCE4CD4;   // "}"
constexpr u32 kText_Equals = 0xCE55BC;   // "="
constexpr u32 kText_Semicolon = 0xCE5698;   // ";"
inline char (&g_symbolName)[256] = global<char[256]>(0xF89758);
namespace exe {
inline char* SceneTokenizer_PeekToken(Word self) { return call<char*>(0x8D8A70, self); }
inline void SceneTokenizer_ConsumeToken(Word self) { callVia<u32>(k3_008D8960, 0x8D8960, self); }
inline bool SceneTokenizer_ExpectToken(Word self, Word a1) { return call<bool>(0x8D9930, self, {a1}); }
inline s32 SceneTokenizer_ReadInt(Word self, Word a1) { return call<s32>(0x8D9AD0, self, {a1}); }
inline s32 CString_CompareInsensitive(Word first, Word second) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, first, second); }
inline s32 SceneEnum_InsertID(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F2E40, 0x8F2E40, self, {a1, a2}); }
}
}
