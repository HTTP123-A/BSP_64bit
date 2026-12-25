// wide_string.cpp - the functions of the game's wide string, and the capital letters of the language (for texts that are drawn in capitals).
#include "wide_string.h"
#include "capital_letters.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
void WideString::resize(s32 newLength) {
    if (newLength == length) return;
    if (newLength <= 0) {                                                 // the game took a length below 0 for 4 billion and wrote the 0 in front of the block
        destroy();
        construct();
        return;
    }
    auto* block = static_cast<u16*>(poolAllocate(bytesFor(newLength)));
    if (characters) std::memcpy(block, characters.get(), 2 * std::min(static_cast<u32>(length), static_cast<u32>(newLength)));
    destroy();
    setRef(characters, block);
    length = newLength;
    block[newLength] = 0;
}
void WideString::assign(const WideString& from) {                         // up to the first 0 of the other text: what lies behind a 0 in the middle stays unset
    if (this == &from) return;
    resize(from.length);
    for (s32 i = 0; i < length; ++i) if (!(characters.get()[i] = from.characters.get()[i])) return;                          // the end is set already
}
void WideString::assign(const u16* from) {
    const u32 count = lengthOf(from);
    resize(static_cast<s32>(count));
    if (characters) std::memmove(characters.get(), from, bytesFor(static_cast<s32>(count)));
}
void WideString::append(const WideString& more) {
    const s32 added = more.length, before = length;
    if (added == 0) return;
    resize(before + added);
    if (characters) std::memcpy(characters.get() + before, more.characters.get(), 2 * static_cast<u32>(added));               // more may be this very string: its text is read after the new block is there
}

