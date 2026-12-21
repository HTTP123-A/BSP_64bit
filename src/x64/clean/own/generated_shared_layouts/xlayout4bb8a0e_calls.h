// xlayout4bb8a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout4bb8a0e_types.h"

namespace game::xlayout4bb8a0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<s32>& g_E19458 = global<Ref<s32>>(game::exe::var::data::data_E19458);
inline s32& g_E1945C = global<s32>(game::exe::var::data::data_E1945C);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline Ref<Object_16>& g_F87440 = global<Ref<Object_16>>(game::exe::var::data::data_F87440);
inline Ref<Object_16>& g_F8753C = global<Ref<Object_16>>(game::exe::var::data::shipGlobals);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(game::exe::var::mission::renderer);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D3F8, game::exe::fn::mission::fn_A4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
}
}
