// xscript6eb6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6eb6b0e_types.h"

namespace game::xscript6eb6b0e {
constexpr u32 kText_PlaneStartPosY = game::exe::var::text::PlaneStartPosY;   // "PlaneStartPosY"
constexpr u32 kText_PlaneStartPosZ = game::exe::var::text::PlaneStartPosZ;   // "PlaneStartPosZ"
constexpr u32 kText_VertRotAngle = game::exe::var::text::VertRotAngle;   // "VertRotAngle"
namespace exe {
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaVariantVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006B87F0, game::exe::fn::script::BSP_LuaVariantVector_Reserve, self, {a1}); }
inline s32 GunClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_007327B0, game::exe::fn::weapons::BSP_GunClass_ReadLuaFields, self, {a1}); }
inline u8 lua_key_less(Word self, Word a1) { return callVia<u8>(k3_00884460, game::exe::fn::script::lua_key_less_00884460, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 lua_key_copy(Word self, Word a1) { return callVia<s32>(k3_00884EF0, game::exe::fn::script::lua_key_copy_00884ef0, self, {a1}); }
inline s32 variant_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00886DA0, game::exe::fn::other::variant_copy_construct_00886da0, self, {a1}); }
}
}
