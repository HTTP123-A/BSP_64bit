// shape_drawing.cpp - fills the buffers of pictures, frames and round bars: done again whenever the picture or the size changes.
// Heights are multiplied with heightOfScreen: the width of the screen is 1, its height less.
#include "drawn_shape.h"
#include "../../hot_node.h"

namespace menu {
namespace {
constexpr const char* kModule = "menu_shape_drawing";
struct Rect { float x, y, width, height; };
struct Edges { float left, top, right, bottom; };
constexpr s32 kSlot = 31;                                                 // function of the table that writes the corners

// ---- icon: one square, perhaps only a part of it
struct IconPicture { Ref<void> texture; GAP(4, C); Edges part; GAP(1C, 2C); Vec2 pivot, size; GAP(3C, 40); };
enum Fill : u32 { kWhole, kFromTop, kFromBottom, kFromLeft, kFromRight };
struct DrawnIcon : Widget {
    s16 state; GAP(EE, F0);
    Vector<IconPicture> states;
    u8 hasPicture; GAP(101, 104);
    String shader;
    GAP(10C, 110);
    u32 fill;                                                             // Fill: a bar shows only the filled share
    float share;
    Edges area;                                                           // part of the picture, 0..1
    GAP(128, 134);
    u8 isSmooth; GAP(135, 138);
};
static_assert(sizeof(IconPicture) == 0x40);
AT_OFFSET(DrawnIcon, shader, 0x104); AT_OFFSET(DrawnIcon, area, 0x118); AT_OFFSET(DrawnIcon, isSmooth, 0x134);
const float& heightOfIcons = global<float>(::game::exe::var::menu::valueValue);

void writeIcon(DrawnIcon* w, CornerStream* corners, const Edges* part, float left, float top, float right, float bottom, const Vec2* size) {
    if (w->share < 0.0f) w->share = 0.0f;
    else if (w->share > 1.0f) w->share = 1.0f;
    Edges shown{0, 0, 1, 1};
    switch (w->fill) {
    case kWhole: break;
    case kFromTop: shown.bottom = w->share; break;
    case kFromBottom: shown.top = 1.0f - w->share; break;
    case kFromLeft: shown.right = w->share; break;
    case kFromRight: shown.left = 1.0f - w->share; break;
    default: return;
    }
    const float width = part->right - part->left, height = part->bottom - part->top;
    const Edges picture{part->left + width * left, part->top + height * top, part->left + width * right, part->top + height * bottom};
    const float du = picture.right - picture.left, dv = picture.bottom - picture.top;
    const float u[2] = {w->fill == kFromRight ? picture.left + du * shown.left : picture.left,
                        w->fill == kFromLeft ? picture.left + du * shown.right : picture.right};
    const float v[2] = {w->fill == kFromBottom ? picture.top + dv * shown.top : picture.top,
                        w->fill == kFromTop ? picture.top + dv * shown.bottom : picture.bottom};
    // Write the bottom right before the bottom left, even for overlapping streams.
    for (s32 i : {0, 1, 3, 2}) {
        const float x = (i & 1) ? (w->fill == kFromLeft ? size->x * shown.right : size->x)
                                : (w->fill == kFromRight ? size->x * shown.left : 0.0f);
        const float y = (i & 2) ? (w->fill == kFromTop ? size->y * heightOfIcons * shown.bottom : size->y * heightOfIcons)
                                : (w->fill == kFromBottom ? size->y * heightOfIcons * shown.top : 0.0f);
        corners->position(i) = {x, y, 0};
        corners->picture(i) = {u[i & 1], v[i >> 1]};
    }
}
Material* iconMaterial(const DrawnIcon* w) {
    if (!w->shader.isEmpty()) return newMaterial(&w->shader);
    return newMaterial(!w->hasPicture ? "guifade.mshd" : w->isSmooth ? "guidefault.mshd" : "guidefault_point.mshd");
}
void drawIcon(DrawnIcon* w, s16 state) {
    constexpr s32 kStrip = 5;
    w->state = state;
    Geometry* g = geometryOfNode(w->node.get());
    CornerStream* corners = cornersOf(g, 4);
    corners->lock(4);
    const bool isNew = !call(exe::fn::menu::elements, g);
    DrawnElement* e = isNew ? call<DrawnElement*>(::game::exe::fn::menu::createSection, 0) : keep(elementOf(g));
    const u8 isSmooth = call<bool>(::game::exe::fn::guiIcon::prefersBilinearFilter, w);                          // a picture in its own size is drawn point by point
    Material* m;
    if (!isNew && isSmooth == w->isSmooth) m = keep(e->material.get());
    else { w->isSmooth = isSmooth; m = iconMaterial(w); }
    linkWidgetConstants(w, m);
    e->kind = kStrip; e->firstNumber = e->firstCorner = 0; e->corners = 4; e->triangles = 2;
    Edges part{0, 0, 1, 1};
    const Vec2* size = &w->size;
    if (w->hasPicture) {
        const IconPicture& picture = w->states[w->state];
        setPicture(m, 0, picture.texture.get());
        w->size = picture.size;
        w->pivot = picture.pivot;
        part = picture.part;
        size = &picture.size;
    } else setPicture(m, 0, nullptr);
    if (!w->flag74) {
        callVirtual(w, kSlot, {corners, &part, w->area.left, w->area.top, w->area.right, w->area.bottom, size});
        for (s32 i = 0; i < 4; ++i) corners->setWhite(i);
    }
    corners->unlock();
    recompose(w);
    finishElement(g, e, m, isNew);
    callVirtual(w, 20, {&w->colour});
}

// ---- frame: the four corners of the picture keep their size, the sides are stretched in one direction, the middle in both
struct FramePicture { Ref<void> texture; GAP(4, C); Vec2 pivot, size; Edges part; };
struct DrawnFrame : Widget { s16 state; GAP(EE, F0); Vector<FramePicture> states; u8 hasPicture; GAP(101, 104); String shader; float left, right, top, bottom; };
static_assert(sizeof(FramePicture) == 0x2C); AT_OFFSET(DrawnFrame, left, 0x10C);
const float& heightOfFrames = global<float>(::game::exe::var::menu::drawIconValue);

void writeRectangle(CornerStream* corners, s32* next, const Rect* place, const Rect* part) {                 // two triangles
    static constexpr bool kRight[6] = {false, true, true, false, true, false}, kDown[6] = {false, false, true, false, true, true};
    for (s32 i = 0; i < 6; ++i, ++*next) {
        corners->position(*next) = {kRight[i] ? place->x + place->width : place->x, kDown[i] ? place->y + place->height : place->y, 0};
        corners->picture(*next) = {kRight[i] ? part->x + part->width : part->x, kDown[i] ? part->y + part->height : part->y};
    }
}
struct Thirds { float from[3], size[3]; };
Thirds thirds(float from, float first, float middle, float last) { return {{from, from + first, from + first + middle}, {first, middle, last}}; }
void writeFrame(DrawnFrame* w, CornerStream* corners, const Vec2* size) {
    const Edges part = callVirtual<const FramePicture*>(w, 38, {static_cast<u16>(w->state)})->part;
    alignas(8) Vec2 whole;
    callRegisters(::game::exe::fn::guiFrameBox::textureNativeSize, &whole, w->states[w->state].texture);         // size of the picture on the screen
    const float u = part.right - part.left, v = part.bottom - part.top, pictureWidth = whole.x * u, pictureHeight = whole.y * v;
    const float top = w->top * heightOfFrames, bottom = w->bottom * heightOfFrames;
    const bool bits24 = (game::cpu().cw & 0x300) == 0;
    const auto rounded = [bits24](double x) { return bits24 ? hot::roundTo24Bits(x) : x; };
    const auto horizontal = [&](double edge) { return static_cast<float>(rounded(edge / pictureWidth) * u); };
    const auto vertical = [&](double edge) { return static_cast<float>(rounded(rounded(edge / pictureHeight) / heightOfFrames) * v); };
    const auto middle = [&](double span, float first, float last) { return static_cast<float>(rounded(span - first) - last); };
    const float leftU = horizontal(w->left), rightU = horizontal(w->right);
    const float topV = vertical(top), bottomV = vertical(bottom);
    const Thirds x = thirds(0, w->left, middle(size->x, w->left, w->right), w->right);
    const Thirds y = thirds(0, top, middle(rounded(double(size->y) * heightOfFrames), top, bottom), bottom);
    const Thirds pictureX = thirds(part.left, leftU, middle(u, leftU, rightU), rightU);
    const Thirds pictureY = thirds(part.top, topV, middle(v, topV, bottomV), bottomV);
    static constexpr u8 kOrder[9][2] = {{0, 0}, {2, 0}, {0, 2}, {2, 2}, {1, 0}, {0, 1}, {2, 1}, {1, 2}, {1, 1}};
    s32 next = 0;
    for (const auto& [i, k] : kOrder) {
        const Rect place{x.from[i], y.from[k], x.size[i], y.size[k]}, picture{pictureX.from[i], pictureY.from[k], pictureX.size[i], pictureY.size[k]};
        writeRectangle(corners, &next, &place, &picture);
    }
}
void drawFrame(DrawnFrame* w, s16 state) {
    constexpr s32 kCorners = 9 * 6;
    w->state = state;
    Geometry* g = geometryOfNode(w->node.get());
    CornerStream* corners = cornersOf(g, kCorners);
    corners->lock(kCorners);
    const bool isNew = !call(exe::fn::menu::elements, g);
    DrawnElement* e = isNew ? call<DrawnElement*>(::game::exe::fn::menu::createSection, 0) : keep(elementOf(g));
    Material* m = !isNew ? keep(e->material.get()) : !w->shader.isEmpty() ? newMaterial(&w->shader) : newMaterial(w->hasPicture ? "GuiDefault.mshd" : "guifade.mshd");
    linkWidgetConstants(w, m);
    e->kind = kTriangleList; e->firstNumber = e->firstCorner = 0; e->corners = kCorners; e->triangles = kCorners / 3;
    const Vec2* size = &w->size;
    if (w->hasPicture) {
        const FramePicture& picture = w->states[w->state];
        setPicture(m, 0, picture.texture.get());
        w->size = picture.size;
        w->pivot = picture.pivot;
        size = &picture.size;
    } else setPicture(m, 0, nullptr);
    if (!w->flag74) {
        callVirtual(w, kSlot, {corners, size});
        for (s32 i = 0; i < kCorners; ++i) corners->setWhite(i);
    }
    corners->unlock();
    recompose(w);
    finishElement(g, e, m, isNew);
    callVirtual(w, 20, {&w->colour});
}

// ---- section: a part of a disc or of a ring, for round bars
enum Kind : s32 { kShaded, kRing, kPicture };                             // kShaded: the picture goes from the middle to the edge
struct Section : Widget {
    GAP(EC, F4);
    float share, start, pictureTurn, firstPart, lastPart, thickness;      // start, pictureTurn: angles; firstPart, lastPart: of the picture along a ring
    u8 isBackwards; GAP(10D, 110);
    s32 drawnAs;                                                          // Kind
    Ref<void> texture;
    Edges part;
    s32 slices;
};
AT_OFFSET(Section, isBackwards, 0x10C); AT_OFFSET(Section, part, 0x118); AT_OFFSET(Section, slices, 0x128);
constexpr s32 kMostSlices = 72;
constexpr float kSlice = 0.087266465f;                                    // 5 degrees; the last slice is smaller

struct Arc {                                                              // goes along the edge
    const Section* w;
    float turned = 0, end;
    float angle() const { return w->isBackwards ? turned + w->start : w->start - turned; }
    void next() { turned = std::min(turned + kSlice, end); }
};
void writeRing(const Section* w, Arc arc, CornerStream* corners, CornerNumbers* numbers) {
    corners->lock(2 * kMostSlices + 2);
    const float width = w->part.right - w->part.left, inner = 1.0f - w->thickness;
    const float step = (w->lastPart - w->firstPart) * width / static_cast<float>(w->slices);
    float u = w->part.left + w->firstPart * width;
    for (s32 i = 0; i <= w->slices; ++i, arc.next(), u += step) {
        const float x = std::sin(arc.angle()) * 0.5f, y = -std::cos(arc.angle()) * 0.5f;
        corners->position(2 * i) = {w->size.x * x * inner + w->size.x * 0.5f, w->size.y * y * inner + w->size.y * 0.5f, 0};
        corners->picture(2 * i) = {u, w->part.bottom};
        corners->position(2 * i + 1) = {w->size.x * x + w->size.x * 0.5f, w->size.y * y + w->size.y * 0.5f, 0};
        corners->picture(2 * i + 1) = {u, w->part.top};
        corners->setWhite(2 * i);
        corners->setWhite(2 * i + 1);
    }
    corners->unlock();
    static constexpr u8 kForwards[6] = {0, 3, 1, 0, 2, 3}, kBackwards[6] = {0, 1, 3, 0, 3, 2};                  // so that the front side is seen
    u16* to = numbers->lock(6 * kMostSlices);
    for (s32 i = 0; i < w->slices; ++i) for (const u8 corner : w->isBackwards ? kBackwards : kForwards) *to++ = static_cast<u16>(2 * i + corner);
    numbers->unlock();
}
void writeDisc(const Section* w, Arc arc, CornerStream* corners, CornerNumbers* numbers) {
    const Edges& p = w->part;
    const Vec2 middle{(p.right + p.left) * 0.5f, (p.bottom + p.top) * 0.5f}, half{(p.right - p.left) * 0.5f, (p.top - p.bottom) * 0.5f};
    const bool isShaded = w->drawnAs == kShaded;
    corners->lock(kMostSlices + 2);
    corners->position(0) = {w->size.x * 0.5f, w->size.y * 0.5f, 0};
    corners->picture(0) = {middle.x, isShaded ? p.bottom : middle.y};
    corners->setWhite(0);
    for (s32 i = 1; i < w->slices + 2; ++i, arc.next()) {
        const float angle = arc.angle(), turned = w->pictureTurn + angle;
        corners->position(i) = {w->size.x * (std::sin(angle) * 0.5f + 0.5f), w->size.y * (0.5f - std::cos(angle) * 0.5f), 0};
        corners->picture(i) = isShaded ? Vec2{middle.x, p.top} : Vec2{std::sin(turned) * half.x + middle.x, std::cos(turned) * half.y + middle.y};
        corners->setWhite(i);
    }
    corners->unlock();
    u16* to = numbers->lock(3 * kMostSlices);
    for (s32 i = 0; i < w->slices; ++i, to += 3) {
        to[0] = 0;
        to[1] = static_cast<u16>(w->isBackwards ? i + 1 : i + 2);
        to[2] = static_cast<u16>(w->isBackwards ? i + 2 : i + 1);
    }
    numbers->unlock();
}
void drawSection(Section* w) {
    if (w->share < 0.0f) w->share = 0.0f;
    else if (w->share > 1.0f) w->share = 1.0f;
    w->start = callFloat(::game::exe::fn::guiSection::normalizeAngleProvisional, 0, {w->start});                        // to 0..2 pi
    Geometry* g = geometryOfNode(w->node.get());
    CornerStream* stream = cornersOf(g, 2 * kMostSlices + 2, 6 * kMostSlices);
    w->slices = static_cast<s32>(w->share * kMostSlices);
    if (w->share - static_cast<float>(w->slices) / kMostSlices > 1e-5f && w->slices < kMostSlices) ++w->slices;
    s32 corners = 0, triangles = 0;
    if (!w->flag74 && w->drawnAs >= kShaded && w->drawnAs <= kPicture) {
        const Arc arc{w, 0, w->share * 6.28318548f};
        if (w->drawnAs == kRing) { writeRing(w, arc, stream, g->numbers.get()); corners = 2 * w->slices + 2; triangles = 2 * w->slices; }
        else { writeDisc(w, arc, stream, g->numbers.get()); corners = w->slices + 2; triangles = w->slices; }
    }
    const bool isNew = !call(exe::fn::menu::elements, g);
    DrawnElement* e;
    if (isNew) { void* raw = call<void*>(::game::exe::fn::section::take, 0x60); e = raw ? call<DrawnElement*>(::game::exe::fn::render::startSection, raw) : nullptr; }
    else e = keep(elementOf(g));
    Material* m = isNew ? newMaterial("GuiDefault.mshd") : keep(e->material.get());
    linkNumber(m, "cOverbrightFactor", &field<float>(w, 0x94));
    setPicture(m, 0, w->texture.get());
    e->kind = kTriangleList; e->firstNumber = e->firstCorner = 0; e->corners = corners; e->triangles = triangles;
    finishElement(g, e, m, isNew);
    recompose(w);
    callVirtual(w, 20, {&w->colour});
}

x32::Rep rows[] = {
    MENU_ROW(0xAB1860, writeIcon),
    MENU_ROW(0xAB3CB0, drawIcon),
    MENU_STDCALL(0xACF260, writeRectangle),
    MENU_ROW(0xACF9B0, writeFrame),
    MENU_ROW(0xAD0D80, drawFrame),
    MENU_ROW(0xABF770, drawSection),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
