// xmenuaa5b40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaa5b40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaa5b40e {
namespace {
// AA5B40
GuiListbox* GuiListbox_CopyConstruct(GuiListbox* self, Object_2* object) {
    exe::GuiWidget_CopyConstruct(self, object);
    self->vtable = kTable_GuiListbox;
    self->field_EC = object->field_EC;
    self->field_F0 = object->field_F0;
    self->firstPair = object->field_F4;
    self->field_F8 = object->field_F8;
    exe::STL_WidgetList_CopyConstruct(&self->items, &object->field_FC);
    self->selection = object->field_108;
    self->field_10C = object->field_10C;
    self->field_110 = object->field_110;
    self->field_114 = object->field_114;
    self->field_118 = object->field_118;
    self->field_11C = object->field_11C;
    self->field_11D = object->field_11D;
    self->field_11E = object->field_11E;
    self->isHorizontal = object->field_11F;
    self->field_120 = object->field_120;
    self->field_121 = object->field_121;
    self->field_124 = object->field_124;
    self->field_128 = object->field_128;
    self->field_12C = object->field_12C;
    self->field_130 = object->field_130;
    self->field_134 = object->field_134;
    self->field_138 = object->field_138;
    self->field_13C = object->field_13C;
    self->field_140 = object->field_140;
    self->field_141 = object->field_141;
    self->field_144 = object->field_144;
    self->isPaged = object->field_148;
    self->field_149 = object->field_149;
    self->field_14A = object->field_14A;
    exe::STL_WidgetList_CopyConstruct(&self->allItems, &object->field_14C);
    self->pageSize = object->field_158;
    self->backwardIcon = object->field_15C;
    self->forwardIcon = object->field_160;
    self->firstOfPage = object->field_164;
    self->field_168 = object->field_168;
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_16C, &object->field_16C);
    return self;
}

// AA5D70
GuiManager* GuiManager_Construct(GuiManager* self) {
    auto* object = &self->field_8;
    self->field_0 = kTable_GuiManager;
    auto* allocateNode = exe::STL_GuiManagerTree_AllocateNode();
    object->field_4.address = addressOf(allocateNode);
    allocateNode->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->pages.field_4.address = 0;
    self->pages.field_8.address = 0;
    self->pages.field_C = 0;
    self->field_24 = 0;
    self->field_28.address = 0;
    self->field_2C.address = 0;
    auto* guiStringList = &self->field_34;
    self->loadedScene = 0;
    guiStringList->head = exe::STL_GuiManagerList_AllocateSentinel();
    guiStringList->size = 0;
    self->field_40 = 0;
    self->pointerEnabled = 0;
    self->pointer = 0.5f;
    self->field_60 = 0.5f;
    self->onlyPage = 0;
    return self;
}

// AA6340
void GuiManager_Destroy_Provisional(GuiManager* self) {
    self->field_0 = kTable_GuiManager;
    auto* child_4 = self->pages.field_4.get();
    auto* object = &self->pages;
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        callVirtual(child_4->field_0.get(), 8);
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        auto* child_0 = child_4->field_0.get();
        if (child_0) callVirtual(child_0, 1, {1});
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 4);
    }
    auto* child_28 = self->field_28.get();
    if (child_28) {
        letGo(child_28);
        self->field_28.address = 0;
    }
    auto* guiStringList = &self->field_34;
    exe::GuiStringList_Clear_Provisional(guiStringList);
    exe::free(guiStringList->head);
    guiStringList->head = 0;
    auto* child_2C = self->field_2C.get();
    if (child_2C) {
        letGo(child_2C);
        self->field_2C.address = 0;
    }
    auto* child_42 = object->field_4.get();
    if (child_42) exe::free(child_42);
    object->field_4.address = 0;
    object->field_8.address = 0;
    object->field_C = 0;
    auto* child_43 = self->field_8.field_4.get();
    auto* object2 = &self->field_8;
    u32 local[2]{};
    exe::STL_GuiTree_EraseRange(object2, local, object2, child_43->field_0, object2, child_43);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    g_F8BC5C = 0;
    self->field_0 = kText_A;
}

// AA6720
void GuiWidget_SetSceneNode(GuiWidget* self, Object_15* node) {
    self->sceneNode.address = addressOf(node);
    if (node) node->field_138 &= 0xFFFFFFFCu;
}

