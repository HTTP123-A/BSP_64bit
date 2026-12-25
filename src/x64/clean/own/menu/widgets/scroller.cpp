// scroller.cpp - the scroller: setting it up, moving the content, taking hold of the slider. Its tick and the place of the slider: own/menu/gui_scroller_update.cpp, gui_scroller_sync_thumb_position.cpp.
#include "scroller.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_scroller";
constexpr float kGreyThumb = 0.2f, kGreyArrow = 0.25f;                    // alpha while there is nothing to scroll

struct GuiPointer { GAP(00, 5C); Vec2 pointer; };                         // of the manager of the widgets
AT_OFFSET(GuiPointer, pointer, 0x5C);

void setPlace(Widget* w, const Vec3* place) { call(exe::fn::widget::setPlace, w, {place}); }
void placeThumb(Scroller* s) { call(exe::fn::hud::BSP_GuiScroller_SyncThumbPosition, s); }
void placeContent(const Scroller* s, float up) {
    if (!s->content) return;
    alignas(16) const Vec3 place{s->contentPlace.x + 0.0f, s->contentPlace.y + up, s->contentPlace.z + 0.0f};
    setPlace(s->content.get(), &place);
}
void moveContent(Scroller* s) {
    placeContent(s, s->scrolled);
    placeThumb(s);
}

// ---- setting it up
Scroller* construct(Scroller* s) {
    const Vec2 pointer = s->pointerAtStart;                               // the game leaves this as it was
    const u8 gap[3] = {s->gap49[0], s->gap49[1], s->gap49[2]};
    std::memset(static_cast<void*>(s), 0, sizeof *s);
    std::memcpy(s->gap49, gap, sizeof gap);
    s->pointerAtStart = pointer;
    s->takesInput = s->showsLimits = 1;
    return s;
}
void setContent(Scroller* s, Widget* content) {                           // null: the content stays, but goes back to its start
    if (content) {
        setRef(s->content, content);
        s->contentPlace = placeOf(content);
    }
    s->scrolled = s->step = s->thumbAtStart = 0;
    s->way = kStandsStill;
    s->isDragged = s->runsByItself = 0;
    placeContent(s, 0.0f);
    placeThumb(s);
}
void setBar(Scroller* s, Widget* thumb, float trackHeight, Widget* startArrow, Widget* endArrow) {
    setRef(s->thumb, thumb);
    s->trackHeight = s->thumbWay = trackHeight;
    s->thumbPlace = placeOf(thumb);
    s->shortestThumb = s->thumbHeight = thumb->size.y;
    setRef(s->startArrow, startArrow);
    setRef(s->endArrow, endArrow);
}
void placesHaveChanged(Scroller* s) {                                     // the page was moved: where things stand now is the start
    if (s->content) s->contentPlace = placeOf(s->content.get());
    if (s->thumb) s->thumbPlace = placeOf(s->thumb.get());
}

// ---- the slider shows by its length how much is hidden: it is shorter by as much as the content is longer, down to a shortest length
void setHiddenHeight(Scroller* s, float hidden) {
    s->hiddenHeight = hidden;
    s->canScroll = 0;
    if (!s->thumb) return;
    const WorkingPrecision kept;
    if (hidden <= 0) {
        s->thumbWay = 0;
        s->thumbHeight = s->shortestThumb + s->trackHeight;
    } else {
        s->thumbHeight = s->shortestThumb;
        s->thumbWay = s->trackHeight;
        if (!(hidden >= s->trackHeight)) {
            const float length = static_cast<float>(kept(static_cast<double>(s->trackHeight) + s->shortestThumb) - hidden);
            if (length > s->shortestThumb) s->thumbHeight = length;
            s->thumbWay = hidden;
        }
        s->canScroll = 1;
    }
    setPlace(s->thumb.get(), &s->thumbPlace);
    const Vec2 size{s->thumb->size.x, s->thumbHeight};
    callVirtual(s->thumb.get(), 22, {&size});
    if (!s->showsLimits) return;
    setAlpha(s->thumb.get(), s->canScroll ? 1.0f : kGreyThumb);
    if (s->startArrow) setAlpha(s->startArrow.get(), s->canScroll ? 1.0f : kGreyArrow);
    if (s->endArrow) setAlpha(s->endArrow.get(), s->canScroll ? 1.0f : kGreyArrow);
}
void setAlphas(Scroller* s, float thumb, float startArrow, float endArrow) {
    setAlpha(s->thumb.get(), thumb);
    if (s->startArrow) setAlpha(s->startArrow.get(), startArrow);
    if (s->endArrow) setAlpha(s->endArrow.get(), endArrow);
}

