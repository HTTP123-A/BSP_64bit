#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7d03a0_types.h"

namespace game::h7d03a0 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
// values of our mod in the exe: the plane or ship it watches
inline u32& g_modOn = global<u32>(0x123010C);
inline u32& g_modUnit = global<u32>(0x1230108);
inline u32& g_modState = global<u32>(0x1230100);
inline u8& g_modFlag = global<u8>(0x1230120);
namespace exe {
inline s32 Mod_unitGone() { return call<s32>(0x12527F3, 0); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return call<s32>(0xC34F70, self, {a1}); }
inline s32 PlaneEffectSlot_Destruct(Word self) { return callVia<s32>(k3_007E2550, 0x7E2550, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free2(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 PlaneFxComponent_Destruct(Word self) { return callVia<s32>(k3_007EC490, 0x7EC490, self); }
inline s32 OwnedPtrHolder_Destruct(Word self) { return callVia<s32>(k3_007D7A10, 0x7D7A10, self); }
inline s32 destroyArray(Word first, Word bytes, Word count, Word destruct) { return call<s32>(0xBF7C6E, 0, {first, bytes, count, destruct}); }
inline s32 STL_DestroyRange(Word first, Word last, Word a1, Word a2) { return callRegisters<s32>(0x7CD430, first, last, {a1, a2}); }
inline s32 LiveEffectReferences_Resize(Word self, Word a1) { return callWith<s32>(0x4C9550, {{&Cpu::ecx, self}, {&Cpu::ebx, 0}}, {a1}); }
inline s32 ProjectileShot_Destruct(Word self) { return call<s32>(0x6E25A0, self); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, 0x959940, self); }
}
}