// AA6A40
bool GuiWidget_ContainsPointer(GuiWidget* self) {
    const float x_20 = self->field_20;
    struct { Object_16 part; u8 rest[4]; } local_{};
    Object_16& local = local_.part;
    local.field_10 = self->pivot * x_20;
    const float x_24 = self->field_24;
    local.field_14 = self->field_1C * x_24;
    u32 local2[3]{};
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self, local2);
    local.field_18 = resolvedPosition->field_0 - local.field_10;
    local.field_1C = resolvedPosition->field_4 - local.field_14;
    const float x_18 = local.field_18;
    local.field_0 = x_18;
    local.field_4 = x_18 + x_20;
    const float x_1C = local.field_1C;
    local.field_8 = x_1C;
    local.field_C = x_1C + x_24;
    callVirtual(self, 25 /* BaseBounds64 */, {&local, &local.field_8, &local.field_4, &local.field_C});
    const float global_F8BC74 = g_F8BC74;
    if (global_F8BC74 >= local.field_0 && local.field_4 >= global_F8BC74) {
        const float global_F8BC78 = g_F8BC78;
        if (global_F8BC78 >= local.field_8 && local.field_C >= global_F8BC78) return true;
    }
    return false;
}

// AA6BC0
void GuiWidget_SetListenerFields(GuiWidget* self, s32 arg1, s32 arg2) {
    self->handler = arg1;
    self->handlesInput.field_1 = u8(arg2);
}

// AA9390
UIContext* UIContext_Construct(UIContext* self, s32 type) {
    self->vtable = kTable_LogicalTextureBase;
    self->head = 1;
    self->vtable = kTable_GuiWidget;
    self->position = 0.0f;
    self->field_10 = 0.0f;
    self->field_14 = 0.0f;
    self->pivot = 0.0f;
    self->field_1C = 0.0f;
    self->size = 0.0f;
    self->field_24 = 0.0f;
    self->scale = 1.0f;
    self->field_2C = 1.0f;
    self->hitOffset = 0.0f;
    self->field_34 = 0.0f;
    self->hitClip = 0.0f;
    self->field_3C = 0.0f;
    self->field_40 = 0.0f;
    self->field_44 = 0.0f;
    self->field_48 = 0.0f;
    self->sceneNode = 0;
    auto* object = &self->children;
    self->colour = 1.0f;
    self->field_54 = 1.0f;
    self->field_58 = 1.0f;
    self->field_5C = 1.0f;
    self->cloneFlagsIndex = type;
    object->field_4 = exe::GuiList_AllocateSentinel();
    object->field_8 = 0;
    self->parent = 0;
    self->field_74 = 0;
    self->field_75 = 0;
    self->field_76 = 0;
    self->field_77 = 0;
    self->handlesInput = 0;
    self->doubleClickMode = 0;
    self->field_84 = 0;
    self->pressTime = 0.0f;
    self->clock = 0.0f;
    self->timedEntries = 0;
    self->timedEntryCount = 0;
    self->timedEntryCapacity = 0;
    self->field_94 = 0.0f;
    self->field_A4 = 0.0f;
    self->field_A8 = 0.0f;
    self->field_AC = 0.0f;
    self->field_B0 = 1.0f;
    self->field_B4 = 1.0f;
    self->field_B8 = 1.0f;
    self->field_BC = 1.0f;
    self->field_C0 = 1.0f;
    self->hovered = 0;
    self->field_D8 = 0;
    self->handler = 0;
    self->wideScreenAnchor = 0;
    self->field_C4 = 0.0f;
    return self;
}

// AAA0F0
// to polish: 4 places without a name
void GuiWidget_VisitChildPaths(GuiButton* self, String* prefix) {
    auto* object = &self->children;
    auto* child_0 = self->children.field_4->field_0.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = addressOf(child_0);
    String string2{};
    String string3{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIterator(child_0 != object->field_4.get());
        auto* child_8 = child_0->field_8.get();
        string.construct(pointer<char>(game::exe::var::strings::dot));
        const s32 characters = string.characters.address;
        auto* concat = exe::NativeString_Concat(prefix, &string3, &string);
        callVirtual(child_8, 27, {exe::NativeString_Concat(concat, &string2, callVirtual<String*>(child_8, 10))});
        string2.destroy();
        string3.destroy();
        if (characters != 0) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
        Object_23* object2 = pointer<Object_23>(at<s32>(&string, 12));
        checked::checkIterator(object2 != object->field_4.get());
        child_0 = object2->field_0.get();
        at<s32>(&string, 12) = addressOf(child_0);
    }
}

