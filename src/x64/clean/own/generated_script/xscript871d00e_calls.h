// xscript871d00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript871d00e_types.h"

namespace game::xscript871d00e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Particle = 0xD0DAD8;   // "Particle"
constexpr u32 kText_UnderWater = 0xD0DB58;   // "UnderWater"
namespace exe {
inline s32 ParticleResource_SetUnderWater(Word self, Word a1) { return callVia<s32>(k3_00AF3E10, 0xAF3E10, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline Ref<ParticleResource>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<ParticleResource>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline s32 ParticleComponentResourcePointers_Reserve(Word self, Word a1) { return call<s32>(0x86A4D0, self, {a1}); }
inline ParticleResource* ParticleResourceCache_Acquire(Word self, Word a1, Word a2, Word a3, Word a4) { return call<ParticleResource*>(0x870DD0, self, {a1, a2, a3, a4}); }
inline s32 ParticleResourceCache_GetSingleton(Word self) { return callVia<s32>(k3_00871BD0, 0x871BD0, self); }
inline DamageableClass* allocate_native_damageable_fake_effect_rows(Word self) { return call<DamageableClass*>(0x8769B0, self); }
inline s32 fill_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00878C40, 0x878C40, 0, {a1, a2, a3}); }
inline s32 copy_backward_native_damageable_fake_effect_rows(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00879870, 0x879870, 0, {a1, a2, a3}); }
inline DamageableClass* uninitialized_copy_native_damageable_fake_effect_rows_8799F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<DamageableClass*>(k3_008799F0, 0x8799F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_xlen_throw() { return call<s32>(0x87A510, 0); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, 0x87AB30, self, edx_, {a1, a2}); }
inline DamageableClass* uninitialized_fill_native_damageable_fake_effect_rows(Word self, Word a1, Word a2, Word a3) { return callVia<DamageableClass*>(k3_0087B5D0, 0x87B5D0, self, {a1, a2, a3}); }
inline s32 STL_DamageableFakeEffectVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x87B8F0, self, {a1, a2, a3, a4, a5}); }
inline DamageableClass* uninitialized_copy_native_damageable_fake_effect_rows(Word self, Word a1, Word a2, Word a3) { return call<DamageableClass*>(0x87BC50, self, {a1, a2, a3}); }
inline s32 insert_native_damageable_fake_effect_vector(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0087C380, 0x87C380, self, {a1, a2, a3, a4}); }
}
}
