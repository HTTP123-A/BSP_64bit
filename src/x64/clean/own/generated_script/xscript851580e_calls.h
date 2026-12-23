// xscript851580e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript851580e_types.h"

namespace game::xscript851580e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kText_AirReloadTime = game::exe::var::text::AirReloadTime;   // "AirReloadTime"
constexpr u32 kText_AirRunOutTime = game::exe::var::text::AirRunOutTime;   // "AirRunOutTime"
constexpr u32 kText_Armor = game::exe::var::text::Armor;   // "Armor"
constexpr u32 kText_DownSpeed = game::exe::var::text::DownSpeed;   // "DownSpeed"
constexpr u32 kText_ExplosionEfx = game::exe::var::text::ExplosionEfx;   // "ExplosionEfx"
constexpr u32 kText_FakeExplosionGroup = game::exe::var::text::FakeExplosionGroup;   // "FakeExplosionGroup"
constexpr u32 kText_HPBlack = game::exe::var::text::HPBlack;   // "HPBlack"
constexpr u32 kText_Height = game::exe::var::text::Height;   // "Height"
constexpr u32 kText_Mesh = game::exe::var::scene::textMesh;   // "Mesh"
constexpr u32 kText_ObjectExplosion = game::exe::var::text::ObjectExplosion;   // "ObjectExplosion"
constexpr u32 kText_PeriscopeDepth = game::exe::var::text::PeriscopeDepth;   // "PeriscopeDepth"
constexpr u32 kText_PeriscopeMoveRange = game::exe::var::text::PeriscopeMoveRange;   // "PeriscopeMoveRange"
constexpr u32 kText_PeriscopeWave = game::exe::var::text::PeriscopeWave;   // "PeriscopeWave"
constexpr u32 kText_SwimDepth1 = game::exe::var::text::SwimDepth1;   // "SwimDepth1"
constexpr u32 kText_SwimDepth2 = game::exe::var::text::SwimDepth2;   // "SwimDepth2"
constexpr u32 kText_SwimDepth3 = game::exe::var::text::SwimDepth3;   // "SwimDepth3"
constexpr u32 kText_UpDownAccel = game::exe::var::text::UpDownAccel;   // "UpDownAccel"
constexpr u32 kText_UpDownRotation = game::exe::var::text::UpDownRotation;   // "UpDownRotation"
constexpr u32 kText_UpDownStopTime = game::exe::var::text::UpDownStopTime;   // "UpDownStopTime"
constexpr u32 kText_UpSpeed = game::exe::var::text::UpSpeed;   // "UpSpeed"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004425C0, game::exe::fn::script::BSP_LuaReader_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_10* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_10*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
inline Ref<Object_7>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_7>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 GameplayEffect_FindIdByName(Word self, Word edi_) { return callWith<s32>(game::exe::fn::other::BSP_GameplayEffect_FindIdByName, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
}
}