// AAA2B0
// to polish: 3 places without a name
Object_24* GuiWidget_FindChildByNameSuffix(GuiWidget* self, Object_26* object) {
    auto* child_0 = self->children.field_4->field_0.get();
    auto* object2 = &self->children;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 12) = addressOf(child_0);
    for (;;) {
        auto* child_4 = object2->field_4.get();
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_0 == child_4) return nullptr;
        checked::checkIterator(child_0 != object2->field_4.get());
        auto* nameHeader = exe::Node_GetNameHeader(child_0->field_8->node_4C);
        const s32 value_0 = object->field_0;
        const u32 value_02 = nameHeader->field_0;
        if (u32(value_0) <= value_02) {
            const s32 value = nameHeader->field_4 - value_0 + s32(value_02);
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(value)))), 1);
            const s32 characters = string.characters.address;
            const s32 length2 = string.length;
            if (characters != 0) std::memcpy(pointer<void>(characters), pointer<void>(value), u32(length2 + 1));
            const s32 value_03 = object->field_0;
            bool yes{};
            if (value_03 == length2) {
                s32 stricmp{};
                if (value_03 == 0) {
                    stricmp = length2 != 0 ? -1 : 0;
                }
                else if (length2 == 0) {
                    stricmp = length2 + 1;
                }
                else {
                    stricmp = exe::stricmp(object->field_4, characters);
                }
                yes = stricmp == 0;
            }
            else {
                yes = false;
            }
            if (characters != 0) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
            child_0 = pointer<Object_23>(at<s32>(&string, 12));
            if (yes) {
                checked::checkIterator(child_0 != object2->field_4.get());
                return child_0->field_8.get();
            }
        }
        checked::checkIterator(child_0 != object2->field_4.get());
        child_0 = child_0->field_0.get();
        at<s32>(&string, 12) = addressOf(child_0);
    }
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

// AAD560
s32 GuiMovie_ReadProperties(GuiMovie* self, Object_28* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    callVirtual(object, 3, {0, kText_MovieName, 0, &self->button, 0, s32(game::exe::var::strings::empty)});
    if (self->size == 1.0f && self->field_24 == 1.0f) {
        self->firstPair = 1;
        return 1;
    }
    self->firstPair = 0;
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiListbox_CopyConstruct), "auto_menu", "GuiListbox_CopyConstruct", GAME_MEMBER(GuiListbox_CopyConstruct)},
    {EXE_ROW(fn::menu::GuiManager_Construct), "auto_menu", "GuiManager_Construct", GAME_MEMBER(GuiManager_Construct)},
    {EXE_ROW(fn::menu::GuiManager_Destroy_Provisional), "auto_menu", "GuiManager_Destroy_Provisional", GAME_MEMBER(GuiManager_Destroy_Provisional)},
    {EXE_ROW(fn::menu::setNode), "auto_menu", "GuiWidget_SetSceneNode", GAME_MEMBER(GuiWidget_SetSceneNode)},
    {EXE_ROW(fn::menu::pointerIsOver), "auto_menu", "GuiWidget_ContainsPointer", GAME_MEMBER(GuiWidget_ContainsPointer)},
    {EXE_ROW(fn::menu::setListener), "auto_menu", "GuiWidget_SetListenerFields", GAME_MEMBER(GuiWidget_SetListenerFields)},
    {EXE_ROW(fn::menu::constructWidget), "auto_menu", "UIContext_Construct", GAME_MEMBER(UIContext_Construct)},
    {EXE_ROW(fn::hud::BSP_GuiWidget_VisitChildPaths), "auto_menu", "GuiWidget_VisitChildPaths", GAME_MEMBER(GuiWidget_VisitChildPaths)},
    {EXE_ROW(fn::hud::BSP_GuiWidget_FindChildByNameSuffix), "auto_menu", "GuiWidget_FindChildByNameSuffix", GAME_MEMBER(GuiWidget_FindChildByNameSuffix)},
    {EXE_ROW(fn::menu::readWidget), "auto_menu", "GuiWidget_ReadPropertiesAndChildren", GAME_MEMBER(GuiWidget_ReadPropertiesAndChildren)},
    {EXE_ROW(fn::menu::writeWidget), "auto_menu", "GuiWidget_DescribeProperties", GAME_MEMBER(GuiWidget_DescribeProperties)},
    {EXE_ROW(fn::menu::GuiMovie_ReadProperties), "auto_menu", "GuiMovie_ReadProperties", GAME_MEMBER(GuiMovie_ReadProperties)},
};
extern "C" const x32::Fn k3a_00AAA710 = GAME_MEMBER(GuiWidget_ReadPropertiesAndChildren); extern "C" void k3_00AAA710(x32::Cpu& c) { k3a_00AAA710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAAED0 = GAME_MEMBER(GuiWidget_DescribeProperties); extern "C" void k3_00AAAED0(x32::Cpu& c) { k3a_00AAAED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA9390 = GAME_MEMBER(UIContext_Construct); extern "C" void k3_00AA9390(x32::Cpu& c) { k3a_00AA9390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAA0F0 = GAME_MEMBER(GuiWidget_VisitChildPaths); extern "C" void k3_00AAA0F0(x32::Cpu& c) { k3a_00AAA0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAA2B0 = GAME_MEMBER(GuiWidget_FindChildByNameSuffix); extern "C" void k3_00AAA2B0(x32::Cpu& c) { k3a_00AAA2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA6720 = GAME_MEMBER(GuiWidget_SetSceneNode); extern "C" void k3_00AA6720(x32::Cpu& c) { k3a_00AA6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA6BC0 = GAME_MEMBER(GuiWidget_SetListenerFields); extern "C" void k3_00AA6BC0(x32::Cpu& c) { k3a_00AA6BC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
