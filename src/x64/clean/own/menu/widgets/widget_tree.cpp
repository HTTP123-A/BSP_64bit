// widget_tree.cpp - widgets below widgets: what a new widget is, finding one by its name or path, and measuring for frames.
#include "widget_manager.h"
#include "text_parts.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_widget_tree";

const String* nameOf(const Widget* w) { return callVirtual<const String*>(w, 10); }

// ---- a new widget: at the corner of its parent, without size, white and opaque. The class table is that of the plain widget, a derived class puts its own in
Widget* construct(Widget* w, s32 kind) {
    w->table = exe::var::rdata::guiWidgetCopyVtable;
    w->users = 1;
    w->position = {};
    w->pivot = w->size = w->hitOffset = {};
    w->scale = {1, 1};
    for (float& limit : w->hitClip) limit = 0;
    w->rotation = 0;
    w->node.address = 0;
    w->colour = {1, 1, 1, 1};
    w->kind = kind;
    w->children.construct();
    w->parent.address = 0;
    w->flag74 = w->visible75 = w->isToBeDeleted = w->isDisabled = w->takesInput = w->doubleClickMode = w->unknown84 = 0;
    w->pressTime = w->clock = 0;
    w->timedEntries = {};
    w->unknown94 = w->unknownC4 = 0;
    w->unknownA4 = {};
    for (float& one : w->unknownB0) one = 1;
    w->hovered = 0;
    w->userData = w->listener.address = 0;
    w->wideScreenAnchor = 0;
    return w;
}
void nothingAfterConstruction(Widget*) {}                                 // what the plain widget does where a derived class has more to do
void nothingOnShow(Widget*, bool) {}
void widenNothing(Widget*, float*, float*, float*, float*) {}

void deleteMarked(Widget* w) {                                            // a widget that is deleted takes itself out of the list of its parent
    for (auto *node = w->children.head->next.get(), *next = node; node != w->children.head.get(); node = next) {
        Widget* child = node->value.get();
        next = node->next.get();
        if (child->isToBeDeleted) deleteWidget(child);
        else deleteMarked(child);
    }
}

// ---- names
bool nameBefore(const Ref<Widget>* a, const Ref<Widget>* b) {             // the order for the sort below
    const String *second = nameOf(b->get()), *first = nameOf(a->get());
    return compareNames(*first, *second) < 0;
}
Vector<Ref<Widget>>* childrenByName(Vector<Ref<Widget>>* list, const Widget* w) {
    list->construct();
    for (const Ref<Widget>& child : w->children) list->append(child);
    callRegisters(exe::fn::other::STL_sort_loop_00aa4e00, list->first, list->last, {list->exactSize(), 0});                 // std::sort by nameBefore
    return list;
}
s32 kindOfKey(const String* key) {                                        // "start_Icon" in a layout file: what stands behind the last _ says what is made
    static constexpr struct { const char* name; WidgetKind kind; } kKinds[] = {
        {"Icon", kIcon}, {"Text", kText}, {"Group", kGroup}, {"Progbar", kProgressBar}, {"Line", kLine}, {"Scrollbar", kScrollbar}, {"Grid", kGrid}, {"Model", kModel}, {"Movie", kFilm},
        {"Listbox", kList}, {"AnimIcon", kAnimatedIcon}, {"Curve", kCurve}, {"Sound", kSound}, {"Button", kButton}, {"ClipBox", kClipBox}, {"Section", kSection}, {"FrameBox", kFrame}};
    const char* kind = key->text() + key->view().rfind('_') + 1;          // none: the whole key
    for (const auto& known : kKinds) if (compareNames(kind, known.name) == 0) return known.kind;
    return kPlain;
}

// ---- paths: names with dots between them, "page.group.button"
void joined(const String* a, const String* b, String* made) { call(exe::fn::other::BSP_NativeString_Concat, a, {made, b}); }
void partOf(const String* text, s32 from, s32 length, String* made) { call(exe::fn::other::BSP_NativeString_Substring, text, {made, from, length}); }
void describeChildren(const Widget* w, const String* path) {              // each child writes its properties down under its own path
    for (const Ref<Widget>& child : w->children) {
        const OwnedString dot(".");
        OwnedString under, own;
        joined(path, &dot, &under);
        joined(&under, nameOf(child.get()), &own);
        callVirtual(child.get(), 27, {&own});
    }
}
Widget* findByEnding(const Widget* w, const String* ending) {             // the first child whose node has a name that ends so. Not deeper
    for (const Ref<Widget>& child : w->children) {
        const String* name = call<const String*>(exe::fn::node::nameOf, child->node);
        if (static_cast<u32>(ending->length) > static_cast<u32>(name->length)) continue;
        const OwnedString end(name->view().substr(static_cast<size_t>(name->length - ending->length)));
        if (sameName(*ending, end)) return child.get();
    }
    return nullptr;
}
struct Path {
    OwnedString rest;                                                     // what is left of it, each name with a dot behind it
    s32 dot() const { return static_cast<s32>(rest.view().find('.')); }
    void next(String* name) {
        const s32 length = dot();
        OwnedString first;
        partOf(&rest, 0, length, &first);
        name->assign(first);
    }
    void removeFirst(s32 length) {
        constexpr s32 kToTheEnd = 0x7FFFFFFF;
        OwnedString behind;
        partOf(&rest, length + 1, kToTheEnd, &behind);
        rest.assign(behind);
    }
};
Widget* findByPath(const String* path) {                                  // the first name is that of a page
    Path at;
    {
        const OwnedString dot(".");
        joined(path, &dot, &at.rest);
    }
    s32 length = at.dot();
    OwnedString name;
    partOf(&at.rest, 0, length, &name);
    auto* w = call<Widget*>(exe::fn::hud::BSP_GuiManager_FindPageByName, guiManager(), {&name});
    while (w) {
        at.removeFirst(length);
        if (at.rest.isEmpty()) break;
        length = at.dot();
        at.next(&name);
        w = call<Widget*>(exe::fn::widget::findChild, w, {&name, 0});
    }
    return w;
}

