// xscripta70000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta70000e_types.h"

namespace game::xscripta70000e {
constexpr u32 kText_AlphaTexture = 0xD5CA88;   // "AlphaTexture"
constexpr u32 kText_Data = 0xD5CA9C;   // "Data"
constexpr u32 kText_Fonts = 0xD5CAE0;   // "Fonts"
constexpr u32 kText_GFX = 0xD5CA98;   // "GFX"
constexpr u32 kText_alphatexturescale = 0xD5CAC0;   // "alphatexturescale"
constexpr u32 kText_datafiles = 0xD5CAA4;   // "datafiles"
constexpr u32 kText_scale_ratio = 0xD5CAD4;   // "scale_ratio"
constexpr u32 kText_uppercase_only = 0xD5CAB0;   // "uppercase_only"
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
namespace exe {
inline Object_9* function_AC3490(Word a1, Word a2, Word a3) { return call<Object_9*>(0xAC3490, 0, {a1, a2, a3}); }
inline s32 function_AC37F0(Word self, Word a1) { return call<s32>(0xAC37F0, self, {a1}); }
inline s32 function_AC4BD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xAC4BD0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Font_LoadGlyphDataAndTextures(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xAD4C30, self, {a1, a2, a3, a4, a5}); }
inline s32 FontDescriptor_Construct_Provisional(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AD55C0, 0xAD55C0, self, {a1, a2, a3, a4}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaReference* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaReference*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
}
}
