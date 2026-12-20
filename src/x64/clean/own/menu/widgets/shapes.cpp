// shapes.cpp - lines, curves, sections of a circle, frames, models, layers, grids, clip boxes, buttons: making, deleting, properties and other short functions.
#include "text_parts.h"
#include "own/shared/x87_copy.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_shapes";

// ---- line
struct Line : Widget { Vector<Vec2> points; u32 unknownFC, unknown100; };
AT_OFFSET(Line, unknownFC, 0xFC);
void lineLoaded(Line* w) { widgetLoaded(w); callVirtual(w, 20, {&w->colour}); callVirtual(w, 32); }
void lineReset(Line* w) {
    w->points.clear();
    w->unknownFC = 0;
    call(::game::exe::fn::guiLine::ensureCapacity, w, {4});                                               // room for four points
    auto* element = static_cast<u32*>(firstElement(w));
    element[4] = element[6] = 0;
}
void lineAddPoint(Line* w, float x, float y) { const Vec2 point{x, y}; call(::game::exe::fn::menu::cam4PairPush, &w->points, {&point}); }

// ---- curve
struct Curve : Widget { GAP(EC, F8); Array<float> widths; GAP(104, 10C); Array<Vec2> points; GAP(118, 124); float unknown124, unknown128; GAP(12C, 140); };
AT_OFFSET(Curve, points, 0x10C); AT_OFFSET(Curve, unknown124, 0x124);
void curveLoaded(Curve* w) { widgetLoaded(w); w->isActive = 1; }
void reservePoints(Array<Vec2>& points, s32 wanted) {                   // 86A350: room for at least 1; the points are copied through the x87, the old block given back
    wanted = std::max(wanted, 1);
    if (points.capacity >= wanted) return;
    Vec2* const larger = static_cast<Vec2*>(::game::allocate(static_cast<u32>(wanted) * 8u));
    ::game::Ref<Vec2> to, from = points.items;
    setRef(to, larger);
    for (s32 i = 0; i < points.count; ++i, to.address += 8u, from.address += 8u)                  // 86A381: 32-bit places; a null place is skipped
        if (to.address) *to.get() = {::game::x87Copy(from.get()->x), ::game::x87Copy(from.get()->y)};
    ::game::release(points.items.get());
    setRef(points.items, larger);
    points.capacity = wanted;
}
void curveClear(Curve* w) {                                               // ABC920: the points resized to 0 (room first when the capacity is below 0), then the widths
    if (w->points.capacity < 0) reservePoints(w->points, 0);
    w->points.count = 0;
    callVia<u32>(k3_00818030, ::game::exe::fn::floatArray::resize, &w->widths, {0});
}
void curveAdd(Curve* w, const Vec2* point, float width) { w->points.append(*point); w->widths.append(width); }
void curveStart(Curve* w) {
    w->table = ::game::exe::vtable::GuiCurve;
    for (u32 offset = 0xEC; offset <= 0x13C; offset += 4) if (offset != 0x130) field<u32>(w, offset) = 0;
    w->unknown124 = w->unknown128 = 1;
}
Curve* curveConstruct(Curve* w) { call(exe::fn::menu::constructWidget, w, {kCurve}); curveStart(w); return w; }
Curve* curveCopy(Curve* w, const Widget* from) { call(exe::fn::menu::copyWidget, w, {from}); curveStart(w); return w; }                             // its points are not copied

// ---- section of a circle
struct Section : Widget { String textureName; GAP(F4, 114); Counted<CountedObject> texture; float textureArea[4]; GAP(128, 12C); };
AT_OFFSET(Section, texture, 0x114);
void sectionDestroy(Section* w) {
    w->table = ::game::exe::vtable::MenuSection;
    w->texture.set(nullptr);
    w->textureName.destroy();
    call(exe::fn::menu::destroyWidget, w);
}
void sectionSetTexture(Section* w, const String* name) {
    if (call<bool>(exe::fn::menu::equalNames, &w->textureName, {name})) return;
    w->textureName.assign(name->view());
    Vec2 size;
    w->texture.address = call(::game::exe::fn::gui::textureOf, guiManager(), {&w->textureName, w->textureArea, &size, 1.0f});
    callVirtual(w, 31);
}

