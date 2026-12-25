// string_functions.cpp - the smaller functions of the game's string, its text builders, and the strings at the end of an object's life.
#include "wide_string.h"
#include "own/text/string_lists.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
using ::menu::field;
struct FixedText { u32 table; Ref<char> characters; u32 room, used; };    // a text with a room that never grows: what does not fit is left out as a whole
static_assert(sizeof(FixedText) == 0x10);
struct NamedValues { String name; Array<float> values; };                 // ? values: 4 bytes each, copied as floats
struct Subscription { u32 table; String name; };
struct NamedPart { u32 unknown00[8]; String name; };
static_assert(offsetof(NamedPart, name) == 0x20);

namespace {
constexpr char kModule[] = "text_string_functions";

// ---- strings inside larger objects, destroyed by functions of their own
template <u32 OFFSET> void destroyStringAt(void* object) { field<String>(object, OFFSET).destroy(); }
void destroyWideAt8(void* object) { field<WideString>(object, 8).destroy(); }
void endNamedPart(void* part) {
    field<u32>(part, 0) = 0;
    field<String>(part, offsetof(NamedPart, name)).destroy();
}
void destroySubscription(Subscription* s) {
    s->table = exe::var::rdata::subscriptionVtable;
    s->name.destroy();
}

// ---- making strings
void constructCopy(String* s, const String* from) { if (s) s->construct(*from); }
String* copyInto(const String* s, String* out) { out->construct(*s); return out; }
String* constructCharacter(String* s, char character) { s->construct({&character, 1}); return s; }
template <class T> String* constructNumber(String* s, T value) {
    const OwnedString number{NumberText(value)};
    s->construct(number);
    return s;
}
NamedValues* constructNamedValue(NamedValues* n, s32 length, Ref<char> characters, float value) {                        // the name comes by value: it ends here
    String name{length, characters};
    n->values = {};
    n->name.construct(name);
    n->values.append(value);
    name.destroy();
    return n;
}

// ---- changing them
void resizeAndFill(String* s, s32 length, char with) {
    const u32 before = static_cast<u32>(s->length);
    s->resize(length, true);
    if (before < static_cast<u32>(s->length)) std::memset(s->characters.get() + before, with, static_cast<u32>(s->length) - before);
}
void upperCase(String* s) { for (char& c : s->bytes().storage) if (c >= 'a' && c <= 'z') c -= 'a' - 'A'; }
void appendCharacter(String* s, char character) {
    const OwnedString one({&character, 1});
    s->append(one.view());
}
String* concatCharacter(const String* s, String* out, char character) {
    out->construct(*s);
    appendCharacter(out, character);
    return out;
}
void insertAt(String* s, const String* more, u32 at) {                    // behind the end = at the end
    const u32 before = static_cast<u32>(s->length), added = static_cast<u32>(more->length);
    at = std::min(at, before);
    s->resize(static_cast<s32>(before + added), true);
    char* const place = s->characters.get() + at;
    std::memmove(place + added, place, before - at);
    std::memcpy(place, more->text(), added);
}

// ---- reading them
bool hasPrefixAt(String* s, const char* part, u32 at) { return part && s->bytes().hasAt(part, at); }
void splitAt(const String* s, char separator, StringArray* parts) {       // empty parts are left out
    const auto isSeparator = [&](u32 i) { return s->characters.get()[i] == separator; };
    for (u32 at = 0, end; at < static_cast<u32>(s->length); at = end) {
        while (at < static_cast<u32>(s->length) && isSeparator(at)) ++at;
        for (end = at; end < static_cast<u32>(s->length) && !isSeparator(end);) ++end;
        if (at == end) continue;
        OwnedString part;
        parts->append(*call<const String*>(exe::fn::other::BSP_NativeString_Substring, s, {&part, at, end - at}));
    }
}

// ---- text builders
TextBuilder* copyBuilder(TextBuilder* b, const TextBuilder* from) {
    b->text.construct(from->text);
    b->integerFormat.construct(from->integerFormat);
    b->floatFormat.construct(from->floatFormat);
    return b;
}
TextBuilder* buildPointer(TextBuilder* b, u32 address) {
    char digits[12];
    std::snprintf(digits, sizeof digits, "0x%08X", address);
    const OwnedString number{std::string_view(digits)};
    b->text.append(number.view());
    return b;
}

FixedText* constructFixed(FixedText* t, u32 room) {
    t->table = exe::var::text::fixedTextTable;
    setRef(t->characters, static_cast<char*>(allocate(room + 1)));
    t->room = room;
    t->used = 0;
    return t;
}
void destroyFixed(FixedText* t) {
    t->table = exe::var::text::fixedTextTable;
    release(t->characters.get());
}
FixedText* append(FixedText* t, const char* from, u32 count) {
    if (t->used + count > t->room) return t;
    std::memcpy(t->characters.get() + t->used, from, count);
    t->used += count;
    t->characters.get()[t->used] = 0;
    return t;
}
FixedText* appendText(FixedText* t, const char* from) { return append(t, from, static_cast<u32>(std::strlen(from))); }
FixedText* appendInteger(FixedText* t, s32 value) {
    const NumberText number(value);
    return append(t, number.text, static_cast<u32>(number.length));
}
FixedText* appendString(FixedText* t, const String* from) { return append(t, from->text(), static_cast<u32>(from->length)); }

// const char* formatStatic(const char* format, ...): into one buffer of the game, good until the next call. The only register-level part: the values for the dots stay on the
// caller's stack, so their guest address is handed on
void formatStatic(Cpu& c) {
    constexpr u32 kRoom = 1024; 
    const u32 format = c.esp + 4;
    call(exe::fn::crt::printInto, 0, {exe::var::text::staticFormatBuffer, kRoom, global<u32>(format), format + 4});
    c.eax = exe::var::text::staticFormatBuffer;
    c.esp += 4;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::text::destroyNameAt4, destroyStringAt<4>),
    MENU_ROW(exe::fn::text::destroyStringAt4, destroyStringAt<4>),
    MENU_ROW(exe::fn::text::destroyTextAt4, destroyStringAt<4>),
    MENU_ROW(exe::fn::text::destroyStringAtC, destroyStringAt<0xC>),
    MENU_ROW(exe::fn::text::destroyStringAt14, destroyStringAt<0x14>),
    MENU_ROW(exe::fn::text::destroyStringAt54, destroyStringAt<0x54>),
    MENU_ROW(exe::fn::text::destroyPooledString, destroyStringAt<0>),
    MENU_ROW(exe::fn::text::destroyWideStringAt8, destroyWideAt8),
    MENU_ROW(exe::fn::text::endNamedPart, endNamedPart),
    MENU_ROW(exe::fn::text::destroySubscriptionName, destroySubscription),
    MENU_ROW2(exe::fn::text::constructStringCopy, constructCopy),
    MENU_ROW(exe::fn::text::copyInto, copyInto),
    MENU_ROW(exe::fn::text::constructCharacter, constructCharacter),
    MENU_ROW(exe::fn::text::constructUnsigned, constructNumber<uint32_t>),
    MENU_ROW(exe::fn::text::constructSigned, constructNumber<int32_t>),
    MENU_ROW(exe::fn::text::constructNamedValue, constructNamedValue),
    MENU_ROW(exe::fn::text::resizeAndFill, resizeAndFill),
    MENU_ROW(exe::fn::text::upperCase, upperCase),
    MENU_ROW(exe::fn::text::appendCharacter, appendCharacter),
    MENU_ROW(exe::fn::text::concatCharacter, concatCharacter),
    MENU_ROW(exe::fn::text::insertAt, insertAt),
    MENU_ROW(exe::fn::text::hasPrefixAt, hasPrefixAt),
    MENU_ROW2(exe::fn::text::splitAt, splitAt),
    MENU_ROW(exe::fn::text::copyBuilder, copyBuilder),
    MENU_ROW(exe::fn::text::buildPointer, buildPointer),
    MENU_ROW(exe::fn::text::constructFixedText, constructFixed),
    MENU_ROW(exe::fn::text::destroyFixedText, destroyFixed),
    MENU_ROW(exe::fn::text::fixedTextAppend, appendText),
    MENU_ROW(exe::fn::text::fixedTextAppendInteger, appendInteger),
    MENU_ROW(exe::fn::text::fixedTextAppendString, appendString),
    {s32(exe::fn::text::formatStatic), kModule, "formatStatic", formatStatic},
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_0093AC30 = game::entryOf<x32::CC_THISCALL, &::text::destroyStringAt<4>>(); extern "C" void k3_0093AC30(x32::Cpu& c) { k3a_0093AC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00436490 = game::entryOf<x32::CC_THISCALL, &::text::destroyStringAt<0xC>>(); extern "C" void k3_00436490(x32::Cpu& c) { k3a_00436490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044BCB0 = game::entryOf<x32::CC_FASTCALL, &::text::constructCopy>(); extern "C" void k3_0044BCB0(x32::Cpu& c) { k3a_0044BCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00531030 = game::entryOf<x32::CC_THISCALL, &::text::constructCharacter>(); extern "C" void k3_00531030(x32::Cpu& c) { k3a_00531030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1750 = game::entryOf<x32::CC_THISCALL, &::text::constructNumber<uint32_t>>(); extern "C" void k3_005F1750(x32::Cpu& c) { k3a_005F1750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1840 = game::entryOf<x32::CC_THISCALL, &::text::constructNumber<int32_t>>(); extern "C" void k3_005F1840(x32::Cpu& c) { k3a_005F1840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFEF30 = game::entryOf<x32::CC_THISCALL, &::text::constructNamedValue>(); extern "C" void k3_00AFEF30(x32::Cpu& c) { k3a_00AFEF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054AA70 = game::entryOf<x32::CC_THISCALL, &::text::appendCharacter>(); extern "C" void k3_0054AA70(x32::Cpu& c) { k3a_0054AA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054AC10 = game::entryOf<x32::CC_THISCALL, &::text::concatCharacter>(); extern "C" void k3_0054AC10(x32::Cpu& c) { k3a_0054AC10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00553C80 = game::entryOf<x32::CC_THISCALL, &::text::hasPrefixAt>(); extern "C" void k3_00553C80(x32::Cpu& c) { k3a_00553C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD20A0 = game::entryOf<x32::CC_FASTCALL, &::text::splitAt>(); extern "C" void k3_00BD20A0(x32::Cpu& c) { k3a_00BD20A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1E80 = game::entryOf<x32::CC_THISCALL, &::text::buildPointer>(); extern "C" void k3_00BD1E80(x32::Cpu& c) { k3a_00BD1E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851E90 = game::entryOf<x32::CC_THISCALL, &::text::constructFixed>(); extern "C" void k3_00851E90(x32::Cpu& c) { k3a_00851E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851EC0 = game::entryOf<x32::CC_THISCALL, &::text::destroyFixed>(); extern "C" void k3_00851EC0(x32::Cpu& c) { k3a_00851EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851F50 = game::entryOf<x32::CC_THISCALL, &::text::appendText>(); extern "C" void k3_00851F50(x32::Cpu& c) { k3a_00851F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851FA0 = game::entryOf<x32::CC_THISCALL, &::text::appendInteger>(); extern "C" void k3_00851FA0(x32::Cpu& c) { k3a_00851FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00852140 = game::entryOf<x32::CC_THISCALL, &::text::appendString>(); extern "C" void k3_00852140(x32::Cpu& c) { k3a_00852140(c); }   // K3 direct target
