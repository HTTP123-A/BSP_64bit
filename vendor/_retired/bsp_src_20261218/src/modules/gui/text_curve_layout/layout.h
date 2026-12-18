// layout.h - layout, layers, scroll bars, grids
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::text_curve_layout {

// ---- layout

// GuiWidget_FitRelativeToSource (78 instructions; ecx = the widget measured, edx = the widget placed on it):
// gives 'placed' the padded size of 'reference' (or the given width) and puts it at the same place, 1 further in depth
inline void __fastcall fitRelativeToSource(GuiWidget* reference, GuiWidget* placed, float width) {
    const Vec2 padding{0.02f, 0.0f};
    Vec2 size, offset;
    game::guiWidgetMeasurePaddedRelativeBounds(reference, &size, &offset, &padding, width);
    if (width > 0.0f) size.x = width;
    vcall<void, 0x58>(placed, &size);                                   // SetSize
    const float referenceX = reference->size[0] * reference->pivot[0];
    const float referenceY = reference->size[1] * reference->pivot[1];
    const float placedX = placed->size[0] * placed->pivot[0];
    const float placedY = placed->size[1] * placed->pivot[1];
    const float moveX = placedX - referenceX + offset.x;
    const float moveY = placedY - referenceY + offset.y;
    Vec3 scratch;
    const Vec3* const position = resolvedPosition(reference, &scratch);
    const Vec3 target{position->x + moveX, position->y + moveY, position->z + 1.0f};
    game::guiWidgetSetResolvedPosition(placed, &target);
}

struct TextIconPair {
    uint32_t vtable;                                        // guess
    Ptr32<GuiWidget> icon;                                  // +04
    uint8_t unknown08[8];
    float extraHeight;                                      // +10
};
static_assert(offsetof(TextIconPair, extraHeight) == 0x10);

// makes the icon as high as the text and centres it on the text
inline void __fastcall layoutTextIconPair(TextIconPair* self, int /*edx*/, GuiWidget* text) {
    constexpr int32_t kTextWidget = 3;
    float height = widgetSize(text)->y + self->extraHeight;
    if (vcall<int32_t, 0x5C>(text) == kTextWidget) height = game::textContextGetNormalizedTextHeight(text) + self->extraHeight;
    game::guiFrameBoxSetIconExtent(self, static_cast<GuiWidget*>(self->icon), -1.0f, height * 1.3333334f);
    const float half = (widgetSize(self->icon)->y - height) * 0.5f;
    const float y = game::guiWidgetGetLocalPosition(text)->y + half - height / 6.0f;
    game::guiWidgetSetLocalY(static_cast<GuiWidget*>(self->icon), y);
}

// ---- layer

inline NativeString* __fastcall getLayerName(GuiLayer* self, int /*edx*/) { return &self->name; }

inline void __fastcall onLayerAttached(GuiLayer* /*self*/, int /*edx*/) {}

// a property travels as pairs of kind and value: its name, where it goes, its default
constexpr uint32_t kTextProperty = 0, kIntProperty = 1, kFloatProperty = 2, kVec2Property = 6;

inline void __fastcall readLayerProperties(GuiLayer* self, int /*edx*/, void* reader) {
    int32_t priority;
    vcall<void, 0xC>(reader, kTextProperty, ptr<const char>(game::kPriorityName), kIntProperty, &priority, kIntProperty, 0);
    self->priority = priority;
    self->currentPriority = priority;
    vcall<void, 0xC>(reader, kTextProperty, ptr<const char>(game::kRenderOrderName), kFloatProperty, &self->renderOrder, kFloatProperty, 0.0f);
    vcall<void, 0x78>(self);
    game::nodePropagateRootRegistration(static_cast<SceneNode*>(self->sceneNode), self->sceneRoot);
    const Vec3 origin{0.0f, 0.0f, 0.0f};
    game::guiWidgetSetLocalPositionAndBounds(self, &origin);
    game::guiWidgetReadPropertiesAndChildren(self, reader);
}

inline GuiLayer* __fastcall copyConstructLayer(GuiLayer* self, int /*edx*/, const GuiLayer* from) {
    game::guiWidgetCopyConstruct(self, from);
    self->vtable = game::kGuiLayerVtable;
    self->sceneRoot = from->sceneRoot;
    self->cameraStore = from->cameraStore;
    self->sharesCamera = from->sharesCamera;
    self->valueF8 = from->valueF8;
    self->priority = from->priority;
    constructString(&self->name, &from->name);
    self->value108 = 0;
    self->value10C = 0.1f;
    self->value110 = 1000.0f;
    self->value114 = 1.0f;
    self->currentPriority = 0;
    self->renderOrder = 0.0f;
    self->flag120 = from->flag120;
    self->flag121 = from->flag121;
    game::guiLayerAcquireCameraStore(self);
    if (self->sharesCamera != 0) self->cameraStore->users += 1;
    return self;
}

// ---- scroll bar and scroll area

// the value within its limits, then the slider is moved (virtual 7Ch)
inline void __fastcall setScrollbarValue(GuiScrollbar* self, int /*edx*/, float value) {
    if (self->minimum > value) self->value = self->minimum;
    else if (value > self->maximum) self->value = self->maximum;
    else self->value = value;
    vcall<void, 0x7C>(self);
}

// looks its parts up (the answers are not used) and goes to the minimum
inline void __fastcall onScrollbarLoaded(GuiScrollbar* self, int /*edx*/) {
    { const TempString name("_BackArrow_Icon"); findChildBySuffix(self, &name);
}
    { const TempString name("_ForwArrow_Icon"); findChildBySuffix(self, &name); }
    { const TempString name("_Background_Icon"); findChildBySuffix(self, &name); }
    { const TempString name("_Slider_Icon"); findChildBySuffix(self, &name); }
    game::guiScrollbarSetValue(self, self->minimum);
    game::guiWidgetDeactivateAndRefreshBounds(self);
}

// offset between (size - content size) and 0, then the content is moved
inline void __fastcall setScrollOffset(GuiGrid* self, int /*edx*/, float x, float y) {
    self->offset[0] = x;
    self->offset[1] = y;
    const float lowestX = -(self->contentSize[0] - self->size[0]);
    if (x > 0.0f) self->offset[0] = 0.0f;
    else if (lowestX > x) self->offset[0] = lowestX;
    const float lowestY = -(self->contentSize[1] - self->size[1]);
    if (y > 0.0f) self->offset[1] = 0.0f;
    else if (lowestY > y) self->offset[1] = lowestY;
    setLocalXY(self->visualGroup, self->offset[0], self->offset[1]);
    vcall<void, 0x7C>(self);
}

// ---- grid

inline void __fastcall describeGridProperties(GuiGrid* self, int /*edx*/, void* description) {
    game::guiWidgetDescribeProperties(self, description);
    vcall<void, 0xC>(description, kTextProperty, ptr<const char>(game::kCellSizeName), kVec2Property, &self->cellSize[0]);
}

inline GuiWidget* findGridScrollbar(GuiGrid* self, uint32_t suffix) {
    const NamedString name(ptr<const char>(suffix));
    return findChildBySuffix(self, &name);
}

// puts the scroll bars at the right and the lower edge
inline void __fastcall onGridLoaded(GuiGrid* self, int /*edx*/) {
    if (self->size[0] == 0.0f || self->size[1] == 0.0f) return;
    GuiWidget* const vertical = findGridScrollbar(self, game::kVerticalScrollbar);
    if (vertical != nullptr) setLocalXY(vertical, self->size[0], 0.0f);
    GuiWidget* const horizontal = findGridScrollbar(self, game::kHorizontalScrollbar);
    if (horizontal != nullptr) setLocalXY(horizontal, 0.0f, self->size[1]);
}

// places all cells, notes the size of the content and the range of the scroll bars
inline void __fastcall layoutGridCells(GuiGrid* self, int /*edx*/) {
    float x = 0.0f, y = 0.0f;
    for (GridColumn* column = self->columns.first; column != self->columns.last; ++column) {
        y = 0.0f;
        for (Ptr32<GuiWidget>* cell = column->cells.first; cell != column->cells.last; ++cell) {
            GuiWidget* const widget = *cell;
            if (widget != nullptr) setLocalXY(widget, x, y);
            y = self->cellSize[1] + y;
        }
        x = x + column->width;
    }
    self->contentSize[0] = x;
    self->contentSize[1] = y;                                           // the height of the last column
    GuiWidget *horizontal, *vertical;
    { const TempString name("_Horizontal_Scrollbar"); horizontal = findChildBySuffix(self, &name); }
    { const TempString name("_Vertical_Scrollbar"); vertical = findChildBySuffix(self, &name); }
    if (horizontal != nullptr) game::guiScrollbarSetMaximum(horizontal, self->contentSize[0] - self->size[0]);
    if (vertical != nullptr) game::guiScrollbarSetMaximum(vertical, self->contentSize[1] - self->size[1]);
}

inline GuiGrid* __fastcall copyConstructGrid(GuiGrid* self, int /*edx*/, const GuiGrid* from) {
    game::guiWidgetCopyConstruct(self, from);
    self->vtable = game::kGuiGridCopyVtable;
    game::gridColumnVectorCopyConstruct(&self->columns, &from->columns);
    self->cellSize[0] = from->cellSize[0];
    self->cellSize[1] = from->cellSize[1];
    self->flag10C = from->flag10C;
    self->offset[0] = from->offset[0];
    self->offset[1] = from->offset[1];
    self->contentSize[0] = from->contentSize[0];
    self->contentSize[1] = from->contentSize[1];
    const TempString name("Visual_Group");
    self->visualGroup = findChild(self, &name);
    return self;
}

}  // namespace gui::text_curve_layout
