// widget_basics.cpp - what every widget has: place, size, flags, the area that answers to the pointer, fades; and the short functions of the GuiManager.
#include "../../shared/owners.h"
#include "widget_parts.h"
#include "own/input/device_owner/state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_widget_basics";

// ---- place and size
Vec3* localPlace(Widget* w) { return &w->position; }
Vec2* sizeOf(Widget* w) { return &w->size; }
void setX(Widget* w, float x) { w->position.x = x; recompose(w); }
void setY(Widget* w, float y) { w->position.y = y; recompose(w); }
void setZ(Widget* w, float z) { w->position.z = z; recompose(w); }
void moveTo(Widget* w, float x, float y) { w->position.x = x; w->position.y = y; recompose(w); refreshBounds(w); }
void moveDepth(Widget* w, float z) { w->position.z = z; recompose(w); refreshBounds(w); }
void setRotation(Widget* w, float angle) { w->rotation = angle; recompose(w); }
void setPivot(Widget* w, const Vec2* pivot) { w->pivot = *pivot; recompose(w); }
void setSize(Widget* w, const Vec2* size) { w->size = *size; recompose(w); }
void setUniformScale(Widget* w, float scale) { setScale(w, {scale, scale}); }
void setScaleOfTree(Widget* w, const Vec2* scale) {
    callVirtual(w, 18, {scale});
    for (const Ref<Widget>& child : w->children) setScaleOfTree(child.get(), scale);
}
void loaded(Widget* w) { widgetLoaded(w); }

// ---- state
void setVisibleFlag(Widget* w, u8 on) { w->visible75 = on; }
void setActiveFlag(Widget* w, u8 on) { w->isActive = on; }
void setNode(Widget* w, SceneNode* node) {
    setRef(w->node, node);
    if (node) field<u32>(node, 0x138) &= ~3u;
}
void setListener(Widget* w, u32 listener, u8 doubleClicks) { w->listener.address = listener; w->doubleClickMode = doubleClicks; }
u32 nameOfNode(Widget* w) { return call(::game::exe::fn::node::nameOf, w->node); }
void nameNode(Widget* w, u32 name) { call(::game::exe::fn::node::assignName, w->node, {name}); }
bool isBefore(const Ref<Widget>* a, const Ref<Widget>* b) {               // order by name
    const auto* nameB = callVirtual<const String*>(b->get(), 10);
    const auto* nameA = callVirtual<const String*>(a->get(), 10);
    return compareNames(*nameA, *nameB) < 0;
}

// ---- the area in which a widget answers to the pointer
void setHitArea(Widget* w, const float* limits, bool childrenToo) {
    std::memcpy(w->hitClip, limits, sizeof w->hitClip);
    if (childrenToo) for (const Ref<Widget>& child : w->children) setHitArea(child.get(), limits, true);
}
void setHitAreaFrom(Widget* w, const Widget* area, bool childrenToo) {
    const Vec3 place = placeOf(area);
    const float limits[4] = {place.x, area->size.x + place.x, place.y, place.y + area->size.y};
    setHitArea(w, limits, childrenToo);
}
void refreshClip(Widget* w) {
    if (w->node && call(exe::fn::menu::hasGeometry, w->node) && call(exe::fn::menu::elements, geometryOf(w))) call(::game::exe::fn::menu::linkClipping, w, {materialOf(w)});
    for (const Ref<Widget>& child : w->children) callVirtual(child.get(), 28);
}
// tells the listener: 0 under the pointer, 1 button 0 went down, 2 button 1 went down; without a listener the parent is asked
void pointerOver(Widget* w, u32) {
    void* listener = w->listener.get();
    if (!listener || w->doubleClickMode) {
        if (w->parent) callVirtual(w->parent.get(), 26, {w});
        return;
    }
    callVirtual(listener, 0, {w});
    const auto* mouse = call<const void*>(::game::exe::fn::menu::device, owners::inputDevices<hot::Ref<void>>().get(), {1, 0});
    if (!mouse) return;
    for (u32 button = 0; button < 2; ++button)
        if (input::historyOf(mouse).pressed(button)) callVirtual(w->listener.get(), static_cast<int>(1 + button), {w});
}

