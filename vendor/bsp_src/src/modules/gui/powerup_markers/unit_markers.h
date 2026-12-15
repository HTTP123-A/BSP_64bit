// unit_markers.h - places of the unit markers, start of the scene screen
#pragma once
#include "../gui_common.h"
#include "score_rows.h"

namespace gui::powerup_markers {

// ------------------------------------------------------------------------------------------------ scene init screen
struct HudSceneInitScreen {
    uint8_t unknown00[0x1C];
    Ptr32<GuiWidget> page, message;  // +1C, +20
    Colour messageColour;            // +24
};
static_assert(offsetof(HudSceneInitScreen, messageColour) == 0x24);

// loads the page "FE_sceneinit", hidden at first
inline void __fastcall registerSceneInitScreen(HudSceneInitScreen* self, int /*edx*/) {
    game::frontEndScreenRegister(self);
    {
        const TempString name("FE_sceneinit");
        void* const manager = guiManager();
        self->page = game::guiManagerLoadPage<GuiWidget*>(manager, static_cast<const NativeString*>(&name), 1, 0);
    }
    {
        const TempString name("Message_Text");
        self->message = findChild(self->page, &name);
    }
    Colour scratch;
    self->messageColour = *currentColour(self->message, &scratch);
    setVisible(self->page, false);
}

// ------------------------------------------------------------------------------------------------ unit markers
struct HudMarkerEntry {
    uint32_t vtable;
    uint8_t flag04, flag05, unknown06[2];
    Ptr32<GuiWidget> parts[6][4];    // +08
    Ptr32<GuiWidget> extra[7];       // +68 ... +80
};
static_assert(offsetof(HudMarkerEntry, extra) == 0x68 && sizeof(HudMarkerEntry) == 0x84);

inline void __fastcall hideAllWidgets(HudMarkerEntry* self, int /*edx*/) {
    self->flag04 = 0;
    self->flag05 = 0;
    for (const auto& group : self->parts)
        for (const Ptr32<GuiWidget>& part : group) setVisible(part, false);
    for (const Ptr32<GuiWidget>& widget : self->extra) setVisible(widget, false);
}

inline void deleteWidget(Ptr32<GuiWidget>* widget) {
    if (*widget == nullptr) return;
    vcall<void, 0x04>(*widget, 1);   // scalar deleting destructor
    *widget = nullptr;
}

inline void __fastcall destroyMarkerWidgets(HudMarkerEntry* self, int /*edx*/) {
    self->vtable = game::kHudUnitMarkerWidgetsVtable;
    for (auto& group : self->parts)
        for (Ptr32<GuiWidget>& part : group) deleteWidget(&part);
    const int32_t order[7] = { 0, 4, 5, 1, 6, 2, 3 };
    for (const int32_t i : order) deleteWidget(&self->extra[i]);
}

struct HudMarkersScreen {
    uint8_t unknown00[0x2C];
    float heading;                   // +2C: direction of the world's y axis on the screen, radians
    uint8_t unknown30[4];
    Vector<uint32_t> markedUnits;    // +34: addresses of units
    Vec2 viewCentre;                 // +44
};
static_assert(offsetof(HudMarkersScreen, markedUnits) == 0x34 && offsetof(HudMarkersScreen, viewCentre) == 0x44);

inline void __fastcall setViewCentre(HudMarkersScreen* self, int /*edx*/, float x, float y) {
    self->viewCentre.x = x;
    self->viewCentre.y = y;
}

inline bool __fastcall containsMarkedUnit(const HudMarkersScreen* self, int /*edx*/, uint32_t unit) {
    const Vector<uint32_t>& units = self->markedUnits;
    for (uint32_t i = 0; i < units.size(); ++i)
        if (units.first[i] == unit) return true;
    return false;
}

// limits of the screen a marker may reach, for 4:3 and for wide screens
inline float lowestX(bool wide) { return global<float>(wide ? game::kLeftEdgeX : game::kLeftLimitX); }
inline float highestX(bool wide) { return global<float>(wide ? game::kRightEdgeX : game::kRightLimitX); }
inline float lowestY() { return global<float>(game::kLowestY); }
inline float highestY() { return global<float>(game::kHighestY); }
constexpr float WIDE_FACTOR = 1.3333334f;
constexpr float QUARTER_TURN = 1.5707964f;

inline void __fastcall clampToScreenMargins(float* x, float* y) {
    const bool wide = wideScreen();
    const float wantedX = *x;
    *x = lowestX(wide) > wantedX ? lowestX(wide) : wantedX > highestX(wide) ? highestX(wide) : wantedX;
    const float wantedY = *y;
    *y = lowestY() > wantedY ? lowestY() : wantedY > highestY() ? highestY() : wantedY;
}

inline float signOf(float v) { return v < 0.0f ? -1.0f : v > 0.0f ? 1.0f : 0.0f; }

// where the line from the middle of the screen to the unit meets the margin, and its angle
inline void __fastcall projectOffscreenArrow(const Vec3* world, float* outX, float* outY, float* outAngle) {
    const void* const view = game::cameraGetViewMatrix(theGame()->cameraNode);
    Vec3 seen;
    game::vector3fTransformAffinePoint<void>(world, &seen, view);
    const float x = seen.x, y = seen.y * WIDE_FACTOR;
    *outAngle = static_cast<float>(arcTangent2(y, x));
    const float halfWidth = 0.5f - lowestX(wideScreen());
    const float halfHeight = 0.5f - lowestY();
    if (absolute(x) > 1e-5f && halfHeight > absolute(y) / absolute(x) * halfWidth) {                  // left or right margin
        *outX = signOf(x) * halfWidth + 0.5f;
        *outY = 0.5f - y / absolute(x) * halfWidth;
    } else {                                                                                             // top or bottom
        *outX = x / absolute(y) * halfHeight + 0.5f;
        *outY = 0.5f - halfHeight * signOf(y);
    }
}

// screen place of a point; true when it lies in front and within the margins
inline bool __fastcall projectAndClip(const Vec3* world, Vec2* out) {
    const uint32_t inside = game::cameraProjectWorldToScreen<uint32_t>(world, out, 1, 0);                   // bits 1 = x, 2 = y, 4 = depth (guess)
    const bool visible = (inside & 7) == 7;
    if (wideScreen()) {
        out->x = (out->x - 0.5f) * WIDE_FACTOR + 0.5f;
        if (!visible) {
            if ((inside & 6) != 6) return false;
            if (!(out->x > lowestX(true) && highestX(true) > out->x)) return false;                      // a wide screen shows more than the projection says
        }
    } else {
        if (!visible) return false;
        if (!(out->x > lowestX(false) && highestX(false) > out->x)) return false;
    }
    return out->y > lowestY() && highestY() > out->y;
}

// the world's y axis in front of the camera, as an angle on the screen
inline void __fastcall updateScreenHeading(HudMarkersScreen* self, int /*edx*/) {
    const CameraNode* const camera = theGame()->cameraNode;
    if ((camera->flags5C & 2) == 0) game::transformRefreshWorldMatrix(camera);
    const Vec3 ahead = { camera->worldPosition.x + camera->forward.x * 10.0f, camera->worldPosition.y + camera->forward.y * 10.0f,
        camera->worldPosition.z + camera->forward.z * 10.0f };
    const Vec3 above = { ahead.x + 0.0f, ahead.y + 1.0f, ahead.z + 0.0f };
    Vec3 aheadSeen, aboveSeen;
    game::cameraProjectWorldToScreen<uint32_t>(&ahead, &aheadSeen, 2, 0);
    game::cameraProjectWorldToScreen<uint32_t>(&above, &aboveSeen, 2, 0);
    const float dx = aboveSeen.x - aheadSeen.x, dy = aboveSeen.y - aheadSeen.y;
    if (dy * dy + dx * dx > 0.001f) self->heading = static_cast<float>(arcTangent2(dx, dy)) - QUARTER_TURN;
}

struct HudColourIconSet {
    uint32_t vtable;
    Ptr32<GuiWidget> yellow, white, coffee, blue, red;
};
static_assert(sizeof(HudColourIconSet) == 0x18);

inline void cloneIcon(Ptr32<GuiWidget>* icon, const GuiWidget* group, const char* name) {
    const TempString text(name);
    *icon = game::guiWidgetCloneSubtree(findChild(group, &text), 0);
}

// copies of the five icons in the page's "CLOSE_Group"
inline HudColourIconSet* __fastcall constructIconSet(HudColourIconSet* self, int /*edx*/, const GuiWidget* page) {
    self->vtable = game::kHudColourIconSetVtable;
    const GuiWidget* group;
    {
        const TempString name("CLOSE_Group");
        group = findChild(page, &name);
    }
    cloneIcon(&self->yellow, group, "Yellow_Icon");
    cloneIcon(&self->white, group, "White_Icon");
    cloneIcon(&self->coffee, group, "Coffe_Icon");
    cloneIcon(&self->blue, group, "Blue_Icon");
    cloneIcon(&self->red, group, "Red_Icon");
    return self;
}

struct MarkedThing { uint32_t unknown00[6]; int32_t kind; };
// one icon, pointing to the unit; a unit of the player's side has its own colour.
// A marker of kind 2 without such a unit has no icon (the game would crash). blinking: small icon that swings with time
inline void __fastcall showIconForKind(HudColourIconSet* self, int /*edx*/, float x, float y, float angle, const MarkedThing* marker, const Ptr32<Unit>* unit,
    uint8_t blinking, const void* selectedUnit) {
    angle = angle - QUARTER_TURN;
    game::hudMarkerClampToScreenMargins(&x, &y);
    setVisible(self->yellow, false);
    setVisible(self->white, false);
    setVisible(self->coffee, false);
    setVisible(self->red, false);
    setVisible(self->blue, false);
    const int32_t kind = marker->kind;
    const GuiWidget* icon = nullptr;
    if (kind == 0) icon = self->yellow;
    else if (kind == 1) icon = self->white;
    else if (kind == 3 || kind == 4 || kind == 5) icon = self->coffee;
    if (*unit != nullptr) {
        const int32_t side = (*unit)->side;
        if (side == theGame()->players[theGame()->localPlayer]->side) icon = side == 0 ? self->blue : self->red;
    }
    setVisible(icon, true);
    setRotation(icon, angle);
    Vec2 size;
    float alpha = 1.0f;
    if (blinking == 0) {
        if (*unit != nullptr && *unit == selectedUnit) size = { 0.053124f, 0.116666995f };
        else size = { 0.035416f, 0.077778f };
        setSize(icon, &size);
    } else {
        size = { 0.020833f, 0.027778f };
        setSize(icon, &size);
        alpha = global<float>(game::kAlpha) + 0.5f;                                                          // a value that swings with time (guess)
    }
    const Colour colour = { 1.0f, 1.0f, 1.0f, alpha };
    setColour(icon, &colour);
    game::guiWidgetSetLocalXYAndBounds(icon, x, y);
    setFrame(icon, blinking != 0 ? 2 : 1);
}

}  // namespace gui::powerup_markers