// ---- where a widget is
bool pointerIsOver(const Widget* w) {                                     // of the rectangle that a derived class may widen
    const Vec2 size = w->size, toCorner{w->pivot.x * size.x, w->pivot.y * size.y};
    const Vec3 place = placeOf(w);
    float left = place.x - toCorner.x, top = place.y - toCorner.y, right = left + size.x, bottom = top + size.y;
    callVirtual(w, 25, {&left, &top, &right, &bottom});
    const float x = global<float>(exe::var::menu::pointerX), y = global<float>(exe::var::menu::pointerY);
    return x >= left && right >= x && y >= top && bottom >= y;
}
// A frame round a widget: its size with a margin, and its place seen from the widget. A text is measured by what it shows, not by its box; textWidth 0 = as it is, else the whole width of the frame
void measureWithMargin(const Widget* w, Vec2* size, Vec2* place, const Vec2* margin, float textWidth) {
    constexpr float kPictureWidth = 960.0f;                               // pixels
    *size = {w->size.x + margin->x, w->size.y + margin->y};
    *place = {-margin->x * 0.5f, -margin->y * 0.5f};
    if (kindOf(w) != kText) return;
    const auto* text = static_cast<const TextWidget*>(w);
    size->x = textWidth == 0 ? text->textWidth / kPictureWidth + margin->x : textWidth;
    size->y = callFloat(exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, w) + margin->y;
    const WorkingPrecision kept;
    const auto free = [&](float whole, float used, float edges) { return kept(whole - kept(static_cast<double>(used) - edges)); };                 // room of the box beside the text
    const auto move = [&](float& at, double by) { at = static_cast<float>(by + at); };
    if (text->alignment == kCentred) move(place->x, kept(free(w->size.x, size->x, margin->x) * 0.5));
    else if (text->alignment == kAtEnd) move(place->x, free(w->size.x, size->x, margin->x));
    if (text->upAlignment == kCentred) move(place->y, kept(free(w->size.y, size->y, margin->y) * 0.5));
    else if (text->alignment == kAtEnd) move(place->y, free(w->size.y, size->y, margin->y));                                // sic: the game asks the alignment to the right, not the one to the bottom
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::menu::constructWidget, construct),
    MENU_ROW(exe::fn::camera_and_input::GuiWidget_BasePostConstructReturn, nothingAfterConstruction),
    MENU_ROW(exe::fn::camera_and_input::GuiWidget_BaseVisibilityChangedNoOp, nothingOnShow),
    MENU_ROW(exe::fn::camera_and_input::GuiWidget_BaseBounds64, widenNothing),
    MENU_ROW(exe::fn::network::fn_AA83F0, deleteMarked),
    MENU_STDCALL(exe::fn::hud::BSP_GuiWidget_NameLess_00aa7810, nameBefore),
    MENU_ROW2(exe::fn::hud::BSP_GuiWidget_CollectSortedChildren, childrenByName),
    MENU_ROW(exe::fn::hud::BSP_GuiLayout_WidgetTypeForKey, kindOfKey),
    MENU_ROW(exe::fn::hud::BSP_GuiWidget_VisitChildPaths, describeChildren),
    MENU_ROW(exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, findByEnding),
    MENU_ROW(exe::fn::menu::GuiManager_FindWidgetByDottedPath, findByPath),
    MENU_ROW(exe::fn::menu::pointerIsOver, pointerIsOver),
    MENU_ROW2(exe::fn::hud::BSP_GuiWidget_MeasurePaddedRelativeBounds, measureWithMargin),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00AA9390 = game::entryOf<x32::CC_THISCALL, &::menu::construct>(); extern "C" void k3_00AA9390(x32::Cpu& c) { k3a_00AA9390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA83F0 = game::entryOf<x32::CC_THISCALL, &::menu::deleteMarked>(); extern "C" void k3_00AA83F0(x32::Cpu& c) { k3a_00AA83F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA7810 = game::entryOf<x32::CC_STDCALL, &::menu::nameBefore>(); extern "C" void k3_00AA7810(x32::Cpu& c) { k3a_00AA7810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA5A00 = game::entryOf<x32::CC_FASTCALL, &::menu::childrenByName>(); extern "C" void k3_00AA5A00(x32::Cpu& c) { k3a_00AA5A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAA0F0 = game::entryOf<x32::CC_THISCALL, &::menu::describeChildren>(); extern "C" void k3_00AAA0F0(x32::Cpu& c) { k3a_00AAA0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAA2B0 = game::entryOf<x32::CC_THISCALL, &::menu::findByEnding>(); extern "C" void k3_00AAA2B0(x32::Cpu& c) { k3a_00AAA2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC06C0 = game::entryOf<x32::CC_FASTCALL, &::menu::measureWithMargin>(); extern "C" void k3_00AC06C0(x32::Cpu& c) { k3a_00AC06C0(c); }   // K3 direct target
