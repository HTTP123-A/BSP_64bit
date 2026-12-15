#pragma once
#include "../auto/auto_support.h"

namespace game::hb35540 {
#pragma pack(push, 1)
struct Interpolator {                                                      // one number of a vertex element
    u8 element;
    u8 component;
};
struct Interpolators {
    Ref<Interpolator> items;
    u32 count;
    u32 capacity;
};
struct VertexElement {
    String name;
};
struct ShaderBuilder {
    u8 unknown_0[0x28];
    Ref<Ref<VertexElement>> elements;
    u8 unknown_2C[0x20];
    String source;
    Interpolators texCoords;
    Interpolators colors;
    u8 fogElement;                                                         // 255 = none
};
#pragma pack(pop)
}