namespace {
constexpr char kModule[] = "text_wide_string";

void destroy(WideString* s) { s->destroy(); }
WideString* assign(WideString* s, const WideString* from) { s->assign(*from); return s; }
WideString* assignText(WideString* s, const u16* from) { s->assign(from); return s; }
void append(WideString* s, const WideString* more) { s->append(*more); }
WideString* constructCopy(WideString* s, const WideString* from) { s->construct(); s->assign(*from); return s; }
WideString* constructText(WideString* s, const u16* from) { s->construct(); s->assign(from); return s; }
WideString* constructCharacter(WideString* s, u16 character) {            // one glyph of a text that is drawn letter by letter
    s->construct();
    s->resize(1);
    s->characters.get()[0] = character;
    return s;
}
WideString* concat(const WideString* s, WideString* out, const WideString* more) {
    constructCopy(out, s);
    out->append(*more);
    return out;
}

bool hasAt(const WideString* s, const WideString* part, u32 at) {         // the part stands in the text at this place
    if (!s->characters || at > static_cast<u32>(s->length)) return false;
    const u16 *here = s->characters.get() + at, *wanted = part->text();
    while (*here && *here == *wanted) ++here, ++wanted;
    return *wanted == 0;
}
s32 findFirstOf(const WideString* s, const WideString* set, s32 from) {   // the first character that is one of the set; -1 = none
    if (!s->characters || s->length == 0 || !set->characters) return -1;
    from = std::max(from, 0);
    if (from > s->length) return -1;
    const u16* text = s->characters.get();
    s32 at = from;
    for (; text[at]; ++at)
        for (const u16* one = set->characters.get(); *one; ++one) if (*one == text[at]) return at == s->length ? -1 : at;
    return at == s->length ? -1 : at;                                     // a 0 in the middle ends the search and is answered as if it were found
}

// ---- a text of a message of the network game, filled up to a fixed width. One string of the program serves all calls
void padForMessage(const u16* from, s32 width) {
    constexpr u8 kSpace = ' ';
    auto& s = global<WideString>(exe::var::data::paddedMessageText);
    s.assign(from);
    const u32 before = static_cast<u32>(s.length);
    s.resize(width);
    if (before < static_cast<u32>(s.length)) std::memset(s.characters.get() + before, kSpace, 2 * (static_cast<u32>(s.length) - before));      // fault of the game: a space in every BYTE, so the filling is U+2020, a dagger
}

// ---- capital letters: a table of the language for those the runtime does not know, then the runtime, then the Latin letters neither knows
struct Language {                                                         // the part of the localization object that is used here
    GAP(0000, 4020);
    Vector<u16> smallLetters, capitalLetters;                             // same place in both = same letter
};
AT_OFFSET(Language, smallLetters, 0x4020); AT_OFFSET(Language, capitalLetters, 0x4030);
u16 capitalOf(const Language* language, u16 letter) {
    const Vector<u16>& small = language->smallLetters;
    const Vector<u16>& capital = language->capitalLetters;
    for (s32 i = 0; i < small.size(); ++i) {
        if (small[i] != letter) continue;
        if (i < capital.size()) return capital[i];
        call(exe::fn::crt::invalidParameter, 0);                          // the tables of the language differ in length: the game ends here
        return letter;
    }
    return latinCapital(call<u16>(exe::fn::other::upperCaseOfRuntime, 0, {letter}));     // a capital stays itself
}
void makeCapitals(const Language* language, WideString* s) {
    for (u32 i = 0; i < static_cast<u32>(s->length); ++i) s->characters.get()[i] = capitalOf(language, s->characters.get()[i]);
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::other::BSP_WideString_Destruct, destroy),
    MENU_ROW(exe::fn::menu::assignWide, assign),
    MENU_ROW(exe::fn::other::BSP_WideString_AssignCString, assignText),
    MENU_ROW(exe::fn::other::BSP_WideString_Append, append),
    MENU_ROW(exe::fn::menu::copyWide, constructCopy),
    MENU_ROW(exe::fn::other::BSP_WideString_ConstructFromWide_0052e0f0, constructText),
    MENU_ROW(exe::fn::menu::WideString_ConstructCodeUnit, constructCharacter),
    MENU_ROW(exe::fn::other::BSP_WideString_Concat, concat),
    MENU_ROW(exe::fn::other::BSP_WideString_MatchesAt, hasAt),
    MENU_ROW(exe::fn::other::BSP_WideString_FindFirstOf, findFirstOf),
    MENU_ROW2(exe::fn::other::BSP_WideString_AssignPadded, padForMessage),
    MENU_ROW(exe::fn::other::BSP_Localization_UppercaseCodeUnit, capitalOf),
    MENU_ROW(exe::fn::menu::upperCase, makeCapitals),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00436430 = game::entryOf<x32::CC_THISCALL, &::text::destroy>(); extern "C" void k3_00436430(x32::Cpu& c) { k3a_00436430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5E20 = game::entryOf<x32::CC_THISCALL, &::text::assign>(); extern "C" void k3_004C5E20(x32::Cpu& c) { k3a_004C5E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3A0C0 = game::entryOf<x32::CC_THISCALL, &::text::assignText>(); extern "C" void k3_00A3A0C0(x32::Cpu& c) { k3a_00A3A0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CF090 = game::entryOf<x32::CC_THISCALL, &::text::append>(); extern "C" void k3_005CF090(x32::Cpu& c) { k3a_005CF090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C8DD0 = game::entryOf<x32::CC_THISCALL, &::text::constructCopy>(); extern "C" void k3_004C8DD0(x32::Cpu& c) { k3a_004C8DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052E0F0 = game::entryOf<x32::CC_THISCALL, &::text::constructText>(); extern "C" void k3_0052E0F0(x32::Cpu& c) { k3a_0052E0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CF570 = game::entryOf<x32::CC_THISCALL, &::text::concat>(); extern "C" void k3_005CF570(x32::Cpu& c) { k3a_005CF570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9EF60 = game::entryOf<x32::CC_THISCALL, &::text::findFirstOf>(); extern "C" void k3_00A9EF60(x32::Cpu& c) { k3a_00A9EF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3A110 = game::entryOf<x32::CC_FASTCALL, &::text::padForMessage>(); extern "C" void k3_00A3A110(x32::Cpu& c) { k3a_00A3A110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9EBA0 = game::entryOf<x32::CC_THISCALL, &::text::capitalOf>(); extern "C" void k3_00A9EBA0(x32::Cpu& c) { k3a_00A9EBA0(c); }   // K3 direct target
