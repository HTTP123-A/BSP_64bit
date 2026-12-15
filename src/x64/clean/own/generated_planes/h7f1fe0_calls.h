#pragma once
#include "h7f1fe0_types.h"

namespace game::h7f1fe0 {
constexpr u32 kTable_SessionMessage = 0xD086F4;   // table of functions
constexpr u32 kText_FireStance = 0xCFC850;   // "FireStance"
constexpr u32 kText_PlayerCommandsEnabled = 0xD08AF8;   // "PlayerCommandsEnabled"
constexpr u32 kText_ReloadEnabled = 0xD08B10;   // "ReloadEnabled"
namespace exe {
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline s32 CommandControllerStateMessage_Build(Word self, Word a1) { return call<s32>(0x721280, self, {a1}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return call<s32>(0x77F0E0, self); }
inline s32 PlaneSquadron_SetHomeAirBase(Word self, Word a1, Word a2) { return call<s32>(0x7F1C00, self, {a1, a2}); }
inline s32 PlaneSquadron_SelectAvoidZoneLayers(Word self, Word a1, Word a2) { return call<s32>(0x7F1D90, self, {a1, a2}); }
inline Object_7* PlaneSquadronCommandBlock_Construct(Word self, Word a1) { return call<Object_7*>(0x84D810, self, {a1}); }
inline Object_10* ScenePropertyBag_Find(Word self, Word a1) { return call<Object_10*>(0x8F2260, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return call<s32>(0x927A80, self); }
inline s32 Unit_BindLuaClass(Word self, Word a1, Word a2) { return call<s32>(0x9292B0, self, {a1, a2}); }
}
}
