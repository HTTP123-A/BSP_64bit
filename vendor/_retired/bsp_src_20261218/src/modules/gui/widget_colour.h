// widget_colour.h - colour and layout leaves of GuiWidget
#pragma once
#include "gui_types.h"

namespace gui::widget_colour {

// the diffuse colour of the first material of the widget's generated mesh, nullptr when the node has no mesh or no element
inline Colour* drawnColour(const GuiWidget* self) {
    if (hasGeometry(self->sceneNode) == 0) return nullptr;
    if (meshElementCount(geometry(self->sceneNode, 0)) == 0) return nullptr;
    const void* const element = meshElement(geometry(self->sceneNode, 0), 0);
    return materialDiffuse(materialOf(element), 0);
}

// the colour the widget is drawn with now; without a mesh the colour it was given
inline Colour* __fastcall getCurrentColour(const GuiWidget* self, int /*edx*/, Colour* out) {
    const Colour* const drawn = drawnColour(self);
    *out = drawn ? *drawn : self->colour;
    return out;
}

inline void __fastcall setColour(GuiWidget* self, int /*edx*/, const Colour* colour) {
    self->colour = *colour;
    if (Colour* const drawn = drawnColour(self)) *drawn = *colour;
}

}  // namespace gui::widget_colour
