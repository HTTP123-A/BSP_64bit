// widget.h - the base of every widget: place, size, name, children
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::gui_manager_widget {

// ================================================================ the widget

// position on the screen: own position + the parent's resolved position - the
// parent's pivot point
inline Vec3* __fastcall getResolvedPosition(const GuiWidget* self, int /*edx*/, Vec3* out) {
    const GuiWidget* const parent = self->parent;
    if (parent == nullptr) {
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z;
        return out;
    }
    const float pivotX = parent->size[0] * parent->pivot[0];
    const float pivotY = parent->size[1] * parent->pivot[1];
    Vec3 scratch;
    const Vec3* const origin = resolvedPosition(parent, &scratch);
    const float x = origin->x + self->position.x, y = origin->y + self->position.y, z = origin->z + self->position.z;
    out->x = x - pivotX;
    out->y = y - pivotY;
    out->z = z;
    return out;
}

// the alpha goes into the diffuse colour of the first material of the widget's mesh, when there is one
inline void applyAlpha(GuiWidget* widget, float alpha) {
    widget->colour.a = alpha;
    if (hasGeometry(widget->sceneNode) == 0 || meshElementCount(geometry(widget->sceneNode, 0)) == 0) return;
    const void* const element = meshElement(geometry(widget->sceneNode, 0), 0);
    materialDiffuse(materialOf(element), 0)->a = alpha;
}

inline void __fastcall setAlpha(GuiWidget* self, int /*edx*/, float alpha) {
    applyAlpha(self, alpha);
}

// the widget and everything below it
inline void __fastcall setAlphaRecursive(GuiWidget* self, int /*edx*/, float alpha) {
    applyAlpha(self, alpha);
    const WidgetListNode* const end = self->children.head;
    for (const WidgetListNode* node = end->next; node != end; node = node->next) game::guiWidgetSetAlphaRecursive(node->widget, alpha);
}

// bounds of the drawn rectangle: its middle and the larger half side
inline void __fastcall refreshBounds(GuiWidget* self, int /*edx*/) {
    if (!self->flag74) return;
    void* const element = meshElement(geometry(self->sceneNode, 0), 0);
    const float width = self->size[0], height = self->size[1];
    const struct { Vec3 middle; float radius; } bounds = {{width * 0.5f, height * 0.5f, 0.0f}, (width > height ? width : height) * 0.5f};
    game::meshElementSetBounds(element, &bounds);
}

// matrix of the scene node = move by -pivot * size, scale, turn (+48h), move to the
// position; y is multiplied by the GUI's vertical factor
inline void __fastcall recomposeTransform(GuiWidget* self, int /*edx*/) {
    const float vertical = global<float>(game::kVertical);
    const float angle = -0.0f - self->value48;
    const float pivotX = -self->pivot[0] * self->size[0], pivotY = -self->pivot[1] * self->size[1] * vertical;
    const Matrix4 toPivot = {{1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 0,  pivotX, pivotY, 0, 1}};
    const Matrix4 scaling = {{self->scale[0], 0, 0, 0,  0, self->scale[1], 0, 0,  0, 0, 1, 0,  0, 0, 0, 1}};
    const Matrix4 toPosition = {{1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 0,  self->position.x, self->position.y * vertical, self->position.z, 1}};
    const auto multiply = [](const Matrix4* a, Matrix4* out, const Matrix4* b) { return game::matrixMultiply4x4<const Matrix4*>(a, out, b); };
    Matrix4 turnStorage, scaled, turned, placed;
    const Matrix4* const turn = game::matrixBuildRotationZ<const Matrix4*>(&turnStorage, &angle);
    const Matrix4* const local = multiply(multiply(multiply(&toPivot, &scaled, &scaling), &turned, turn), &placed, &toPosition);
    vcall<void, 0x38>(self->sceneNode, local);
}

inline void __fastcall setLocalY(GuiWidget* self, int /*edx*/, float y) {
    self->position.y = y;
    recomposeLocalTransform(self);
}

inline void __fastcall setScale(GuiWidget* self, int /*edx*/, const float* scale) {
    self->scale[0] = scale[0];
    self->scale[1] = scale[1];
    recomposeLocalTransform(self);
}

inline void __fastcall setLocalPosition(GuiWidget* self, int /*edx*/, const Vec3* local) {
    const Vec3 position = *local;
    self->position = position;
    recomposeLocalTransform(self);
    refreshLocalBounds(self);
}

// puts the widget at `screen` whatever its parents are (the reverse of widgetPlaceOnScreen)
inline void __fastcall setResolvedPosition(GuiWidget* self, int /*edx*/, const Vec3* screen) {
    if (const GuiWidget* const parent = self->parent) {
        const float pivotX = parent->pivot[0] * parent->size[0];
        const float pivotY = parent->pivot[1] * parent->size[1];
        Vec3 scratch;
        const Vec3* const origin = resolvedPosition(parent, &scratch);
        const float x = screen->x - origin->x, y = screen->y - origin->y, z = screen->z - origin->z;
        self->position = {x + pivotX, y + pivotY, z + 0.0f};
    } else {
        const Vec3 position = *screen;
        self->position = position;
    }
    recomposeLocalTransform(self);
    refreshLocalBounds(self);
}

// the first direct child with this name (case ignored), or nullptr. The last
// argument is never read
inline GuiWidget* __fastcall findChildByName(const GuiWidget* self, int /*edx*/, const NativeString* name, uint32_t /*unused*/) {
    for (const WidgetListNode* node = self->children.head->next; node != self->children.head; node = node->next) {
        const SceneNode* const drawn = node->widget->sceneNode;
        if (drawn != nullptr && sameName(game::nodeGetNameHeader(drawn), name)) return node->widget;
    }
    return nullptr;
}

// is an animation / fade running on the widget?
inline bool __fastcall hasLiveEntries(const GuiWidget* self, int /*edx*/) {
    const PtrArray<TimedEntry>& entries = self->timedEntries;
    for (int32_t i = 0; i < entries.size; ++i)
        if (entries.data[i] != nullptr) return true;
    return false;
}

// fills the class description of cGuiElement once
struct TypeInfo {
    uint32_t id, rootId;
    Ptr32<const char> name;
};
inline void __fastcall initialiseTypeInfo(TypeInfo* self, int /*edx*/) {
    uint8_t& done = global<uint8_t>(game::kTypeInfoMade);
    if (done) return;
    done = 1;
    self->name = ptr<const char>(::game::exe::var::text::cGuiElement);
    TypeInfo& root = global<TypeInfo>(game::kRootTypeInfo);
    game::typeInfoInitializeRoot(&root);
    self->rootId = root.id;
    struct IdCounter { uint32_t unknown00, next; };
    IdCounter* const counter = game::typeIdGetCounterSingleton<IdCounter*>();
    self->id = counter->next++;
}

// lets go of the scene nodes of the whole tree; a text widget drops its
// letters too
inline void __fastcall releaseSceneNodes(GuiWidget* self, int /*edx*/) {
    for (const WidgetListNode* node = self->children.head->next; node != self->children.head; node = node->next) releaseNodes(node->widget);
    const void* const textClass = game::guiTextGetClassDescriptor();
    if (vcall<bool, 0x0C>(self, textClass)) game::guiTextWidgetReleaseGlyphNode(self);   // is it of that class?
    if (self->sceneNode != nullptr) {
        unlinkAndReleaseNode(self->sceneNode);
        self->sceneNode = nullptr;
    }
}

// takes the child's node out of the scene tree and the child out of the parent's list
inline void detach(GuiWidget* parent, GuiWidget* child) {
    if (child->sceneNode != nullptr) {
        setNodeParent(child->sceneNode, nullptr);
        setNodeRoot(child->sceneNode, 0);
        if (parent->sceneNode != nullptr) unlinkChildNode(parent->sceneNode, child->sceneNode);
    }
    const PageSlot removed = child;
    game::guiWidgetListRemoveMatchingValues(&parent->children, &removed);                // std::list::remove
    child->parent = nullptr;
}

inline void __fastcall detachChild(GuiWidget* self, int /*edx*/, GuiWidget* child) {
    if (child != nullptr) detach(self, child);
}

// children first, then x of an anchored widget moves outwards on a wide screen
inline void __fastcall applyWideScreenLayout(GuiWidget* self, int /*edx*/) {
    const WidgetListNode* node = self->children.head->next;
    for (uint32_t left = self->children.size; left != 0; --left, node = node->next) game::guiWidgetApplyWideScreenLayout(node->widget);

    constexpr float wideScreenShift = 0.14166668f;
    const int32_t anchor = self->wideScreenAnchor;                        // 1 = left side, 2 = right side
    if (anchor == 0 || !display()->wideScreen) self->position.x = self->layoutX;
    else if (anchor == 1) self->position.x = self->layoutX - wideScreenShift;
    else if (anchor == 2) self->position.x = self->layoutX + wideScreenShift;

    if (self->handler != 0) vcall<void, 0x1C>(ptr<void>(self->handler));
    recomposeLocalTransform(self);
    refreshLocalBounds(self);
    vcall<void, 0x24>(self);                                              // layout finished; does nothing in the base class
}

// children before their parent; the nearest widget (smaller z, the first one of equals) whose
// rectangle holds the pointer becomes the result
inline void __fastcall hitTestRecursive(GuiWidget* self, int /*edx*/, const Vec3* parentOrigin) {
    const float pivotX = self->pivot[0] * self->size[0];
    const float pivotY = self->pivot[1] * self->size[1];
    const float x = self->position.x + parentOrigin->x;
    const float y = self->position.y + parentOrigin->y;
    const float z = self->position.z + parentOrigin->z;
    const Vec3 origin = {x - pivotX, y - pivotY, z};
    for (const WidgetListNode* node = self->children.head->next; node != self->children.head; node = node->next)
        if (isVisible(node->widget)) game::guiWidgetHitTestRecursive(node->widget, &origin);

    if (!self->handlesInput || self->flag77) return;
    float left = origin.x, top = origin.y;
    float right = origin.x + self->size[0], bottom = origin.y + self->size[1];
    vcall<void, 0x64>(self, &left, &top, &right, &bottom);                // the class may change the rectangle
    left += self->hitOffset[0];
    top += self->hitOffset[1];
    right += self->hitOffset[0];
    bottom += self->hitOffset[1];

    const float* const clip = self->hitClip;                              // left, right, top, bottom limits; 0 = none
    if (clip[0] != 0.0f && clip[0] > right) return;
    if (clip[1] != 0.0f && left > clip[1]) return;
    if (clip[2] != 0.0f && clip[2] > bottom) return;
    if (clip[3] != 0.0f && top > clip[3]) return;

    HitTest& hit = hitTest();
    const bool inside = hit.pointer.x >= left && right >= hit.pointer.x && hit.pointer.y >= top && bottom >= hit.pointer.y;
    if (inside && hit.depth > origin.z) {
        hit.widget = self;
        hit.depth = origin.z;
    }
}

// a copy with its own clone of the scene node, without children and animations. layoutX, the press
// time and the clock are not copied (they stay what the memory held)
inline GuiWidget* __fastcall copyConstruct(GuiWidget* self, int /*edx*/, const GuiWidget* from) {
    self->value04 = 1;
    self->vtable = game::kGuiWidgetCopyVtable;
    self->position = from->position;
    for (int i = 0; i < 2; ++i) self->pivot[i] = from->pivot[i];
    for (int i = 0; i < 2; ++i) self->size[i] = from->size[i];
    for (int i = 0; i < 2; ++i) self->scale[i] = from->scale[i];
    for (int i = 0; i < 2; ++i) self->hitOffset[i] = from->hitOffset[i];
    for (int i = 0; i < 4; ++i) self->hitClip[i] = from->hitClip[i];
    self->value48 = from->value48;
    self->sceneNode = nullptr;
    self->colour = from->colour;
    self->cloneFlagsIndex = from->cloneFlagsIndex;
    self->children.head = game::guiListAllocateSentinel(&self->children);
    self->children.size = 0;
    self->parent = from->parent;
    self->flag74 = from->flag74;
    self->flag75 = from->flag75;
    self->flag76 = 1;
    self->flag77 = from->flag77;
    self->handlesInput = from->handlesInput;
    self->doubleClickMode = from->doubleClickMode;
    self->flag84 = from->flag84;
    self->timedEntries = {nullptr, 0, 0};
    self->value94 = from->value94;
    for (int i = 0; i < 8; ++i) self->valueA4[i] = from->valueA4[i];
    self->valueC4 = from->valueC4;
    self->hovered = from->hovered;
    self->valueD8 = from->valueD8;
    self->handler = from->handler;
    self->wideScreenAnchor = from->wideScreenAnchor;
    const uint32_t* const cloneFlags = ptr<const uint32_t>(game::kCloneFlags);
    SceneNode* const node = vcall<SceneNode*, 0x10>(from->sceneNode, cloneFlags[from->cloneFlagsIndex], 0);
    self->sceneNode = node;
    if (node != nullptr) node->flags138 &= ~3u;
    return self;
}

// destructor: scene nodes, children, place in the parent, animations, the memory of both containers.
// The game's array template also handles negative sizes and growing; neither can happen here
inline void __fastcall destroyWidget(GuiWidget* self, int /*edx*/) {
    self->vtable = game::kGuiWidgetCopyVtable;
    game::guiWidgetReleaseSceneNodes(self);
    while (self->children.size != 0) {                                    // a deleted child takes itself out of the list
        const WidgetListNode* const head = self->children.head;
        const WidgetListNode* const front = head->next;
        if (front == head) break;                                         // damaged list: the game ends the program
        if (front->widget != nullptr) deleteWidget(front->widget);
    }
    if (self->parent != nullptr) detach(self->parent, self);
    if (self->sceneNode != nullptr) {
        unlinkAndReleaseNode(self->sceneNode);
        self->sceneNode = nullptr;
    }

    PtrArray<TimedEntry>& entries = self->timedEntries;
    for (int32_t i = 0; i < entries.size; ++i) {
        Ptr32<TimedEntry>& slot = entries.data[i];
        if (slot == nullptr) continue;
        vcall<void, 0x00>(slot, 1);
        slot = nullptr;
    }
    entries.size = 0;
    game::freeArray(static_cast<Ptr32<TimedEntry>*>(entries.data));

    WidgetList& children = self->children;
    WidgetListNode* node = children.head->next;
    children.head->next = children.head;
    children.head->prev = children.head;
    children.size = 0;
    while (node != children.head) {
        WidgetListNode* const next = node->next;
        freeMemory(node);
        node = next;
    }
    freeMemory(children.head);
    children.head = nullptr;
    self->vtable = game::kRefCountedVtable;                                              // base class: reference counted object
    game::refCountedDestroyBase(self);
}

// deleting destructor: bit 0 of `flags` = give the memory back to the widget pool
inline GuiWidget* __fastcall deleteWidgetBase(GuiWidget* self, int /*edx*/, uint32_t flags) {
    game::guiWidgetDestroyBase(self);
    if (flags & 1) game::guiWidgetPoolFree(ptr<void>(game::kGuiWidgetPool), self);
    return self;
}

// names of all parents and the own one, joined with the separator of the game
inline NativeString* __fastcall getQualifiedName(const GuiWidget* self, int /*edx*/, NativeString* out) {
    const auto copyFrom = [out](const NativeString* from) {
        out->length = 0;
        out->text = nullptr;
        if (out == from) return;
        resizeString(out, from->length, true);
        if (from->length != 0 && out->text != nullptr) std::memcpy(out->text, from->text, out->length);
    };
    if (self->parent == nullptr) {
        copyFrom(widgetName(self));
        return out;
    }
    NativeString separator, parentName, prefix, full;
    makeString(&separator, ".");
    const NativeString* const above = game::guiWidgetGetQualifiedName(self->parent, &parentName);
    const NativeString* const before = concat(above, &prefix, &separator);
    copyFrom(concat(before, &full, widgetName(self)));
    releaseString(full);
    releaseString(prefix);
    releaseString(parentName);
    releaseString(separator);
    return out;
}

}  // namespace gui::gui_manager_widget
