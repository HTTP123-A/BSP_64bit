// xscript95e5b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript95e5b0e_types.h"

namespace game::xscript95e5b0e {
constexpr u32 kText_DummyObjectID = 0xCFC840;   // "DummyObjectID"
constexpr u32 kText_LaunchClassID = 0xCE9270;   // "LaunchClassID"
constexpr u32 kText_LaunchEquipment = 0xD1A98C;   // "LaunchEquipment"
constexpr u32 kText_botLevelHandler = 0xD1A91C;   // "_botLevelHandler"
constexpr u32 kText_enablePlayerSteer = 0xD1A8D8;   // "enablePlayerSteer"
constexpr u32 kText_exitTimer = 0xD1A90C;   // "exitTimer"
constexpr u32 kText_fireState = 0xD1A8CC;   // "fireState"
constexpr u32 kText_lastFireTime = 0xD1A8FC;   // "lastFireTime"
constexpr u32 kText_lastSmokeTime = 0xD1A8EC;   // "lastSmokeTime"
constexpr u32 kText_torpedoDeviation = 0xD1A8B8;   // "torpedoDeviation"
constexpr u32 kText_vehicle = 0xD1A930;   // "_vehicle"
constexpr u32 kText_weaponDirector = 0xD1A8A8;   // "weaponDirector"
inline u8& g_F87152 = global<u8>(0xF87152);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 SkillLevel_Read(Word self, Word a1) { return callVia<s32>(k3_006E6360, 0x6E6360, self, {a1}); }
inline Object_8* UnitGunneryAi_Construct(Word self) { return callVia<Object_8*>(k3_00864580, 0x864580, self); }
inline s32 UnitTickableEntity_SEntityInitSlotA4(Word self) { return call<s32>(0x87BF80, self); }
inline Object_9* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_9*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 unit_gather_gun_ranges(Word self) { return callVia<s32>(k3_00953B80, 0x953B80, self); }
inline s32 Unit_RebuildWeaponCategoryIndex(Word self) { return callVia<s32>(k3_00956C20, 0x956C20, self); }
inline s32 Unit_AttachFlagNode(Word self) { return call<s32>(0x95DE00, self); }
}
}
