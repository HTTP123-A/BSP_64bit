// xshared47b3c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared47b3c0e_types.h"

namespace game::xshared47b3c0e {
constexpr u32 kTable_NamedClassBase = 0xCE660C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_GamePath = 0xCE641C;   // "GamePath"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_F87544 = global<s32>(0xF87544);
namespace exe {
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<s32>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline Object_4* VehicleVisualClass_ConstructFromVehicleClass(Word self, Word a1) { return call<Object_4*>(0x47A800, self, {a1}); }
inline Ref<Object_4>* VehicleVisualClassRegistry_Index(Word self, Word a1) { return callVia<Ref<Object_4>*>(k3_0047B0C0, 0x47B0C0, self, {a1}); }
inline s32 VehicleVisualClassRegistry_GetSingleton(Word self) { return call<s32>(0x47B2F0, self); }
inline s32 function_485410() { return call<s32>(0x485410, 0); }
inline s32 World_BorderZoneAtPoint(Word self, Word a1, Word a2) { return call<s32>(0x4C74C0, self, {a1, a2}); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, 0x922F30, self, {a1}); }
}
}
