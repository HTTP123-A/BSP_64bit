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
struct Line { char text[1020]; bool is(const char* other) const { return compareNames(text, other) == 0; } };

struct TextFile {
    s32 bytes, place, end;
    String name;
    Ref<char> data;
    s32 lines;                                                            // ?

    u32 load(const char* path);                                           // answers the bytes read
    void destroy();
    void rewind() { place = lines = 0; }
    bool next(Line& line);                                                // without the spaces in front; false = at the end
    void skipBlock();                                                     // what stands behind a name nobody knows
    // calls each(Words) for every line of the next block that is not empty
    template <class EACH> void readBlock(EACH each) {
        Line line;
        do { if (!next(line)) return; } while (!line.is("{"));
        while (next(line) && !line.is("}"))
            if (line.text[0] != 0) each(Words(line.text));
    }
};
static_assert(sizeof(TextFile) == 0x1C);
}  // namespace effects
