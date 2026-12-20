#pragma once
#include "auto_support.h"

namespace game::checked {
// MSVC checked iterators compare guest addresses unsigned. Vector size uses
// signed pointer subtraction, then converts the element count to size_t.
inline void checkIterator(bool valid) {
    if (!valid) call(::game::exe::fn::crt::invalidParameter, 0);
}
inline void checkIteratorOwner(u32 owner, u32 other) {
    checkIterator(owner && owner == other);
}
inline void checkIteratorNode(u32 owner, u32 node) {
    checkIterator(owner != 0);
    checkIterator(node != at<u32>(owner, 4));
}
inline void checkIteratorRange(u32 first, u32 last) {
    checkIterator(first <= last);
}
template<class T> void checkIteratorPoint(T* vector, u32 point) {
    checkIterator(point <= at<u32>(vector, 8) && point >= at<u32>(vector, 4));
}
// SAR rounds negative, unaligned byte differences down, unlike signed division.
template<int Shift, class T> void checkIndexShift(T* vector, u32 index) {
    const u32 first = at<u32>(vector, 4);
    checkIterator(first && index < u32(s32(at<u32>(vector, 8) - first) >> Shift));
}
template<int Stride, class T> void checkIndex(T* vector, u32 index) {
    const u32 first = at<u32>(vector, 4);
    if (!first) {
        checkIterator(false);
        return;
    }
    const s32 bytes = s32(at<u32>(vector, 8) - first);
    checkIterator(index < u32(Stride == 4 ? bytes >> 2 : bytes / Stride));
}
}
