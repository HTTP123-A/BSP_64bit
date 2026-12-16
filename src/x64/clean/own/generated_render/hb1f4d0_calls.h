#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb1f4d0_types.h"

namespace game::hb1f4d0 {

namespace exe {
inline s32 RenderCommandPointers_Reserve(Word self, Word a1) { return call<s32>(0xB1C6C0, self, {a1}); }
inline s32 InstanceGroups_UploadAndQueue(Word self) { return call<s32>(0xB1E990, self); }
inline InstanceGroups* RenderCommand_Construct(Word self, Word a1, Word a2, Word a3) { return call<InstanceGroups*>(0xB1F170, self, {a1, a2, a3}); }
inline s32 Scene_TraverseVisibleNodes(Word self, Word a1) { return call<s32>(0xB72190, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
