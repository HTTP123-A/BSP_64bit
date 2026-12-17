// xscript9596f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9596f0e_types.h"

namespace game::xscript9596f0e {
constexpr u32 kText_Class = game::exe::var::text::Class_D1A95C;   // "Class_"
constexpr u32 kText_DiveBomber = game::exe::var::text::DiveBomber;   // "DiveBomber"
constexpr u32 kText_Fighter = game::exe::var::text::Fighter;   // "Fighter"
constexpr u32 kText_Kamikaze = game::exe::var::text::Kamikaze;   // "Kamikaze"
constexpr u32 kText_LargeReconPlane = game::exe::var::text::LargeReconPlane;   // "LargeReconPlane"
constexpr u32 kText_LevelBomber = game::exe::var::text::LevelBomber;   // "LevelBomber"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_ReconPlane = game::exe::var::text::ReconPlane;   // "ReconPlane"
constexpr u32 kText_SmallReconPlane = game::exe::var::text::SmallReconPlane;   // "SmallReconPlane"
constexpr u32 kText_TorpedoBomber = game::exe::var::text::TorpedoBomber;   // "TorpedoBomber"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText_enemy = game::exe::var::text::enemy_D1A954;   // "enemy_"
constexpr u32 kText_own = game::exe::var::text::own;   // "own_"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline LuaObject* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<LuaObject*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline LuaObject* NativeString_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 VehicleClassPartyRows_Resize(Word self, Word a1) { return callVia<s32>(k3_004359E0, game::exe::fn::other::BSP_VehicleClassPartyRows_Resize, self, {a1}); }
inline Object_10* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_10*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline LuaObject* NativeString_AppendInt(Word self, Word a1) { return callVia<LuaObject*>(k3_004CACA0, game::exe::fn::other::BSP_NativeString_AppendInt, self, {a1}); }
inline s32 function_7480A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007480A0, game::exe::fn::planes::fn_7480A0, self, edx_, {a1, a2}); }
inline s32 copy_14(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009588A0, game::exe::fn::other::copy_14_009588a0, 0, {a1, a2, a3}); }
inline s32 function_9596F0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009596F0, game::exe::fn::script::fn_9596F0, 0, {a1, a2, a3}); }
inline s32 uninitialized_fill_n_14(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0095A740, game::exe::fn::app::uninitialized_fill_n_14_0095a740, self, edx_, {a1, a2, a3, a4}); }
inline bool VehicleClass_IsEnemyOfLocalParty(Word self) { return callVia<bool>(k3_0095BAB0, game::exe::fn::other::BSP_VehicleClass_IsEnemyOfLocalParty, self); }
}
}