// ---- frame: a box with a border, drawn from nine parts of a picture
struct FrameState { Ref<void> texture; GAP(4, C); Vec2 place; GAP(14, 2C); };
static_assert(sizeof(FrameState) == 0x2C);
struct Frame : Widget { s16 state; GAP(EE, F0); Vector<FrameState> states; u8 isFixed; GAP(101, 104); String shader; Vec2 border, corner; };
AT_OFFSET(Frame, isFixed, 0x100); static_assert(sizeof(Frame) == 0x11C);
Frame* frameConstruct(Frame* w) {
    call(exe::fn::menu::constructWidget, w, {kFrame});
    w->table = ::game::exe::vtable::GuiFrameBoxCopy;
    w->state = -1;
    w->states.construct();
    w->isFixed = 1;
    w->shader.construct();
    w->border = {0.058333f, 0.058333f};
    w->corner = {0.077777f, 0.077777f};
    return w;
}
void frameDestroy(Frame* w) {
    w->table = ::game::exe::vtable::GuiFrameBoxCopy;
    w->shader.destroy();
    call(::game::exe::fn::stl::vectorTidyDestroy, &w->states);
    call(exe::fn::menu::destroyWidget, w);
}
s32 frameStates(const Frame* w) { return w->states.size(); }
void frameLoaded(Frame* w) { widgetLoaded(w); callVirtual(w, 33, {0}); }
void frameSelect(Frame* w, u32 state) {
    const s16 index = static_cast<s16>(state);
    if (index == w->state) return;
    if (static_cast<u32>(index) >= static_cast<u32>(w->states.size()) && w->isFixed) return;
    callVirtual(w, 32, {state});
}
void framePlace(Frame* w, const Vec2* place) {
    w->pivot = *place;
    recompose(w);
    if (w->state == -1) return;
    w->states[w->state].place = *place;
    callVirtual(w, 34);
}
Vec2* frameStateSize(Frame* w, Vec2* to, s32 index) { callRegisters(::game::exe::fn::guiFrameBox::textureNativeSize, to, w->states[index].texture); return to; }

// ---- model
void modelDestroy(ModelWidget* w) {
    w->table = ::game::exe::vtable::MenuModel;
    w->resource.set(nullptr);
    w->animation.destroy();
    w->file.destroy();
    call(exe::fn::menu::destroyWidget, w);
}
void modelSetTransform(ModelWidget* w, const Vec3* turn, const Vec3* place) {
    w->turn = *turn;
    w->place = *place;
    alignas(16) float matrix[16];
    const Vec3 position = w->place, zero{};
    const u32 made = callRegistersVia<u32>(k3_00B64470, ::game::exe::fn::matrix::composeEulerScaleTranslation, matrix, &zero, {&position, &w->turn});
    callVirtual(w->model.get(), 14, {made});
}

// ---- layer: a page with its own camera
struct Layer : Widget { Counted<CountedObject> scene; u32 camera; u8 ownsScene; GAP(F5, FC); s32 priority; String name; };
AT_OFFSET(Layer, name, 0x100);
void layerDestroy(Layer* w) {
    w->table = ::game::exe::vtable::GuiLayer;
    if (!w->ownsScene) w->scene.set(nullptr);
    else {
        call(::game::exe::fn::guiManager::removeCameraStore, guiManager(), {w->camera});
        if (w->scene) call(::game::exe::fn::nativeScene::release, w->scene);
        w->scene.address = 0;
    }
    w->name.destroy();
    call(exe::fn::menu::destroyWidget, w);
}
void layerSetName(Layer* w, const String* name) { if (&w->name != name) w->name.assign(name->view()); }
void layerWrite(Layer* w, void* writer) {
    writeProperty(writer, "Priority", w->priority, 0);
    call(exe::fn::menu::writeWidget, w, {writer});
}
void writeWhole(void* writer, u32 nameType, u32 name, s32 value, s32 otherwise) {
    if (!sameProperty(value, otherwise)) callVirtual(writer, 3, {nameType, name, kWholeProperty, value});
}

// ---- clip box
struct ClipBox : Widget { GAP(EC, 104); Vec2 border; };
constexpr Vec2 kUsualBorder{0.1f, 0.1f};
void clipRead(ClipBox* w, void* reader) {
    call(exe::fn::menu::readWidget, w, {reader});
    const Vec2 usual = kUsualBorder;
    readProperty(reader, "BorderWidth", Property::at(kPairProperty, &w->border), Property::at(kPairProperty, &usual));
    callVirtual(w, 9);
}
void clipWrite(ClipBox* w, void* writer) {
    call(exe::fn::menu::writeWidget, w, {writer});
    const Vec2 usual = kUsualBorder;
    writeProperty(writer, "BorderWidth", Property::at(kPairProperty, &w->border), Property::at(kPairProperty, &usual));
}

// ---- grid
struct Grid : Widget { Vector<u8> columns; u32 unknownFC, unknown100; Vec2 cellSize; u8 unknown10C; GAP(10D, 110); float unknown110, unknown114; Ref<Widget> group; float unknown11C, unknown120; };
static_assert(sizeof(Grid) == 0x124);
Grid* gridConstruct(Grid* w) {
    call(exe::fn::menu::constructWidget, w, {kGrid});
    w->table = ::game::exe::vtable::GuiGridCopy;
    w->columns.construct();
    w->unknownFC = w->unknown100 = 0;
    w->cellSize = {};
    w->unknown10C = 1;
    w->unknown110 = w->unknown114 = w->unknown11C = w->unknown120 = 0;
    w->group.address = 0;
    return w;
}
void gridDestroy(Grid* w) {
    w->table = ::game::exe::vtable::GuiGridCopy;
    callVia<u32>(k3_00ACB9B0, ::game::exe::fn::guiGrid::setCellCount, w, {0});                                               // no cells
    if (w->columns.first) {
        callRegisters(::game::exe::fn::stl::dwordVectorRecordRangeDestroy, w->columns.first, w->columns.last, {&w->columns, w});
        game::release(w->columns.first.get());
    }
    w->columns.construct();
    call(exe::fn::menu::destroyWidget, w);
}
void gridRead(Grid* w, void* reader) { call(exe::fn::menu::readWidget, w, {reader}); readProperty(reader, "CellSize", Property::at(kPairProperty, &w->cellSize)); }
void gridConstructed(Grid* w) {                                           // what is shown in the cells hangs below a group
    call(exe::fn::gui::managerOf, 0);                                          // makes the manager if there is none yet
    const OwnedString name("Visual_Group");
    setRef(w->group, callRegisters<Widget*>(::game::exe::fn::guiWidget::createWithSceneNode, kGroup, &name, {0}));
    call(::game::exe::fn::menu::attach, w, {w->group, 0});
}

