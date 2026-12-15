#pragma once
#include "h770e50_types.h"

namespace game::h770e50 {

namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 wcsncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBFAEEF, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x4C53E0, self, {a1, a2}); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return call<s32>(0x4C8DD0, self, {a1}); }
}
}
