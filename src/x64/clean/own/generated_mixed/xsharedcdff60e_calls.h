// xsharedcdff60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcdff60e_types.h"

namespace game::xsharedcdff60e {
constexpr u32 kFunction_976360 = game::exe::fn::other::fn_976360;
inline Ref<s32>& g_F8A738 = global<Ref<s32>>(game::exe::var::data::data_F8A738);
inline s32& g_F8A73C = global<s32>(game::exe::var::data::data_F8A73C);
inline Ref<s32>& g_F8A744 = global<Ref<s32>>(game::exe::var::data::data_F8A744);
inline s32& g_F8A748 = global<s32>(game::exe::var::data::data_F8A748);
inline Ref<Object_1>& g_F8AA70 = global<Ref<Object_1>>(game::exe::var::data::data_F8AA70);
inline s32& g_F8AA74 = global<s32>(game::exe::var::data::data_F8AA74);
inline Ref<Object_2>& g_F8AA7C = global<Ref<Object_2>>(game::exe::var::data::data_F8AA7C);
inline s32& g_F8AA80 = global<s32>(game::exe::var::data::data_F8AA80);
namespace exe {
inline s32 BotTaskFactory_Unregister(Word self) { return callVia<s32>(k3_0099EBE0, game::exe::fn::ai::BSP_BotTaskFactory_Unregister, self); }
inline s32 function_A04FD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A04FD0, game::exe::fn::other::fn_A04FD0, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_971B70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971B70, game::exe::fn::other::fn_971B70, self, {a1, a2, a3, a4, a5}); }
}
}
