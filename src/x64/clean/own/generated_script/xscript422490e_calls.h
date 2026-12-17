// xscript422490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript422490e_types.h"

namespace game::xscript422490e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_InterlockedIncrement = game::exe::var::imports::interlockedIncrement;   // import
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_ExplosionEfx = game::exe::var::text::ExplosionEfx;   // "ExplosionEfx"
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
constexpr u32 kText_false = game::exe::var::text::false_;   // "false"
constexpr u32 kText_function = game::exe::var::text::function;   // ""_function_"
constexpr u32 kText_nil = game::exe::var::text::nil;   // "nil"
constexpr u32 kText_other_type = game::exe::var::text::other_type;   // ""_other_type:_"
constexpr u32 kText_ptr = game::exe::var::text::ptr;   // ""_ptr_"
constexpr u32 kText_ptr_x = game::exe::var::text::ptr_x;   // ""_ptr_x_""
constexpr u32 kText_true = game::exe::var::text::true_;   // "true"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CE4368;   // "_""
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return callVia<bool>(k3_00B66160, game::exe::fn::render::BSP_LuaObject_IsLightUserdata, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline Object_7* LuaObject_ToUserdata(Word self) { return callVia<Object_7*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline s32 Lua_ToPointerThunk(Word self) { return callVia<s32>(k3_00B662E0, game::exe::fn::mission::asPointer, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline String* LuaObject_GetTypeName(Word self, Word a1) { return callVia<String*>(k3_00B68550, game::exe::fn::script::BSP_LuaObject_GetTypeName, self, {a1}); }
inline s32 Node_GetInverseWorldMatrix(Word self) { return callVia<s32>(k3_00B6E0D0, game::exe::fn::physics::matrixToPart, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, game::exe::fn::other::BSP_CountedRecord_Destruct, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00439820, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, self, edx_, {a1, a2}); }
inline s32 NativeString_ConstructFromFloat(Word self, Word a1) { return callVia<s32>(k3_0043BDF0, game::exe::fn::other::BSP_NativeString_ConstructFromFloat, self, {a1}); }
inline bool PropertyMap_EraseByName(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_PropertyMap_EraseByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 LuaTable_CopyIntoPropertyBag(Word self, Word edx_) { return callRegistersVia<s32>(k3_0043D8F0, game::exe::fn::luaTable::copyIntoPropertyBag, self, edx_); }
inline s32* function_43F8E0(Word self, Word a1) { return callVia<s32*>(k3_0043F8E0, game::exe::fn::script::fn_43F8E0, self, {a1}); }
inline s32 std_Uninit_fill_n_LuaObject(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00440600, game::exe::fn::script::std_Uninit_fill_n_LuaObject_00440600, self, edx_, {a1, a2, a3, a4}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline Ref<Object_23>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_23>*>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
inline Ref<LuaObject>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<LuaObject>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 UnitTickableEntity_OnKilled(Word self) { return callVia<s32>(k3_00878990, game::exe::fn::units::tickableDestroyed, self); }
inline s32 DamageableClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_0087CA80, game::exe::fn::script::BSP_DamageableClass_ReadLuaFields, self, {a1}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3710, game::exe::fn::bag::addInt, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3770, game::exe::fn::bag::addFloat, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddStringProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F38A0, game::exe::fn::other::BSP_ScenePropertyBag_AddStringProperty, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddBoolProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3940, game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddSubBagProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3B60, game::exe::fn::other::BSP_ScenePropertyBag_AddSubBagProperty, self, {a1, a2}); }
inline PropertyMap* ScenePropertyBag_Construct(Word self, Word a1) { return callVia<PropertyMap*>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
}
}
