// xscript6eb6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript6eb6b0e_types.h"

namespace game::xscript6eb6b0e {
constexpr u32 kText_PlaneStartPosY = 0xCFA9DC;   // "PlaneStartPosY"
constexpr u32 kText_PlaneStartPosZ = 0xCFA9EC;   // "PlaneStartPosZ"
constexpr u32 kText_VertRotAngle = 0xCFA9FC;   // "VertRotAngle"
namespace exe {
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloat(0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 LuaVariantVector_Reserve(Word self, Word a1) { return call<s32>(0x6B87F0, self, {a1}); }
inline s32 GunClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x7327B0, self, {a1}); }
inline u8 lua_key_less(Word self, Word a1) { return call<u8>(0x884460, self, {a1}); }
inline s32 variant_destruct(Word self) { return call<s32>(0x884AF0, self); }
inline s32 lua_key_copy(Word self, Word a1) { return call<s32>(0x884EF0, self, {a1}); }
inline s32 variant_copy_construct(Word self, Word a1) { return call<s32>(0x886DA0, self, {a1}); }
}
}
