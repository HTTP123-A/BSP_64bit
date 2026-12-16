// xscript422490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript422490e_types.h"

namespace game::xscript422490e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_InterlockedIncrement = 0xCE221C;   // import
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_ExplosionEfx = 0xCE44AC;   // "ExplosionEfx"
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
constexpr u32 kText_false = 0xCE4370;   // "false"
constexpr u32 kText_function = 0xCE4348;   // ""_function_"
constexpr u32 kText_nil = 0xCE4380;   // "nil"
constexpr u32 kText_other_type = 0xCE4338;   // ""_other_type:_"
constexpr u32 kText_ptr = 0xCE4360;   // ""_ptr_"
constexpr u32 kText_ptr_x = 0xCE4354;   // ""_ptr_x_""
constexpr u32 kText_true = 0xCE4378;   // "true"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_x = 0xCE4368;   // "_""
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return call<bool>(0xB66160, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline Object_7* LuaObject_ToUserdata(Word self) { return call<Object_7*>(0xB662D0, self); }
inline s32 Lua_ToPointerThunk(Word self) { return call<s32>(0xB662E0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline String* LuaObject_GetTypeName(Word self, Word a1) { return call<String*>(0xB68550, self, {a1}); }
inline s32 Node_GetInverseWorldMatrix(Word self) { return call<s32>(0xB6E0D0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, 0x41E7A0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x439820, self, edx_, {a1, a2}); }
inline s32 NativeString_ConstructFromFloat(Word self, Word a1) { return call<s32>(0x43BDF0, self, {a1}); }
inline bool PropertyMap_EraseByName(Word self, Word ebx_, Word a1) { return callWith<bool>(0x43D870, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 LuaTable_CopyIntoPropertyBag(Word self, Word edx_) { return callRegisters<s32>(0x43D8F0, self, edx_); }
inline s32* function_43F8E0(Word self, Word a1) { return call<s32*>(0x43F8E0, self, {a1}); }
inline s32 std_Uninit_fill_n_LuaObject(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x440600, self, edx_, {a1, a2, a3, a4}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline Ref<Object_23>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_23>*>(k3_008689C0, 0x8689C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline Ref<LuaObject>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<LuaObject>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 UnitTickableEntity_OnKilled(Word self) { return callVia<s32>(k3_00878990, 0x878990, self); }
inline s32 DamageableClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x87CA80, self, {a1}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3710, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3770, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddStringProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F38A0, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddBoolProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3940, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddSubBagProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3B60, self, {a1, a2}); }
inline PropertyMap* ScenePropertyBag_Construct(Word self, Word a1) { return callVia<PropertyMap*>(k3_008F41A0, 0x8F41A0, self, {a1}); }
}
}
