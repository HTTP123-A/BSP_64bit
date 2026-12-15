#pragma once
#include "hbf47e0_types.h"

namespace game::hbf47e0 {
constexpr u32 kImport_FindClose = 0xCE2130;   // import
constexpr u32 kImport_FindFirstFileA = 0xCE2128;   // import
constexpr u32 kImport_FindNextFileA = 0xCE212C;   // import
constexpr u32 kText_MidwayDL_Content = 0xD69154;   // "MidwayDL_Content"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 Path_JoinCanonicalName(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xBEE520, self, edx_, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return call<String*>(0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return call<bool>(0x425850, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return call<s32>(0x4CDC20, self, {a1}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return call<s32>(0x54AA70, self, {a1}); }
}
}
