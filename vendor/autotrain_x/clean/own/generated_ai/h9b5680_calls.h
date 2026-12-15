#pragma once
#include "h9b5680_types.h"

namespace game::h9b5680 {
inline u32& g_F876B0 = global<u32>(0xF876B0);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_2* GameTuning_GetSingleton(Word self) { return call<Object_2*>(0x42E740, self); }
inline float Unit_LargestAaGunRange(Word self) { return callFloat(0x7B5BE0, self); }
}
}
