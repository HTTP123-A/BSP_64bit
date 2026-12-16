// xsceneae84e0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae84e0f_types.h"

namespace game::xsceneae84e0f {
constexpr u32 kText_Effects_foliage_FoliageTypes_lua = 0xD5D634;   // "Effects\foliage\FoliageTypes.lua "
constexpr u32 kText_Foliage = 0xD5D5CC;   // "Foliage '"
constexpr u32 kText_Foliages = 0xD5D628;   // "Foliages"
constexpr u32 kText_height = 0xD5D5E4;   // "height"
constexpr u32 kText_model = 0xD5D620;   // "model"
constexpr u32 kText_modeltype = 0xD5D614;   // "modeltype"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_percent = 0xD5D60C;   // "percent"
constexpr u32 kText_scale = 0xD5D5EC;   // "scale"
constexpr u32 kText_se_modell_se_uptexture_nincs_megadva = 0xD5D5A0;   // "' se modell, se uptexture nincs megadva!"
constexpr u32 kText_sidetexture = 0xD5D5F4;   // "sidetexture"
constexpr u32 kText_topheight = 0xD5D5D8;   // "topheight"
constexpr u32 kText_uptexture = 0xD5D600;   // "uptexture"
namespace exe {
inline s32 FoliageTypeRecord_Destroy(Word self) { return call<s32>(0xAD77E0, self); }
inline s32 FoliageTypeRecord_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_00AE6590, 0xAE6590, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_AE6FB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AE6FB0, 0xAE6FB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_AE7910(Word self, Word a1) { return call<s32>(0xAE7910, self, {a1}); }
inline s32 function_AE7EB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AE7EB0, 0xAE7EB0, self, {a1, a2, a3, a4, a5}); }
inline LuaObject* function_AE8430(Word self, Word a1) { return call<LuaObject*>(0xAE8430, self, {a1}); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return call<LuaObject*>(0xB66290, self); }
inline LuaObject* LuaObject_GetString(Word self) { return call<LuaObject*>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline LuaObject* free(Word a1) { return call<LuaObject*>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AppendInt(Word self, Word a1) { return callVia<s32>(k3_004CACA0, 0x4CACA0, self, {a1}); }
}
}
