#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "habdd80_types.h"

namespace game::habdd80 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline Object_3* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<Object_3*>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
}
}
