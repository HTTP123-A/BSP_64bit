// xmenuaa5b40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaa5b40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaa5b40e {
namespace {
// AA6720
void GuiWidget_SetSceneNode(GuiWidget* self, Object_15* node) {
    self->sceneNode.address = addressOf(node);
    if (node) node->field_138 &= 0xFFFFFFFCu;
}

// AA6BC0
void GuiWidget_SetListenerFields(GuiWidget* self, s32 arg1, s32 arg2) {
    self->handler = arg1;
    self->handlesInput.field_1 = u8(arg2);
}

// AAA710
// to polish: 30 places without a name, block left with break, long
void GuiWidget_ReadPropertiesAndChildren(GuiWidget* self, Object_28* object) {
    struct { String part; u8 rest[2028]; } string_{};
    String& string = string_.part;
    at<float>(&string, 20) = 0.0f;
    at<float>(&string, 24) = 0.0f;
    at<float>(&string, 28) = 0.0f;
    auto* p = &self->position;
    callVirtual(object, 3, {0, kText_Pos, 5, p, 5, advance(&string, 20)});
    string.length = bitsOf(0.0f);
    string.characters.address = bitsOf(0.0f);
    callVirtual(object, 3, {0, kText_Size, 6, &self->field_20, 6, &string});
    string.length = bitsOf(0.0f);
    string.characters.address = bitsOf(0.0f);
    callVirtual(object, 3, {0, kText_Pivot, 6, &self->pivot, 6, &string});
    string.length = bitsOf(1.0f);
    string.characters.address = bitsOf(1.0f);
    callVirtual(object, 3, {0, kText_Scale, 6, &self->scale, 6, &string});
    callVirtual(object, 3, {0, kText_Rotate, 2, &self->field_48, 2, 0});
    if (!(g_F8BCF0 & 1)) {
        global<u32>(game::exe::var::data::data_F8BCF0) |= 1;
        g_F8BCE0 = 1.0f;
        g_F8BCE4 = 1.0f;
        g_F8BCE8 = 1.0f;
        g_F8BCEC = 1.0f;
    }
    callVirtual(object, 3, {0, kText_Color, 8, &self->colour, 8, game::exe::var::data::data_F8BCE0});
    if (!(g_F8BCDC & 1)) {
        global<u32>(game::exe::var::data::data_F8BCDC) |= 1;
        g_F8BCCC = 0.0f;
        g_F8BCD0 = 0.0f;
        g_F8BCD4 = 0.0f;
        g_F8BCD8 = 1.0f;
    }
    callVirtual(object, 3, {0, kText_LowColor, 8, &self->field_A4, 8, game::exe::var::data::data_F8BCCC});
    if (!(g_F8BCF0 & 1)) {
        global<u32>(game::exe::var::data::data_F8BCF0) |= 1;
        g_F8BCE0 = 1.0f;
        g_F8BCE4 = 1.0f;
        g_F8BCE8 = 1.0f;
        g_F8BCEC = 1.0f;
    }
    callVirtual(object, 3, {0, kText_HighColor, 8, &self->field_B4, 8, game::exe::var::data::data_F8BCE0});
    callVirtual(object, 3, {0, kText_BlendFactor, 2, &self->field_C4, 2, 0});
    string.length = 0;
    string.characters.address = 0;
    callVirtual(object, 3, {0, kText_WideScreenAlign, 0, &string, 0, s32(game::exe::var::strings::empty)});
    const s32 characters = string.characters.address;
    if (characters != 0 && exe::stricmp(characters, kText_Left) == 0) {
        self->wideScreenAnchor = 1;
    }
    else if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Right)) {
        self->wideScreenAnchor = 0;
    }
    else {
        self->wideScreenAnchor = 2;
    }
    string.destroy();
    do {
        const s32 wideScreenAnchor = self->wideScreenAnchor;
        const float p2 = *p;
        at<float>(&string, 8) = p2;
        self->size = bitsOf(p2);
        if (wideScreenAnchor != 0 && g_109CF04->field_D != 0) {
            float x{};
            if (wideScreenAnchor == 1) {
                x = at<float>(&string, 8) - 0.14166668f;
            }
            else {
                if (wideScreenAnchor != 2) break;
                x = at<float>(&string, 8) + 0.14166668f;
            }
            *p = x;
        }
    } while (false);
    if (callVirtual<s32>(self, 23 /* GetTypeId */) != 1) {
        auto* p3 = &self->field_E4;
        callVirtual(object, 3, {0, kText_Visible, 3, p3, 3, 1});
        callVirtual(self, 13 /* SetVisible */, {*p3});
    }
    auto* p4 = &self->field_84;
    callVirtual(object, 3, {0, kText_MouseBlock, 3, p4, 3, 0});
    if (*p4 == 0) {
        callVirtual(object, 3, {0, kText_MouseHit, 3, &self->handlesInput, 3, 0});
    }
    else {
        self->handlesInput.field_0 = 1;
    }
    exe::GuiWidget_RecomposeLocalTransform(self);
    auto* object2 = as<Object_31>(advance(&string, 32));
    s32 value = 249;
    for (;;) {
        object2->field_0 = -1;
        ++object2;
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    at<s32>(&string, 2032) = 0;
    callVirtual(object, 6, {advance(&string, 32)});
    string.length = 0;
    if (at<s32>(&string, 2032) > 0) {
        at<s32>(&string, 8) = addressOf(advance(&string, 32));
        auto* object3 = as<Object_31>(advance(&string, 32));
        Ref<GeneratedModel> local{};
        s32 value3{};
        do {
            if (object3->field_0 == 0) {
                const s32 value_4 = object3->field_4;
                advance(&string, 12)->construct(pointer<char>(value_4));
                const s32 value4 = at<s32>(&string, 16);
                auto* widgetTypeForKey = exe::GuiLayout_WidgetTypeForKey(advance(&string, 12), value4);
                if (widgetTypeForKey) {
                    auto* widgetOfType = exe::GuiLayout_CreateWidgetOfType(widgetTypeForKey, 0);
                    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
                    local.address = addressOf(allocateCanonicalSlot);
                    Node* construct{};
                    if (!allocateCanonicalSlot) {
                        construct = nullptr;
                    }
                    else {
                        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, advance(&string, 12));
                    }
                    widgetOfType->node_4C.address = addressOf(construct);
                    if (construct) construct->boundsState &= 0xFFFFFFFCu;
                    auto* guiWidget_70 = widgetOfType->guiWidget_70.get();
                    local.address = addressOf(widgetOfType);
                    if (guiWidget_70) exe::GuiWidget_DetachChild(widgetOfType->guiWidget_70, widgetOfType);
                    auto* child_4 = self->children.field_4.get();
                    auto* generatedModel_4 = child_4->generatedModel_4.get();
                    at<s32>(&string, 24) = addressOf(child_4);
                    local.address = addressOf(exe::GuiWidget_ListAllocateNode(child_4, generatedModel_4, &local));
                    exe::STL_xlen_throw(&self->children, 1);
                    auto* local2 = local.get();
                    at<s32>(pointer<u8>(at<s32>(&string, 24)), 4) = addressOf(local2);
                    (*local2->references.get()).address = addressOf(local2);
                    widgetOfType->guiWidget_70.address = addressOf(self);
                    exe::Node_SetParent(widgetOfType->node_4C, self->sceneNode);
                    callVirtual(widgetOfType, 29);
                    Object_31* object4 = pointer<Object_31>(at<s32>(&string, 8));
                    callVirtual(object, 1, {object4->field_0, object4->field_4});
                    callVirtual(widgetOfType, 6 /* ReleasePointLightsChildrenAndSelf */, {object});
                    callVirtual(object, 2);
                    callVirtual(widgetOfType, 30);
                }
                advance(&string, 12)->destroy();
            }
            value3 = string.length + 1;
            object3 = pointer<Object_31>(at<s32>(&string, 8) + 8);
            string.length = value3;
            at<s32>(&string, 8) = addressOf(object3);
        } while (value3 < at<s32>(&string, 2032));
    }
}

