// particle_text.h - reading of the particle files: lines, words, and blocks in curly brackets.
#pragma once
#include "effects_calls.h"

namespace effects {
using namespace game;

struct Word {                                                             // one word with an end, as the game's functions want it
    char text[252];
    float number() const;                                                 // 0 if it is none
    s32 whole() const;
    bool isOn() const { return whole() > 0; }
    bool is(const char* other) const { return compareNames(text, other) == 0; }
    bool isEmpty() const { return text[0] == 0; }
};
class Words {                                                             // a line, cut at its spaces. A word that is not there is empty
public:
    explicit Words(const char* line) : line_(line ? line : "") {}
    Word operator[](int number) const;
    int count() const;
    const char* from(int number) const;                                   // the rest of the line from that word on
private:
    const char* line_;
};
// the game compares a text with a name by making both into texts of the pool, the name first (435C40: the same length, then
// without case); used where the whole text is compared, not a word of it
inline bool isWord(const char* text, const char* name) {
    const OwnedString known(name), own(text);
    return sameName(own, known);
}
// a text of the game in one pointer: a 0-terminated copy in the pool of strings, null when there is none. The game's readers of
// the particle files keep their lines and words so: every word they ask for is a new text of the pool, given back when it is
// no longer used. Our readers ask for the same words in the same order, so the pool sees the same takes and gives
class PoolText {
public:
    PoolText() { text_.address = 0; }
    explicit PoolText(const char* from);                                  // AF5660 / AEE2E0: a copy, null stays null
    PoolText(const PoolText&) = delete;
    PoolText& operator=(const PoolText&) = delete;
    ~PoolText() { clear(); }
    const char* get() const { return text_.get(); }
    std::string_view view() const { return get() ? get() : ""; }
    void assign(const PoolText& from);                                    // AF56C0
    void clear();                                                         // AEE2A0
    s32 takeWord(const char* from);                                       // AEE340: the word at the start of from; answers its length
    s32 takeRest(const char* from);                                       // AF4450: from there to the end of the line, tabs too; answers its length
    // stricmp, atoi and atof as the game; on a null text (a word the line does not have) the game crashed: never equal, 0
    bool is(const char* name) const { return get() && compareNames(get(), name) == 0; }
    s32 whole() const { return get() ? static_cast<s32>(std::strtol(get(), nullptr, 10)) : 0; }
    float number() const { return get() ? static_cast<float>(std::strtod(get(), nullptr)) : 0.0f; }
private:
    Ref<char> text_;
};
PoolText wordOf(const char* line, int number);                            // AEE3C0: word number of line (null if it has none)
PoolText restOf(const char* line, int number);                            // AF44C0: the line from word number on (null if it has none)
inline PoolText wordOf(const PoolText& line, int number) { return wordOf(line.get(), number); }
inline PoolText restOf(const PoolText& line, int number) { return restOf(line.get(), number); }

struct TextFile {
    s32 bytes, place, end;
    String name;
    Ref<char> data;
    s32 lines;                                                            // ?

    u32 load(const char* path);                                           // answers the bytes read
    void destroy();
    void rewind() { place = lines = 0; }
    bool next(PoolText& line);                                            // AF5740: without the spaces in front, through the game's line buffer F8C2C8; false = at the end
    void skipBlock();                                                     // what stands behind a name nobody knows
    // a block as every reader of the game walks it: on to the next line "{", then each(line) for every line up to "}" that is
    // not empty. line is the reader's own: its text goes back to the pool when the next line is read into it
    template <class EACH> void forEachLine(PoolText& line, EACH each) {
        while (next(line) && !line.is("{")) {}
        while (next(line) && !line.is("}"))
            if (!line.is("")) each(static_cast<const PoolText&>(line));
    }
};
static_assert(sizeof(TextFile) == 0x1C);
}  // namespace effects
