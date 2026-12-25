// scene_tokens_test.cpp - text of a scene file (.scn, .props) that is longer than the tokenizer's room for one token.
// own/scene/scene_tokenizer.cpp (peekToken) and own/text/scene_tokenizer.cpp (acceptWord ..) as they are in the product.
// flags: -DK3_VIA_DISPATCHER clean/own/shared/strings.cpp
#define GUEST_TEST_WITHOUT_TEXT                                            // own/text has a namespace of that name
#include "guest_test.h"
#include "../../own/scene/scene_tokenizer.cpp"
#include "../../own/text/scene_tokenizer.cpp"
namespace fn = ::game::exe::fn::other;
static void ground() {
    setText(0xCE5000, " \t\r\n"); word(::game::exe::var::text::blanksOfFiles) = 0xCE5000;
    stub(fn::strchr, [](Cpu& c) { const char* s = chars(arg(c, 0)); const char* f = strchr(s, int(arg(c, 1))); answer(c, f ? u32(uintptr_t(f)) : 0); });
    stub(fn::fn_BFB7B0, [](Cpu& c) { strncat(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2)); });
}
static u32 tokenizer(const std::string& s) {                              // the fields that SceneTokenizer_ConstructFromStream (8D9F20) sets
    const u32 at = block(0x838);
    auto* t = reinterpret_cast<scene_tokenizer::SceneTokenizer*>(uintptr_t(at));
    static u32 delimiters = 0; if (!delimiters) delimiters = guest_test::text("(){};,=");
    t->delimiters.address = delimiters; t->text.address = guest_test::text(s.c_str()); t->length = s32(s.size());
    return at;
}
static const char* read(u32 t) {                                           // the word ahead and its end by their rows (scene/scene_tokenizer.cpp); all else of own/text looks through text/word_scanner.h
    static std::string word; word = chars(game::call<u32>(::game::exe::fn::text::peekWord, t)); game::call(::game::exe::fn::text::takeWord, t); return word.c_str();
}
static std::string scene(size_t letters, bool quoted) { const std::string word(letters, 'a'); return quoted ? "\"" + word + "\" next;" : word + " next;"; }
TEST("words of a normal length come as they are") {
    ground();
    for (const size_t n : {1, 8, 216, 1022}) for (const bool quoted : {false, true}) {
        const u32 t = tokenizer(scene(n, quoted));
        CHECK(strlen(read(t)) == n); CHECK(!strcmp(read(t), "next")); CHECK(!strcmp(read(t), ";"));
    }
    CHECK(guest_test::logged == 0);
}
TEST("a quoted text of 1024 letters and more is cut, the next word is right") {
    ground();
    for (const size_t n : {1024, 2048, 5000}) { const u32 t = tokenizer(scene(n, true)); CHECK(strlen(read(t)) == 1023); CHECK(!strcmp(read(t), "next")); }
    CHECK(guest_test::logged == 3);
}
TEST("a word of 1024 letters and more is cut, the next word is right") {
    ground();
    for (const size_t n : {1024, 2048, 5000}) { const u32 t = tokenizer(scene(n, false)); CHECK(strlen(read(t)) == 1023); CHECK(!strcmp(read(t), "next")); }
}
TEST("a missing end quote") { ground(); const u32 t = tokenizer("\"" + std::string(9000, 'b')); CHECK(strlen(read(t)) == 1023); }
TEST("a keyword that stands behind a long word") {                         // acceptWord looks through text/word_scanner.h, not through the row above
    ground(); stub(fn::strchr, [](Cpu&) { CHECK(false); });
    for (const bool quoted : {false, true}) for (const size_t n : {1, 1023, 1024, 5000}) {
        auto* t = reinterpret_cast<text::SceneTokenizer*>(uintptr_t(tokenizer(scene(n, quoted)))); guest_test::logged = 0;
        CHECK(!text::acceptWord(t, "next")); CHECK(strlen(text::peekWord(t)) == std::min<size_t>(n, 1023)); CHECK(guest_test::logged == (n >= 1023)); text::takeWord(t); CHECK(text::acceptWord(t, "next"));
    }
}
TEST("a scene file that is not there reads as an empty one") {           // an incomplete game folder: the exe read on in what the memory held before
    ground();
    const u32 files = block(0x18), table = block(0x40), at = block(0x838);
    word(files) = table; word(table + 4) = 0x100; word(::game::exe::var::mission::fileSystem) = files;
    stub(0x100, [](Cpu& c) { answer(c, 0); });
    word(::game::exe::var::text::usualDelimiters) = guest_test::text(";");
    memset(chars(at), 0x5A, 0x838);
    const std::string name = "universe/scenes/gone.scn"; const u32 owned = guest_test::take(name.size() + 1); strcpy(chars(owned), name.c_str());   // construct() ends the name
    auto* t = reinterpret_cast<text::SceneTokenizer*>(uintptr_t(at)); guest_test::logged = 0;
    text::construct(t, s32(name.size()), ::game::Ref<char>(owned), "{}");
    CHECK(t->size == 0); CHECK(t->position == 0); CHECK(t->content.address == 0); CHECK(guest_test::logged == 1);
    CHECK(!strcmp(t->words.delimiters.get(), ";{}")); CHECK(!*text::peekWord(t)); text::takeWord(t); text::peekWord(t); CHECK(t->words.wasAtEnd);
    text::destroy(t);
}
