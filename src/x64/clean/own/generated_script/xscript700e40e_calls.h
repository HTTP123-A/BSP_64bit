// xscript700e40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript700e40e_types.h"

namespace game::xscript700e40e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_DummyTargetVehicleClass = 0xCFD1DC;   // "DummyTargetVehicleClass"
constexpr u32 kText_ExplosionEfx = 0xCE44AC;   // "ExplosionEfx"
constexpr u32 kText_OpenAfterTime = 0xCFC878;   // "OpenAfterTime"
constexpr u32 kText_OpenAtFallingSpeed = 0xCFD1F4;   // "OpenAtFallingSpeed"
constexpr u32 kText_OpenTime = 0xCFD1D0;   // "OpenTime"
constexpr u32 kText_SlowingFactor = 0xCFD1C0;   // "SlowingFactor"
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline s32 LuaTable_ReadNumberOrDefault_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6FE780, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberFieldOr_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x700290, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x700330, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberField_placed_7003B0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x7003B0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline LuaObject* LuaObject_GetInteger(Word self) { return call<LuaObject*>(0xB66290, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, 0x6E1BE0, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline Ref<Object_4>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_4>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 VehicleClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x960230, self, {a1}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
