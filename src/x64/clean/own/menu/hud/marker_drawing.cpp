// marker_drawing.cpp - puts the widgets of one marker into their places: four corners around a unit in view, or an arrow with texts beside it.
#include "../../shared/owners.h"
#include "marker_types.h"
#include "../aids/aa_hooks.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_marker_drawing";
namespace fn {
}  // namespace fn
constexpr Colour kWhite{1, 1, 1, 1}, kGrey{0.5f, 0.5f, 0.5f, 1};
constexpr Vec2 kNormalCorner{0.035416f, 0.077778f}, kBigCorner{0.053124f, 0.116666995f}, kSmallCorner{0.017708f, 0.038889f};
constexpr float kInFront = -23, kQuarterTurn = 1.57079637f, kHalfTurn = 3.14159274f;

template <class T> void hide(const Ref<T>& w) { show(w, false); }
void turn(Widget* w, float angle) { callVirtual(w, 17, {angle}); }
void setSize(Widget* w, Vec2 size) { callVirtual(w, 22, {&size}); }
void setLocalPlace(Widget* w, const Vec3& place) { call(exe::fn::widget::setLocalPlace, w, {&place}); }
void setPlace(Widget* w, const Vec3& place) { call(exe::fn::widget::setPlace, w, {&place}); }
void clampToScreen(float* x, float* y) { callRegisters(exe::fn::hud::clamp, x, y); }
Widget* childOf(const Ref<Widget>& w, const char* name) { const OwnedString text(name); return call<Widget*>(exe::fn::widget::findChild, w, {&text, 1}); }
float widthOfText(const Widget* text) { return field<float>(text, 0x114) / 960.0f; }
bool isNear(const Unit* unit) { return owners::playerObject<hot::Ref<Unit>>().get() && call<bool>(exe::fn::hud::isNear, hudScreen(0x48), {unit}); }
s32 iconOf(const Unit* unit) { return callRegisters<s32>(exe::fn::hud::iconOfUnit, partyOf(unit), 0); }
bool isOut(const Unit* unit) { return is(unit, kCanBeOut) && unit->isOut; }                               // drawn in grey
bool sameSize(const Vec2& a, const Vec2& b) { return a.x == b.x && a.y == b.y; }

// ours [aa_aids] label: the distance and altitude of an enemy plane, bright when the AA guns in hand reach it, dark when not
void colourByReach(Widget* text, const Unit* unit) { if (float c[3]; ::aa_aids::hooks.colour && ::aa_aids::hooks.colour(unit, c)) setColour(text, {c[0], c[1], c[2], 1}); }

