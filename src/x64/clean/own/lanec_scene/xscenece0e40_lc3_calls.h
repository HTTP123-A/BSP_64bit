// xscenece0e40_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscenece0e40_lc3_types.h"

namespace game::xscenece0e40_lc3 {

namespace exe {
inline s32 MeshObjectPool_Destroy(Word self) { return call<s32>(game::exe::fn::models::BSP_MeshObjectPool_Destroy, self); }
inline s32 NativeModelPool_Destroy(Word self) { return call<s32>(game::exe::fn::models::BSP_NativeModelPool_Destroy, self); }
}
}
