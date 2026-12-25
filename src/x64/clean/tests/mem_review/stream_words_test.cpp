// stream_words_test.cpp - a word that is longer than the scanner's room for one, in a text that is read from a stream (scripts, options, tables): own/text/text_scanner.cpp.
// The same scanner over memory: scene_tokens_test.cpp.
// flags: -DK3_VIA_DISPATCHER clean/own/shared/strings.cpp
#define GUEST_TEST_WITHOUT_TEXT                                            // own/text has a namespace of that name
#include "guest_test.h"
#include "../../own/text/text_scanner.cpp"
TEST("a word of any length read from a stream") {                          // text_scanner.cpp: scripts, options, tables
    static std::string left; static size_t at; setText(0xCE5010, " \t\r\n"); word(::game::exe::var::text::blanksOfStreams) = 0xCE5010;
    stub(0x100, [](Cpu& c) { const bool more = at < left.size(); if (more) *chars(arg(c, 0)) = left[at++]; word(arg(c, 2)) = more; });
    const u32 stream = block(4), table = block(0x40); word(stream) = table; word(table + 4 * text::kStreamRead) = 0x100;
    for (const bool quoted : {false, true}) for (const size_t n : {1, 1023, 1024, 5000}) {
        auto* t = reinterpret_cast<text::TextScanner*>(uintptr_t(block(sizeof(text::TextScanner)))); t->stream.address = stream; t->words.delimiters.address = guest_test::text("(){};,="); const std::string letters(n, 'a'); left = quoted ? "\"" + letters + "\" next;" : letters + " next;"; at = 0; guest_test::logged = 0;
        CHECK(strlen(text::peekWord(t)) == std::min<size_t>(n, 1023)); CHECK(guest_test::logged == (n >= 1023)); text::scan(t).takeWord(); CHECK(!strcmp(text::peekWord(t), "next"));
    }
}
