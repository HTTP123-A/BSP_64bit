// by hand: fix_network, 15.12.2026; the judge: weak
#include "h990340_calls.h"

namespace game::h990340 {
namespace {
// 990340
// basic_filebuf<char>::overflow of the C++ library: a letter that has no place in the buffer goes into the file, through the converter if there is one.
// The answer is the letter, or -1 when it could not be written
s32 StdFilebuf_Overflow(StdBasicStreambuf* self, s32 letter) {
    if (letter == -1) return 0;
    char* const next = (*self->field_24.get()).get();
    if (next && next < next + *self->field_34.get()) {
        --*self->field_34.get();
        (*self->field_24.get()).address = addressOf(next + 1);
        *next = char(letter);
        return letter;
    }
    if (!self->file) return -1;
    if (!self->converter) return exe::fputc(s8(letter), self->file) != -1 ? letter : -1;

    const char one[4] = {char(letter)};
    Ref<const char> taken{};
    Ref<char> end{};
    LegacySboString text{};
    text.capacity = 15;
    text.length = 8;
    s32 answer = -1;
    for (;;) {
        const s32 result = callVirtual<s32>(self->converter.get(), 5, {&self->state, one, one + 1, &taken, text.characters(), text.characters() + text.length, &end});
        if (result == 3) {        // nothing to convert
            if (exe::Filebuf_WriteLetter(one[0], self->file)) answer = letter;
            break;
        }
        if (result < 0 || result > 1) break;
        char* const characters = text.characters();
        const s32 count = s32(addressOf(end.get()) - addressOf(characters));
        if (count != 0 && count != exe::fwrite(characters, 1, count, self->file)) break;
        self->wroteSome = 1;
        if (taken.address != addressOf(one)) {
            answer = letter;
            break;
        }
        if (count == 0) {        // the place was too small
            if (text.length >= 32) break;
            exe::LegacySboString_Append(&text, 8, 0);
        }
    }
    exe::LegacySboString_Destroy(&text);
    return answer;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::StdFilebuf_Overflow), "auto_scene", "StdFilebuf_Overflow", GAME_MEMBER(StdFilebuf_Overflow)},
};
const bool installed = install(rows);
}  // namespace
}