// ---- fades and moves
Ref<void>* entryPlace(Widget* w, s32 index) {
    if (index >= w->timedEntries.count) call(exe::fn::menu::resizeEntries, &w->timedEntries, {index + 1});
    return &w->timedEntries[index];
}
void* entryOf(Widget* w, s32 index) {                                     // made when it is asked for the first time
    if (!*entryPlace(w, index)) {
        void* made = callRegisters<void*>(exe::fn::menu::createEntry, index, w);
        setRef(*entryPlace(w, index), made);
    }
    return entryPlace(w, index)->get();
}
void deleteEntryOf(Widget* w, s32 index) {
    if (w->timedEntries.count < index) return;
    Ref<void>& place = *entryPlace(w, index);
    if (place) callVirtual(place.get(), 0, {1});
    place.address = 0;
}
struct Fade { u32 table; float left; Ref<Widget> owner; float target, perSecond; };
bool fadeStep(Fade* f, float seconds) {                                   // false = there
    alignas(16) Colour room;
    const float from = callVirtual<const Colour*>(f->owner.get(), 21, {&room})->a, step = f->perSecond * seconds;
    if (f->target == from) return false;
    setAlpha(f->owner.get(), f->target > from ? std::min(from + step, f->target) : std::max(from - step, f->target));
    return true;
}
void pauseFilms(Widget* w, u32 on) {                                      // all films below a widget
    for (const Ref<Widget>& child : w->children) {
        if (kindOf(child.get()) == kFilm) call(::game::exe::fn::menu::pauseFilmsCall, child, {on});
        pauseFilms(child.get(), on);
    }
}
template <u32 PLACE> void storeGlobal(u32 value) { global<u32>(PLACE) = value; }

// ---- GuiManager
struct Manager { GAP(0, 14); Vector<Ref<Widget>> pages; GAP(24, 50); Ref<Widget> pointer, pointerNormal, pointerHeld; Vec2 pointerPlace; GAP(64, 74); Ref<Widget> highlights[2], safeZone[2]; u8 safeZoneShown; };
AT_OFFSET(Manager, safeZoneShown, 0x84);
void showPointer(Manager* m, u32 on) { callVirtual(m->pointer.get(), 13, {on}); }
Widget* highlight(Manager* m, s32 number) { return number == 1 || number == 2 ? m->highlights[number - 1].get() : nullptr; }
void choosePointer(Manager* m, bool first) { show(m->pointer, false); m->pointer = first ? m->pointerNormal : m->pointerHeld; }
void pointerPicture(Manager* m, s32 picture) {
    setFrame(m->pointer.get(), picture);
    callRegisters(field<u32>(m, 4), m->pointer, 0);                       // a function tells what the pointer does now ?
}
void movePointer(Manager* m, float x, float y) { m->pointerPlace = {x, y}; moveTo(m->pointer.get(), x, y); }
void showSafeZone(Manager* m, bool on) {                                  // two pictures: for normal and for wide screens
    if (on == (m->safeZoneShown != 0)) return;
    if (on) show(m->safeZone[field<u8>(owners::application<hot::Ref<void>>().get(), 0xD) ? 1 : 0], true);
    else { show(m->safeZone[1], false); show(m->safeZone[0], false); }
    m->safeZoneShown = on;
}
void forgetPage(Manager* m, u32 page) {
    for (Ref<Widget>* at = m->pages.begin(); at != m->pages.end(); ++at) {
        if (at->address != page) continue;
        std::memmove(static_cast<void*>(at), at + 1, static_cast<size_t>(m->pages.end() - at - 1) * sizeof *at);
        m->pages.last.address -= sizeof *at;
        return;
    }
}
void languageChanged(Manager* m) { for (const Ref<Widget>& page : m->pages) callVia<u32>(k3_00AA40A0, ::game::exe::fn::guiManager::refreshWidgetLocale, m, {page}); }
void resetDrawing(void*) { call(::game::exe::fn::renderCommandQueue::resetModeAndCycleFrame, call<void*>(::game::exe::fn::render::commandQueue, 0)); }

