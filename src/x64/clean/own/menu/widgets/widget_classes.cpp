// widget_classes.cpp - the kinds of widgets: their numbers and names, how each is made, copied and deleted, and the pools their memory comes from.
// The loader of the layout files asks createWidget for a kind; copies are made for rows of lists and for icons on the map.
#include "../menu.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../scene/pools.h"

namespace menu {
namespace {
constexpr char kModule[] = "menu_widget_classes";

// ---- type numbers: each class has its own number, followed by those of the classes it comes from, and its name
template <u32 PLACE> u32 typeWord(const Widget*) { return global<u32>(PLACE); }
template <u32 FIRST, u32 COUNT> bool isKindOf(const Widget*, u32 type) {
    for (u32 i = 0; i < COUNT; ++i) if (global<u32>(FIRST + 4 * i) == type) return true;
    return false;
}
u32 newTypeNumber() { return field<u32>(callVia<u8*>(k3_006FAC20, ::game::exe::fn::scene::typeCounter, 0), 4)++; }
void nameBaseClass() { call(::game::exe::fn::guiElement::typeIdInit, ::game::exe::var::menu::nameBaseClassValue); }
struct TypeRecord { u32 type, base, root, name; };
void nameClass(TypeRecord* record, u8& isNamed, u32 name) {               // type = own number, base = number of Widget
    if (isNamed) return;
    isNamed = 1;
    record->name = name;
    nameBaseClass();
    record->base = global<u32>(::game::exe::var::menu::nameBaseClassValue);
    record->root = global<u32>(::game::exe::var::menu::nameClassValue);
    record->type = newTypeNumber();
}
void nameIcon(TypeRecord* record) { nameClass(record, global<u8>(::game::exe::var::menu::nameIconValue), ::game::exe::var::menu::nameIconValue2); }
void nameIconAtStart() { nameIcon(&global<TypeRecord>(::game::exe::var::menu::nameIconAtStartValue)); }
void nameTextAtStart() { nameClass(&global<TypeRecord>(::game::exe::var::menu::nameTextAtStartValue), global<u8>(::game::exe::var::menu::nameTextAtStartValue2), ::game::exe::var::menu::nameTextAtStartValue3); }

// ---- memory
template <u32 POOL, u32 FUNCTION> void* takePlace(u32) { return call<void*>(FUNCTION, POOL); }
template <u32 POOL, u32 FUNCTION> void givePlace(void* object) { call(FUNCTION, POOL, {object}); }
template <class BLOCK> void* take(Pool<BLOCK>* pool) { return pool->take(); }
template <class BLOCK> void give(Pool<BLOCK>* pool, void* object) { pool->give(object); }

// ---- making one: a copy of from, or a new one
template <u32 TAKE, u32 BYTES, u32 COPY, u32 CONSTRUCT> Widget* create(const Widget* from) {
    auto* place = call<Widget*>(TAKE, BYTES);
    if (!place) return nullptr;
    return from ? call<Widget*>(COPY, place, {from}) : call<Widget*>(CONSTRUCT, place);
}
Widget* createWidget(s32 kind, const Widget* from) {                      // the order is that of WidgetKind, from 1
    if (kind < 1 || kind > 18) return nullptr;
    // the jump table of the exe: layer, group, text, line, bar, icon, scrollbar, grid, model, film, list, moving icon, curve, sound, button, clip box, section, frame
    static constexpr u32 kMakers[] = {::game::exe::fn::guiLayer::createInstance, ::game::exe::fn::guiGroup::create, ::game::exe::fn::guiText::defaultOrCopyFactory, ::game::exe::fn::guiLine::defaultOrCopyFactory, ::game::exe::fn::guiProgbar::defaultOrCopyFactory, ::game::exe::fn::guiIcon::defaultOrCopyFactory, ::game::exe::fn::guiScrollbar::defaultOrCopyFactory, ::game::exe::fn::guiGrid::defaultOrCopyFactory, ::game::exe::fn::guiModel::defaultOrCopyFactory, ::game::exe::fn::guiMovie::defaultOrCopyFactory, ::game::exe::fn::guiListbox::createOrCopy, ::game::exe::fn::guiAnimIcon::defaultOrCopyFactory, ::game::exe::fn::guiCurve::defaultOrCopyFactory, ::game::exe::fn::guiSound::defaultOrCopyFactory, ::game::exe::fn::guiButton::defaultOrCopyFactory, ::game::exe::fn::guiClipBox::defaultOrCopyFactory, ::game::exe::fn::guiSection::defaultOrCopyFactory, ::game::exe::fn::guiFrameBox::allocateAndConstruct};
    return call<Widget*>(kMakers[kind - 1], from);
}
Widget* createNamedInScene(s32 kind, u32 name, const Widget* from) {      // and a node of the scene that draws it
    Widget* w = callRegisters<Widget*>(::game::exe::fn::guiLayout::createWidgetOfType, kind, from);
    void* model = call<void*>(::game::exe::fn::menu::allocateNode, 0x184);
    if (model) model = call<void*>(::game::exe::fn::effects::generatedModel, model, {name});
    callVia<u32>(k3_00AA6720, ::game::exe::fn::menu::setNode, w, {model});
    callVirtual(w, 29);
    return w;
}

// ---- deleting
template <u32 DESTROY, u32 GIVE, u32 TABLE = 0> Widget* deleteFrom(Widget* w, u32 how) {
    if constexpr (TABLE != 0) w->table = TABLE;
    call(DESTROY, w);
    if (how & 1) call(GIVE, w);
    return w;
}
template <u32 DESTROY, u32 POOL, u32 GIVE, u32 TABLE = 0> Widget* deleteInto(Widget* w, u32 how) {
    if constexpr (TABLE != 0) w->table = TABLE;
    call(DESTROY, w);
    if (how & 1) call(GIVE, POOL, {w});
    return w;
}
void destroyAnimated(Widget* w) { w->table = exe::vtable::MenuAnimated; call(exe::fn::menu::destroyIcon, w); }
void destroyCounted(u32* w) { *w = ::game::exe::vtable::CountedObject; callVia<u32>(k3_00BD30F0, ::game::exe::fn::counted::end, w); }
u32* deleteCounted(u32* w, u32 how) { destroyCounted(w); if (how & 1) game::release(w); return w; }

// ---- group, clip box: nothing but their children
template <u32 TABLE, s32 KIND> Widget* constructPlain(Widget* w) { call(exe::fn::menu::constructWidget, w, {KIND}); w->table = TABLE; return w; }
template <u32 TABLE> Widget* copyPlain(Widget* w, const Widget* from) { call(exe::fn::menu::copyWidget, w, {from}); w->table = TABLE; return w; }
// ---- line
struct Line : Widget { Vector<Vec2> points; u32 unknownFC, unknown100; };
AT_OFFSET(Line, unknown100, 0x100);
Line* constructLine(Line* w) {
    call(exe::fn::menu::constructWidget, w, {kLine});
    w->table = exe::vtable::MenuLine;
    for (const u32 offset : {0xF0u, 0xF4u, 0xF8u, 0xFCu}) field<u32>(w, offset) = 0;
    field<u32>(w, 0x100) = 4;
    return w;
}
Line* copyLine(Line* w, const Line* from) {
    call(exe::fn::menu::copyWidget, w, {from});
    w->table = exe::vtable::MenuLine;
    callVia<u32>(k3_0079EE20, ::game::exe::fn::menu::copyLineCall, &w->points, {&from->points});
    return w;
}
Line* deleteLine(Line* w, u32 how) {                                      // its points are a std::vector at +EC
    w->table = exe::vtable::MenuLine;
    if (void* points = field<Ref<void>>(w, 0xF0).get()) game::release(points);
    field<u32>(w, 0xF0) = field<u32>(w, 0xF4) = field<u32>(w, 0xF8) = 0;
    call(exe::fn::menu::destroyWidget, w);
    if (how & 1) call(::game::exe::fn::guiLinePool::free, ::game::exe::var::menu::deleteLineValue, {w});
    return w;
}
// ---- progress bar
struct ProgressBar : Widget { GAP(EC, 138); float value; };
AT_OFFSET(ProgressBar, value, 0x138);
ProgressBar* constructBar(ProgressBar* w) {
    call(exe::fn::menu::constructIcon, w);
    w->table = exe::vtable::MenuBar;
    w->value = 1;
    w->kind = kProgressBar;
    return w;
}
ProgressBar* copyBar(ProgressBar* w, const ProgressBar* from) {
    call(exe::fn::menu::copyIcon, w, {from});
    w->table = exe::vtable::MenuBar;
    w->value = from->value;
    return w;
}
float barValue(const ProgressBar* w) { return w->value; }
// ---- scrollbar
struct Scrollbar : Widget { float value, least, most; u32 unknownF8; };
AT_OFFSET(Scrollbar, unknownF8, 0xF8);
Scrollbar* constructScrollbar(Scrollbar* w) {
    call(exe::fn::menu::constructWidget, w, {kScrollbar});
    w->table = exe::vtable::MenuScrollbar;
    w->value = w->least = w->most = 0;
    w->unknownF8 = 1;
    return w;
}
Scrollbar* copyScrollbar(Scrollbar* w, const Scrollbar* from) {
    call(exe::fn::menu::copyWidget, w, {from});
    w->table = exe::vtable::MenuScrollbar;
    w->value = from->value;
    w->least = from->least;
    w->most = from->most;
    w->unknownF8 = from->unknownF8;
    return w;
}
void setMost(Scrollbar* w, float most) {
    w->most = most;
    if (w->least > most) w->least = most;
    if (w->value > most) call(::game::exe::fn::guiScrollbar::setValue, w, {most});
    callVirtual(w, 31);
}
// ---- model
Widget* constructModel(Widget* w) {
    call(exe::fn::menu::constructWidget, w, {kModel});
    w->table = exe::vtable::MenuModel;
    for (const u32 offset : {0xECu, 0xF0u, 0x10Cu, 0x110u, 0x114u, 0x118u}) field<u32>(w, offset) = 0;
    return w;
}
// ---- icon with a row of pictures
struct AnimatedIcon : Widget { GAP(EC, 138); float picturesPerSecond, unknown13C; u8 unknown140, isLoop, isForward; };
AT_OFFSET(AnimatedIcon, isForward, 0x142);
AnimatedIcon* constructAnimated(AnimatedIcon* w) {
    call(exe::fn::menu::constructIcon, w);
    w->table = exe::vtable::MenuAnimated;
    w->unknown140 = w->isLoop = w->isForward = 1;
    w->picturesPerSecond = 30;
    w->unknown13C = 0;
    w->kind = kAnimatedIcon;
    return w;
}
AnimatedIcon* copyAnimated(AnimatedIcon* w, const AnimatedIcon* from) {
    call(exe::fn::menu::copyIcon, w, {from});
    w->table = exe::vtable::MenuAnimated;
    w->picturesPerSecond = from->picturesPerSecond;
    w->unknown13C = from->unknown13C;
    w->unknown140 = from->unknown140;
    w->isLoop = from->isLoop;
    w->isForward = from->isForward;
    return w;
}
void setForward(AnimatedIcon* w, u8 on) { w->isForward = on; }
void setLoop(AnimatedIcon* w, u8 on) { w->isLoop = on; }
void setPicturesPerSecond(AnimatedIcon* w, float speed) { w->picturesPerSecond = speed; }
// ---- section of a circle
Widget* constructSection(Widget* w) {
    call(exe::fn::menu::constructWidget, w, {kSection});
    w->table = exe::vtable::MenuSection;
    for (const u32 offset : {0xECu, 0xF0u, 0x110u, 0x114u}) field<u32>(w, offset) = 0;
    for (const u32 offset : {0xF4u, 0xF8u, 0xFCu, 0x100u, 0x118u, 0x11Cu}) field<float>(w, offset) = 0;
    for (const u32 offset : {0x104u, 0x120u, 0x124u}) field<float>(w, offset) = 1;
    field<float>(w, 0x108) = 0.5f;
    field<u8>(w, 0x10C) = 1;
    return w;
}
void setSizeOfSection(Widget* w, const Vec2* size) { call(::game::exe::fn::guiWidget::setSize, w, {size}); callVirtual(w, 31); }
float angleInCircle(void*, float angle) {                                 // into -pi .. pi
    constexpr float kTurn = 6.28318548f, kHalf = 3.14159274f;
    angle = static_cast<float>(std::fmod(static_cast<double>(angle), static_cast<double>(kTurn)));
    if (angle <= -kHalf) return angle + kTurn;
    return angle > kHalf ? angle - kTurn : angle;
}
// ---- button: all buttons stand in a list
struct Button : Widget { u32 unknownEC; Ref<Widget> label; String labelName; };
AT_OFFSET(Button, labelName, 0xF4);
Button* constructButton(Button* w) {
    call(exe::fn::menu::constructWidget, w, {15});
    w->table = exe::vtable::MenuButton;
    w->unknownEC = 0;
    w->label.address = 0;
    w->labelName.construct();
    Ref<Widget> self;
    setRef(self, static_cast<Widget*>(w));
    global<List<Ref<Widget>>>(::game::exe::var::menu::constructButtonValue).append(self);
    return w;
}
void destroyButton(Button* w) {
    w->table = exe::vtable::MenuButton;
    Ref<Widget> self;
    setRef(self, static_cast<Widget*>(w));
    call(::game::exe::fn::stl::buttonListRemove, ::game::exe::var::menu::constructButtonValue, {&self});
    global<u32>(::game::exe::var::menu::theValue) = 0;                                            // the chosen button
    w->labelName.destroy();
    call(exe::fn::menu::destroyWidget, w);
}
void startButtonList() {
    auto& list = global<List<Ref<Widget>>>(::game::exe::var::menu::constructButtonValue);
    setRef(list.head, call<List<Ref<Widget>>::Node*>(::game::exe::fn::stl::buttonListAllocateSentinel, &list));
    list.count = 0;
    call(::game::exe::fn::scene::atEnd, 0, {::game::exe::fn::guiButtonRegistry::destroyGlobal});
}

// ---- fades and moves that run on a widget
struct TimedEntry { u32 table; float left; u32 owner; };
TimedEntry* constructEntry(TimedEntry* e, u32 owner) { *e = {exe::vtable::MenuEntry, 0, owner}; return e; }
void resetEntry(TimedEntry* e) { e->table = exe::vtable::MenuEntry; }
TimedEntry* deleteEntry(TimedEntry* e, u32 how) { e->table = exe::vtable::MenuEntry; if (how & 1) game::release(e); return e; }
bool advanceEntry(TimedEntry* e, float seconds, u32) {                    // true = still runs or went on with the next step
    e->left -= seconds;
    if (e->left >= 0) return true;
    const bool goesOn = callVirtual<bool>(e, 2, {-e->left});              // the time that is left over
    e->left = 0;
    return goesOn;
}
struct FadeEntry : TimedEntry { float from, to; };
FadeEntry* constructFade(FadeEntry* e, u32 owner) { constructEntry(e, owner); e->table = exe::vtable::MenuFade; e->from = e->to = 1; return e; }
void fadeRange(FadeEntry* e, float from, float to) { e->from = from; e->to = to; }

x32::Rep rows[] = {
    MENU_ROW(0xA9E070, isKindOf<0xF8BC88, 2>),
    MENU_ROW(0xAA1CC0, isKindOf<0xF8BDD8, 3>),
    MENU_ROW(0xAA38B0, isKindOf<0xF8BF88, 3>),
    MENU_ROW(0xAA6700, typeWord<0xF8BC88>),
    MENU_ROW(0xAA6710, typeWord<0xF8BC90>),
    MENU_ROW(0xAA6E20, typeWord<0x109DB84>),
    MENU_ROW(0xAAC7D0, typeWord<0xF8BD84>),
    MENU_ROW(0xAAC7E0, typeWord<0xF8BD90>),
    MENU_ROW(0xAAFEB0, isKindOf<0xF8BD84, 3>),
    MENU_ROW(0xAB1080, typeWord<0xF8BDD8>),
    MENU_ROW(0xAB1090, typeWord<0xF8BDE4>),
    MENU_ROW(0xAB6A30, typeWord<0xF8BE28>),
    MENU_ROW(0xAB6A60, typeWord<0xF8BE34>),
    MENU_ROW(0xAB83D0, isKindOf<0xF8BE28, 3>),
    MENU_ROW(0xABC020, typeWord<0xF8BE94>),
    MENU_ROW(0xABC030, typeWord<0xF8BEA0>),
    MENU_ROW(0xABE610, typeWord<0xF8BEE4>),
    MENU_ROW(0xABE620, typeWord<0xF8BEF0>),
    MENU_ROW(0xABF4C0, isKindOf<0xF8BEE4, 3>),
    MENU_ROW(0xAC1B90, typeWord<0xF8BF34>),
    MENU_ROW(0xAC1BA0, typeWord<0xF8BF40>),
    MENU_ROW(0xAC2920, isKindOf<0xF8BF34, 3>),
    MENU_ROW(0xAC3F80, typeWord<0xF8BF88>),
    MENU_ROW(0xAC3F90, typeWord<0xF8BF94>),
    MENU_ROW(0xAC6F70, isKindOf<0xF8BFD8, 3>),
    MENU_ROW(0xAC77A0, typeWord<0xF8BFEC>),
    MENU_ROW(0xAC77B0, typeWord<0xF8BFFC>),
    MENU_ROW(0xAC77F0, isKindOf<0xF8BFEC, 4>),
    MENU_ROW(0xAC7C00, typeWord<0xF8C03C>),
    MENU_ROW(0xAC7C10, typeWord<0xF8C048>),
    MENU_ROW(0xAC7C60, isKindOf<0xF8C03C, 3>),
    MENU_ROW(0xAC8EC0, typeWord<0xF8C088>),
    MENU_ROW(0xAC8ED0, typeWord<0xF8C094>),
    MENU_ROW(0xACB140, isKindOf<0xF8C088, 3>),
    MENU_ROW(0xACBCD0, typeWord<0xF8C0D4>),
    MENU_ROW(0xACBCE0, typeWord<0xF8C0E0>),
    MENU_ROW(0xACC780, isKindOf<0xF8C0D4, 3>),
    MENU_ROW(0xACE080, typeWord<0xF8C174>),
    MENU_ROW(0xACE090, typeWord<0xF8C180>),
    MENU_ROW(0xACE0C0, isKindOf<0xF8C174, 3>),
    MENU_ROW(0xACEAE0, typeWord<0xF8C1C0>),
    MENU_ROW(0xACEAF0, typeWord<0xF8C1CC>),
    MENU_ROW(0xAD26A0, isKindOf<0xF8C1C0, 3>),
    MENU_ROW(0xAB3180, nameIcon),
    MENU_STDCALL(0xCD71A0, nameIconAtStart),
    MENU_STDCALL(0xCD7210, nameTextAtStart),
    // making
    MENU_ROW(0xAA12F0, create<0xAC76D0, 0xEC, 0xAC6FA0, 0xAC6F50>),        // group
    MENU_ROW(0xAA1380, create<0xAB79E0, 0x1F4, 0xABB2C0, 0xAB9650>),       // text
    MENU_ROW(0xAA14A0, create<0xAB2B60, 0x140, 0xAC7840, 0xAC77C0>),       // progress bar
    MENU_ROW(0xAA1530, create<0xAC2380, 0x104, 0xAC2D60, 0xAC2D00>),       // line
    MENU_ROW(0xAA15C0, create<0xAC84F0, 0xFC, 0xAC7CB0, 0xAC7C20>),        // scrollbar
    MENU_ROW(0xAA1650, create<0xAC9EA0, 0x124, 0xACB3F0, 0xACB0A0>),       // grid
    MENU_ROW(0xAA16E0, create<0xACC490, 0x11C, 0xACCF70, 0xACC740>),       // model
    MENU_ROW(0xAA1770, create<0xAAD990, 0x130, 0xAAFFF0, 0xAAFE20>),       // film
    MENU_ROW(0xAA1800, create<0xABC790, 0x140, 0xABE100, 0xABE030>),       // curve
    MENU_ROW(0xAA1920, create<0xACEA10, 0x10C, 0xACE0F0, 0xACE0A0>),       // clip box
    MENU_ROW(0xAA19B0, create<0xABF080, 0x12C, 0xABF5B0, 0xABF420>),       // section
    MENU_ROW(0xAA1A40, create<0xAD0280, 0x11C, 0xAD27A0, 0xAD2600>),       // frame
    MENU_ROW(0xAA2340, create<0xAD3960, 0x144, 0xAA1C60, 0xAD2D50>),       // moving icon
    MENU_ROW(0xAA4440, create<0xAAC260, 0xFC, 0xAA3C60, 0xAAC6F0>),        // button
    MENU_ROW(0xAA64B0, create<0xA9B7E0, 0x17C, 0xAA5B40, 0xA9DF40>),       // list
    MENU_ROW2(0xAA6560, createWidget),
    MENU_ROW2(0xAA6640, createNamedInScene),
    MENU_ROW(0xAC6F50, constructPlain<exe::vtable::MenuGroup, kGroup>),
    MENU_ROW(0xAC6FA0, copyPlain<exe::vtable::MenuGroup>),
    MENU_ROW(0xACE0A0, constructPlain<exe::vtable::MenuClip, kClipBox>),
    MENU_ROW(0xACE0F0, copyPlain<exe::vtable::MenuClip>),
    MENU_ROW(0xAC2D00, constructLine),
    MENU_ROW(0xAC2D60, copyLine),
    MENU_ROW(0xAC2CA0, deleteLine),
    MENU_ROW(0xAC77C0, constructBar),
    MENU_ROW(0xAC7840, copyBar),
    MENU_ROW(0xAC7820, barValue),
    MENU_ROW(0xAC7C20, constructScrollbar),
    MENU_ROW(0xAC7CB0, copyScrollbar),
    MENU_ROW(0xAC7DE0, setMost),
    MENU_ROW(0xACC740, constructModel),
    MENU_ROW(0xAD2D50, constructAnimated),
    MENU_ROW(0xAA1C60, copyAnimated),
    MENU_ROW(0xAD2E00, setForward),
    MENU_ROW(0xAD2E10, setLoop),
    MENU_ROW(0xAD2E20, setPicturesPerSecond),
    MENU_ROW(0xABF420, constructSection),
    MENU_ROW(0xABE670, setSizeOfSection),
    MENU_ROW(0xABE960, angleInCircle),
    MENU_ROW(0xAAC6F0, constructButton),
    MENU_ROW(0xAAC530, destroyButton),
    MENU_STDCALL(0xCD70C0, startButtonList),
    // deleting
    MENU_ROW(0xAD2DC0, destroyAnimated),
    MENU_ROW(0xAA1D50, deleteFrom<0xAD2DC0, 0xAD3420>),
    MENU_ROW(0xAA38F0, deleteFrom<0xAC5480, 0xAC4C40>),
    MENU_ROW(0xAA3D10, deleteFrom<0xAAC530, 0xAABD60>),
    MENU_ROW(0xAC7900, deleteFrom<exe::fn::menu::destroyIcon, 0xAB24A0, exe::vtable::MenuBar>),
    MENU_ROW(0xA9E210, deleteInto<0xA9E130, 0xF8BC10, 0xA9B150>),
    MENU_ROW(0xAB0480, deleteInto<0xAAFEF0, 0xF8BD4C, 0xAAD1C0>),
    MENU_ROW(0xAB8EE0, deleteInto<0xAB8250, 0xF8BDF0, 0xAB75A0>),
    MENU_ROW(0xABE010, deleteInto<0xABDE90, 0xF8BE5C, 0xABC410>),
    MENU_ROW(0xABF590, deleteInto<0xABF4F0, 0xF8BEAC, 0xABEC40>),
    MENU_ROW(0xACBC90, deleteInto<0xACBBF0, 0xF8C050, 0xAC9640>),
    MENU_ROW(0xACC880, deleteInto<0xACC7B0, 0xF8C09C, 0xACC050>),
    MENU_ROW(0xAD29B0, deleteInto<0xAD2880, 0xF8C188, 0xACF610>),
    MENU_ROW(0xAC8210, deleteInto<exe::fn::menu::destroyWidget, 0xF8C004, 0xAC80A0, exe::vtable::MenuScrollbar>),
    MENU_ROW(0xACE620, deleteInto<exe::fn::menu::destroyWidget, 0xF8C13C, 0xACE4A0, exe::vtable::MenuClip>),
    MENU_ROW(0xAC73E0, deleteInto<exe::fn::menu::destroyWidget, 0xF8BFA0, 0xAC7260, exe::vtable::MenuGroup>),
    MENU_ROW(0xAA6E10, destroyCounted),
    MENU_ROW(0xAA6E30, deleteCounted),
    // pools
    MENU_ROW(0x736090, give<PoolBlock<0x18, 1024>>),
    MENU_ROW(0xAA75F0, give<PoolBlock<0xEC, 64>>),
    MENU_ROW(0xAB75A0, give<PoolBlock<0x1F4, 64>>),
    MENU_ROW(0xAC47F0, give<PoolBlock<0x124, 32>>),
    MENU_ROW(0xAC7260, give<PoolBlock<0xEC, 32>>),
    MENU_ROW(0xAC9640, give<PoolBlock<0x124, 16>>),
    MENU_ROW(0xAC80A0, give<PoolBlock<0xFC, 16>>),
    MENU_ROW(0xA9B580, take<PoolBlock<0x17C, 16>>),
    MENU_ROW(0xAC83C0, take<PoolBlock<0xFC, 16>>),
    MENU_ROW(0xACC350, take<PoolBlock<0x11C, 8>>),
    MENU_ROW(0x7373F0, givePlace<0xE1768C, 0x736090>),
    MENU_ROW(0xA9B330, givePlace<0xF8BC10, 0xA9B150>),
    MENU_ROW(0xA9B7E0, takePlace<0xF8BC10, 0xA9B580>),
    MENU_ROW(0xAABD60, givePlace<0xF8BD00, 0xAABAB0>),
    MENU_ROW(0xAAD550, givePlace<0xF8BD4C, 0xAAD1C0>),
    MENU_ROW(0xAAD990, takePlace<0xF8BD4C, 0xAAD6D0>),
    MENU_ROW(0xAB24A0, givePlace<0xF8BDA0, 0xAB2150>),
    MENU_ROW(0xAB2B60, takePlace<0xF8BDA0, 0xAB2930>),
    MENU_ROW(0xAB76F0, givePlace<0xF8BDF0, 0xAB75A0>),
    MENU_ROW(0xAB79E0, takePlace<0xF8BDF0, 0xAB78A0>),
    MENU_ROW(0xABC560, givePlace<0xF8BE5C, 0xABC410>),
    MENU_ROW(0xABC790, takePlace<0xF8BE5C, 0xABC650>),
    MENU_ROW(0xABED90, givePlace<0xF8BEAC, 0xABEC40>),
    MENU_ROW(0xABF080, takePlace<0xF8BEAC, 0xABEF40>),
    MENU_ROW(0xAC2080, givePlace<0xF8BEFC, 0xAC1F30>),
    MENU_ROW(0xAC2380, takePlace<0xF8BEFC, 0xAC2240>),
    MENU_ROW(0xAC4C40, givePlace<0xF8BF50, 0xAC47F0>),
    MENU_ROW(0xAC51A0, takePlace<0xF8BF50, 0xAC4E50>),
    MENU_ROW(0xAC73D0, givePlace<0xF8BFA0, 0xAC7260>),
    MENU_ROW(0xAC76D0, takePlace<0xF8BFA0, 0xAC7590>),
    MENU_ROW(0xAC8200, givePlace<0xF8C004, 0xAC80A0>),
    MENU_ROW(0xAC84F0, takePlace<0xF8C004, 0xAC83C0>),
    MENU_ROW(0xAC98F0, givePlace<0xF8C050, 0xAC9640>),
    MENU_ROW(0xAC9EA0, takePlace<0xF8C050, 0xAC9C10>),
    MENU_ROW(0xACC1C0, givePlace<0xF8C09C, 0xACC050>),
    MENU_ROW(0xACC490, takePlace<0xF8C09C, 0xACC350>),
    MENU_ROW(0xACE610, givePlace<0xF8C13C, 0xACE4A0>),
    MENU_ROW(0xACEA10, takePlace<0xF8C13C, 0xACE8D0>),
    MENU_ROW(0xACF8E0, givePlace<0xF8C188, 0xACF610>),
    MENU_ROW(0xAD0280, takePlace<0xF8C188, 0xAD0050>),
    MENU_ROW(0xAD3420, givePlace<0xF8C1D4, 0xAD32B0>),
    MENU_ROW(0xAD3960, takePlace<0xF8C1D4, 0xAD3820>),
    // fades and moves
    MENU_ROW(0xAD3970, constructEntry),
    MENU_ROW(0xAD3990, resetEntry),
    MENU_ROW(0xAD3A40, deleteEntry),
    MENU_ROW(0xAD39A0, advanceEntry),
    MENU_ROW(0xAC2ED0, constructFade),
    MENU_ROW(0xAC2F20, fadeRange),
};
extern "C" const x32::Fn k3a_00AA6560 = (game::entryOf<x32::CC_FASTCALL, &createWidget>()); extern "C" void k3_00AA6560(x32::Cpu& c) { k3a_00AA6560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA6640 = (game::entryOf<x32::CC_FASTCALL, &createNamedInScene>()); extern "C" void k3_00AA6640(x32::Cpu& c) { k3a_00AA6640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB3180 = (game::entryOf<x32::CC_THISCALL, &nameIcon>()); extern "C" void k3_00AB3180(x32::Cpu& c) { k3a_00AB3180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ABE960 = (game::entryOf<x32::CC_THISCALL, &angleInCircle>()); extern "C" void k3_00ABE960(x32::Cpu& c) { k3a_00ABE960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC2F20 = (game::entryOf<x32::CC_THISCALL, &fadeRange>()); extern "C" void k3_00AC2F20(x32::Cpu& c) { k3a_00AC2F20(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
