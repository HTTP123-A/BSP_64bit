// library_string.cpp - the functions of std::string and std::wstring that the compiler left in the game as functions of their own.
#include "library_string.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
// the two complaints throw an exception of the game: nothing after them runs
static void positionIsWrong() { call(exe::fn::crt::invalidStringPosition, 0); }
static void textIsTooLong() { call(exe::fn::crt::stringTooLong, 0); }

template <class C> C* LibraryString<C>::allocateCharacters(u32 count) {   // the game threw bad_alloc here for more than 4 GB; asked for all memory, operator new throws the same
    return static_cast<C*>(allocate(count > 0xFFFFFFFFu / sizeof(C) ? 0xFFFFFFFFu : count * static_cast<u32>(sizeof(C))));
}
template <class C> void LibraryString<C>::grow(u32 wanted, u32 kept) {     // still a function of the game: a larger block, at least half as large again
    call(sizeof(C) == 1 ? exe::fn::other::BSP_LegacySboString_GrowAllocation : exe::fn::text::growWide, this, {wanted, kept});
}
template <class C> void LibraryString<C>::makeRoom(u32 count) {
    if (count > kMost) textIsTooLong();
    if (room < count) grow(count, length);
}
template <class C> void LibraryString<C>::erase(u32 at, u32 count) {
    if (at > length) return positionIsWrong();
    count = std::min(count, length - at);
    if (count == 0) return;
    std::memmove(text() + at, text() + at + count, (length - at - count) * sizeof(C));
    setLength(length - count);
}
template <class C> void LibraryString<C>::assign(LibraryString& from, u32 at, u32 count) {
    if (at > from.length) return positionIsWrong();
    count = std::min(count, from.length - at);
    if (this == &from) {
        erase(at + count, kAll);
        erase(0, at);
        return;
    }
    makeRoom(count);
    if (count > 0) std::memcpy(text(), from.text() + at, count * sizeof(C));
    setLength(count);
}
template <class C> void LibraryString<C>::assign(const C* from, u32 count) {
    const u32 start = addressOf(text()), place = addressOf(from);
    if (place >= start && place < start + length * sizeof(C)) return assign(*this, static_cast<u32>(from - text()), count);
    makeRoom(count);
    if (count > 0) std::memcpy(text(), from, count * sizeof(C));
    setLength(count);
}

