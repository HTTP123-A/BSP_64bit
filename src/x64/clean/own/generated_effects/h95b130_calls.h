#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h95b130_types.h"

namespace game::h95b130 {

namespace exe {
inline void free(Word block) { call(game::exe::fn::ship::deleteSlot, 0, {block}); }
inline u32 ElementVector_Size(Word self) { return callVia<u32>(k3_0080E7B0, game::exe::fn::other::fn_80E7B0, self); }
inline Element* allocateElements(Word count) { return callVia<Element*>(k3_00952B60, game::exe::fn::effects::fn_952B60, count); }
inline void fill(Word first, Word last, Word value) { callVia<u32>(k3_00955090, game::exe::fn::other::fill_44_00955090, 0, {first, last, value}); }
inline Element* uninitializedCopy(Word first, Word last, Word to, Word self, Word a3) { return callRegistersVia<Element*>(k3_009552B0, game::exe::fn::effects::fn_9552B0, first, last, {to, self, a3, 0}); }
inline void moveBackward(Word first, Word last, Word toLast) { callVia<u32>(k3_00957280, game::exe::fn::other::fn_957280, 0, {first, last, toLast}); }
inline Element* uninitializedFill(Word self, Word first, Word count, Word value) { return callVia<Element*>(k3_00958670, game::exe::fn::effects::fn_958670, self, {first, count, value}); }
inline Element* uninitializedMove(Word self, Word first, Word last, Word to) { return callVia<Element*>(k3_00959020, game::exe::fn::other::fn_959020, self, {first, last, to}); }
inline void throwTooLong() { callVia<u32>(k3_0095A680, game::exe::fn::effects::fn_95A680, 0); }
}
}
