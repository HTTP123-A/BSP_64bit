// xlayout774dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout774dc0e_types.h"

namespace game::xlayout774dc0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03754;   // table of functions
inline float& g_E0AF18 = global<float>(game::exe::var::data::data_E0AF18);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline u8& g_F876A1 = global<u8>(game::exe::var::data::data_F876A1);
inline u32& g_F88A34 = global<u32>(game::exe::var::data::data_F88A34);
inline s32& g_F88A38 = global<s32>(game::exe::var::data::data_F88A38);
inline Ref<Object_18>& g_F8A2FC = global<Ref<Object_18>>(game::exe::var::networkSession);
inline Ref<Object_15>& g_F8ABE8 = global<Ref<Object_15>>(game::exe::var::users);
inline Ref<Object_37>& g_1090AB0 = global<Ref<Object_37>>(game::exe::var::timer);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
