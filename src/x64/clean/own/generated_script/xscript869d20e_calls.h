// xscript869d20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript869d20e_types.h"

namespace game::xscript869d20e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kText_ApplyAtBottomOnly = game::exe::var::text::ApplyAtBottomOnly;   // "ApplyAtBottomOnly"
constexpr u32 kText_ApplyAtTopOnly = game::exe::var::text::ApplyAtTopOnly;   // "ApplyAtTopOnly"
constexpr u32 kText_Color = game::exe::var::text::Color;   // "Color"
constexpr u32 kText_Color2 = game::exe::var::text::Color2;   // "Color2"
constexpr u32 kText_DiffuseColor = game::exe::var::text::DiffuseColor;   // "DiffuseColor"
constexpr u32 kText_Distance = game::exe::var::text::Distance;   // "Distance"
constexpr u32 kText_Duration = game::exe::var::text::Duration;   // "Duration"
constexpr u32 kText_Effects_nil = game::exe::var::rdata::rdata_D0D4AC;   // "Effects=nil\n"
constexpr u32 kText_ElementTable = game::exe::var::text::ElementTable;   // "ElementTable"
constexpr u32 kText_FOREGROUNDSPRITE = game::exe::var::text::FOREGROUNDSPRITE;   // "FOREGROUNDSPRITE"
constexpr u32 kText_FarPlaneClip = game::exe::var::text::FarPlaneClip;   // "FarPlaneClip"
constexpr u32 kText_Gravity = game::exe::var::text::Gravity;   // "Gravity"
constexpr u32 kText_Lifetime = game::exe::var::text::Lifetime;   // "Lifetime"
constexpr u32 kText_MaxLifeTime = game::exe::var::text::MaxLifeTime;   // "MaxLifeTime"
constexpr u32 kText_MaxSize = game::exe::var::text::MaxSize;   // "MaxSize"
constexpr u32 kText_MinLifeTime = game::exe::var::text::MinLifeTime;   // "MinLifeTime"
constexpr u32 kText_MinSize = game::exe::var::text::MinSize;   // "MinSize"
constexpr u32 kText_NoCameraMove = game::exe::var::text::NoCameraMove;   // "NoCameraMove"
constexpr u32 kText_Radius = game::exe::var::text::Radius;   // "Radius"
constexpr u32 kText_Range = game::exe::var::text::Range;   // "Range"
constexpr u32 kText_Rotation = game::exe::var::text::Rotation;   // "Rotation"
constexpr u32 kText_SCREENSPACE = game::exe::var::text::SCREENSPACE;   // "SCREENSPACE"
constexpr u32 kText_Scale = game::exe::var::text::Scale;   // "Scale"
constexpr u32 kText_ScaleBlow = game::exe::var::text::ScaleBlow;   // "ScaleBlow"
constexpr u32 kText_ScaleDamp = game::exe::var::text::ScaleDamp;   // "ScaleDamp"
constexpr u32 kText_ScaleMul = game::exe::var::text::ScaleMul;   // "ScaleMul"
constexpr u32 kText_ScalePower = game::exe::var::text::ScalePower;   // "ScalePower"
constexpr u32 kText_ScaleSpeed = game::exe::var::text::ScaleSpeed;   // "ScaleSpeed"
constexpr u32 kText_SpecularColor = game::exe::var::text::SpecularColor;   // "SpecularColor"
constexpr u32 kText_StartTopOffScreen = game::exe::var::text::StartTopOffScreen;   // "StartTopOffScreen"
constexpr u32 kText_State = game::exe::var::planes::nameState;   // "State"
constexpr u32 kText_StickyPercent = game::exe::var::text::StickyPercent;   // "StickyPercent"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_TextureName = game::exe::var::text::TextureName;   // "TextureName"
constexpr u32 kText_TextureName_d = game::exe::var::text::TextureName_d;   // "TextureName%d"
constexpr u32 kText_WORLDSPACE = game::exe::var::text::WORLDSPACE;   // "WORLDSPACE"
constexpr u32 kText_WaterdropCount = game::exe::var::text::WaterdropCount;   // "WaterdropCount"
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(game::exe::var::theGame);
inline Ref<Object_15>& g_F8D394 = global<Ref<Object_15>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline char* LuaObject_Assign(Word self, Word a1) { return callVia<char*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* LuaObject_GetVector4OrDefault(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67D40, game::exe::fn::script::BSP_LuaObject_GetVector4OrDefault, self, {a1, a2}); }
inline char* LuaObject_ReadPackedBgra(Word self, Word a1) { return callVia<char*>(k3_00B67F10, game::exe::fn::script::BSP_LuaObject_ReadPackedBgra, self, {a1}); }
inline char* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<char*>(game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline char* TracerParameterCurve_AppendPoint(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BAC670, game::exe::fn::effects::BSP_TracerParameterCurve_AppendPoint, self, {a1, a2}); }
inline TracerParameterCurve* TracerParameterCurve_Construct(Word self) { return callVia<TracerParameterCurve*>(k3_00BACAA0, game::exe::fn::effects::BSP_TracerParameterCurve_Construct, self); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline char* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<char*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, self, {a1}); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A280, game::exe::fn::other::BSP_NativeDwordVector_Reserve_0086A280, self, {a1}); }
inline s32 NativeDwordVector_ResizeZeroFill(Word self, Word a1) { return callVia<s32>(k3_0086AA10, game::exe::fn::other::BSP_NativeDwordVector_ResizeZeroFill_0086AA10, self, {a1}); }
}
}
