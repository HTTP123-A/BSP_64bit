#pragma once
#include "../auto/auto_support.h"

namespace game::hb37000 {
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
struct PixelShader {
    u8 unknown_0[0x30];
    u8 usesPosition;
};
struct ShaderBuilder {
    u8 unknown_0[0x28];
    Ref<Ref<VertexElement>> elements;
    u8 unknown_2C[0x20];
    String source;
    Interpolators texCoords;
    Interpolators colors;
    u8 fogElement;                                                         // 255 = none
    u8 unknown_6D[0x3];
    Ref<PixelShader> field_70;
    Ref<PixelShader> field_74;
    u8 unknown_78[0x20];
    u8 withoutFog;
};
#pragma pack(pop)
}
