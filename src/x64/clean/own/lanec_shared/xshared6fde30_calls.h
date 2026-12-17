// xshared6fde30_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6fde30_types.h"

namespace game::xshared6fde30 {
constexpr u32 kText_OpenAfterTime = game::exe::var::text::OpenAfterTime;   // "OpenAfterTime"
constexpr u32 kText_SubmarineClass = game::exe::var::text::SubmarineClass;   // "SubmarineClass"
namespace exe {
inline s32 LuaTable_ReadNumberOrDefault_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaTable_ReadNumberOrDefault, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline VehicleClass* LuaObject_GetInteger(Word self) { return callVia<VehicleClass*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline DummySubmarine* operator_new(Word a1) { return call<DummySubmarine*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, game::exe::fn::weapons::BSP_BombClass_ReadLuaFields, self, {a1}); }
inline s32 MDestroyer_ScalarDeletingDtor(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_MDestroyer_ScalarDeletingDtor, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline Object_12* DummySubmarine_Construct(Word self, Word a1) { return callVia<Object_12*>(k3_006FF800, game::exe::fn::launch::makeDummySubmarine, self, {a1}); }
inline s32 Gun_Destruct(Word self) { return callVia<s32>(k3_0072D950, game::exe::fn::weapons::BSP_Gun_Destruct, self); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
