#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h706760_types.h"

namespace game::h706760 {
constexpr u32 kText_DL_Content_0000062 = 0xCE7E34;   // "DL_Content_0000062"
constexpr u32 kText_englishauthentic = 0xCFD390;   // "englishauthentic"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline Object_6* FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline Object_5* ProfileHintsOwner_GetSingleton(Word self) { return call<Object_5*>(0x4C1E90, self); }
inline Object_4* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_004C7F10, 0x4C7F10, self, {a1, a2}); }
inline s32 STL_NativeStringSetCI_Insert(Word self, Word a1, Word a2) { return call<s32>(0x4D0640, self, {a1, a2}); }
inline s32 MessageMap_BuildPath(Word a1, Word a2) { return callVia<s32>(k3_00702A80, 0x702A80, 0, {a1, a2}); }
inline s32 MessageManager_LoadActorsAndMessages(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x706160, self, {a1, a2, a3, a4}); }
inline u8 Profile_OwnsContentId(Word self, Word a1) { return callVia<u8>(k3_007F8890, 0x7F8890, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, 0x8D4870, self); }
inline s32 GameSettings_SelectLanguageByName(Word self, Word ebx_, Word a1) { return callWith<s32>(0x8D56C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GameSettings_CollectLanguageNames(Word a1) { return callVia<s32>(k3_008D76C0, 0x8D76C0, 0, {a1}); }
}
}
