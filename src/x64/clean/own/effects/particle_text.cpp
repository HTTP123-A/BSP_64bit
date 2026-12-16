// particle_text.cpp - see particle_text.h.
#include "particle_text.h"
#include <cstdlib>
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {
constexpr bool isPrintable(char c) { return c >= ' ' && c <= '~'; }
}
const char* Words::from(int number) const {
    const char* at = line_;
    for (; number > 0; --number) {
        while (isPrintable(*at) && *at != ' ') ++at;
        while (*at == ' ') ++at;
    }
    return at;
}
Word Words::operator[](int number) const {
    Word word;
    const char* at = from(number);
    size_t length = 0;
    for (; length + 1 < sizeof(word.text) && isPrintable(at[length]) && at[length] != ' '; ++length) word.text[length] = at[length];
    word.text[length] = 0;
    return word;
}
int Words::count() const {                                                // spaces at the start or end of the line have an empty word beside them, as in the game
    int number = 1;
    for (const char* at = line_; isPrintable(*at); ++at)
        if (*at == ' ' && at[1] != ' ') ++number;
    return number;
}
float Word::number() const { return static_cast<float>(std::strtod(text, nullptr)); }
s32 Word::whole() const { return static_cast<s32>(std::strtol(text, nullptr, 10)); }

bool TextFile::next(Line& line) {
    line.text[0] = 0;
    if (!data || place >= end) return false;
    const char* text = data.get();
    s32 from = place;
    while (place < end && text[place] != '\n') ++place;
    while (from < place && static_cast<signed char>(text[from]) < '!') ++from;
    size_t length = 0;
    for (; from < place; ++from)
        if (static_cast<signed char>(text[from]) >= ' ' && length + 1 < sizeof(line.text)) line.text[length++] = text[from];
    line.text[length] = 0;
    ++place;
    return true;
}
void TextFile::skipBlock() {
    Line line;
    int depth = 0;
    while (next(line)) {
        if (line.is("{")) ++depth;
        else if (line.is("}") && --depth <= 0) return;
    }
}
u32 TextFile::load(const char* path) {
    bytes = end = place = lines = 0;
    data.address = 0;
    name.assign(path ? path : "");
    void* files = global<Ref<void>>(exe::var::mission::fileSystem).get();
    call(exe::fn::effects::resolveName, files, {&name});
    auto* file = callVirtual<CountedObject*>(files, 1, {&name, 0x32});
    if (!file) return 0;                                                  // the game crashed here
    bytes = end = callVirtual<s32>(file, 12);
    setRef(data, static_cast<char*>(allocate(static_cast<u32>(bytes))));
    u32 got = 0;
    callVirtual(file, 9, {data, bytes, &got});
    if (got != static_cast<u32>(bytes)) {
        release(data.get());
        data.address = got = 0;
    }
    if (_InterlockedDecrement(reinterpret_cast<long*>(&file->users)) == 0) callVirtual(file, 0);
    return got;
}
void TextFile::destroy() {
    release(data.get());
    name.destroy();
}

namespace {
float numberOf(const Ref<const char>* text) { return *text ? static_cast<float>(std::strtod(text->get(), nullptr)) : 0.0f; }
s32 countWords(const Ref<const char>* text) { return *text ? Words(text->get()).count() : 0; }
u32 load(TextFile* file, const char* path) { return file->load(path); }
void destroy(TextFile* file) { file->destroy(); }
x32::Rep rows[] = {
    {0xAEDF60, "particle_text", "numberOf", GAME_MEMBER(numberOf)},
    {0xAF3E90, "particle_text", "countWords", GAME_MEMBER(countWords)},
    {0xAF5620, "particle_text", "destroyText", GAME_MEMBER(destroy)},
    {0xAF5850, "particle_text", "loadText", GAME_MEMBER(load)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects
