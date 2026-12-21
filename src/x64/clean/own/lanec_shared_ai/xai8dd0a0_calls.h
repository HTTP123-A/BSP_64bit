#pragma once
#include "../lanec_shared_layouts/xlayout8dd0a0_calls.h"

namespace game::xlayout8dd0a0::exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline bool VehicleClass_IsTorpedoProofSmallCraft(Word self) { return callVia<bool>(k3_00828EC0, game::exe::fn::vehicleClass::isTorpedoProofSmallCraft, self); }
inline bool Gun_TargetInFireWindow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0085A9A0, game::exe::fn::weapons::BSP_Gun_TargetInFireWindow, self, {a1, a2, a3, a4}); }
}
