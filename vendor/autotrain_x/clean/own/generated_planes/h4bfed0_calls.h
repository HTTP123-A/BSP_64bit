#pragma once
#include "h4bfed0_types.h"

namespace game::h4bfed0 {
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(0xE188D8);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(0xE198C4);
namespace exe {
inline Unit* Unit_CastIfClassFlag0F(Word self) { return call<Unit*>(0x4BEAD0, self); }
inline Unit* function_78E470(Word self) { return call<Unit*>(0x78E470, self); }
inline bool function_798C30(Word self, Word a1) { return call<bool>(0x798C30, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return call<bool>(0x7B8AD0, self); }
}
}
