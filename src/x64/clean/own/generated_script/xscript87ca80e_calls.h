// xscript87ca80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript87ca80e_types.h"

namespace game::xscript87ca80e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_DamageableSection = game::exe::var::rdata::rdata_D0DF04;   // table of functions
constexpr u32 kText_Armour = game::exe::var::text::Armour;   // "Armour"
constexpr u32 kText_BigFire = game::exe::var::text::BigFire;   // "BigFire"
constexpr u32 kText_Comment = game::exe::var::text::Comment;   // "Comment"
constexpr u32 kText_Damage = game::exe::var::text::Damage;   // "Damage"
constexpr u32 kText_Emberkek = game::exe::var::text::Emberkek;   // "Emberkek"
constexpr u32 kText_ExplosionType = game::exe::var::text::ExplosionType;   // "ExplosionType"
constexpr u32 kText_FailureChance = game::exe::var::text::FailureChance;   // "FailureChance"
constexpr u32 kText_FailureDamageThreshold = game::exe::var::text::FailureDamageThreshold;   // "FailureDamageThreshold"
constexpr u32 kText_FakeExplosionEffects = game::exe::var::text::FakeExplosionEffects;   // "FakeExplosionEffects"
constexpr u32 kText_FireEfx = game::exe::var::text::FireEfx;   // "FireEfx"
constexpr u32 kText_HP = game::exe::var::text::HP;   // "HP"
constexpr u32 kText_Index = game::exe::var::text::Index;   // "Index"
constexpr u32 kText_Mesh = game::exe::var::scene::textMesh;   // "Mesh"
constexpr u32 kText_MshCategory = game::exe::var::text::MshCategory;   // "MshCategory"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Sections = game::exe::var::text::Sections;   // "Sections"
constexpr u32 kText_Unique = game::exe::var::text::Unique;   // "Unique"
constexpr u32 kText_d = game::exe::var::rdata::rdata_CE3A34;   // "%d"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_IsTable(Word self) { return callVia<u8>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline String* LuaObject_GetInteger(Word self) { return callVia<String*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline String* LuaObject_GetString(Word self) { return callVia<String*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline String* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<String*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline String* LuaObject_Assign(Word self, Word a1) { return callVia<String*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline String* LuaObject_Destruct(Word self, Word eax_) { return callWith<String*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<String*>(game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Duplicate(Word self) { return callVia<String*>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline s32 MeshCategory_FromName(Word self) { return callVia<s32>(k3_007149D0, game::exe::fn::models::BSP_MeshCategory_FromName, self); }
inline Ref<Object_9>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_9>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline Ref<Object_9>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_9>*>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
inline Object_13* STL_DamageableCrewTree_Subscript(Word self, Word a1) { return callVia<Object_13*>(k3_0087B750, game::exe::fn::script::STL_DamageableCrewTree_Subscript_0087B750, self, {a1}); }
inline s32 DamageableSectionVector_Append(Word self, Word a1) { return callVia<s32>(k3_0087C870, game::exe::fn::other::BSP_DamageableSectionVector_Append, self, {a1}); }
inline s32 resize_native_damageable_fake_effect_vector(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0087C920, game::exe::fn::other::resize_native_damageable_fake_effect_vector_0087, self, {a1, a2, a3, a4, a5}); }
}
}
