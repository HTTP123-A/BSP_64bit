// xsceneae84e0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae84e0f_types.h"

namespace game::xsceneae84e0f {
constexpr u32 kText_Effects_foliage_FoliageTypes_lua = game::exe::var::text::Effects_foliage_FoliageTypes_lua;   // "Effects\foliage\FoliageTypes.lua "
constexpr u32 kText_Foliage = game::exe::var::text::Foliage_D5D5CC;   // "Foliage '"
constexpr u32 kText_Foliages = game::exe::var::text::Foliages;   // "Foliages"
constexpr u32 kText_height = game::exe::var::text::height;   // "height"
constexpr u32 kText_model = game::exe::var::text::model;   // "model"
constexpr u32 kText_modeltype = game::exe::var::text::modeltype;   // "modeltype"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_percent = game::exe::var::text::percent;   // "percent"
constexpr u32 kText_scale = game::exe::var::text::scale;   // "scale"
constexpr u32 kText_se_modell_se_uptexture_nincs_megadva = game::exe::var::text::se_modell_se_uptexture_nincs_megadva;   // "' se modell, se uptexture nincs megadva!"
constexpr u32 kText_sidetexture = game::exe::var::text::sidetexture;   // "sidetexture"
constexpr u32 kText_topheight = game::exe::var::text::topheight;   // "topheight"
constexpr u32 kText_uptexture = game::exe::var::text::uptexture;   // "uptexture"
namespace exe {
inline s32 FoliageTypeRecord_Destroy(Word self) { return callVia<s32>(k3_00AD77E0, game::exe::fn::ocean::BSP_FoliageTypeRecord_Destroy, self); }
inline s32 FoliageTypeRecord_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_00AE6590, game::exe::fn::ocean::BSP_FoliageTypeRecord_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_AE6FB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AE6FB0, game::exe::fn::scene::fn_AE6FB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_AE7910(Word self, Word a1) { return callVia<s32>(k3_00AE7910, game::exe::fn::other::fn_AE7910, self, {a1}); }
inline s32 function_AE7EB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AE7EB0, game::exe::fn::scene::fn_AE7EB0, self, {a1, a2, a3, a4, a5}); }
inline LuaObject* function_AE8430(Word self, Word a1) { return callVia<LuaObject*>(k3_00AE8430, game::exe::fn::other::fn_AE8430, self, {a1}); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return callVia<LuaObject*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline LuaObject* LuaObject_GetString(Word self) { return callVia<LuaObject*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline LuaObject* free(Word a1) { return call<LuaObject*>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AppendInt(Word self, Word a1) { return callVia<s32>(k3_004CACA0, game::exe::fn::other::BSP_NativeString_AppendInt, self, {a1}); }
}
}
