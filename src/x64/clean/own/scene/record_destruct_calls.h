#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "record_destruct_types.h"

namespace game::scene_record_destruct {
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline bool function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { return call<bool>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00468050, game::exe::fn::other::BSP_PodPointerArray_Resize, self, {a1}); }
inline s32 SceneRecordHeader_Destruct(Word self) { return callVia<s32>(k3_004C6520, game::exe::fn::other::BSP_SceneRecordHeader_Destruct, self); }
inline void SoundRecordSet_Destruct(Word self) { callVia<u32>(k3_004C9870, game::exe::fn::sound::BSP_SoundRecordSet_Destruct, self); }
inline s32 EffectHandleVector_Resize(Word self, Word a1) { return callVia<s32>(k3_004CB160, game::exe::fn::other::BSP_EffectHandleVector_Resize, self, {a1}); }
inline s32 Unknown_Dtor(Word self) { return callVia<s32>(k3_004CCB70, game::exe::fn::other::Unknown_Dtor_004ccb70, self); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D1A50, game::exe::fn::rawStringTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
}
}
