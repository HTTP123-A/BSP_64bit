// xsceneb49f80y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsceneb49f80y_types.h"

namespace game::xsceneb49f80y {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
namespace exe {
inline Object_7* D3D9Renderer_GetDevice(Word self) { return call<Object_7*>(0xB1FEF0, self); }
inline s32 D3D9_TranslateResourceFlags(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xB20A80, self, edx_, {a1, a2}); }
inline s32 PhysicalIndexBuffer_ReleaseForReset(Word self) { return call<s32>(0xB23180, self); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
