// widget_update.cpp - what runs in every frame: widgets with their fades and the pointer, lists with their highlight, the layers that are drawn.
#include "../../shared/owners.h"
#include "list_parts.h"
#include "own/input/device_owner/state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_widget_update";

// ---- a widget
struct Pointer;                                                          // the mouse; what it has down: input::historyOf
struct InputDevices { GAP(0, 90); Vector<Ref<Pointer>> pointers; };
AT_OFFSET(InputDevices, pointers, 0x90);

enum ListenerCall { kPressed = 1, kReleased0 = 3, kReleased1 = 4, kDoubleClick = 5, kHoverChanged = 6 };
void tell(Widget* w, ListenerCall what) { callVirtual(w->listener.get(), what, {w}); }

// the listener is told of the first press, and of a second one that follows in time
void followPress(Widget* w, const Pointer* pointer) {
    if (!w->hovered) { w->pressTime = 0; return; }
    const bool isNew = input::historyOf(pointer).pressed(0);
    if (w->pressTime == 0) {
        if (!isNew) return;
        w->pressTime = w->clock;
        tell(w, kPressed);
        return;
    }
    const float since = w->clock - w->pressTime, longest = callVirtualFloat(pointer, 14);
    if (isNew ? longest <= since : since <= longest) return;
    w->pressTime = 0;
    if (isNew) tell(w, kDoubleClick);
}
void followPointer(Widget* w) {
    const bool isOver = call<bool>(exe::fn::menu::pointerIsOver, w);
    if (isOver != (w->hovered != 0)) callVirtual(w->listener.get(), kHoverChanged, {w, isOver});
    w->hovered = isOver;
    const auto& pointers = owners::inputDevices<hot::Ref<InputDevices>>().get()->pointers;
    if (pointers.isEmpty() || !pointers[0]) return;
    const Pointer* pointer = pointers[0].get();
    if (w->doubleClickMode) return followPress(w, pointer);
    for (int button = 0; button < 2; ++button)
        if (input::historyOf(pointer).released(button)) tell(w, button ? kReleased1 : kReleased0);
}
bool hasEntry(const Widget* w) {
    for (const Ref<void>& entry : w->timedEntries) if (entry) return true;
    return false;
}
void update(Widget* w, float seconds) {
    w->clock += seconds;
    auto* node = w->children.head->next.get();
    for (s32 left = w->children.count; left > 0; --left, node = node->next.get()) {
        Widget* child = node->value.get();
        if (isVisible(child) || hasEntry(child)) callVirtual(child, 16, {seconds});                       // hidden ones only while they fade or move
    }
    for (s32 i = 0; i < w->timedEntries.count; ++i) {
        if (!w->timedEntries[i] || call<bool>(exe::fn::menu::advanceEntry, w->timedEntries[i], {seconds, w})) continue;
        if (i >= w->timedEntries.count) call(exe::fn::menu::resizeEntries, &w->timedEntries, {i + 1});              // the entry may have thrown the others away
        Ref<void>& done = w->timedEntries[i];
        if (done) callVirtual(done.get(), 0, {1});
        done.address = 0;
    }
    if (w->takesInput && w->listener) followPointer(w);
}

// ---- a list
struct Wishes { bool up, down, take; };
Wishes askInput(const ListBox* w) {
    alignas(4) u8 up[4] = {}, down[4] = {}, take[4] = {};
    callRegisters(w->inputFilter ? w->inputFilter : global<u32>(exe::var::menu::usualInput), up, down, {take});
    return {up[0] != 0, down[0] != 0, take[0] != 0};
}
bool takeIsPressed() {                                                    // the button that takes a row, on the keyboard (0) or the game pad (2)
    const void* keyboard = call<void*>(exe::fn::menu::device, owners::inputDevices<hot::Ref<void>>().get(), {0, 0});
    const void* pad = call<void*>(exe::fn::menu::device, owners::inputDevices<hot::Ref<void>>().get(), {2, 0});
    return (keyboard && callVirtual<bool>(keyboard, 11)) || (pad && callVirtual<bool>(pad, 11));
}
void takeRow(ListBox* w) {
    Widget* row = chosenRow(w);
    if (w->rowListener && row && !row->isDisabled) callVirtual(w->rowListener.get(), 1, {row, w});
    callRegisters(global<u32>(exe::var::menu::afterInput), 0, 1);
}
void updateList(ListBox* w, float seconds) {
    if (w->isDisabled || !w->isActive || !isVisible(w) || field<u8>(guiManager(), 0x70)) return;
    call(exe::fn::menu::updateWidget, w, {seconds});
    if (w->highlightIsHigh && w->unknown168 > 0) w->unknown168 -= seconds;
    if (!callVirtual<bool>(w, 35)) { chooseNone(w); redrawRows(w); }      // no row can be chosen
    else if (w->chosen.address == w->rows.head.address) call(exe::fn::menu::firstUsableRow, w);

    const Wishes wishes = askInput(w);
    if (wishes.take) { if (takeIsPressed()) takeRow(w); }
    else if (wishes.up != wishes.down && w->chosen.address != w->rows.head.address) { callVirtual(w, 33, {wishes.down}); redrawRows(w); }

    if (w->staysActive && w->isActive && !w->isDisabled)
        for (Rows::Node* node = w->rows.head->next.get(); node != w->rows.head.get(); node = node->next.get())
            lookOfRow(w, node, node == w->chosen.get() ? RowLook::kChosen : node->value->isDisabled ? RowLook::kOutOfUse : RowLook::kNormal);
    Widget* row = chosenRow(w);
    Widget* highlight = highlightOf(w);
    if (w->hasOwnHighlight) { call(exe::fn::menu::placeHighlight, w, {row, w->highlightIsHigh, placeOf(highlight).z}); return; }
    show(highlight, row != nullptr);
    if (row) callRegisters(exe::fn::menu::fitHighlight, row, highlight, {0.0f});
}
void setResolvedPlace(Widget* w, const Vec3& place) { call(exe::fn::widget::setPlace, w, {&place}); }
void placeHighlight(ListBox* w, Widget* row, bool isHigh, float depth) {
    Widget* h = highlightOf(w);
    if (!h) return;
    const Vec3 before = placeOf(h);
    setResolvedPlace(h, {before.x, before.y, depth});
    if (!row) return show(h, false);
    const void* node = row->node.get();
    const void* above = field<Ref<void>>(node, 0x30).get();
    const float own = field<float>(node, 0xAC);
    show(h, (above ? callFloat(exe::fn::menu::visibilityOfNode, above) * own : own) != 0);
    callRegisters(exe::fn::menu::fitHighlight, row, h, {w->unknown124});
    w->highlightPlace = placeOf(h);
    const float up = isHigh ? 0.001f : -0.002f, higher = isHigh ? -0.002f : -0.006f;
    const Vec3 to{w->highlightPlace.x + w->highlightOffset.x, w->highlightPlace.y + w->highlightOffset.y, w->highlightPlace.z + w->highlightOffset.z};
    setResolvedPlace(h, {to.x, to.y + up, to.z});
    const Vec2 size{h->size.x, h->size.y + higher + w->highlightHeight};
    callVirtual(h, 22, {&size});
}

