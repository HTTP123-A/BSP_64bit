#pragma once
#include "../auto/auto_support.h"

namespace game::h95b130 {
#pragma pack(push, 1)
struct Element {
    u32 words[17];
};
static_assert(sizeof(Element) == 68);
struct ElementVector {                                                    // std::vector
    u32 unknown_0;
    Ref<Element> begin;
    Ref<Element> end;
    Ref<Element> capacityEnd;
    u32 size() const { return begin ? u32(end.get() - begin.get()) : 0; }
    u32 capacity() const { return begin ? u32(capacityEnd.get() - begin.get()) : 0; }
};
#pragma pack(pop)
}
