// particle_text.cpp - see particle_text.h.
#include "../shared/owners.h"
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

// ---- texts of the pool
namespace {
constexpr bool isShown(char c) { return static_cast<signed char>(c) >= ' ' && static_cast<signed char>(c) < 127; }   // DEL and bytes above it are not (signed)
u32 sizeOf(const char* text) { return static_cast<u32>(std::strlen(text)) + 1; }
char* copyToPool(const char* text) {
    const u32 bytes = sizeOf(text);
    auto* copy = static_cast<char*>(poolAllocate(bytes));
    std::memcpy(copy, text, bytes);
    return copy;
}
}  // namespace
PoolText::PoolText(const char* from) {
    text_.address = 0;
    if (from) setRef(text_, copyToPool(from));
}
void PoolText::clear() {
    if (text_) poolRelease(text_.get(), sizeOf(text_.get()));
    text_.address = 0;
}
void PoolText::assign(const PoolText& from) {                             // sic: a null text leaves the old pointer, already given back
    if (text_) poolRelease(text_.get(), sizeOf(text_.get()));
    if (from.text_) setRef(text_, copyToPool(from.get()));
}
s32 PoolText::takeWord(const char* from) {
    if (!from || !(static_cast<signed char>(from[0]) > ' ')) return 0;
    s32 length = 0;
    while (static_cast<signed char>(from[length]) < 127) {
        ++length;
        if (!(static_cast<signed char>(from[length]) > ' ')) break;
    }
    if (length == 0) return 0;
    if (text_) poolRelease(text_.get(), sizeOf(text_.get()));
    auto* word = static_cast<char*>(poolAllocate(static_cast<u32>(length) + 1));
    std::memcpy(word, from, static_cast<size_t>(length));
    word[length] = 0;
    setRef(text_, word);
    return length;
}
s32 PoolText::takeRest(const char* from) {
    if (!from) return 0;
    s32 length = 0;
    while (from[length] == '\t' || isShown(from[length])) ++length;
    if (length == 0) return 0;
    if (text_) poolRelease(text_.get(), sizeOf(text_.get()));
    auto* rest = static_cast<char*>(poolAllocate(static_cast<u32>(length) + 1));
    std::memcpy(rest, from, static_cast<size_t>(length));
    rest[length] = 0;
    setRef(text_, rest);
    return length;
}
namespace {
// AEE3C0 / AF44C0: words are cut at single spaces and runs of them; the line ends at a byte that is not shown. A space at the very
// start is word 0 of no letters. The part is taken into a text of its own, then copied into the answer
template <s32 (PoolText::*TAKE)(const char*)> PoolText partOf(const char* line, int number) {
    PoolText found;
    if (line) {
        const s32 length = static_cast<s32>(std::strlen(line));
        int word = length > 0 && isShown(line[0]) ? 0 : -1;
        for (s32 at = 0; at < length && isShown(line[at]);) {
            if (word == number) { (found.*TAKE)(line + at); break; }
            if (line[at] != ' ') { ++at; continue; }
            ++word;
            while (at < length && line[at] == ' ') ++at;
        }
    }
    return PoolText(found.get());
}
}  // namespace
PoolText wordOf(const char* line, int number) { return partOf<&PoolText::takeWord>(line, number); }
PoolText restOf(const char* line, int number) { return partOf<&PoolText::takeRest>(line, number); }

bool TextFile::next(PoolText& line) {
    char* const buffer = &global<char>(exe::var::data::lineBuffer);             // the game's line buffer
    constexpr u32 kLongest = 4095;                                             // guard: 4096 places (modelCount F8D2C8 comes behind them); the exe writes a longer line over the data behind them
    if (!data || place >= end) return false;
    const char* text = data.get();
    s32 from = place;
    while (text[place] != '\n' && ++place < end) {}
    while (from < place && !(static_cast<signed char>(text[from]) > ' ')) ++from;
    u32 length = 0;
    for (; static_cast<u32>(from) < static_cast<u32>(place); ++from)
        if (static_cast<signed char>(text[from]) >= ' ' && length < kLongest) buffer[length++] = text[from];
    buffer[length] = 0;
    ++place;
    const PoolText read(buffer);
    line.assign(read);
    return true;
}
void TextFile::skipBlock() {
    PoolText line;
    int depth = 0;
    while (next(line)) {
        if (line.is("{")) ++depth;
        else if (line.is("}") && --depth <= 0) return;
    }
}
u32 TextFile::load(const char* path) {                                     // AF5850
    name.resize(path ? static_cast<s32>(std::strlen(path)) : 0, false);    // the old text is not kept, the new one copied over it
    if (name.characters) std::memcpy(name.characters.get(), path, static_cast<size_t>(name.length));
    const auto& files = owners::fileSystem<Ref<void>>();                   // read again for each call, as the exe does
    call(exe::fn::effects::resolveName, files.get(), {&name});
    auto* file = callVirtual<CountedObject*>(files.get(), 1, {&name, 0x32});
    if (!file) {                                                          // the game crashed here; an empty text instead
        bytes = end = place = lines = 0;
        data.address = 0;
        return 0;
    }
    bytes = end = callVirtual<s32>(file, 12);
    place = lines = 0;
    setRef(data, static_cast<char*>(allocate(static_cast<u32>(bytes))));
    u32 got = word(path);  // The read count reuses the path argument slot.
    callVirtual(file, 9, {data, bytes, &got});
    if (got != static_cast<u32>(bytes)) {                                 // sic: the game keeps its hold on a file it could not read
        release(data.get());
        data.address = 0;
        return 0;
    }
    if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&file->users)) == 0) callVirtual(file, 0);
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