// AAAED0
// to polish: block left with break, long
void GuiWidget_DescribeProperties(GuiWidget* self, Object_34* sink) {
    Object_37 local3{};
    local3.field_0 = 5;
    TaggedValue taggedValue{};
    taggedValue.tag = 5;
    Object_37 local4{};
    local3.field_4 = addressOf(&local4);
    local4.field_0 = bitsOf(0.0f);
    local4.field_4 = bitsOf(0.0f);
    local4.field_8 = 0.0f;
    taggedValue.value = addressOf(&self->position);
    if (!exe::TaggedValue_Equals(&taggedValue, &local3)) callVirtual(sink, 3, {0, kText_Pos, taggedValue.tag, taggedValue.value});
    taggedValue.value = addressOf(&self->field_20);
    local3.field_0 = bitsOf(0.0f);
    local3.field_4 = bitsOf(0.0f);
    local4.field_0 = 6;
    local4.field_4 = addressOf(&local3);
    taggedValue.tag = 6;
    if (!exe::TaggedValue_Equals(&taggedValue, &local4)) callVirtual(sink, 3, {0, kText_Size, taggedValue.tag, taggedValue.value});
    taggedValue.value = addressOf(&self->pivot);
    local4.field_0 = bitsOf(0.0f);
    local4.field_4 = bitsOf(0.0f);
    local3.field_0 = 6;
    local3.field_4 = addressOf(&local4);
    taggedValue.tag = 6;
    if (!exe::TaggedValue_Equals(&taggedValue, &local3)) callVirtual(sink, 3, {0, kText_Pivot, taggedValue.tag, taggedValue.value});
    taggedValue.value = addressOf(&self->scale);
    local3.field_0 = 6;
    taggedValue.tag = 6;
    local4.field_0 = bitsOf(1.0f);
    local4.field_4 = bitsOf(1.0f);
    local3.field_4 = addressOf(&local4);
    if (!exe::TaggedValue_Equals(&taggedValue, &local3)) callVirtual(sink, 3, {0, kText_Scale, taggedValue.tag, taggedValue.value});
    local4.field_4 = bitsOf(0.0f);
    const float x_48 = self->field_48;
    local4.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_48);
    if (!exe::TaggedValue_Equals(&taggedValue, &local4)) callVirtual(sink, 3, {0, kText_Rotate, taggedValue.tag, taggedValue.value});
    if (!(g_F8BCF0 & 1)) {
        global<u32>(game::exe::var::data::data_F8BCF0) |= 1;
        g_F8BCE0 = 1.0f;
        g_F8BCE4 = 1.0f;
        g_F8BCE8 = 1.0f;
        g_F8BCEC = 1.0f;
    }
    local4.field_0 = 8;
    local4.field_4 = game::exe::var::data::data_F8BCE0;
    taggedValue.tag = 8;
    taggedValue.value = addressOf(&self->colour);
    if (!exe::TaggedValue_Equals(&taggedValue, &local4)) callVirtual(sink, 3, {0, kText_Color, taggedValue.tag, taggedValue.value});
    if (!(g_F8BCDC & 1)) {
        global<u32>(game::exe::var::data::data_F8BCDC) |= 1;
        g_F8BCCC = 0.0f;
        g_F8BCD0 = 0.0f;
        g_F8BCD4 = 0.0f;
        g_F8BCD8 = 1.0f;
    }
    local4.field_0 = 8;
    local4.field_4 = game::exe::var::data::data_F8BCCC;
    taggedValue.tag = 8;
    taggedValue.value = addressOf(&self->field_A4);
    if (!exe::TaggedValue_Equals(&taggedValue, &local4)) {
        callVirtual(sink, 3, {0, kText_LowColor, taggedValue.tag, taggedValue.value});
    }
    if (!(g_F8BCF0 & 1)) {
        global<u32>(game::exe::var::data::data_F8BCF0) |= 1;
        g_F8BCE0 = 1.0f;
        g_F8BCE4 = 1.0f;
        g_F8BCE8 = 1.0f;
        g_F8BCEC = 1.0f;
    }
    local4.field_0 = 8;
    taggedValue.tag = 8;
    local4.field_4 = game::exe::var::data::data_F8BCE0;
    taggedValue.value = addressOf(&self->field_B4);
    if (!exe::TaggedValue_Equals(&taggedValue, &local4)) {
        callVirtual(sink, 3, {0, kText_HighColor, taggedValue.tag, taggedValue.value});
    }
    local4.field_0 = 2;
    taggedValue.tag = 2;
    local4.field_4 = bitsOf(0.0f);
    taggedValue.value = bitsOf(self->field_C4);
    if (!exe::TaggedValue_Equals(&taggedValue, &local4)) {
        callVirtual(sink, 3, {0, kText_BlendFactor, taggedValue.tag, taggedValue.value});
    }
    Object_34 local{};
    Object_35 local2{};
    Object_34* object{};
    do {
        const s32 wideScreenAnchor = self->wideScreenAnchor;
        if (wideScreenAnchor == 0) {
            object = sink;
        }
        else {
            if (wideScreenAnchor == 1) {
                local2.field_4 = kText_Left;
            }
            else {
                if (wideScreenAnchor != 2) {
                    object = sink;
                    break;
                }
                local2.field_4 = kText_Right;
            }
            local2.field_0 = 0;
            callVirtual(sink, 3, {0, kText_WideScreenAlign, local2.field_0, local2.field_4});
            object = &local;
        }
    } while (false);
    if (callVirtual<s32>(self, 23 /* GetTypeId */) != 1) {
        part<u8>(taggedValue.value, 0) = self->field_E4;
        local4.field_0 = 3;
        taggedValue.tag = 3;
        part<u8>(local4.field_4, 0) = 1;
        if (!exe::TaggedValue_Equals(&taggedValue, &local4)) callVirtual(sink, 3, {0, kText_Visible, taggedValue.tag, taggedValue.value});
    }
    do {
        const s32 value_84 = self->field_84;
        s32 value{};
        s32 tag{};
        s32 value2{};
        if (u8(value_84) == 0) {
            part<u8>(taggedValue.value, 0) = self->handlesInput.field_0;
            local4.field_0 = 3;
            taggedValue.tag = 3;
            part<u8>(local4.field_4, 0) = 0;
            if (exe::TaggedValue_Equals(&taggedValue, &local4)) break;
            value = taggedValue.value;
            tag = taggedValue.tag;
            value2 = at<s32>(pointer<u8>(sink->table), 12);
            local.field_4 = kText_MouseHit;
            local.table = 0u;
        }
        else {
            value = u8(value_84);
            local.table = 0u;
            local.field_4 = kText_MouseBlock;
            value2 = at<s32>(pointer<u8>(sink->table), 12);
            tag = 3;
            object = &local;
        }
        call(u32(value2), sink, {local.table, local.field_4, tag, value});
    } while (false);
    GuiWidget guiWidget{};
    exe::GuiWidget_CollectSortedChildren(&guiWidget, self);
    const u32 size = guiWidget.size;
    u32 head = guiWidget.head;
    const s32 value3 = addressOf(object) & 0xFFFFFF00u;
    if (head > size) {
        checked::checkIterator(false);
        head = guiWidget.head;
        checked::checkIteratorRange(head, guiWidget.size);
    }
    exe::STL_sort_loop(head, size, s32(size - head) >> 2, value3);
    u32 i = guiWidget.head;
    u32 size2 = guiWidget.size;
    checked::checkIteratorRange(i, size2);
    for (;; i += 4) {
        checked::checkIteratorRange(guiWidget.head, size2);
        checked::checkIteratorOwner(addressOf(&guiWidget), addressOf(&guiWidget));
        if (i == size2) break;
        checked::checkIterator(addressOf(&guiWidget) != 0);
        checked::checkIterator(i < guiWidget.size);
        auto* object2 = (*pointer<Ref<Object_38>>(i)).get();
        auto* result = callVirtual<Object_39*>(object2, 10);
        s32 value_4 = result->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F8BCF4;
        callVirtual(sink, 1, {0, value_4});
        callVirtual(object2, 7, {sink});
        callVirtual(sink, 2);
        checked::checkIterator(i < guiWidget.size);
        size2 = guiWidget.size;
    }
    const u32 head2 = guiWidget.head;
    if (head2 != 0u) exe::free(head2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::setNode), "auto_menu", "GuiWidget_SetSceneNode", GAME_MEMBER(GuiWidget_SetSceneNode)},
    {EXE_ROW(fn::menu::setListener), "auto_menu", "GuiWidget_SetListenerFields", GAME_MEMBER(GuiWidget_SetListenerFields)},
    {EXE_ROW(fn::menu::readWidget), "auto_menu", "GuiWidget_ReadPropertiesAndChildren", GAME_MEMBER(GuiWidget_ReadPropertiesAndChildren)},
    {EXE_ROW(fn::menu::writeWidget), "auto_menu", "GuiWidget_DescribeProperties", GAME_MEMBER(GuiWidget_DescribeProperties)},
};
extern "C" const x32::Fn k3a_00AAA710 = GAME_MEMBER(GuiWidget_ReadPropertiesAndChildren); extern "C" void k3_00AAA710(x32::Cpu& c) { k3a_00AAA710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAAED0 = GAME_MEMBER(GuiWidget_DescribeProperties); extern "C" void k3_00AAAED0(x32::Cpu& c) { k3a_00AAAED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA6720 = GAME_MEMBER(GuiWidget_SetSceneNode); extern "C" void k3_00AA6720(x32::Cpu& c) { k3a_00AA6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA6BC0 = GAME_MEMBER(GuiWidget_SetListenerFields); extern "C" void k3_00AA6BC0(x32::Cpu& c) { k3a_00AA6BC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
