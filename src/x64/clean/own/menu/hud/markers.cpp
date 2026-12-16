// markers.cpp - the marks that the HUD draws around units: a box around a unit in view, an arrow at the edge of the screen for the others, with name, distance and health.
#include "marker_types.h"

namespace menu {
namespace {
constexpr char kModule[] = "menu_markers";
namespace fn {
constexpr u32 kIsLow = game::exe::fn::submarine::isLow, kProject = game::exe::fn::hud::project, kProjectArrow = game::exe::fn::hud::projectArrow, kBounds = game::exe::fn::hud::bounds, kAddUnitMarker = game::exe::fn::hud::addUnitMarker, kFreeArrow = game::exe::fn::hud::freeArrow, kShowArrow = game::exe::fn::hud::showArrow;
constexpr u32 kEmitBox = game::exe::fn::hud::emitBox, kEmitPointer = game::exe::fn::hud::emitPointer, kUpdateLead = game::exe::fn::hud::updateLead, kPlayerUnit = game::exe::fn::hud::playerUnit, kNameFor = game::exe::fn::side::nameFor, kRelation = game::exe::fn::side::relation, kIsTarget = game::exe::fn::hud::isTarget, kTargetOrder = game::exe::fn::hud::targetOrder;
constexpr u32 kHealth = game::exe::fn::entity::health, kIsLeader = game::exe::fn::plane::isLeader, kIsInSight = game::exe::fn::entity::isInSight, kLength = game::exe::fn::math::length, kFindChild = game::exe::fn::widget::findChild, kClone = game::exe::fn::widget::clone;
}  // namespace fn
// ---- making the widgets
Widget* cloneOf(Widget* page, const char* name) {
    const OwnedString text(name);
    return call<Widget*>(fn::kClone, call(fn::kFindChild, page, {&text, 1}), {0});
}
Marker* constructMarker(Marker* m, Widget* page) {
    m->table = game::exe::vtable::Marker;
    const OwnedString name("CLOSE_Group");
    auto* close = call<Widget*>(fn::kFindChild, page, {&name, 1});
    for (u32 kind = 0; kind < game::limits::kMarkerColours; ++kind)
        for (Ref<Widget>& part : m->closeParts[kind]) { setRef(part, cloneOf(close, object<char>(game::exe::var::hud::markerColourNames + 4 * kind))); show(part, false); }
    setRef(m->health, cloneOf(page, "HPCsik_Icon"));
    setRef(m->healthBack, cloneOf(page, "HPCsikBack_Icon"));
    setRef(m->device, cloneOf(page, "DeviceMarker_Text"));
    setRef(m->distance, cloneOf(page, "DistanceMarker_Text"));
    setRef(m->type, cloneOf(page, "type_Icon"));
    setRef(m->side, cloneOf(page, "sidemarker_Group"));
    setRef(m->building, cloneOf(page, "commandbuilding_Group"));
    return m;
}
struct FogMarker { u32 table; Ref<Widget> icon; };
FogMarker* constructFogMarker(FogMarker* m, Widget* page) {
    m->table = game::exe::vtable::FogMarker;
    setRef(m->icon, cloneOf(page, "BefogoMarker_Icon"));
    show(m->icon, true);
    return m;
}
Marker* nextMarker(Markers* all, u8 isPlain) {                            // used ones of the frame before are taken again
    if (all->used == all->markers.size()) {
        Ref<Marker> made;
        setRef(made, constructMarker(static_cast<Marker*>(allocate(sizeof(Marker))), all->page.get()));
        all->markers.append(made);
    }
    Marker* m = all->markers[all->used++].get();
    m->isPlain = isPlain;
    return m;
}

// ---- what is written at a marker
Colour* healthColour(Colour* to, float health) {                          // 0 red, half yellow, 1 green
    constexpr Colour kGreen{0.392156869f, 0.909803927f, 0.145098045f, 1}, kYellow{0.992156863f, 0.941176474f, 0.125490203f, 1}, kRed{0.843137264f, 0.168627456f, 0.168627456f, 1};
    const bool isUpper = health > 0.5f;
    const Colour &low = isUpper ? kYellow : kRed, &high = isUpper ? kGreen : kYellow;
    const float share = isUpper ? (health - 0.5f) * 2 : health * 2, rest = 1 - share;
    *to = {high.r * share + low.r * rest, high.g * share + low.g * rest, high.b * share + low.b * rest, high.a * share + low.a * rest};
    return to;
}
float distanceTo(const Unit* unit, const Unit* from) {
    const Vec3 own = placeOfUnit(from), other = placeOfUnit(unit), between{other.x - own.x, other.y - own.y, other.z - own.z};
    return callFloat(fn::kLength, &between);
}
Unit* ownUnit() { return object<Unit>(calls::kControlledUnit); }
void writeDistance(void*, String* to, const Unit* unit) {                 // "3.4 km": one digit behind the point. The game counts 100 m as a kilometre
    to->assign(std::string_view());
    if (!ownUnit() || !unit) return;
    float distance = distanceTo(unit, ownUnit());
    if (distance == 0) return;
    const bool inMiles = global<u8>(calls::kSettings + 8) != 0;
    distance /= inMiles ? 185.2f : 100.0f;
    const s32 all = static_cast<s32>(distance);
    s32 whole = all / 10, tenths = all % 10;
    if (distance - static_cast<float>(all) > 0.5f) ++tenths;
    if (tenths == 10) { ++whole; tenths = 0; }
    to->appendNumber(whole);
    to->append(&global<char>(game::exe::var::strings::dot));
    to->appendNumber(tenths);
    to->append(&global<char>(game::exe::var::strings::bar));
    to->append(inMiles ? "globals.mile" : "globals.kilometer");
}
template <class T> T* ofPlayer(u32 table) { return ofGame<Ref<T>>(table + 4 * ofGame<u32>(0x18EC)).get(); }
u32 playerParty() { return field<u32>(ofPlayer<void>(0x18CC), 0x28); }
enum ColourOfMarker : s32 { kParty1 = 0, kParty0 = 1, kOrder0 = 2, kOrder1 = 3, kOrder3 = 4, kUnknownUnit = 5 };
s32 colourOf(void*, const Unit* unit) {                                   // units of an order of the player have colours of their own
    const s32 usual = unit->party == 0 ? kParty0 : unit->party == 1 ? kParty1 : kUnknownUnit;
    if (callRegisters<s32>(fn::kRelation, playerParty(), unit) != 1) return usual;
    void* targets = ofPlayer<void>(0x21A4);
    if (!call<bool>(fn::kIsTarget, targets, {unit})) return usual;
    switch (field<s32>(call<void*>(fn::kTargetOrder, targets, {unit}), 0x18)) {
    case 0: return kOrder0;
    case 1: return kOrder1;
    case 3: case 4: return kOrder3;
    default: return usual;
    }
}
u32 nameOf(u32 unit) { return callRegisters(fn::kNameFor, playerParty(), unit); }                          // as far as the player's side knows it
bool isUnknownName(u32 name) { return compareNames("globals.unknown", &global<char>(name)) == 0; }

// ---- where
bool project(const Vec3& place, Vec3* onScreen) { return callRegisters<bool>(fn::kProject, &place, onScreen); }                      // true = in view
void liftToSurface(const Unit* unit, Vec3* place) {                       // a submarine under water, seen from above: its mark floats
    if (is(unit, kSubmarine) && call<bool>(fn::kIsLow, unit) && placeOfUnit(ofGame<Ref<Unit>>(0x1ED4).get()).y > 0) place->y = 0;
}
struct Arrow { float x, y, angle; };
Arrow arrowTo(const Vec3& place) { Arrow a; callRegisters(fn::kProjectArrow, &place, &a.x, {&a.y, &a.angle}); return a; }

void boundsOnScreen(Markers* all, float x, float y, float z, const Unit* unit, u8* isPoint, float* left, float* top, float* right, float* bottom) {
    Vec3 middle{x, y, z};
    const UnitClass* size = unit->unitClass.get();
    *isPoint = 0;
    *left = *top = 1e10f;
    *right = *bottom = -1e10f;
    posed(unit);
    Vec3 up = unit->up;
    const Vec3 right3 = unit->right, forward = unit->forward;
    if (is(unit, kMoves) && !is(unit, kSubmarine)) {                      // the place of a ship is at its water line: the box gets twice the height
        middle = {middle.x + up.x * size->height, middle.y + up.y * size->height, middle.z + up.z * size->height};
        up = {up.x * 2, up.y * 2, up.z * 2};
    }
    const auto lower = [](float now, float before) { return now > before ? before : now; };                   // a place that is no number stays visible as such:
    const auto higher = [](float now, float before) { return before > now ? before : now; };                    // then the box is not made wider below
    Vec3 seen;
    for (float i : {-1.0f, 1.0f}) for (float j : {-1.0f, 1.0f}) for (float k : {-1.0f, 1.0f}) {
        const float a = size->width * 0.5f * i, b = size->height * 0.5f * j, c = size->length * 0.5f * k;
        project({middle.x + right3.x * a + up.x * b + forward.x * c, middle.y + right3.y * a + up.y * b + forward.y * c, middle.z + right3.z * a + up.z * b + forward.z * c}, &seen);
        *left = lower(seen.x, *left); *top = lower(seen.y, *top); *right = higher(seen.x, *right); *bottom = higher(seen.y, *bottom);
    }
    const auto widen = [](float* from, float* to, float least) {
        const float missing = least - (*to - *from);
        if (!(missing > 0)) return false;                                 // also if a place on the screen is no number
        *from -= missing * 0.5f;
        *to += missing * 0.5f;
        return true;
    };
    const float least = all->leastSize / 1.5f;
    const bool isNarrow = widen(left, right, least), isFlat = widen(top, bottom, least * 1.33f);
    if (!isNarrow || !isFlat) return;
    *isPoint = 1;                                                         // too small for a box
    project(middle, &seen);
    *left = *right = seen.x;
    *top = *bottom = seen.y;
}

// ---- one marker
struct Corners { Vec2 at[4], middle; };
Corners cornersOf(Markers* all, Marker* m, const Vec3& place, const Unit* unit, const Vec3& seen) {
    alignas(4) u8 isPoint[4];
    float left, top, right, bottom;
    call(fn::kBounds, all, {place.x, place.y, place.z, unit, isPoint, &left, &top, &right, &bottom});
    m->isPoint = isPoint[0];
    return {{{left, top}, {left, bottom}, {right, bottom}, {right, top}}, {seen.x, seen.y}};
}
bool isOfChosenParty(const Markers* all, const Unit* unit) { return all->chosen && partyOf(unit) == partyOf(all->chosen.get()); }
String distanceText(Markers* all, const Unit* unit) { String text; text.construct(); writeDistance(all, &text, unit); return text; }          // goes to the function that draws the marker
void emitBox(Markers* all, Marker* m, const Corners& corners, s32 colour, u32 name, const Unit* unit, const Unit* healthOf, u32 last) {
    const bool isChosen = isOfChosenParty(all, unit);
    const String distance = distanceText(all, unit);
    Colour health;
    healthColour(&health, 1.0f);
    call(fn::kEmitBox, m, {&corners, colour, isChosen, 0, name, unit, distance.length, distance.characters, callFloat(fn::kHealth, healthOf), health.r, health.g, health.b, health.a, last});
}
void emitPointer(Markers* all, Marker* m, const Arrow& at, s32 colour, u32 name, const Unit* unit, const Unit* healthOf, bool isBig) {
    const String distance = distanceText(all, unit);
    Colour health;
    healthColour(&health, 1.0f);
    call(fn::kEmitPointer, m, {unit, at.x, at.y, at.angle, colour, health.r, health.g, health.b, health.a, name, distance.length, distance.characters, callFloat(fn::kHealth, healthOf), isBig});
}
bool canBeMarked(const Unit* unit) { return unit && unit->isAlive && !unit->unknown5D && !unit->unknown60 && !unit->unknown5E; }

void markSimple(Markers* all, const Unit* unit, bool isNamed, bool b, bool c) {
    if (!canBeMarked(unit)) return;
    Marker* m = nextMarker(all, 0);
    Vec3 place = placeOfUnit(unit), seen;
    place.y += unit->unitClass->height;
    liftToSurface(unit, &place);
    if (project(place, &seen)) {
        const Corners corners = cornersOf(all, m, placeOfUnit(unit), unit, seen);
        if (!b || !c) m->isPlain = !c && !isNamed;
        const s32 colour = colourOf(all, unit);
        emitBox(all, m, corners, colour, isNamed || c ? nameOf(addressOf(unit)) : calls::kEmptyText, unit, unit, 0);
        return;
    }
    place = placeOfUnit(unit);
    liftToSurface(unit, &place);
    project(place, &seen);
    const Arrow arrow = arrowTo(place);
    const s32 colour = colourOf(all, unit);
    emitPointer(all, m, arrow, colour, isNamed ? nameOf(addressOf(unit)) : calls::kEmptyText, unit, unit, isNamed);
}

enum class Show : s32 { kBox = 0, kBoxInSight = 2 };                      // others: only a pointer
void markUnit(Markers* all, Unit* unit, bool isNamed, bool b, bool c, u32 last, Show how) {
    if (!canBeMarked(unit)) return;
    Ref<Unit> shown;
    setRef(shown, unit);
    all->shown.append(shown);
    const bool isPlain = !isNamed && !b && !c;
    s32 colour = colourOf(all, unit);
    Vec3 place = placeOfUnit(unit), seen;
    liftToSurface(unit, &place);
    const bool isInView = project(place, &seen), isAircraft = is(unit, kPlane);
    const auto isLeader = [&] { return call<bool>(fn::kIsLeader, unit); };
    const auto name = [&](bool ofSquadron) {                              // a plane is called by its squadron
        const u32 text = !isAircraft ? nameOf(addressOf(partyOf(unit))) : ofSquadron ? nameOf(unit->squadron) : calls::kEmptyText;
        if (isUnknownName(text)) colour = kUnknownUnit;
        return text;
    };
    const auto isAway = [&] { return ownUnit() && distanceTo(unit, ownUnit()) != 0; };
    if (isInView && (colour == kOrder0 || how == Show::kBox || (how == Show::kBoxInSight && call<bool>(fn::kIsInSight, hudScreen(0xCC), {unit})))) {
        Marker* m = nextMarker(all, isPlain);
        const Corners corners = cornersOf(all, m, place, unit, seen);
        const bool leads = isAircraft && isLeader();
        const u32 text = name(b || c || (isNamed && leads));
        if (isAway()) emitBox(all, m, corners, colour, text, unit, partyOf(unit), last);
    } else if (isInView) {
        Marker* m = nextMarker(all, isPlain);
        const u32 text = name(!isNamed || (isAircraft && isLeader()));
        if (isAway()) emitPointer(all, m, {seen.x, seen.y, 1.57079637f}, colour, text, unit, partyOf(unit), isNamed);
    } else if (isNamed) {
        const Arrow arrow = arrowTo(place);
        const u32 text = name(isAircraft && isLeader());
        if (isAway()) emitPointer(all, nextMarker(all, 0), arrow, colour, text, unit, partyOf(unit), true);
    }
    if (isAircraft && all->lead && is(all->lead.get(), kPlane)) call(fn::kUpdateLead, all, {unit});
}

// a place or a unit that an objective of the mission names
void markObjective(Markers* all, float x, float y, float z, const u8* objective, const Ref<Unit>* target) {
    if (!call(fn::kPlayerUnit, theGame())) return;
    Vec3 place{x, y, z}, seen;
    if (*target) liftToSurface(target->get(), &place);
    Arrow at;
    const bool isInView = project(place, &seen);
    if (isInView && *target) { call(fn::kAddUnitMarker, all, {*target, 0, 0, 2}); return; }
    if (isInView) at = {seen.x + 0.002f, seen.y, all->unknown2C};
    else if (field<u32>(objective, 0x18) == 0) at = arrowTo(place);
    else return;
    call(fn::kShowArrow, call(fn::kFreeArrow, all), {at.x, at.y, at.angle, objective, target, isInView, all->chosen});
}

x32::Rep rows[] = {
    MENU_ROW(0x63C110, constructMarker),
    MENU_ROW(0x63E950, constructFogMarker),
    MENU_ROW(0x6407A0, nextMarker),
    MENU_ROW(0x77A2F0, healthColour),
    MENU_ROW(0x63E5C0, writeDistance),
    MENU_ROW(0x639990, colourOf),
    MENU_ROW(0x63A6C0, boundsOnScreen),
    MENU_ROW(0x641910, markSimple),
    MENU_ROW(0x642040, markUnit),
    MENU_ROW(0x643360, markObjective),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
