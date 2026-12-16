#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h617470_types.h"

namespace game::h617470 {
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(0xE198C4);
inline s32& g_F88C30 = global<s32>(0xF88C30);
namespace exe {
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xABE6E0, self, {a1, a2, a3, a4}); }
inline PowerupSlotRecord* STL_Map_Subscript(Word self, Word a1) { return call<PowerupSlotRecord*>(0x617030, self, {a1}); }
inline float PowerupSlotRecord_GetCooldownFraction(Word self) { return callFloatVia(k3_008E4BB0, 0x8E4BB0, self); }
}
}
