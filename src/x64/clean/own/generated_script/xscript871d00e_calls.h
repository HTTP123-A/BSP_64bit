// xscript871d00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript871d00e_types.h"

namespace game::xscript871d00e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Particle = game::exe::var::text::Particle;   // "Particle"
constexpr u32 kText_UnderWater = game::exe::var::text::UnderWater;   // "UnderWater"
namespace exe {
inline s32 ParticleResource_SetUnderWater(Word self, Word a1) { return callVia<s32>(k3_00AF3E10, game::exe::fn::files::ParticleResource_SetUnderWater_00AF3E10, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline Ref<ParticleResource>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<ParticleResource>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, self, {a1}); }
inline s32 ParticleComponentResourcePointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A4D0, game::exe::fn::files::BSP_ParticleComponentResourcePointers_Reserve, self, {a1}); }
inline ParticleResource* ParticleResourceCache_Acquire(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<ParticleResource*>(k3_00870DD0, game::exe::fn::files::BSP_ParticleResourceCache_Acquire, self, {a1, a2, a3, a4}); }
inline s32 ParticleResourceCache_GetSingleton(Word self) { return callVia<s32>(k3_00871BD0, game::exe::fn::effects::particleFiles, self); }
inline DamageableClass* allocate_native_damageable_fake_effect_rows(Word self) { return callVia<DamageableClass*>(k3_008769B0, game::exe::fn::other::allocate_native_damageable_fake_effect_rows_0087, self); }
inline s32 fill_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00878C40, game::exe::fn::other::fill_native_damageable_fake_effect_rows_00878c40, 0, {a1, a2, a3}); }
inline s32 copy_backward_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00879870, game::exe::fn::other::copy_backward_native_damageable_fake_effect_rows_879870, 0, {a1, a2, a3}); }
inline DamageableClass* uninitialized_copy_native_damageable_fake_effect_rows_8799F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<DamageableClass*>(k3_008799F0, game::exe::fn::app::uninitialized_copy_native_damageable_fake_effect, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_0087A510, game::exe::fn::other::STL_xlen_throw_0087a510, 0); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, game::exe::fn::other::BSP_DamageableClass_ReleaseOwnerRows, self, edx_, {a1, a2}); }
inline DamageableClass* uninitialized_fill_native_damageable_fake_effect_rows(Word self, Word a1, Word a2, Word a3) { return callVia<DamageableClass*>(k3_0087B5D0, game::exe::fn::app::uninitialized_fill_native_damageable_fake_effect_87B5D0, self, {a1, a2, a3}); }
inline s32 STL_DamageableFakeEffectVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0087B8F0, game::exe::fn::other::STL_DamageableFakeEffectVector_Erase_0087B8F0, self, {a1, a2, a3, a4, a5}); }
inline DamageableClass* uninitialized_copy_native_damageable_fake_effect_rows(Word self, Word a1, Word a2, Word a3) { return callVia<DamageableClass*>(k3_0087BC50, game::exe::fn::app::uninitialized_copy_native_damageable_fake_effect_87BC50, self, {a1, a2, a3}); }
inline s32 insert_native_damageable_fake_effect_vector(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0087C380, game::exe::fn::other::insert_native_damageable_fake_effect_vector_0087, self, {a1, a2, a3, a4}); }
}
}
