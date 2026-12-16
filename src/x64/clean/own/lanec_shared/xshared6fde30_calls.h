// xshared6fde30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6fde30_types.h"

namespace game::xshared6fde30 {
constexpr u32 kText_OpenAfterTime = 0xCFC878;   // "OpenAfterTime"
constexpr u32 kText_SubmarineClass = 0xCFCD08;   // "SubmarineClass"
namespace exe {
inline s32 LuaTable_ReadNumberOrDefault_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6FE780, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline VehicleClass* LuaObject_GetInteger(Word self) { return call<VehicleClass*>(0xB66290, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline DummySubmarine* operator_new(Word a1) { return call<DummySubmarine*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, 0x6E1BE0, self, {a1}); }
inline s32 MDestroyer_ScalarDeletingDtor(Word self, Word edi_, Word a1) { return callWith<s32>(0x6FE570, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline Object_12* DummySubmarine_Construct(Word self, Word a1) { return callVia<Object_12*>(k3_006FF800, 0x6FF800, self, {a1}); }
inline s32 Gun_Destruct(Word self) { return call<s32>(0x72D950, self); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
