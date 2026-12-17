// xshared6d1e90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6d1e90_types.h"

namespace game::xshared6d1e90 {
constexpr u32 kTable_AirFieldLockSingleton = game::exe::var::rdata::rdata_CF8E48;   // table of functions
constexpr u32 kTable_MarkerInstance = game::exe::var::rdata::rdata_CF8F68;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_eN = game::exe::vtable::Node;   // "`eN"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline s32& g_E19954 = global<s32>(game::exe::var::data::data_E19954);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 AirOpsBlock_ForwardToTraffic08(Word self, Word a1) { return callVia<s32>(k3_006BA670, game::exe::fn::ship::stepAirBase, self, {a1}); }
inline Object_4* AirField_FindUsableHangarObject(Word self) { return callVia<Object_4*>(k3_006D2730, game::exe::fn::planes::BSP_AirField_FindUsableHangarObject, self); }
inline s32 Unit_UpdateOwnerHudState(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::planes::updateHud, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
}
}