// ---- a box
void hideCorners(Marker* m, Vec2* corners) {                              // and the corners come back to the size and the places they may have
    for (auto& group : m->closeParts)
        for (int i = 0; i < 4; ++i) {
            Widget* part = group[i].get();
            show(part, false);
            if (sameSize(part->size, kNormalCorner) || sameSize(part->size, kBigCorner)) setSize(part, kSmallCorner);
            clampToScreen(&corners[i].x, &corners[i].y);
        }
}
float pulseOf(s32 colour, bool isStrong) {
    const float pulse = global<float>(exe::var::settingsObject + 0x80);
    return colour >= 2 && colour <= 4 ? pulse + 0.5f : isStrong ? pulse + 0.29f : pulse;
}
void drawCorners(Marker* m, const Vec2* corners, s32 colour, bool isChosen, bool isStrong) {
    const s32 picture = isChosen ? 1 : m->isPoint ? 2 : 0;
    for (int i = 0; i < 4; ++i) {
        Widget* part = m->closeParts[colour][i].get();
        if (m->isPoint && i) { show(part, false); continue; }
        show(part, true);
        setLocalPlace(part, {corners[i].x, corners[i].y, 0});
        setFrame(part, picture);
        turn(part, m->isPoint ? 0.0f : static_cast<float>(i) * kQuarterTurn + (isChosen ? -2.3561945f : 0.0f));
        setColour(part, {1, 1, 1, m->isPlain && !isChosen ? pulseOf(colour, isStrong) : 1.0f});
    }
}
void drawDetails(Marker* m, const Unit* unit, const String* distance, float health, const Colour& healthColour) {       // below the name: icon, distance, health
    const bool near = isNear(unit);
    show(m->distance, true);
    call(exe::fn::widget::setTextSource, m->distance, {distance, 1});
    setColour(m->distance.get(), near ? Colour{1, 1, 1, 0.9f} : Colour{0.9f, 0.9f, 0.9f, 0.7f});
    colourByReach(m->distance.get(), unit);
    const Vec3 name = placeOf(m->device.get());
    const float halfName = widthOfText(m->device.get()) * 0.5f;
    setPlace(m->distance.get(), {name.x, name.y, -3});
    const Vec3 below = placeOf(m->distance.get());
    const float halfDistance = widthOfText(m->distance.get()) * 0.5f;
    const bool nameIsWider = halfName > halfDistance;                     // icon and health stand beside the wider text
    const float middle = nameIsWider ? name.x : below.x, y = nameIsWider ? name.y : below.y, half = nameIsWider ? halfName : halfDistance;

    show(m->type, true);
    setFrame(m->type.get(), iconOf(unit));
    const Vec2 icon = m->type->size;
    setPlace(m->type.get(), {middle - half - icon.x * 0.5f, icon.y / 1.6f + y, 1});
    setColour(m->type.get(), kWhite);
    const Vec3 right{half + middle + 0.01f, y + 0.05f, kInFront};
    show(m->healthBack, true);
    setPlace(m->healthBack.get(), right);
    setColour(m->healthBack.get(), kWhite);
    show(m->health, true);
    setPlace(m->health.get(), right);
    setColour(m->health.get(), healthColour);
    setSize(m->health.get(), {m->health->size.x, m->healthBack->size.y * health});
    if (isOut(unit)) for (const Ref<Widget>* w : {&m->distance, &m->device, &m->type, &m->healthBack, &m->health}) setColour(w->get(), kGrey);
}
// corners: left top, left bottom, right bottom, right top, middle
void drawBox(Marker* m, Vec2* corners, s32 colour, bool isChosen, bool nameIsAbove, const char* name, const Unit* unit, String distance, float health, float r, float g, float b, float a, bool isStrong) {
    const bool isBuilding = unit && is(unit, kBuilding);
    for (const Ref<Widget>* w : {&m->health, &m->healthBack, &m->distance, &m->type}) hide(*w);
    hideCorners(m, corners);
    const float middle = (corners[2].x + corners[1].x) * 0.5f;
    setPlace(m->device.get(), {middle, nameIsAbove ? corners[0].y - 0.04f : corners[2].y + 0.01f + 0.05f, -1});
    bool hasDetails = false;
    if (isBuilding) {
        Widget* building = m->building.get();
        setScale(building, {1, 1});
        show(building, true);
        setLocalPlace(building, {corners[4].x, corners[4].y, 0});
        setFrame(childOf(m->building, "commandbuilding_Icon"), unit->party);
        for (const Ref<Widget>& part : m->closeParts[colour]) show(part, isChosen);
        hasDetails = owners::playerObject<hot::Ref<Unit>>().get() != unit;
    } else {
        hide(m->building);
        for (const Ref<Widget>& part : m->closeParts[colour]) show(part, true);
        if (m->isPlain) {
            for (const Ref<Widget>* w : {&m->health, &m->distance, &m->type, &m->device, &m->healthBack}) hide(*w);
            name = nullptr;
        } else {
            show(m->device, true);
            hasDetails = !nameIsAbove;
            if (hasDetails) for (const Ref<Widget>* w : {&m->health, &m->distance, &m->type, &m->healthBack}) show(*w, true);
        }
    }
    hide(m->side);
    if (!isBuilding || !m->isPlain) drawCorners(m, corners, colour, isChosen, isStrong);
    if (name) {
        show(m->device, *name != 0);
        setTextAt(m->device.get(), name);
        setColour(m->device.get(), kWhite);
    }
    if (hasDetails && isBuilding && m->isPlain) { isNear(unit); for (const Ref<Widget>* w : {&m->distance, &m->type, &m->healthBack, &m->health}) hide(*w); }
    else if (hasDetails) drawDetails(m, unit, &distance, health, {r, g, b, a});
    distance.destroy();
}