x32::Rep rows[] = {
    MENU_ROW(0xAA67F0, localPlace),
    MENU_ROW(0xAA6740, sizeOf),
    MENU_ROW(0xAA78D0, setX),
    MENU_ROW(0xAA78F0, setY),
    MENU_ROW(0xAA7910, setZ),
    MENU_ROW(0xAA7D00, moveTo),
    MENU_ROW(0xAA7D40, moveDepth),
    MENU_ROW(0xAA7930, setRotation),
    MENU_ROW(0xA9E0B0, setPivot),
    MENU_ROW(0xAA7970, setSize),
    MENU_ROW(0x4FB9E0, setUniformScale),
    MENU_ROW(0xAA86B0, setScaleOfTree),
    MENU_ROW(0xAA7170, loaded),
    MENU_ROW(0xAB6AA0, loaded),
    MENU_ROW(0xAA6820, setVisibleFlag),
    MENU_ROW(0xAA6A30, setActiveFlag),
    MENU_ROW(0xAA6720, setNode),
    MENU_ROW(0xAA6BC0, setListener),
    MENU_ROW(0xAA6800, nameOfNode),
    MENU_ROW(0xAA6810, nameNode),
    MENU_STDCALL(0xAA2420, isBefore),
    MENU_ROW(0xAA8EC0, setHitArea),
    MENU_ROW(0xAA8F30, setHitAreaFrom),
    MENU_ROW(0xAAA3E0, refreshClip),
    MENU_ROW(0xAA7190, pointerOver),
    MENU_ROW(0xAA8B00, entryOf),
    MENU_ROW(0xAA8B80, deleteEntryOf),
    MENU_ROW(0xAC2F40, fadeStep),
    MENU_ROW(0xAA8E40, pauseFilms),
    MENU_ROW(0xAA6BE0, storeGlobal<0xF8BC84>),
    MENU_ROW(0xAAB5E0, storeGlobal<0xF8BCFC>),
    MENU_ROW(0xAA0E50, showPointer),
    MENU_ROW(0xAA0F50, highlight),
    MENU_ROW(0xAA0E20, choosePointer),
    MENU_ROW(0xAA0E60, pointerPicture),
    MENU_ROW(0xAA1FA0, movePointer),
    MENU_ROW(0xAA2110, showSafeZone),
    MENU_ROW(0xAA30C0, forgetPage),
    MENU_ROW(0xAA4650, languageChanged),
    MENU_ROW(0xAA2B80, resetDrawing),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_004FB9E0 = &x32::FnT<decltype(&::menu::setUniformScale)>::adapt<x32::CC_THISCALL, &::menu::setUniformScale>; extern "C" void k3_004FB9E0(x32::Cpu& c) { k3a_004FB9E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA0E20 = &x32::FnT<decltype(&::menu::choosePointer)>::adapt<x32::CC_THISCALL, &::menu::choosePointer>; extern "C" void k3_00AA0E20(x32::Cpu& c) { k3a_00AA0E20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA0E50 = &x32::FnT<decltype(&::menu::showPointer)>::adapt<x32::CC_THISCALL, &::menu::showPointer>; extern "C" void k3_00AA0E50(x32::Cpu& c) { k3a_00AA0E50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA0F50 = &x32::FnT<decltype(&::menu::highlight)>::adapt<x32::CC_THISCALL, &::menu::highlight>; extern "C" void k3_00AA0F50(x32::Cpu& c) { k3a_00AA0F50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA1FA0 = &x32::FnT<decltype(&::menu::movePointer)>::adapt<x32::CC_THISCALL, &::menu::movePointer>; extern "C" void k3_00AA1FA0(x32::Cpu& c) { k3a_00AA1FA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA2110 = &x32::FnT<decltype(&::menu::showSafeZone)>::adapt<x32::CC_THISCALL, &::menu::showSafeZone>; extern "C" void k3_00AA2110(x32::Cpu& c) { k3a_00AA2110(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA2420 = &x32::FnT<decltype(&::menu::isBefore)>::adapt<x32::CC_STDCALL, &::menu::isBefore>; extern "C" void k3_00AA2420(x32::Cpu& c) { k3a_00AA2420(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA2B80 = &x32::FnT<decltype(&::menu::resetDrawing)>::adapt<x32::CC_THISCALL, &::menu::resetDrawing>; extern "C" void k3_00AA2B80(x32::Cpu& c) { k3a_00AA2B80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA30C0 = &x32::FnT<decltype(&::menu::forgetPage)>::adapt<x32::CC_THISCALL, &::menu::forgetPage>; extern "C" void k3_00AA30C0(x32::Cpu& c) { k3a_00AA30C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA4650 = &x32::FnT<decltype(&::menu::languageChanged)>::adapt<x32::CC_THISCALL, &::menu::languageChanged>; extern "C" void k3_00AA4650(x32::Cpu& c) { k3a_00AA4650(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA6740 = &x32::FnT<decltype(&::menu::sizeOf)>::adapt<x32::CC_THISCALL, &::menu::sizeOf>; extern "C" void k3_00AA6740(x32::Cpu& c) { k3a_00AA6740(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA67F0 = &x32::FnT<decltype(&::menu::localPlace)>::adapt<x32::CC_THISCALL, &::menu::localPlace>; extern "C" void k3_00AA67F0(x32::Cpu& c) { k3a_00AA67F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA6820 = &x32::FnT<decltype(&::menu::setVisibleFlag)>::adapt<x32::CC_THISCALL, &::menu::setVisibleFlag>; extern "C" void k3_00AA6820(x32::Cpu& c) { k3a_00AA6820(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA7170 = &x32::FnT<decltype(&::menu::loaded)>::adapt<x32::CC_THISCALL, &::menu::loaded>; extern "C" void k3_00AA7170(x32::Cpu& c) { k3a_00AA7170(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA78D0 = &x32::FnT<decltype(&::menu::setX)>::adapt<x32::CC_THISCALL, &::menu::setX>; extern "C" void k3_00AA78D0(x32::Cpu& c) { k3a_00AA78D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA78F0 = &x32::FnT<decltype(&::menu::setY)>::adapt<x32::CC_THISCALL, &::menu::setY>; extern "C" void k3_00AA78F0(x32::Cpu& c) { k3a_00AA78F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA7910 = &x32::FnT<decltype(&::menu::setZ)>::adapt<x32::CC_THISCALL, &::menu::setZ>; extern "C" void k3_00AA7910(x32::Cpu& c) { k3a_00AA7910(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA7D00 = &x32::FnT<decltype(&::menu::moveTo)>::adapt<x32::CC_THISCALL, &::menu::moveTo>; extern "C" void k3_00AA7D00(x32::Cpu& c) { k3a_00AA7D00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA7D40 = &x32::FnT<decltype(&::menu::moveDepth)>::adapt<x32::CC_THISCALL, &::menu::moveDepth>; extern "C" void k3_00AA7D40(x32::Cpu& c) { k3a_00AA7D40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA86B0 = &x32::FnT<decltype(&::menu::setScaleOfTree)>::adapt<x32::CC_THISCALL, &::menu::setScaleOfTree>; extern "C" void k3_00AA86B0(x32::Cpu& c) { k3a_00AA86B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA8E40 = &x32::FnT<decltype(&::menu::pauseFilms)>::adapt<x32::CC_THISCALL, &::menu::pauseFilms>; extern "C" void k3_00AA8E40(x32::Cpu& c) { k3a_00AA8E40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA8F30 = &x32::FnT<decltype(&::menu::setHitAreaFrom)>::adapt<x32::CC_THISCALL, &::menu::setHitAreaFrom>; extern "C" void k3_00AA8F30(x32::Cpu& c) { k3a_00AA8F30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA6BE0 = &x32::FnT<decltype(&::menu::storeGlobal<16301188>)>::adapt<x32::CC_THISCALL, &::menu::storeGlobal<16301188>>; extern "C" void k3_00AA6BE0(x32::Cpu& c) { k3a_00AA6BE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AAB5E0 = &x32::FnT<decltype(&::menu::storeGlobal<16301308>)>::adapt<x32::CC_THISCALL, &::menu::storeGlobal<16301308>>; extern "C" void k3_00AAB5E0(x32::Cpu& c) { k3a_00AAB5E0(c); }   // K3 direct target (batch 6: adapter of this module)
