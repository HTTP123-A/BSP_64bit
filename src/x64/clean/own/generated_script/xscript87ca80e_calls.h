// xscript87ca80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript87ca80e_types.h"

namespace game::xscript87ca80e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_DamageableSection = 0xD0DF04;   // table of functions
constexpr u32 kText_Armour = 0xD0E1B8;   // "Armour"
constexpr u32 kText_BigFire = 0xD0E188;   // "BigFire"
constexpr u32 kText_Comment = 0xCE4E54;   // "Comment"
constexpr u32 kText_Damage = 0xCE66C8;   // "Damage"
constexpr u32 kText_Emberkek = 0xD0E164;   // "Emberkek"
constexpr u32 kText_ExplosionType = 0xD0E1A8;   // "ExplosionType"
constexpr u32 kText_FailureChance = 0xD0AC88;   // "FailureChance"
constexpr u32 kText_FailureDamageThreshold = 0xD0AC70;   // "FailureDamageThreshold"
constexpr u32 kText_FakeExplosionEffects = 0xD0E170;   // "FakeExplosionEffects"
constexpr u32 kText_FireEfx = 0xCFE79C;   // "FireEfx"
constexpr u32 kText_HP = 0xCE6750;   // "HP"
constexpr u32 kText_Index = 0xCE55B4;   // "Index"
constexpr u32 kText_Mesh = 0xCE5FD0;   // "Mesh"
constexpr u32 kText_MshCategory = 0xD0E190;   // "MshCategory"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_Sections = 0xD0E19C;   // "Sections"
constexpr u32 kText_Unique = 0xD0E1C0;   // "Unique"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline u8 LuaObject_IsTable(Word self) { return call<u8>(0xB661B0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline String* LuaObject_GetInteger(Word self) { return call<String*>(0xB66290, self); }
inline String* LuaObject_GetString(Word self) { return call<String*>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline String* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<String*>(k3_00B66380, 0xB66380, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline String* LuaObject_Assign(Word self, Word a1) { return call<String*>(0xB67690, self, {a1}); }
inline String* LuaObject_Destruct(Word self, Word eax_) { return callWith<String*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<String*>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Duplicate(Word self) { return callVia<String*>(k3_00438E40, 0x438E40, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, 0x4B1400, self); }
inline s32 MeshCategory_FromName(Word self) { return call<s32>(0x7149D0, self); }
inline Ref<Object_9>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_9>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline Ref<Object_9>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_9>*>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
inline Object_13* STL_DamageableCrewTree_Subscript(Word self, Word a1) { return call<Object_13*>(0x87B750, self, {a1}); }
inline s32 DamageableSectionVector_Append(Word self, Word a1) { return call<s32>(0x87C870, self, {a1}); }
inline s32 resize_native_damageable_fake_effect_vector(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0087C920, 0x87C920, self, {a1, a2, a3, a4, a5}); }
}
}