// ---- drawing
struct LayerCamera { GAP(0, 18); u32 camera, scene; s32 widgets; };
struct CameraNode { Ref<CameraNode> left, above, right; u32 key; Ref<LayerCamera> value; u8 colour, isHead; };
struct CameraPlace { u32 tree; Ref<CameraNode> node; };
struct DrawManager { GAP(0, 8); struct { u32 unknown; Ref<CameraNode> head; } cameras; GAP(10, 40); Ref<void> unknown40; };
AT_OFFSET(DrawManager, unknown40, 0x40);
void drawLayers(DrawManager* m) {
    if (m->unknown40) callVirtual(m->unknown40.get(), 16);
    CameraPlace at{addressOf(&m->cameras), m->cameras.head->left};
    while (at.node.address != m->cameras.head.address) {
        const LayerCamera* layer = at.node->value.get();
        if (layer->widgets > 0) call(::game::exe::fn::guiManager::submitLayerPass, m, {layer->scene, layer->camera});
        call(::game::exe::fn::guiCameraStoreTree::incrementIterator, &at);                                              // the next one in the order of the tree
    }
}
struct Display { GAP(0, D); u8 isWide; GAP(E, 10); float aspect; };
struct ScreenSize { GAP(0, C); s32 width, height; };
void setFlatProjection(void* camera, float left, float right, float bottom, float top, float nearest, float farthest) {
    constexpr float kNormal = 1.33333337f, kWide = 1.77777779f;
    const auto* display = owners::application<hot::Ref<Display>>().get();
    const float aspect = display->isWide ? kWide : kNormal, across = aspect / kNormal, upright = aspect / display->aspect;
    alignas(16) float matrix[16];
    call(::game::exe::fn::render::setProjection, camera, {call(::game::exe::fn::matrix::orthoOffCenterLH, matrix, {left * across, right * across, bottom * upright, top * upright, nearest, farthest})});
    const auto* screen = callVirtual<const ScreenSize*>(owners::renderer<hot::Ref<void>>().get(), 12);
    const s32 size[2] = {screen->width, screen->height};
    callVia<u32>(k3_00B1F940, ::game::exe::fn::render::viewportSize, call<void*>(::game::exe::fn::render::viewport, camera), {size});
}

x32::Rep rows[] = {
    MENU_ROW(0xAA87B0, update),
    MENU_ROW(0xA9D030, updateList),
    MENU_ROW(0xA9C540, placeHighlight),
    MENU_ROW(0xAA45A0, drawLayers),
    MENU_ROW(0xAA2020, setFlatProjection),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00AA2020 = &x32::FnT<decltype(&::menu::setFlatProjection)>::adapt<x32::CC_THISCALL, &::menu::setFlatProjection>; extern "C" void k3_00AA2020(x32::Cpu& c) { k3a_00AA2020(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA45A0 = &x32::FnT<decltype(&::menu::drawLayers)>::adapt<x32::CC_THISCALL, &::menu::drawLayers>; extern "C" void k3_00AA45A0(x32::Cpu& c) { k3a_00AA45A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AA87B0 = &x32::FnT<decltype(&::menu::update)>::adapt<x32::CC_THISCALL, &::menu::update>; extern "C" void k3_00AA87B0(x32::Cpu& c) { k3a_00AA87B0(c); }   // K3 direct target (batch 6: adapter of this module)
