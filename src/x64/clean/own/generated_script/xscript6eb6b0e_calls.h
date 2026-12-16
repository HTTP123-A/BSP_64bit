// xscript6eb6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6eb6b0e_types.h"

namespace game::xscript6eb6b0e {
constexpr u32 kText_PlaneStartPosY = 0xCFA9DC;   // "PlaneStartPosY"
constexpr u32 kText_PlaneStartPosZ = 0xCFA9EC;   // "PlaneStartPosZ"
constexpr u32 kText_VertRotAngle = 0xCFA9FC;   // "VertRotAngle"
namespace exe {
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 LuaVariantVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006B87F0, 0x6B87F0, self, {a1}); }
inline s32 GunClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x7327B0, self, {a1}); }
inline u8 lua_key_less(Word self, Word a1) { return callVia<u8>(k3_00884460, 0x884460, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 lua_key_copy(Word self, Word a1) { return callVia<s32>(k3_00884EF0, 0x884EF0, self, {a1}); }
inline s32 variant_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00886DA0, 0x886DA0, self, {a1}); }
}
}
