// xshared4b4eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4b4eb0e_types.h"

namespace game::xshared4b4eb0e {
constexpr u32 kTable_GameSingleton = game::exe::var::rdata::rdata_CE754C;   // table of functions
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline Ref<ControlledListener>& g_E188DC = global<Ref<ControlledListener>>(game::exe::var::shipUnit::controlledUnit);
inline s32& g_E18AD8 = global<s32>(game::exe::var::data::data_E18AD8);
inline s32& g_E18ADC = global<s32>(game::exe::var::data::data_E18ADC);
inline s32& g_E19A64 = global<s32>(game::exe::var::data::data_E19A64);
inline s32& g_F871B4 = global<s32>(game::exe::var::data::data_F871B4);
inline s32& g_F8998C = global<s32>(game::exe::var::data::data_F8998C);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(game::exe::var::ship::updateSubmarine);
inline s32& g_109CF08 = global<s32>(game::exe::var::data::data_109CF08);
namespace exe {
inline s32 RenderResources_SetListenerHandle(Word self, Word a1) { return callVia<s32>(k3_00B0D7B0, game::exe::fn::mission::setListener, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 LuaMW_RunInitScriptOnce(Word self) { return callVia<s32>(k3_006F7670, game::exe::fn::script::BSP_LuaMW_RunInitScriptOnce, self); }
}
}