// ---- button
struct Button : Widget { u32 unknownEC; Ref<Widget> label; String labelName; };
void buttonRead(Button* w, void* reader) {
    call(exe::fn::menu::readWidget, w, {reader});
    readProperty(reader, "Label", Property::at(kTextProperty, &w->labelName), {kTextProperty, exe::var::strings::empty});
    if (!w->labelName.isEmpty()) setRef(w->label, call<Widget*>(::game::exe::fn::widget::findChild, w, {&w->labelName, 1}));
    if (w->label) callVirtual(w->label.get(), 32, {w->isDisabled ? 3 : 0});
}
void buttonWrite(Button* w, void* writer) {
    call(exe::fn::menu::writeWidget, w, {writer});
    writeProperty(writer, "Label", {kTextProperty, w->labelName.characters ? w->labelName.characters.address : ::game::exe::var::menu::buttonWriteValue}, {kTextProperty, exe::var::strings::empty});
}

x32::Rep rows[] = {
    MENU_ROW(0xAC1BB0, lineLoaded),
    MENU_ROW(0xAC2950, lineReset),
    MENU_ROW(0xAC2DC0, lineAddPoint),
    MENU_ROW(0xABC040, curveLoaded),
    MENU_ROW(0xABC920, curveClear),
    MENU_ROW(0xABC970, curveAdd),
    MENU_ROW(0xABE030, curveConstruct),
    MENU_ROW(0xABE100, curveCopy),
    MENU_ROW(0xABF4F0, sectionDestroy),
    MENU_ROW(0xABF6F0, sectionSetTexture),
    MENU_ROW(0xAD2600, frameConstruct),
    MENU_ROW(0xAD2880, frameDestroy),
    MENU_ROW(0xAD2720, frameStates),
    MENU_ROW(0xACEB50, frameLoaded),
    MENU_ROW(0xACF070, frameSelect),
    MENU_ROW(0xACF1D0, framePlace),
    MENU_ROW(0xACF0C0, frameStateSize),
    MENU_ROW(0xACC7B0, modelDestroy),
    MENU_ROW(0xACBEC0, modelSetTransform),
    MENU_ROW(0xAC5480, layerDestroy),
    MENU_ROW(0xAC57E0, layerSetName),
    MENU_ROW(0xAC4D30, layerWrite),
    MENU_ROW(0xAC4AD0, writeWhole),
    MENU_ROW(0xACE650, clipRead),
    MENU_ROW(0xACE6D0, clipWrite),
    MENU_ROW(0xACB0A0, gridConstruct),
    MENU_ROW(0xACBBF0, gridDestroy),
    MENU_ROW(0xAC9900, gridRead),
    MENU_ROW(0xACA0B0, gridConstructed),
    MENU_ROW(0xAABD70, buttonRead),
    MENU_ROW(0xAAC270, buttonWrite),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00ABC920 = &x32::FnT<decltype(&::menu::curveClear)>::adapt<x32::CC_THISCALL, &::menu::curveClear>; extern "C" void k3_00ABC920(x32::Cpu& c) { k3a_00ABC920(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00ABC970 = &x32::FnT<decltype(&::menu::curveAdd)>::adapt<x32::CC_THISCALL, &::menu::curveAdd>; extern "C" void k3_00ABC970(x32::Cpu& c) { k3a_00ABC970(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00ABF6F0 = &x32::FnT<decltype(&::menu::sectionSetTexture)>::adapt<x32::CC_THISCALL, &::menu::sectionSetTexture>; extern "C" void k3_00ABF6F0(x32::Cpu& c) { k3a_00ABF6F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00ACBEC0 = &x32::FnT<decltype(&::menu::modelSetTransform)>::adapt<x32::CC_THISCALL, &::menu::modelSetTransform>; extern "C" void k3_00ACBEC0(x32::Cpu& c) { k3a_00ACBEC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00ACF0C0 = &x32::FnT<decltype(&::menu::frameStateSize)>::adapt<x32::CC_THISCALL, &::menu::frameStateSize>; extern "C" void k3_00ACF0C0(x32::Cpu& c) { k3a_00ACF0C0(c); }   // K3 direct target (batch 6: adapter of this module)