// ---- an arrow: the texts go around it, so that they stay on the screen
Vec2 placeOfTexts(float x, float y, float angle, float nameWidth, float gap) {
    constexpr float kUp = 2.4238f, kRight = 0.7423f, kDown = -2.4009f;
    if ((angle > kUp && angle <= kHalfTurn) || (angle >= -kHalfTurn && angle <= kDown)) {                 // left edge
        const float turned = angle > kUp ? angle - kUp : kHalfTurn + angle + 0.717792741f;
        return {x + 0.06f, (1 - turned / 1.45848548f) * 0.05f + y};
    }
    if (angle >= kRight && angle < kUp) return {x - nameWidth * 0.5f + (angle - kRight) * 0.05f / 1.6815f - 0.02f, y + 0.09f};
    if (angle >= -kRight && angle < kRight) return {x - nameWidth - gap - 0.01f, (angle + kRight) * 0.05f / 1.4846f + y};
    if (angle >= kDown && angle < -kRight) return {x - nameWidth * 0.5f + (-angle - kRight) * 0.05f / 1.6586f - 0.02f, y - 0.046f};
    return {x, y};
}
void drawPointer(Marker* m, const Unit* unit, float x, float y, float angle, s32 colour, float r, float g, float b, float a, const char* name, String distance, float health, bool isBig) {
    clampToScreen(&x, &y);
    for (const Ref<Widget>* w : {&m->building, &m->health, &m->distance, &m->type, &m->device, &m->healthBack}) hide(*w);
    for (auto& group : m->closeParts) for (Ref<Widget>& part : group) hide(part);
    const bool isBuilding = is(unit, kBuilding);
    Widget* arrow = m->closeParts[colour][0].get();
    show(arrow, true);
    setFrame(arrow, 1);
    show(m->side, true);
    turn(arrow, angle - kQuarterTurn);
    setColour(arrow, kWhite);
    setLocalPlace(arrow, {x, y, isBig ? -1.0f : 0.0f});
    if (isBig) setSize(arrow, kBigCorner);

    Widget* nameText = childOf(m->side, "Unit_name_Text");
    Widget* distanceText = childOf(m->side, "Distance_Text");
    Widget* bar = childOf(m->side, "HP_Icon");
    Widget* barBack = childOf(m->side, "HP_BG_Icon");
    Widget* type = childOf(m->side, "type_Icon");
    show(distanceText, true);
    { const OwnedString text(distance.view()); call(exe::fn::widget::setTextSource, distanceText, {&text, 1}); }
    setColour(distanceText, isNear(unit) ? kWhite : kGrey);
    colourByReach(distanceText, unit);
    setTextAt(nameText, name);
    setColour(nameText, kWhite);
    show(type, !isBuilding);
    setFrame(type, iconOf(unit));
    setColour(type, kWhite);
    setSize(bar, {bar->size.x, barBack->size.y * health});
    setColour(bar, {r, g, b, a});
    const Vec3 start = placeOf(nameText);
    const float width = widthOfText(nameText);
    setPlace(distanceText, {width * 0.5f + start.x, start.y + 0.02f, start.z});
    const Vec3 behindName = placeOf(nameText), right{behindName.x + width + 0.01f, behindName.y + 0.03f, kInFront};
    setPlace(barBack, right);
    setAlpha(barBack, 0.4f);
    setColour(barBack, kWhite);
    setPlace(bar, right);
    const Vec2 texts = placeOfTexts(x, y, angle, width, isBuilding && !isBig ? 0.03f : 0.051f);
    setLocalPlace(m->side.get(), {texts.x, texts.y, isBig ? 1.0f : 0.0f});
    if (isBuilding) {
        show(m->building, true);
        setLocalPlace(m->building.get(), placeOf(type));
        hide(m->type);
        Widget* icon = childOf(m->building, "commandbuilding_Icon");
        show(icon, true);
        setFrame(icon, unit->party);
        setPlace(icon, placeOf(type));
        show(m->side, isBig);
    }
    if (isOut(unit)) for (Widget* w : {distanceText, nameText, type, barBack, bar}) setColour(w, kGrey);
    distance.destroy();
}

x32::Rep rows[] = {
    MENU_ROW(0x63C620, drawBox),
    MENU_ROW(0x63D1E0, drawPointer),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_0063C620 = &x32::FnT<decltype(&::menu::drawBox)>::adapt<x32::CC_THISCALL, &::menu::drawBox>; extern "C" void k3_0063C620(x32::Cpu& c) { k3a_0063C620(c); }   // K3 direct target (batch 6: adapter of this module)
