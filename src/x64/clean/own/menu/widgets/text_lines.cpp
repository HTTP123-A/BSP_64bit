// text_lines.cpp - builds the picture of a text: breaks it into lines, places every character and writes a square of two triangles for each.
#include "../../shared/owners.h"
#include "drawn_shape.h"
#include "text_parts.h"

namespace menu {
namespace {
constexpr const char* kModule = "menu_text_lines";
template <class T> Ref<T> toRef(T* p) { Ref<T> r; setRef(r, p); return r; }
constexpr float kScreenWidth = 960.0f, kScreenHeight = 720.0f;            // the menus are made for this size
const float& heightOfScreen = global<float>(::game::exe::var::menu::inValue);                    // in units of the menu scene; the width is 1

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
    const Glyph* glyph(u16 character) const { return call<const Glyph*>(::game::exe::fn::menu::glyph, font, {character}); }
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
    void* raw = call<void*>(::game::exe::fn::menu::newText, ::game::exe::var::menu::textPool);
    const Ref<Widget> button = toRef(raw ? call<Widget*>(::game::exe::fn::menu::constructText, raw) : nullptr);
    Widget* b = button.get();
    WrittenText* pattern = w->buttonPattern.get();
    call(::game::exe::fn::menu::appendChild, &w->buttons, {&button});
    call(::game::exe::fn::menu::setNode, b, {callVirtual(pattern->node.get(), 4, {0x26, 0})});                 // a copy of the node
    call(::game::exe::fn::menu::ensureElements, b);
    show(b, true);
    call(::game::exe::fn::menu::setListener, b, {w->buttonListener, 0});
    b->takesInput = 1;
    call(::game::exe::fn::menu::setFont, b, {&pattern->fontName});
    const Colour black{0, 0, 0, 1};
    call(::game::exe::fn::menu::setShadow, b, {true, 0, 0.05f, &black});
    { const OwnedString shader("GuiFontBilinear.mshd"); call(::game::exe::fn::menu::setShaderName, b, {&shader}); }
    alignas(8) u16 both[2] = {character, 0};
    const WideText one{1, toRef(both)};
    call(::game::exe::fn::textContext::updateUtf16Geometry, b, {&one});
    callVirtual(b, 20, {&b->colour});
    call(::game::exe::fn::menu::attach, w, {b, 0});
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
    call(::game::exe::fn::widget::setPlace, b, {&place});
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
        corners->lock(4 * w->written.length);                             // ABA013, ABA032: the length is read again after each lock
        numbers = geometry->numbers->lock(6 * w->written.length);
        setCount(static_cast<u32>(w->written.length));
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
        call(::game::exe::fn::textContext::writeGlyphQuad, w, {g, &pen, corners, numbers + 6 * count, &pen, &pen, count, height, 4 * count, character});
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

// ---- loc (22/12): lines of Chinese, Japanese and Thai. They have no spaces between words: a line may also break
//   - after U+200B (zero width space: the loc layer puts it between Thai words; its glyph is empty, advance 0),
//   - before or after a CJK character (kana, ideographs, full width forms), except before a closing mark (、。」ー ...) and after an opening one (「（ ...).
// Text without such characters breaks exactly as before.
bool isCjk(u16 c) {
    return (c >= 0x2E80 && c <= 0x9FFF) || (c >= 0xAC00 && c <= 0xD7AF) || (c >= 0xF900 && c <= 0xFAFF) || (c >= 0xFF00 && c <= 0xFFEF);
}
bool noBreakBefore(u16 c) {                                               // Japanese kinsoku / Chinese: never at the start of a line
    static constexpr u16 kMarks[] = {0x3001, 0x3002, 0xFF0C, 0xFF0E, 0xFF1A, 0xFF1B, 0xFF01, 0xFF1F, 0x300D, 0x300F, 0xFF09, 0x3011, 0x3009, 0x300B,
                                     0x30FC, 0x30FB, 0x3005, 0x309D, 0x309E, 0x30FD, 0x30FE, 0x3041, 0x3043, 0x3045, 0x3047, 0x3049, 0x3063, 0x3083,
                                     0x3085, 0x3087, 0x308E, 0x30A1, 0x30A3, 0x30A5, 0x30A7, 0x30A9, 0x30C3, 0x30E3, 0x30E5, 0x30E7, 0x30EE, 0x30F5,
                                     0x30F6, 0xFF5E, 0x2026, 0x2025, '!', '?', '.', ',', ':', ';', ')', ']', '%', 0x200B};
    for (u16 m : kMarks) if (c == m) return true;
    return false;
}
bool noBreakAfter(u16 c) { return c == 0x300C || c == 0x300E || c == 0xFF08 || c == 0x3010 || c == 0x3008 || c == 0x300A || c == '(' || c == '['; }
bool mayBreakBetween(u16 before, u16 after) {                             // a line may end with before and the next one start with after
    if (before == 0x200B) return !noBreakBefore(after);
    if (!isCjk(before) && !isCjk(after)) return false;
    if (before == ' ' || after == ' ') return false;                      // spaces break as before
    return !noBreakAfter(before) && !noBreakBefore(after);
}

Line findLine(const WrittenText* w, const u16* from, s32 room, s32 spaceWidth) {
    const u16* c = from;
    const u16* lastSpace = nullptr;
    const u16* lastSoft = nullptr;                                         // loc: the last character after which a CJK / U+200B break may come
    float softWidth = 0;
    s32 softSpaces = 0;
    float width = 0;
    Line line{nullptr, 0, 0};
    bool isBlank = true;
    for (; *c && *c != '\n'; ++c) {
        if (c != from && mayBreakBetween(c[-1], c[0])) { lastSoft = c - 1; softWidth = width; softSpaces = line.spaces; }
        const float wider = static_cast<float>(w->glyph(*c)->advance) * w->characterScale + width;
        if (wider > unsignedNumber(room)) {
            if (lastSoft && (!lastSpace || lastSoft > lastSpace)) {         // loc: break there (it is later than the last space)
                line.end = lastSoft + 1;
                line.width = static_cast<s32>(softWidth);
                line.spaces = softSpaces;
                return line;
            }
            if (*c == ' ') --c;
            break;
        }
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
    call(::game::exe::fn::menu::removeButtons, w);
    const s32 fontHeight = w->font->height;
    const float height = static_cast<float>(fontHeight);
    if (&w->written != text) {
        call(::game::exe::fn::menu::resizeWide, &w->written, {text->length, 1});
        if (text->length) {
            const u16* from = text->characters.get();
            u16* to = w->written.characters.get();
            while ((*to++ = *from++) != 0) {}
        }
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
// loc (22/12): capitals of the Latin letters the game's own upper case leaves alone (it knows Latin-1): Latin Extended-A, o/u with horn,
// and Latin Extended Additional (all Vietnamese letters with two marks). A font with "uppercase_only" (Viper19) has only capitals.
u16 upperLatin(u16 c) {
    if (c >= 0xE0 && c <= 0xFE && c != 0xF7) return static_cast<u16>(c - 0x20);
    if ((c >= 0x100 && c <= 0x12F) || (c >= 0x132 && c <= 0x137) || (c >= 0x14A && c <= 0x177) || (c >= 0x1EA0 && c <= 0x1EFF)) return static_cast<u16>(c & ~1u);
    if (((c >= 0x139 && c <= 0x148) || (c >= 0x179 && c <= 0x17E)) && (c & 1) == 0) return static_cast<u16>(c - 1);
    if (c == 0x1A1 || c == 0x1B0) return static_cast<u16>(c - 1);         // o, u with horn
    return c;
}
bool isChanged(const WrittenText* w, const WideText& to) {
    if (!w->written.length) return to.length != 0;
    return !to.length || call<s32>(::game::exe::fn::menu::smallCall, 0, {to.characters, w->written.characters}) != 0;                        // small and capital letters count as the same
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
    call(::game::exe::fn::menu::setCorners, g, {0, geometry->streams[0]});
    call(::game::exe::fn::menu::setNumbers, g, {geometry->numbers});
    e->kind = from->kind; e->firstNumber = from->firstNumber; e->firstCorner = from->firstCorner; e->corners = from->corners; e->triangles = from->triangles;
    layoutChanged(e, g);
    const Material* letters = from->material.get();
    Material* m = e->material.get();
    setPicture(m, 0, letters->pictures > 0 ? letters->picture.get() : nullptr);
    if (hasFontShader) {
        setShader(m, letters->shader.get());
        call(::game::exe::fn::menu::linkClipping, w, {m});
        linkNumber(m, "cBlendFactor", &global<float>(::game::exe::var::menu::noBlending));    // replaced at once by the next line
        linkLetterConstants(w, m, &field<float>(w, 0xC4));
    }
    *call<Colour*>(::game::exe::fn::menu::materialColour, elementOf(geometryOfNode(w->shadow.get()))->material, {0}) = w->shadowColour;
}
void placeShadow(WrittenText* w) {
    const float height = w->font ? static_cast<float>(w->font->height) : 0.0f, distance = height / kScreenHeight * w->shadowDistance;
    const Vec3 place{distance, distance, w->shadowKind ? -0.5f : 0.5f};
    callVirtual(w->shadow.get(), 11, {&place});
    call(exe::fn::node::putBelow, w->shadow, {w->hasShadow ? w->node.address : 0});
    if (!w->hasShadow) call(exe::fn::ship::initModel, w->shadow, {0});
}
void setWrittenText(WrittenText* w, const WideText* text) {
    call(::game::exe::fn::menu::ensureElements, w);
    WideText to;
    call(::game::exe::fn::menu::copyWide, &to, {text});
    if (w->font->isUpperCaseOnly) {
        call(::game::exe::fn::menu::upperCase, owners::translator<u32>(), {&to});
        if (to.characters) for (s32 i = 0; i < to.length; ++i) to.characters.get()[i] = upperLatin(to.characters.get()[i]);   // loc: Vietnamese capitals
    }
    if (!isChanged(w, to)) return to.destroy();
    w->widestLine = 0;
    call(::game::exe::fn::menu::removeButtons, w);
    Geometry* geometry = geometryOfNode(w->node.get());
    DrawnElement* element = elementOf(geometry);
    call(::game::exe::fn::menu::assignWide, &w->written, {&to});
    if (!to.length) {
        element->triangles = element->corners = 0;
        DrawnElement* shadow = elementOf(geometryOfNode(w->shadow.get()));
        shadow->triangles = shadow->corners = 0;
        return to.destroy();
    }
    call(::game::exe::fn::menu::createBuffers, w, {to.length, geometry});
    Material* m = element->material.get();
    element->kind = kTriangleList;
    element->firstNumber = element->firstCorner = element->corners = element->triangles = 0;
    const bool hasFontShader = call<bool>(::game::exe::fn::menu::ownShader, w);
    if (hasFontShader) {
        setShader(m, w->loadedShader.get());
        w->brightness = {field<float>(w, 0x94), w->fontScale};
        linkLetterConstants(w, m, &field<float>(w, 0xC4));
        call(::game::exe::fn::menu::linkClipping, w, {m});
    }
    layoutChanged(element, geometry);
    call(w->isSeveralLines ? ::game::exe::fn::textContext::buildGlyphGeometry : ::game::exe::fn::textContext::buildSingleLineGlyphGeometry, w, {&to, element});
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
