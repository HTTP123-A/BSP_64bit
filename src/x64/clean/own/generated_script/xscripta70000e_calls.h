// xscripta70000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta70000e_types.h"

namespace game::xscripta70000e {
constexpr u32 kText_AlphaTexture = game::exe::var::text::AlphaTexture;   // "AlphaTexture"
constexpr u32 kText_Data = game::exe::var::text::Data;   // "Data"
constexpr u32 kText_Fonts = game::exe::var::text::Fonts_D5CAE0;   // "Fonts"
constexpr u32 kText_GFX = game::exe::var::text::GFX;   // "GFX"
constexpr u32 kText_alphatexturescale = game::exe::var::text::alphatexturescale;   // "alphatexturescale"
constexpr u32 kText_datafiles = game::exe::var::text::datafiles;   // "datafiles"
constexpr u32 kText_scale_ratio = game::exe::var::text::scale_ratio;   // "scale_ratio"
constexpr u32 kText_uppercase_only = game::exe::var::text::uppercase_only;   // "uppercase_only"
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
namespace exe {
inline Object_9* function_AC3490(Word a1, Word a2, Word a3) { return callVia<Object_9*>(k3_00AC3490, game::exe::fn::script::fn_AC3490, 0, {a1, a2, a3}); }
inline s32 function_AC37F0(Word self, Word a1) { return callVia<s32>(k3_00AC37F0, game::exe::fn::other::fn_AC37F0, self, {a1}); }
inline s32 function_AC4BD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_AC4BD0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Font_LoadGlyphDataAndTextures(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AD4C30, game::exe::fn::render::BSP_Font_LoadGlyphDataAndTextures, self, {a1, a2, a3, a4, a5}); }
inline s32 FontDescriptor_Construct_Provisional(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AD55C0, game::exe::fn::script::BSP_FontDescriptor_Construct_Provisional, self, {a1, a2, a3, a4}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaReference* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaReference*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
}
}