namespace {
constexpr char kModule[] = "text_library_string";

u16* allocateWide(u32 count, u32) { return Utf16String::allocateCharacters(count); }                                     // the count comes in ecx
template <class C> LibraryString<C>* erase(LibraryString<C>* s, u32 at, u32 count) { s->erase(at, count); return s; }
template <class C> LibraryString<C>* assignCounted(LibraryString<C>* s, const C* from, u32 count) { s->assign(from, count); return s; }
template <class C> LibraryString<C>* assignPart(LibraryString<C>* s, LibraryString<C>* from, u32 at, u32 count) { s->assign(*from, at, count); return s; }
void assignText(ByteString* s, const char* from) { s->assign(from, static_cast<u32>(std::strlen(from))); }
void assignWideText(Utf16String* s, const u16* from) {
    u32 count = 0;
    while (from[count]) ++count;
    s->assign(from, count);
}
ByteString* constructText(ByteString* s, const char* from) { s->construct(); assignText(s, from); return s; }
ByteString* constructCopy(ByteString* s, ByteString* from) { s->construct(); s->assign(*from, 0, ByteString::kAll); return s; }
void destroy(ByteString* s) { s->destroy(); }
void leaveBlock(ByteString* s, bool hasText, u32 kept) {                  // back to the place inside, with the first kept characters
    kept = std::min(kept, ByteString::kInside - 1);                       // the game wrote its 0 outside the object
    if (hasText && !s->isInside()) {
        char* block = s->block.get();
        if (kept > 0) std::memcpy(s->inside, block, kept);
        release(block);
    }
    s->room = ByteString::kInside - 1;
    s->setLength(kept);
}

// ---- checked iterators: a place in a string together with the string it belongs to
void complain() { call(exe::fn::crt::invalidParameter, 0); }              // the game ends here
template <class C> struct Iterator { Ref<LibraryString<C>> owner; Ref<C> at; };
template <class C> bool lies(LibraryString<C>* in, const C* at) { return at && at >= in->text() && at <= in->text() + in->length; }

template <class C> Iterator<C>* constructIterator(Iterator<C>* it, C* at, LibraryString<C>* owner) {
    if (!owner || !lies(owner, at)) complain();
    setRef(it->owner, owner);
    setRef(it->at, at);
    return it;
}
constexpr u32 kUnchecked = static_cast<u32>(-2);                          // an owner that says: do not check
s32 distance(u32 owner, const char* at, u32 ownerOfStart, const char* start) {
    if (!at) return 0;
    if (owner != kUnchecked && (owner == 0 || owner != ownerOfStart)) complain();
    return static_cast<s32>(at - start);
}
Iterator<char>* eraseRange(ByteString* s, Iterator<char>* out, u32 firstOwner, const char* first, u32 lastOwner, const char* last) {
    const u32 at = static_cast<u32>(distance(firstOwner, first, addressOf(s), s->text()));
    s->erase(at, static_cast<u32>(distance(lastOwner, last, firstOwner, first)));
    return constructIterator(out, s->text() + at, s);
}
void clear(ByteString* s) { s->erase(0, s->length); }

x32::Rep rows[] = {
    MENU_STDCALL(exe::fn::other::BSP_LegacySboString_AllocateBytes, ByteString::allocateCharacters),
    MENU_ROW2(exe::fn::text::allocateWideCharacters, allocateWide),
    MENU_ROW(exe::fn::other::BSP_LegacySboString_Erase, erase<char>),
    MENU_ROW(exe::fn::other::STL_WString_Erase_0056a9b0, erase<uint16_t>),
    MENU_ROW(exe::fn::other::BSP_CharacterString_AssignCounted, assignCounted<char>),
    MENU_ROW(exe::fn::other::STL_WString_AssignN_0067d5a0, assignCounted<uint16_t>),
    MENU_ROW(exe::fn::other::BSP_LegacySboString_AssignSubstring, assignPart<char>),
    MENU_ROW(exe::fn::other::STL_WString_AssignSubstr_0056f160, assignPart<uint16_t>),
    MENU_ROW(exe::fn::save::LegacySboString_AssignCString, assignText),
    MENU_ROW(exe::fn::other::BSP_WideString_AssignZ_0067d6b0, assignWideText),
    MENU_ROW(exe::fn::other::BSP_LegacySboString_ConstructFromCString, constructText),
    MENU_ROW(exe::fn::other::BSP_LegacySboString_CopyConstruct, constructCopy),
    MENU_ROW(exe::fn::other::BSP_LegacySboString_Destroy, destroy),
    MENU_ROW(exe::fn::mixed::LegacySboString_Tidy, leaveBlock),
    MENU_ROW(exe::fn::text::iteratorAt, constructIterator<char>),
    MENU_ROW(exe::fn::text::wideIteratorAt, constructIterator<uint16_t>),
    MENU_ROW(exe::fn::text::eraseRange, eraseRange),
    MENU_ROW(exe::fn::text::clearString, clear),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00408B60 = game::entryOf<x32::CC_STDCALL, &::text::ByteString::allocateCharacters>(); extern "C" void k3_00408B60(x32::Cpu& c) { k3a_00408B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00567EE0 = game::entryOf<x32::CC_FASTCALL, &::text::allocateWide>(); extern "C" void k3_00567EE0(x32::Cpu& c) { k3a_00567EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004087F0 = game::entryOf<x32::CC_THISCALL, &::text::erase<char>>(); extern "C" void k3_004087F0(x32::Cpu& c) { k3a_004087F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056A9B0 = game::entryOf<x32::CC_THISCALL, &::text::erase<uint16_t>>(); extern "C" void k3_0056A9B0(x32::Cpu& c) { k3a_0056A9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00408720 = game::entryOf<x32::CC_THISCALL, &::text::assignCounted<char>>(); extern "C" void k3_00408720(x32::Cpu& c) { k3a_00408720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067D5A0 = game::entryOf<x32::CC_THISCALL, &::text::assignCounted<uint16_t>>(); extern "C" void k3_0067D5A0(x32::Cpu& c) { k3a_0067D5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00408120 = game::entryOf<x32::CC_THISCALL, &::text::assignPart<char>>(); extern "C" void k3_00408120(x32::Cpu& c) { k3a_00408120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056F160 = game::entryOf<x32::CC_THISCALL, &::text::assignPart<uint16_t>>(); extern "C" void k3_0056F160(x32::Cpu& c) { k3a_0056F160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067D6B0 = game::entryOf<x32::CC_THISCALL, &::text::assignWideText>(); extern "C" void k3_0067D6B0(x32::Cpu& c) { k3a_0067D6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00407290 = game::entryOf<x32::CC_THISCALL, &::text::constructText>(); extern "C" void k3_00407290(x32::Cpu& c) { k3a_00407290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004116A0 = game::entryOf<x32::CC_THISCALL, &::text::constructCopy>(); extern "C" void k3_004116A0(x32::Cpu& c) { k3a_004116A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004072D0 = game::entryOf<x32::CC_THISCALL, &::text::destroy>(); extern "C" void k3_004072D0(x32::Cpu& c) { k3a_004072D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098E340 = game::entryOf<x32::CC_THISCALL, &::text::constructIterator<char>>(); extern "C" void k3_0098E340(x32::Cpu& c) { k3a_0098E340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00569F30 = game::entryOf<x32::CC_THISCALL, &::text::constructIterator<uint16_t>>(); extern "C" void k3_00569F30(x32::Cpu& c) { k3a_00569F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A44700 = game::entryOf<x32::CC_THISCALL, &::text::eraseRange>(); extern "C" void k3_00A44700(x32::Cpu& c) { k3a_00A44700(c); }   // K3 direct target
