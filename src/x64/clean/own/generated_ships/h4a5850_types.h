#pragma once
#include "../auto/auto_containers.h"

namespace game::h4a5850 {
#pragma pack(push, 1)
struct BuoyClass;
struct BuoyField {
    s32 field_0;
    u8 unknown_4[0x1C];
    Vector<Ref<BuoyClass>> classes;
    Vector<float> weights;                                                // one for each class
    float spacing;
    float field_44;
    Vector<Vector<Ref<void>>> cells;                                      // columns of rows
    Box box;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    s32 field_80;
};
static_assert(sizeof(BuoyField) == 0x84);
#pragma pack(pop)
}
