// widget_tree.h - widget tree
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::widget_icon_text {

// ==== widget tree

struct WidgetListIterator {
    uint32_t list;
    uint32_t node;
};

// takes the child from its old parent and puts it at the end of the list, or before `where`
inline void __fastcall attachChild(GuiWidget* self, int /*edx*/, GuiWidget* newChild, const WidgetListIterator* where) {
    Ptr32<GuiWidget> child = newChild;
    if (child == nullptr) return;
    if (child->parent != nullptr) game::guiWidgetDetachChild(child->parent, newChild);
    if (where == nullptr) {
        WidgetListNode* const head = self->children.head;
        auto* const node = game::guiWidgetListAllocateNode(&self->children, head, static_cast<WidgetListNode*>(head->prev), &child);
        game::xlenThrow(&self->children, 1);                                                                   // size += 1, checked
        head->prev = node;
        node->prev->next = node;
    } else {
        WidgetListIterator inserted;
        game::childListInsert(&self->children, &inserted, where->list, where->node, &child);
    }
    child->parent = self;
    game::nodeSetParent(child->sceneNode, static_cast<SceneNode*>(self->sceneNode));
}

// a copy of the widget with all children, under `parent` or, without one, beside the original
inline GuiWidget* __fastcall cloneSubtree(GuiWidget* self, int /*edx*/, GuiWidget* parent) {
    game::guiManagerGetOrCreate<void*>();
    auto* const copy = game::guiLayoutCreateWidgetOfType(ptr<void>(self->cloneFlagsIndex), self);               // BSP_GuiLayout_CreateWidgetOfType(type, original)
    if (parent == nullptr && copy != nullptr) parent = self->parent;
    if (parent != nullptr) game::guiWidgetAttachChild(parent, copy, nullptr);
    for (WidgetListNode* node = self->children.head->next; node != self->children.head; node = node->next) {
        game::guiWidgetCloneSubtree(node->widget, copy);
    }
    const float layoutX = self->layoutX;
    recomposeLocalTransform(copy);                                                                                      // inlined SetPosition with the position it has
    refreshLocalBounds(copy);
    copy->layoutX = layoutX;
    return copy;
}

struct HoistedWidget {
    NativeString path;
    Ptr32<GuiWidget> widget;
};
static_assert(sizeof(HoistedWidget) == 12);

// goes through the tree; children with flag76 are handed to the manager together with
// the path of their parents, the others are searched in turn. The path comes by value (length, text) and is freed here.
inline void __fastcall hoistFlaggedChildren(GuiWidget* self, int /*edx*/, uint32_t pathLength, char* pathText) {
    NativeString path;
    path.length = pathLength;
    path.text = pathText;
    WidgetListNode* node = self->children.head->next;
    while (node != self->children.head) {
        GuiWidget* const child = node->widget;
        if (child->flag76 != 0) {
            node = node->next;
            HoistedWidget hoisted;
            copyConstruct(&hoisted.path, &path);
            hoisted.widget = child;
            const void* const manager = game::guiManagerGetOrCreate<const void*>();
            game::guiManagerAdoptHoistedWidget(manager, &hoisted);
            freeString(hoisted.path);
            continue;
        }
        if (self->cloneFlagsIndex == 1) {                                                                               // a root: its name is not part of the path
            NativeString samePath;
            copyConstruct(&samePath, &path);
            game::guiWidgetHoistFlaggedChildren(node->widget, samePath.length, static_cast<char*>(samePath.text));
        } else {
            TempString separator(".");
            NativeString withSeparator, childPath;
            const void* const prefix = game::nativeStringConcat<const void*>(&path, &withSeparator, &separator);
            const NativeString* const ownName = vcall<const NativeString*, 0x28>(self);
            game::nativeStringConcat<void*>(prefix, &childPath, ownName);
            game::guiWidgetHoistFlaggedChildren(node->widget, childPath.length, static_cast<char*>(childPath.text));
            freeString(withSeparator);
        }
        node = node->next;
    }
    freeString(path);
}

// gives a material the shader parameters of the nearest clipping parent
inline void __fastcall registerClipParameters(WidgetWithClip* self, int /*edx*/, void* material) {
    GuiWidget* widget = self;
    while (widget != nullptr && vcall<int32_t, 0x5C>(widget) != CLIPPING_WIDGET_TYPE) widget = widget->parent;
    auto* const clipping = static_cast<ClippingWidget*>(widget);
    self->clipEnabled = clipping != nullptr ? 1.0f : 0.0f;
    {
        const TempString name("cClip");
        game::materialRegisterFloatParameter(material, &name, &self->clipEnabled);
    }
    if (self->clipEnabled == 0.0f) return;
    NativeString name;
    constructFromGameText(&name, "cClipCenter");
    game::materialRegisterFloat2Parameter(material, &name, &clipping->clipCenter[0]);
    freeString(name);
    constructFromGameText(&name, "cClipBorder");
    game::materialRegisterFloat4ArrayParameter(material, &name, &clipping->clipBorder[0], 1);
    freeString(name);
    constructFromGameText(&name, "cAspectRatio");
    game::materialRegisterFloatParameter(material, &name, ptr<float>(game::kIconAspectRatio));
    freeString(name);
}

inline uint32_t __fastcall equalColours(const Colour* self, int /*edx*/, const Colour* other) {
    return self->r == other->r && self->g == other->g && self->b == other->b && self->a == other->a ? 1u : 0u;
}

}  // namespace gui::widget_icon_text
