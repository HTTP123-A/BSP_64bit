// widen_text.cpp - the one place where the game turns a byte string (Lua text, mission names, chat) into the wide string it draws (4C5E60).
// The exe sizes the wide string to the length of the C string and copies every byte, with the terminator, into one 16-bit character each.
// Here a valid UTF-8 multi-byte sequence becomes one character instead (own/text/utf8_widen.h); every other byte is copied as the exe does.
// So the wide string can be shorter than the C string. Plain ASCII and Latin-1 text give the exe's result.
#include "own/shared/game.h"
#include "own/text/utf8_widen.h"

namespace text_widen_text {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;

struct WideString { s32 length; Ref<u16> characters; };          // characters: 16-bit units, one terminator after the last
static_assert(sizeof(WideString) == 8);

// 4C5E60: a wide string made from a C string. Returns the string it built.
WideString* constructFromCString(WideString* self, const char* bytes) {
    self->length = 0;
    self->characters.address = 0;
    const u8* from = reinterpret_cast<const u8*>(bytes);
    call(fn::menu::resizeWide, self, {static_cast<s32>(::text::widenText(from, nullptr)), 1});
    u16* to = self->characters.get();
    if (to) ::text::widenText(from, to);                              // the terminator is written too
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_WideString_ConstructFromCString), "text_widen_text", "constructFromCString", GAME_MEMBER(constructFromCString)},
};
extern "C" const x32::Fn k3a_004C5E60 = GAME_MEMBER(constructFromCString); extern "C" void k3_004C5E60(x32::Cpu& c) { k3a_004C5E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace text_widen_text
