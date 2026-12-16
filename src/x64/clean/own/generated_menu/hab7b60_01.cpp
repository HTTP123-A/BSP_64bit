// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hab7b60_calls.h"

namespace game::hab7b60 {
namespace {
// AB7B60
void GuiText_DescribeProperties(GuiText* self, Object_2* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    Object_3 local{};
    local.field_0 = 0;
    s32 value_1CC = self->field_1CC;
    if (value_1CC == 0) value_1CC = game::exe::var::data::emptyTextF8BE4C;
    local.field_4 = value_1CC;
    callVirtual(object, 3, {0, kText_Font, local.field_0, local.field_4});
    Object_5 local2{};
    local2.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    local2.field_4 = bitsOf(1.0f);
    taggedValue.value = bitsOf(self->glyphScale);
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_FontScale, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->field_FC;
    local2.field_0 = 3;
    taggedValue.tag = 3;
    part<u8>(local2.field_4, 0) = 1;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_Multiline, taggedValue.tag, taggedValue.value});
    }
    local2.field_0 = 2;
    taggedValue.tag = 2;
    local2.field_4 = bitsOf(0.0f);
    taggedValue.value = bitsOf(self->field_10C);
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_DistanceBetweenLines, taggedValue.tag, taggedValue.value});
    }
    s32 value_F8 = self->field_F8;
    local2.field_0 = 0;
    local2.field_4 = game::exe::var::strings::empty;
    taggedValue.tag = 0;
    if (value_F8 == 0) value_F8 = game::exe::var::data::emptyTextF8BE4C;
    taggedValue.value = value_F8;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_DefaultText, taggedValue.tag, taggedValue.value});
    }
    if (self->field_1C0 != 0) {
        s32 value_1C4 = self->field_1C4;
        local2.field_0 = 0;
        local2.field_4 = game::exe::var::strings::empty;
        taggedValue.tag = 0;
        if (value_1C4 == 0) value_1C4 = game::exe::var::data::emptyTextF8BE4C;
        taggedValue.value = value_1C4;
        if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
            callVirtual(object, 3, {0, kText_ShaderName, taggedValue.tag, taggedValue.value});
        }
    }
    const s32 alignment = self->alignment;
    if (alignment == 2) {
        local.field_4 = kText_Right;
    }
    else if (alignment == 1) {
        local.field_4 = kText_Center;
    }
    else if (alignment == 3) {
        local.field_4 = kText_Justified;
    }
    else {
        local.field_4 = kText_Left;
    }
    local.field_0 = 0;
    callVirtual(object, 3, {0, kText_Align, local.field_0, local.field_4});
    Object_5 local3{};
    local3.field_8 = 0;
    local3.field_C = 0;
    const s32 value_104 = self->field_104;
    if (value_104 == 2) {
        local.field_4 = kText_Bottom;
    }
    else if (value_104 == 1) {
        local.field_4 = kText_Center;
    }
    else {
        local.field_4 = kText_Top;
    }
    local.field_0 = 0;
    callVirtual(object, 3, {0, kText_VerticalAlign, local.field_0, local.field_4});
    if (self->field_118 != 0) {
        callVirtual(object, 1, {0, kText_MISColors});
        callVirtual(object, 3, {0, kText_Normal, 8, &self->field_11C});
        callVirtual(object, 3, {0, kText_Focus, 8, &self->field_12C});
        callVirtual(object, 3, {0, kText_Selected, 8, &self->field_13C});
        callVirtual(object, 3, {0, kText_Disabled, 8, &self->field_14C});
        callVirtual(object, 2);
    }
    const s32 value_1D0 = self->field_1D0;
    local2.field_0 = 1;
    taggedValue.tag = 1;
    local2.field_4 = -1;
    taggedValue.value = value_1D0;
    bool equals = exe::TaggedValue_Equals(&taggedValue, &local2);
    if (!equals) callVirtual(object, 3, {0, kText_DefaultShadow, taggedValue.tag, taggedValue.value});
    TaggedValue taggedValue2{};
    if (self->field_1D0 == -1) {
        part<u8>(taggedValue.value, 0) = self->field_15C;
        local2.field_0 = 3;
        taggedValue.tag = 3;
        part<u8>(local2.field_4, 0) = 0;
        equals = exe::TaggedValue_Equals(&taggedValue, &local2);
        if (!equals) callVirtual(object, 3, {0, kText_Shadowed, taggedValue.tag, taggedValue.value});
        if (self->field_15C != 0) {
            local2.field_0 = 8;
            taggedValue.tag = 8;
            local2.field_4 = game::exe::var::menu::textShadowPresetValue;
            taggedValue.value = addressOf(&self->field_168);
            if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
                callVirtual(object, 3, {0, kText_ShadowColor, taggedValue.tag, taggedValue.value});
            }
            callVirtual(object, 3, {0, kText_ShadowPos, 0, kText_Behind});
            local3.field_0 = 2;
            taggedValue2.tag = 2;
            local3.field_4 = bitsOf(0.05f);
            taggedValue2.value = bitsOf(self->field_164);
            equals = exe::TaggedValue_Equals(&taggedValue2, &local3);
            if (!equals) callVirtual(object, 3, {0, kText_ShadowOffset, taggedValue2.tag, taggedValue2.value});
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiText_DescribeProperties), "auto_menu", "GuiText_DescribeProperties", GAME_MEMBER(GuiText_DescribeProperties)},
};
const bool installed = install(rows);
}  // namespace
}
