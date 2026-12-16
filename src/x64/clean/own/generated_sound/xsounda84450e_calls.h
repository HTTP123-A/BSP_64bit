// xsounda84450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda84450e_types.h"

namespace game::xsounda84450e {

namespace exe {
inline s32 SoundResourceCacheRecord_DestroyStorage_Provisional(Word self) { return callVia<s32>(k3_00A842E0, game::exe::fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov, self); }
inline s32 SoundResourceCacheRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00A843A0, game::exe::fn::files::BSP_SoundResourceCacheRecord_CopyConstruct, self, {a1}); }
inline s32 SoundResourceCacheRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A84450, game::exe::fn::files::BSP_SoundResourceCacheRecords_Reserve, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