// ---- moving
void scrollToStart(Scroller* s, float by) {
    if (!(s->hiddenHeight > 0)) return;
    s->scrolled = by + s->scrolled;
    if (s->scrolled > 0) s->scrolled = 0;
    moveContent(s);
}
void scrollToEnd(Scroller* s, float by) {
    if (!(s->hiddenHeight > 0)) return;
    s->scrolled = s->scrolled - by;
    if (-s->hiddenHeight > s->scrolled) s->scrolled = -s->hiddenHeight;
    moveContent(s);
}
void runByItself(Scroller* s, s32 way, float step, bool on) {
    s->way = way;
    s->step = step;
    s->runsByItself = on;
}
void takeThumb(Scroller* s) {                                             // the mouse button went down on the slider
    s->way = kStandsStill;
    s->pointerAtStart = static_cast<const GuiPointer*>(guiManager())->pointer;
    s->thumbAtStart = placeOf(s->thumb.get()).y - s->thumbPlace.y;
    s->isDragged = 1;
}
void letThumbGo(Scroller* s) { s->isDragged = 0; }

x32::Rep rows[] = {
    MENU_ROW(exe::fn::menu::constructScroller, construct),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_AttachContent, setContent),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_AttachScrollBar, setBar),
    MENU_ROW(exe::fn::screen::recaptureScroller, placesHaveChanged),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_SetScrollRange, setHiddenHeight),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_SetWidgetAlphas, setAlphas),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, scrollToStart),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, scrollToEnd),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_SetAutoScroll, runByItself),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, takeThumb),
    MENU_ROW(exe::fn::hud::BSP_GuiScroller_EndThumbDrag, letThumbGo),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00683610 = game::entryOf<x32::CC_THISCALL, &::menu::construct>(); extern "C" void k3_00683610(x32::Cpu& c) { k3a_00683610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683790 = game::entryOf<x32::CC_THISCALL, &::menu::setContent>(); extern "C" void k3_00683790(x32::Cpu& c) { k3a_00683790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683380 = game::entryOf<x32::CC_THISCALL, &::menu::setBar>(); extern "C" void k3_00683380(x32::Cpu& c) { k3a_00683380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006833F0 = game::entryOf<x32::CC_THISCALL, &::menu::placesHaveChanged>(); extern "C" void k3_006833F0(x32::Cpu& c) { k3a_006833F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006834A0 = game::entryOf<x32::CC_THISCALL, &::menu::setHiddenHeight>(); extern "C" void k3_006834A0(x32::Cpu& c) { k3a_006834A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683330 = game::entryOf<x32::CC_THISCALL, &::menu::setAlphas>(); extern "C" void k3_00683330(x32::Cpu& c) { k3a_00683330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683680 = game::entryOf<x32::CC_THISCALL, &::menu::scrollToStart>(); extern "C" void k3_00683680(x32::Cpu& c) { k3a_00683680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683700 = game::entryOf<x32::CC_THISCALL, &::menu::scrollToEnd>(); extern "C" void k3_00683700(x32::Cpu& c) { k3a_00683700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683300 = game::entryOf<x32::CC_THISCALL, &::menu::runByItself>(); extern "C" void k3_00683300(x32::Cpu& c) { k3a_00683300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683A40 = game::entryOf<x32::CC_THISCALL, &::menu::takeThumb>(); extern "C" void k3_00683A40(x32::Cpu& c) { k3a_00683A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683320 = game::entryOf<x32::CC_THISCALL, &::menu::letThumbGo>(); extern "C" void k3_00683320(x32::Cpu& c) { k3a_00683320(c); }   // K3 direct target
