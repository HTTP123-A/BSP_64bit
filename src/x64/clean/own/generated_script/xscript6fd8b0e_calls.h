// xscript6fd8b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6fd8b0e_types.h"

namespace game::xscript6fd8b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_KamikazePlaneClass = 0xCFC864;   // "KamikazePlaneClass"
constexpr u32 kText_OpenAfterTime = 0xCFC878;   // "OpenAfterTime"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline s32 LuaTable_ReadNumberOrDefault_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6FE780, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline VehicleClass* LuaObject_GetInteger(Word self) { return call<VehicleClass*>(0xB66290, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, 0x6E1BE0, self, {a1}); }
inline s32 UnitInstance_OnKilledLua(Word self) { return callVia<s32>(k3_0077D270, 0x77D270, self); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_9* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_9*>(0x837DE0, self); }
inline Ref<Object_6>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Object_6>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
