#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "plane_unit_instance_destruct_types.h"

namespace game::planes_plane_unit_instance_destruct {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
// values of our mod in the exe: the plane or ship it watches
inline u32& g_modOn = global<u32>(game::exe::var::ultra::ultra_123010C);
inline u32& g_modUnit = global<u32>(game::exe::var::ultra::ultra_1230108);
inline u32& g_modState = global<u32>(game::exe::var::ultra::ultra_1230100);
inline u8& g_modFlag = global<u8>(game::exe::var::ultra::ultra_1230120);
namespace exe {
inline s32 Mod_unitGone() { return call<s32>(game::exe::fn::mod::unitGone, 0); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return callVia<s32>(k3_00C34F70, game::exe::fn::ship::releaseBody, self, {a1}); }
inline s32 PlaneEffectSlot_Destruct(Word self) { return callVia<s32>(k3_007E2550, game::exe::fn::planes::BSP_PlaneEffectSlot_Destruct_007e2550, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free2(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 PlaneFxComponent_Destruct(Word self) { return callVia<s32>(k3_007EC490, game::exe::fn::planes::BSP_PlaneFxComponent_Destruct, self); }
inline s32 OwnedPtrHolder_Destruct(Word self) { return callVia<s32>(k3_007D7A10, game::exe::fn::other::BSP_OwnedPtrHolder_Destruct_00D06848, self); }
inline s32 destroyArray(Word first, Word bytes, Word count, Word destruct) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {first, bytes, count, destruct}); }
inline s32 STL_DestroyRange(Word first, Word last, Word a1, Word a2) { return callRegistersVia<s32>(k3_007CD430, game::exe::fn::other::STL_DestroyRange_007cd430, first, last, {a1, a2}); }
inline s32 LiveEffectReferences_Resize(Word self, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_LiveEffectReferences_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, 0}}, {a1}); }
inline s32 ProjectileShot_Destruct(Word self) { return callVia<s32>(k3_006E25A0, game::exe::fn::other::BSP_ProjectileShot_Destruct, self); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, game::exe::fn::unitGameObject::destruct, self); }
}
}
