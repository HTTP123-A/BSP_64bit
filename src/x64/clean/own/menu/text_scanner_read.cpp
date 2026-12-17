// text_scanner_read.cpp - the game's text scanner (script and table files): the next byte, and a number read as the next word.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu_text_scanner_read {
namespace {
using namespace ::game;

#pragma pack(push, 1)
struct TextScanner {
    u8 unknown000;
    char word[0x400];          // the word peekWord found
    char token[0x400];         // the word taken
    u8 wordPeeked;
    u8 unknown802;
    char byte;                 // the byte peeked
    u8 bytePeeked;
    u8 atEnd;
    u8 unknown806[0x12];
    u32 line;
    u8 unknown81C[8];
    Ref<void> stream;          // read(buffer, size, &got) in slot 9
};
#pragma pack(pop)
static_assert(offsetof(TextScanner, word) == 0x1 && offsetof(TextScanner, token) == 0x401 && offsetof(TextScanner, wordPeeked) == 0x801);
static_assert(offsetof(TextScanner, byte) == 0x803 && offsetof(TextScanner, bytePeeked) == 0x804 && offsetof(TextScanner, atEnd) == 0x805);
static_assert(offsetof(TextScanner, line) == 0x818 && offsetof(TextScanner, stream) == 0x824);
constexpr int kStreamRead = 9;

// BEE840
// the next byte without taking it: read from the stream once; a new line counts; nothing left = 0 and the end is marked
u8 peekByte(TextScanner* self) {
    if (self->bytePeeked) return static_cast<u8>(self->byte);
    u32 got = addressOf(self);   // the exe's slot for it starts with the scanner's address (push ecx); the stream sees it
    callVirtual(self->stream.get(), kStreamRead, {&self->byte, 1, &got});
    if (got == 0) {
        self->byte = 0;
        self->atEnd = 1;
        return 0;
    }
    self->bytePeeked = 1;
    if (self->byte == '\n') ++self->line;
    return static_cast<u8>(self->byte);
}

// the word is taken as the token, letter by letter like the game
void takeWord(TextScanner* self) {
    const char* from = self->word;
    char* to = self->token;
    char letter;
    do { letter = *from++; *to++ = letter; } while (letter != 0);
    self->wordPeeked = 0;
}

// BEF100
// the next word as a whole number; *ok says whether it was one (if not, only white space is skipped)
s32 readInteger(TextScanner* self, u8* ok) {
    s32 value;
    const u32 text = call(::game::exe::fn::mission::peekWord, self);
    *ok = call(::game::exe::fn::other::FID_conflict_sscanf, 0, {text, ::game::exe::var::rdata::rdata_CE3A34, &value}) == 1;
    if (!*ok) {
        call(::game::exe::fn::hud::BSP_TextScanner_SkipWhitespace, self);
        *ok = 0;
        return 0;
    }
    takeWord(self);
    return value;
}

// BEF170
// the next word as a float, like readInteger
float readFloat(TextScanner* self, u8* ok) {
    float value;
    const u32 text = call(::game::exe::fn::mission::peekWord, self);
    *ok = call(::game::exe::fn::other::FID_conflict_sscanf, 0, {text, ::game::exe::var::rdata::rdata_CE4334, &value}) == 1;
    if (!*ok) {
        call(::game::exe::fn::hud::BSP_TextScanner_SkipWhitespace, self);
        *ok = 0;
        return 0.0f;
    }
    takeWord(self);
    return value;
}

x32::Rep rows[] = {
    {0xBEE840, "menu_text_scanner_read", "peekByte", GAME_MEMBER(peekByte)},
    {0xBEF100, "menu_text_scanner_read", "readInteger", GAME_MEMBER(readInteger)},
    {0xBEF170, "menu_text_scanner_read", "readFloat", GAME_MEMBER(readFloat)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00BEE840 = GAME_MEMBER(peekByte); extern "C" void k3_00BEE840(x32::Cpu& c) { k3a_00BEE840(c); }   // K3 direct target
}  // namespace
}  // namespace menu_text_scanner_read
