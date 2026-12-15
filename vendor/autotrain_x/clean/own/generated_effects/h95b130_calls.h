#pragma once
#include "h95b130_types.h"

namespace game::h95b130 {

namespace exe {
inline void free(Word block) { call(0xBF65AC, 0, {block}); }
inline u32 ElementVector_Size(Word self) { return call<u32>(0x80E7B0, self); }
inline Element* allocateElements(Word count) { return call<Element*>(0x952B60, count); }
inline void fill(Word first, Word last, Word value) { call(0x955090, 0, {first, last, value}); }
inline Element* uninitializedCopy(Word first, Word last, Word to, Word self, Word a3) { return callRegisters<Element*>(0x9552B0, first, last, {to, self, a3, 0}); }
inline void moveBackward(Word first, Word last, Word toLast) { call(0x957280, 0, {first, last, toLast}); }
inline Element* uninitializedFill(Word self, Word first, Word count, Word value) { return call<Element*>(0x958670, self, {first, count, value}); }
inline Element* uninitializedMove(Word self, Word first, Word last, Word to) { return call<Element*>(0x959020, self, {first, last, to}); }
inline void throwTooLong() { call(0x95A680, 0); }
}
}
