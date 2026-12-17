#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "habdd80_types.h"

namespace game::habdd80 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
namespace exe {
inline Object_3* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_3*>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
