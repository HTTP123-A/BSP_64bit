// text_lines.cpp - builds the picture of a text: breaks it into lines, places every character and writes a square of two triangles for each.
#include "drawn_shape.h"
#include "text_parts.h"

namespace menu {
namespace {
constexpr const char* kModule = "menu_text_lines";
template <class T> Ref<T> toRef(T* p) { Ref<T> r; setRef(r, p); return r; }
namespace fn {
constexpr u32 glyph = 0xAD4480, resizeWide = 0x4C53E0, copyWide = 0x4C8DD0, assignWide = 0x4C5E20, upperCase = 0xA9EC30, languages = 0xF8BC4C;
constexpr u32 textPool = 0xF8BDF0, newText = 0xAB78A0, constructText = 0xAB9650, appendChild = 0x5DAD40, setNode = 0xAA6720, ensureElements = 0xAB8530;
constexpr u32 setListener = 0xAA6BC0, setFont = 0xAB8C30, setShadow = 0xAB6C30, setShaderName = 0xAB8E70, attach = 0xAAA5A0, setPlace = 0xAA8240;
constexpr u32 removeButtons = 0xAB80C0, createBuffers = 0xAB8400, ownShader = 0xAB8CE0, linkClipping = 0xAA9F10, setCorners = 0xB73BB0, setNumbers = 0xB73B70;
constexpr u32 materialColour = 0xB179F0, setParent = 0xB6E680, leaveScene = 0xB6D890, noBlending = 0xF8BE54;
}  // namespace fn
constexpr float kScreenWidth = 960.0f, kScreenHeight = 720.0f;            // the menus are made for this size
const float& heightOfScreen = global<float>(0xE12FD4);                    // in units of the menu scene; the width is 1

struct WideText {
    s32 length;
    Ref<u16> characters;
    const u16* text() const { static const u16 nothing = 0; return characters ? characters.get() : &nothing; }
    void destroy() { if (characters) poolRelease(characters.get(), 2 * static_cast<u32>(length) + 2); }
};
struct Glyph { float top, left, bottom, right; s16 before; u16 advance, width; GAP(16, 18); Ref<void> picture, secondPicture; };
struct Font { GAP(0, 14); s16 height; GAP(16, 48); u8 isUpperCaseOnly; };
AT_OFFSET(Glyph, picture, 0x18); AT_OFFSET(Font, isUpperCaseOnly, 0x48);
enum Align : s32 { kLeft, kMiddle, kRight, kBlock };
// the part of TextWidget this file works with
struct WrittenText : Widget {
    WideText written;
    GAP(F4, FC);
    u8 isSeveralLines, gapFD[3];
    s32 align, alignHeight;                                               // alignHeight: 1 middle, 2 bottom
    Ref<Font> font;
    float lineFactor;                                                     // line distance in heights of the font
    s32 lines;
    float widestLine;
    GAP(118, 15C);
    u8 hasShadow, gap15D[3];
    u32 shadowKind;
    float shadowDistance;
    Colour shadowColour;
    float writtenHeight;
    GAP(17C, 188);
    Ref<void> shadow;                                                     // node
    float firstX;
    GAP(190, 194);
    Vector<Ref<Widget>> buttons;                                          // a picture of a pad button is a text of its own in another font
    WideText buttonCharacters;                                            // which characters stand for buttons
    Ref<void> buttonListener;
    Ref<WrittenText> buttonPattern;                                       // the buttons look like this text
    u8 hasButtonOffset, gap1B5[3];
    Vec2 buttonOffset;
    String shader, fontName;
    s32 shadowPreset;
    float fontScale, characterScale;                                      // characterScale: only in the width
    Vec2 brightness;
    GAP(1E4, 1EC);
    Ref<void> loadedShader;
    GAP(1F0, 1F4);
    const Glyph* glyph(u16 character) const { return call<const Glyph*>(fn::glyph, font, {character}); }
    s32 room() const { return static_cast<s32>(size.x * kScreenWidth); }
};
AT_OFFSET(WrittenText, lineFactor, 0x10C); AT_OFFSET(WrittenText, hasShadow, 0x15C); AT_OFFSET(WrittenText, writtenHeight, 0x178); AT_OFFSET(WrittenText, firstX, 0x18C);
AT_OFFSET(WrittenText, buttonCharacters, 0x1A4); AT_OFFSET(WrittenText, shader, 0x1C0); AT_OFFSET(WrittenText, brightness, 0x1DC); static_assert(sizeof(WrittenText) == 0x1F4);

// ---- one character
bool isButton(const WrittenText* w, u16 character) {
    if (!w->buttonPattern || !w->buttonListener || w->listener || !w->buttonCharacters.length) return false;
    for (const u16* c = w->buttonCharacters.text(); *c; ++c) if (*c == character) return true;
    return false;
}
void addButton(WrittenText* w, const Vec3& pen, u16 character) {
    void* raw = call<void*>(fn::newText, fn::textPool);
    const Ref<Widget> button = toRef(raw ? call<Widget*>(fn::constructText, raw) : nullptr);
    Widget* b = button.get();
    WrittenText* pattern = w->buttonPattern.get();
    call(fn::appendChild, &w->buttons, {&button});
    call(fn::setNode, b, {callVirtual(pattern->node.get(), 4, {0x26, 0})});                 // a copy of the node
    call(fn::ensureElements, b);
    show(b, true);
    call(fn::setListener, b, {w->buttonListener, 0});
    b->takesInput = 1;
    call(fn::setFont, b, {&pattern->fontName});
    const Colour black{0, 0, 0, 1};
    call(fn::setShadow, b, {true, 0, 0.05f, &black});
    { const OwnedString shader("GuiFontBilinear.mshd"); call(fn::setShaderName, b, {&shader}); }
    alignas(8) u16 both[2] = {character, 0};
    const WideText one{1, toRef(both)};
    call(0xABA8D0, b, {&one});
    callVirtual(b, 20, {&b->colour});
    call(fn::attach, w, {b, 0});
    const Vec2 middle{0.5f, 0.5f};
    callVirtual(b, 12, {&middle});

    Vec3 place = placeOf(pattern);
    place.z -= 100.0f;                                                    // in front of the text
    if (w->hasButtonOffset) { place.x += w->buttonOffset.x; place.y += w->buttonOffset.y; }
    else {
        if (pattern->written.length != 1) place.x += (pen.x - 26.0f) / kScreenWidth;        // the pattern stands where the line begins
        place.x -= 0.01f;
        place.y -= 0.0138f;
    }
    call(fn::setPlace, b, {&place});
}
void writeGlyph(WrittenText* w, const Glyph* g, const Vec3* pen, CornerStream* corners, u16* numbers, const Vec3*, const Vec3*, u32 index, u16 height, s32 first, u16 character) {
    const float left = static_cast<float>(g->before) + pen->x, right = static_cast<float>(g->width) * w->characterScale + left;
    const float x0 = left / kScreenWidth, x1 = right / kScreenWidth;
    const float y0 = heightOfScreen * (pen->y / kScreenHeight), y1 = heightOfScreen * ((static_cast<float>(height) + pen->y) / kScreenHeight);
    const Vec3 places[4] = {{x0, y0, 0}, {x1, y0, 0}, {x1, y1, 0}, {x0, y1, 0}};
    const Vec2 pictures[4] = {{g->left, g->top}, {g->right, g->top}, {g->right, g->bottom}, {g->left, g->bottom}};
    for (s32 i = 0; i < 4; ++i) {
        corners->position(first + i) = places[i];
        corners->picture(first + i) = pictures[i];
        corners->setWhite(first + i);
    }
    static constexpr u16 kTwoTriangles[6] = {0, 1, 2, 0, 2, 3};
    for (s32 i = 0; i < 6; ++i) numbers[i] = static_cast<u16>(4 * index + kTwoTriangles[i]);
    if (!isButton(w, character)) return;
    for (s32 i = 0; i < 4; ++i) corners->picture(first + i) = {0, 0};     // the letter itself is not seen
    addButton(w, *pen, character);
}

// ---- a whole text
struct Writer {
    WrittenText* w;
    DrawnElement* element;
    Geometry* geometry;
    CornerStream* corners;
    u16* numbers;
    u32 count = 0;
    bool isFirst = true;
    Writer(WrittenText* text, DrawnElement* e) : w(text), element(e), geometry(geometryOfNode(text->node.get())), corners(geometry->streams[0].get()) {
        const s32 length = w->written.length;
        corners->lock(4 * length);
        numbers = geometry->numbers->lock(6 * length);
        setCount(static_cast<u32>(length));
    }
    void setCount(u32 characters) { element->corners = static_cast<s32>(4 * characters); element->triangles = static_cast<s32>(2 * characters); }
    void add(const Glyph* g, float x, float y, u16 height, u16 character) {
        if (isFirst) {                                                    // all characters of a font are on one picture
            setPicture(element->material.get(), 0, g->picture.get());
            setPicture(element->material.get(), 1, g->secondPicture.get());
            w->firstX = x;
            isFirst = false;
        }
        const Vec3 pen{x, y, 0};
        call(0xAB98F0, w, {g, &pen, corners, numbers + 6 * count, &pen, &pen, count, height, 4 * count, character});
        ++count;
    }
    void finish() { geometry->numbers->unlock(); corners->unlock(); }
};
float unsignedNumber(s32 v) { return static_cast<float>(static_cast<u32>(v)); }              // the game converts without a sign: too wide a line gives a huge number

void writeOneLine(WrittenText* w, const WideText*, DrawnElement* element) {
    w->lines = 0;
    Writer to(w, element);
    w->widestLine = 0;
    for (const u16* c = w->written.text(); *c; ++c) w->widestLine += static_cast<float>(w->glyph(*c)->advance) * w->characterScale;
    float x = 0;
    if (w->align == kRight) x = unsignedNumber(w->room()) - w->widestLine;
    if (w->align == kMiddle) x = (unsignedNumber(w->room()) - w->widestLine) * 0.5f;
    const u16 height = static_cast<u16>(w->font->height);
    for (const u16* c = w->written.text(); *c; ++c) {
        const Glyph* g = w->glyph(*c);
        to.add(g, x, 0, height, *c);
        x += static_cast<float>(g->advance) * w->characterScale;
    }
    to.finish();
    layoutChanged(element, to.geometry);
}

struct Line { const u16* end; s32 width, spaces; };                      // end: first character of the next line; width of the words and the spaces between them
Line findLine(const WrittenText* w, const u16* from, s32 room, s32 spaceWidth) {
    const u16* c = from;
    const u16* lastSpace = nullptr;
    float width = 0;
    Line line{nullptr, 0, 0};
    bool isBlank = true;
    for (; *c && *c != '\n'; ++c) {
        const float wider = static_cast<float>(w->glyph(*c)->advance) * w->characterScale + width;
        if (wider > unsignedNumber(room)) { if (*c == ' ') --c; break; }
        if (*c == ' ') { ++line.spaces; line.width = static_cast<s32>(width); lastSpace = c; }
        else isBlank = false;
        width = wider;
    }
    if (*from && !isBlank) for (; *c == ' '; --c) { --line.spaces; line.width -= spaceWidth; }                  // spaces at the end do not count
    if (!*c) line.end = c;
    else line.end = (line.spaces && *c != '\n' ? lastSpace : c) + 1;      // a word longer than the line is cut one character too late
    if (!line.width || !*c || *c == '\n') line.width = static_cast<s32>(width);
    if (*from && line.end <= from) line.end = from + 1;                   // safe: the game stays here for ever if the line is narrower than a space
    line.spaces = !*c || *c == '\n' ? -1 : line.spaces;                   // -1: end of a paragraph
    return line;
}
bool skipsSpaces(const WrittenText* w, const u16* c) {                    // a line that was broken does not begin with a space
    return *c == ' ' && (w->align != kLeft || (c != w->written.text() && c[-1] != '\n'));
}
void writeLines(WrittenText* w, const WideText* text, DrawnElement* element) {
    call(fn::removeButtons, w);
    const s32 fontHeight = w->font->height;
    const float height = static_cast<float>(fontHeight);
    if (&w->written != text) {
        call(fn::resizeWide, &w->written, {text->length, 1});
        if (text->length) std::memcpy(w->written.characters.get(), text->characters.get(), 2 * static_cast<size_t>(text->length) + 2);
    }
    Writer to(w, element);
    w->lines = 0;
    const s32 room = w->room(), space = w->glyph(' ')->advance;
    float top = 1e10f, bottom = -1e10f, x = 0, y = 0, spaceWidth = 0;
    for (const u16* c = w->written.text(); *c;) {
        if (skipsSpaces(w, c)) while (*c == ' ') ++c;
        const Line line = findLine(w, c, room, space);
        const float rest = unsignedNumber(room - line.width);
        if (w->align >= kLeft && w->align <= kBlock) { x = 0; spaceWidth = static_cast<float>(space); }
        if (w->align == kMiddle) x = rest * 0.5f;
        if (w->align == kRight) x = rest;
        if (w->align == kBlock && line.spaces >= 0) spaceWidth = line.spaces ? rest / static_cast<float>(line.spaces - 1) + static_cast<float>(space) : 0.0f;
        float width = 0;
        if (c != line.end) { top = std::min(top, y); bottom = std::max(bottom, y + height); }
        while (c != line.end) {
            const Glyph* g = w->glyph(*c);
            to.add(g, x, y, static_cast<u16>(fontHeight), *c);
            if (*c == ' ') { x += spaceWidth; width += spaceWidth; }
            else { x += static_cast<float>(g->advance) * w->characterScale; width += static_cast<float>(g->advance); }
            ++c;
        }
        w->widestLine = std::max(w->widestLine, width);
        ++w->lines;
        y += (w->lineFactor + 1.0f - 0.15f) * height;
    }
    w->writtenHeight = bottom - top;
    float down = 0;
    if (w->alignHeight == 1 || w->alignHeight == 2) down = heightOfScreen * w->size.y - heightOfScreen * (w->writtenHeight / kScreenHeight);
    if (w->alignHeight == 1) down *= 0.5f;
    to.setCount(to.count & 0xFFFF);
    for (s32 i = 0; i < element->corners; ++i) {
        Vec3 place = to.corners->readPosition(i);
        place.y += down;
        to.corners->position(i) = place;
    }
    to.finish();
}

// ---- a new text
bool isChanged(const WrittenText* w, const WideText& to) {
    if (!w->written.length) return to.length != 0;
    return !to.length || call<s32>(0xC03A39, 0, {to.characters, w->written.characters}) != 0;                        // small and capital letters count as the same
}
void linkLetterConstants(WrittenText* w, Material* m, const void* blending) {
    linkPair(m, "cOverbrightAlphatex", &w->brightness);
    linkColour(m, "cLowColor", &field<Colour>(w, 0xA4));
    linkColour(m, "cHighColor", &field<Colour>(w, 0xB4));
    linkNumber(m, "cBlendFactor", blending);
}
void shareWithShadow(WrittenText* w, Geometry* geometry, const DrawnElement* from, bool hasFontShader) {
    Geometry* g = geometryOfNode(w->shadow.get());                        // the same corners, drawn a second time in another place and colour
    DrawnElement* e = elementOf(g);
    call(fn::setCorners, g, {0, geometry->streams[0]});
    call(fn::setNumbers, g, {geometry->numbers});
    e->kind = from->kind; e->firstNumber = from->firstNumber; e->firstCorner = from->firstCorner; e->corners = from->corners; e->triangles = from->triangles;
    layoutChanged(e, g);
    const Material* letters = from->material.get();
    Material* m = e->material.get();
    setPicture(m, 0, letters->pictures > 0 ? letters->picture.get() : nullptr);
    if (hasFontShader) {
        setShader(m, letters->shader.get());
        call(fn::linkClipping, w, {m});
        linkNumber(m, "cBlendFactor", &global<float>(fn::noBlending));    // replaced at once by the next line
        linkLetterConstants(w, m, &field<float>(w, 0xC4));
    }
    *call<Colour*>(fn::materialColour, elementOf(geometryOfNode(w->shadow.get()))->material, {0}) = w->shadowColour;
}
void placeShadow(WrittenText* w) {
    const float height = w->font ? static_cast<float>(w->font->height) : 0.0f, distance = height / kScreenHeight * w->shadowDistance;
    const Vec3 place{distance, distance, w->shadowKind ? -0.5f : 0.5f};
    callVirtual(w->shadow.get(), 11, {&place});
    call(fn::setParent, w->shadow, {w->hasShadow ? w->node.address : 0});
    if (!w->hasShadow) call(fn::leaveScene, w->shadow, {0});
}
void setWrittenText(WrittenText* w, const WideText* text) {
    call(fn::ensureElements, w);
    WideText to;
    call(fn::copyWide, &to, {text});
    if (w->font->isUpperCaseOnly) call(fn::upperCase, global<u32>(fn::languages), {&to});
    if (!isChanged(w, to)) return to.destroy();
    w->widestLine = 0;
    call(fn::removeButtons, w);
    Geometry* geometry = geometryOfNode(w->node.get());
    DrawnElement* element = elementOf(geometry);
    call(fn::assignWide, &w->written, {&to});
    if (!to.length) {
        element->triangles = element->corners = 0;
        DrawnElement* shadow = elementOf(geometryOfNode(w->shadow.get()));
        shadow->triangles = shadow->corners = 0;
        return to.destroy();
    }
    call(fn::createBuffers, w, {to.length, geometry});
    Material* m = element->material.get();
    element->kind = kTriangleList;
    element->firstNumber = element->firstCorner = element->corners = element->triangles = 0;
    const bool hasFontShader = call<bool>(fn::ownShader, w);
    if (hasFontShader) {
        setShader(m, w->loadedShader.get());
        w->brightness = {field<float>(w, 0x94), w->fontScale};
        linkLetterConstants(w, m, &field<float>(w, 0xC4));
        call(fn::linkClipping, w, {m});
    }
    layoutChanged(element, geometry);
    call(w->isSeveralLines ? 0xABA270 : 0xAB9FD0, w, {&to, element});
    callVirtual(w, 20, {&w->colour});
    shareWithShadow(w, geometry, element, hasFontShader);
    placeShadow(w);
    to.destroy();
}

x32::Rep rows[] = {
    MENU_ROW(0xAB98F0, writeGlyph),
    MENU_ROW(0xAB9FD0, writeOneLine),
    MENU_ROW(0xABA270, writeLines),
    MENU_ROW(0xABA8D0, setWrittenText),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
