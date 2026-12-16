// xrenderb25830_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb25830_calls.h"

namespace game::xrenderb25830 {
namespace {
// B25830
Object_3* RendererCapabilityRecords_PushBack(RendererCapabilityRecords* self, Object_2* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::RendererCapabilityRecords_Reserve(self, value);
    }
    Object_3* object2 = pointer<Object_3>(self->field_0 + self->field_4 * 12);
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
    }
    ++self->field_4;
    return object2;
}

// B28000
void RendererIndexPointerArray_Clear(RendererIndexPointerArray* self) {
    exe::RendererIndexPointerArray_Resize(self, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RendererCapabilityRecords_PushBack), "lanec_render", "RendererCapabilityRecords_PushBack", GAME_MEMBER(RendererCapabilityRecords_PushBack)},
    {EXE_ROW(fn::render::RendererIndexPointerArray_Clear), "lanec_render", "RendererIndexPointerArray_Clear", GAME_MEMBER(RendererIndexPointerArray_Clear)},
};
const bool installed = install(rows);
}  // namespace
}
