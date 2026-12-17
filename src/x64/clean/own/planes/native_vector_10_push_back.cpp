// by hand: fix_network, 15.12.2026; the judge: proven
#include "native_vector_10_push_back_calls.h"

namespace game::planes_native_vector_10_push_back {
namespace {
// 6D1B60
Object_4* NativeVector10_PushBack(Object_1* self, Object_2* object) {
    const u32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        const u32 value = value_8 * 2 + 2;
        self->field_8 = value;
        auto* new_ = exe::operator_new(value * 16);
        auto* object2 = new_;
        const s32 value2 = 0;
        for (u32 i = 0u; i < self->field_4; ++i) {
            if (object2) {
                auto* child_0 = self->field_0.get();
                auto* object3 = as<Object_5>(&child_0->items_0[i]);
                object2->items_0[i].field_0 = child_0->items_0[i].field_0;
                object2->items_0[i].field_4 = object3->field_4;
                object2->items_0[i].field_8 = object3->field_8;
                object2->items_0[i].field_C = object3->field_C;
            }
        }
        auto* child_02 = self->field_0.get();
        if (child_02) exe::free(child_02);
        self->field_0.address = addressOf(new_);
    }
    auto* object4 = &self->field_0->items_0[s32(self->field_4)];
    if (object4) {
        object4->field_0 = object->field_0;
        object4->field_4 = object->field_4;
        object4->field_8 = object->field_8;
        object4->field_C = object->field_C;
    }
    ++self->field_4;
    return object4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::NativeVector10_PushBack), "planes_native_vector_10_push_back", "NativeVector10_PushBack", GAME_MEMBER(NativeVector10_PushBack)},
};
const bool installed = install(rows);
}  // namespace
}
