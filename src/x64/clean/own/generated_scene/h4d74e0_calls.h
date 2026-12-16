#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4d74e0_types.h"

namespace game::h4d74e0 {
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kFunction_SceneRecordPlayerSlot_Destroy = 0x4C9820;
constexpr u32 kTable_SceneRecord = 0xCE7950;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline bool function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { return call<bool>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return call<s32>(0x468050, self, {a1}); }
inline s32 SceneRecordHeader_Destruct(Word self) { return call<s32>(0x4C6520, self); }
inline void SoundRecordSet_Destruct(Word self) { call(0x4C9870, self); }
inline s32 EffectHandleVector_Resize(Word self, Word a1) { return callVia<s32>(k3_004CB160, 0x4CB160, self, {a1}); }
inline s32 Unknown_Dtor(Word self) { return callVia<s32>(k3_004CCB70, 0x4CCB70, self); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D1A50, self, {a1, a2, a3, a4, a5}); }
}
}
