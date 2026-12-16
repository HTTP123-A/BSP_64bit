// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h95b130_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h95b130 {
namespace {
// 95B130
constexpr u32 kMostElements = 0xFFFFFFFFu / sizeof(Element);

// std::vector::_Insert_n: count copies of a value in front of place
void ElementVector_InsertCopies(ElementVector* self, u32 /* vector of the iterator */, Element* place, u32 count, const Element* original) {
    const Element value = *original;                                      // it may lie in the vector itself
    u32 capacity = self->capacity();
    if (count == 0) return;
    if (kMostElements - self->size() < count) exe::throwTooLong();
    if (capacity < self->size() + count) {
        capacity = kMostElements - capacity / 2 >= capacity ? capacity + capacity / 2 : 0;
        if (capacity < self->size() + count) capacity = exe::ElementVector_Size(self) + count;
        Element* elements = exe::allocateElements(capacity);
        Element* to = exe::uninitializedCopy(self->begin, place, elements, self, elements);
        to = exe::uninitializedFill(self, to, count, &value);
        exe::uninitializedCopy(place, self->end, to, self, elements);
        const u32 size = self->size() + count;
        if (self->begin) exe::free(self->begin);
        self->capacityEnd.address = addressOf(elements + capacity);
        self->end.address = addressOf(elements + size);
        self->begin.address = addressOf(elements);
        return;
    }
    Element* end = self->end.get();
    const u32 behind = u32(end - place);
    if (behind < count) {
        exe::uninitializedMove(self, place, end, place + count);
        exe::uninitializedFill(self, self->end, count - u32(self->end.get() - place), &value);
        self->end.address += count * sizeof(Element);
        exe::fill(place, self->end.get() - count, &value);
    }
    else {
        self->end.address = addressOf(exe::uninitializedMove(self, end - count, end, end));
        exe::moveBackward(place, end - count, end);
        exe::fill(place, place + count, &value);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::ElementVector_InsertCopies), "auto_effects", "ElementVector_InsertCopies", GAME_MEMBER(ElementVector_InsertCopies)},
};
extern "C" const x32::Fn k3a_0095B130 = GAME_MEMBER(ElementVector_InsertCopies); extern "C" void k3_0095B130(x32::Cpu& c) { k3a_0095B130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
