// xscript470820e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript470820e_types.h"

namespace game::xscript470820e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_SoldierType = 0xCE66DC;   // table of functions
constexpr u32 kText_AirDrag = 0xCE6C2C;   // "AirDrag"
constexpr u32 kText_BuoyClass_nil = 0xCE5E24;   // "BuoyClass=nil\n"
constexpr u32 kText_CloudClass_nil = 0xCE5FA0;   // "CloudClass=nil\n"
constexpr u32 kText_CloudType = 0xCE5FF4;   // "CloudType"
constexpr u32 kText_Damage = 0xCE66C8;   // "Damage"
constexpr u32 kText_Defence = 0xCE6684;   // "Defence"
constexpr u32 kText_ExplosionEfx = 0xCE44AC;   // "ExplosionEfx"
constexpr u32 kText_FakeEffects = 0xCE666C;   // "FakeEffects"
constexpr u32 kText_FakeFireEfx = 0xCE67A0;   // "FakeFireEfx"
constexpr u32 kText_FireChance = 0xCE66D0;   // "FireChance"
constexpr u32 kText_GravityMul = 0xCE6C20;   // "GravityMul"
constexpr u32 kText_MaxDistance = 0xCE66B0;   // "MaxDistance"
constexpr u32 kText_MaxEntity = 0xCE66A4;   // "MaxEntity"
constexpr u32 kText_MaxTime = 0xCE65C4;   // "MaxTime"
constexpr u32 kText_MaxinRow = 0xCE668C;   // "MaxinRow"
constexpr u32 kText_Mesh = 0xCE5FD0;   // "Mesh"
constexpr u32 kText_MinDistance = 0xCE66BC;   // "MinDistance"
constexpr u32 kText_MinTime = 0xCE65BC;   // "MinTime"
constexpr u32 kText_MininRow = 0xCE6698;   // "MininRow"
constexpr u32 kText_OutingDelay = 0xCE6678;   // "OutingDelay"
constexpr u32 kText_ParticleMultiplier = 0xCE5FD8;   // "ParticleMultiplier"
constexpr u32 kText_PlanePartClass_nil = 0xCE6A78;   // "PlanePartClass=nil\n"
constexpr u32 kText_Radius = 0xCE5B54;   // "Radius"
constexpr u32 kText_RotationDecline = 0xCE6C00;   // "RotationDecline"
constexpr u32 kText_RotationSpeed = 0xCE6C10;   // "RotationSpeed"
constexpr u32 kText_SmokeEfx = 0xCE6BE4;   // "SmokeEfx"
constexpr u32 kText_StartVelocity = 0xCE6F58;   // "StartVelocity"
constexpr u32 kText_StartVelocityAdd = 0xCE6C48;   // "StartVelocityAdd"
constexpr u32 kText_StartVelocityAngle = 0xCE6F44;   // "StartVelocityAngle"
constexpr u32 kText_StartVelocityDirAdd = 0xCE6C34;   // "StartVelocityDirAdd"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_TimeToLive = 0xCE6C5C;   // "TimeToLive"
constexpr u32 kText_WaterSplashEfx = 0xCE6BF0;   // "WaterSplashEfx"
constexpr u32 kText_Weight = 0xCE65B4;   // "Weight"
constexpr u32 kText_fire = 0xCE6798;   // "fire"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline u8 LuaObject_IsTable(Word self) { return call<u8>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline char* LuaObject_GetString(Word self) { return call<char*>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline char* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<char*>(k3_00B66380, 0xB66380, self, {a1}); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<char*>(0xB67720, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline s32 CloudManager_CreateCloudClass(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BBD6C0, 0xBBD6C0, self, {a1, a2, a3}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline char* NativeString_Assign(Word self, Word a1) { return callVia<char*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 LuaTable_CopyIntoPropertyBag(Word self, Word edx_) { return callRegisters<s32>(0x43D8F0, self, edx_); }
inline s32 PodPointerArray_Reserve(Word self, Word a1) { return call<s32>(0x482510, self, {a1}); }
inline Vec3* STL_inst(Word self, Word a1, Word a2) { return call<Vec3*>(0x484270, self, {a1, a2}); }
inline SoldierFakeEffect* SoldierFakeEffect_ConstructFromLua(Word self, Word a1) { return callVia<SoldierFakeEffect*>(k3_00487770, 0x487770, self, {a1}); }
inline s32 NamedClassBase_ReadLua(Word self, Word a1) { return callVia<s32>(k3_0048F670, 0x48F670, self, {a1}); }
inline s32 TrafficRecord_ApplyProperties(Word self, Word a1) { return call<s32>(0x49CF80, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00718870, 0x718870, self, {a1, a2}); }
inline GameResource* Resource_LoadWithGameFactory(Word self) { return callVia<GameResource*>(k3_007188A0, 0x7188A0, self); }
inline Ref<Object_12>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_12>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, 0x8F5410, self); }
}
}
