// xscript869d20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript869d20e_types.h"

namespace game::xscript869d20e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kText_ApplyAtBottomOnly = 0xD0D524;   // "ApplyAtBottomOnly"
constexpr u32 kText_ApplyAtTopOnly = 0xD0D500;   // "ApplyAtTopOnly"
constexpr u32 kText_Color = 0xCE93F8;   // "Color"
constexpr u32 kText_Color2 = 0xD0D72C;   // "Color2"
constexpr u32 kText_DiffuseColor = 0xD0D4CC;   // "DiffuseColor"
constexpr u32 kText_Distance = 0xCE6988;   // "Distance"
constexpr u32 kText_Duration = 0xCE7340;   // "Duration"
constexpr u32 kText_Effects_nil = 0xD0D4AC;   // "Effects=nil\n"
constexpr u32 kText_ElementTable = 0xD0D75C;   // "ElementTable"
constexpr u32 kText_FOREGROUNDSPRITE = 0xD0D6F0;   // "FOREGROUNDSPRITE"
constexpr u32 kText_FarPlaneClip = 0xD0D74C;   // "FarPlaneClip"
constexpr u32 kText_Gravity = 0xD0A488;   // "Gravity"
constexpr u32 kText_Lifetime = 0xD0D740;   // "Lifetime"
constexpr u32 kText_MaxLifeTime = 0xD0D558;   // "MaxLifeTime"
constexpr u32 kText_MaxSize = 0xD0D548;   // "MaxSize"
constexpr u32 kText_MinLifeTime = 0xD0D564;   // "MinLifeTime"
constexpr u32 kText_MinSize = 0xD0D550;   // "MinSize"
constexpr u32 kText_NoCameraMove = 0xD0D4F0;   // "NoCameraMove"
constexpr u32 kText_Radius = 0xCE5B54;   // "Radius"
constexpr u32 kText_Range = 0xCFA1A8;   // "Range"
constexpr u32 kText_Rotation = 0xD0D734;   // "Rotation"
constexpr u32 kText_SCREENSPACE = 0xD0D704;   // "SCREENSPACE"
constexpr u32 kText_Scale = 0xCE60AC;   // "Scale"
constexpr u32 kText_ScaleBlow = 0xD0D6E4;   // "ScaleBlow"
constexpr u32 kText_ScaleDamp = 0xD0D6CC;   // "ScaleDamp"
constexpr u32 kText_ScaleMul = 0xD0D6C0;   // "ScaleMul"
constexpr u32 kText_ScalePower = 0xD0D6B4;   // "ScalePower"
constexpr u32 kText_ScaleSpeed = 0xD0D6D8;   // "ScaleSpeed"
constexpr u32 kText_SpecularColor = 0xD0D4BC;   // "SpecularColor"
constexpr u32 kText_StartTopOffScreen = 0xD0D510;   // "StartTopOffScreen"
constexpr u32 kText_State = 0xCF8818;   // "State"
constexpr u32 kText_StickyPercent = 0xD0D538;   // "StickyPercent"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_TextureName = 0xCE8F24;   // "TextureName"
constexpr u32 kText_TextureName_d = 0xD0D71C;   // "TextureName%d"
constexpr u32 kText_WORLDSPACE = 0xD0D710;   // "WORLDSPACE"
constexpr u32 kText_WaterdropCount = 0xD0D4E0;   // "WaterdropCount"
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(0xE188A8);
inline Ref<Object_15>& g_F8D394 = global<Ref<Object_15>>(0xF8D394);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, 0xB66380, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline char* LuaObject_Assign(Word self, Word a1) { return call<char*>(0xB67690, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline char* LuaObject_GetVector4OrDefault(Word self, Word a1, Word a2) { return call<char*>(0xB67D40, self, {a1, a2}); }
inline char* LuaObject_ReadPackedBgra(Word self, Word a1) { return call<char*>(0xB67F10, self, {a1}); }
inline char* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<char*>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline char* TracerParameterCurve_AppendPoint(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BAC670, 0xBAC670, self, {a1, a2}); }
inline TracerParameterCurve* TracerParameterCurve_Construct(Word self) { return callVia<TracerParameterCurve*>(k3_00BACAA0, 0xBACAA0, self); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline char* NativeString_Resize(Word self, Word a1, Word a2) { return call<char*>(0x41DD40, self, {a1, a2}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return call<s32>(0x86A280, self, {a1}); }
inline s32 NativeDwordVector_ResizeZeroFill(Word self, Word a1) { return call<s32>(0x86AA10, self, {a1}); }
}
}
