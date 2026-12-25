// word_scanner.h - a text file read word by word. The game has this scanner twice: one reads from memory (scene files and tables, scene_tokenizer.cpp), one from a stream (scripts
// and options, text_scanner.cpp). Both read the same language:
//   blanks (also the comma) part the words; // and /* */ are comments; a delimiter (usually ;) is a word of its own; "a text in quotes" is one word.
// The scanner looks one word ahead: peekWord() can be asked as often as one likes, takeWord() goes on to the next.
#pragma once
#include "own/text/string_lists.h"

namespace x32 { void glog(const char* format, ...); }

namespace text {
struct WordScanner {
    u8 isQuoted;                                                          // so an empty word is a word, too
    char word[0x400];                                                     // the word ahead. The game does not check its length; add() does
    char token[0x400];                                                    // the word taken last
    u8 hasWord;
    char current, next;                                                   // the character taken last, the character ahead
    u8 hasNext, atEnd;
    u8 wasAtEnd;                                                          // before the word ahead was looked for: there was no more word
    u8 gap807;
    u32 unknown808[3];                                                    // always 0
    Ref<char> delimiters;
    s32 line;                                                             // lines read so far
};
static_assert(offsetof(WordScanner, token) == 0x401 && offsetof(WordScanner, next) == 0x803 && offsetof(WordScanner, delimiters) == 0x814 && sizeof(WordScanner) == 0x81C);

inline bool isOneOf(char character, const char* set) { return std::strchr(set, character) != nullptr; }                  // the 0 at the end of a file is one of every set
inline bool sameWord(const char* a, const char* b) { return a == b || (a && b && compareNames(a, b) == 0); }
// the game's own scanf; the word is a text in game memory
template <class T> bool parse(const char* word, u32 format, T& value) { return call<s32>(exe::fn::other::FID_conflict_sscanf, 0, {word, format, &value}) == 1; }

// Source: static bool read(Scanner&, char& to) gets the next character; static const char* blanks(). Scanner has a WordScanner called "words"
template <class Source, class Scanner> struct Scanning {
    Scanner& from;
    WordScanner& s = from.words;

    char peek() const {
        if (s.hasNext) return s.next;
        if (!Source::read(from, s.next)) {
            s.atEnd = 1;
            s.next = 0;
            return 0;
        }
        s.hasNext = 1;
        if (s.next == '\n') ++s.line;
        return s.next;
    }
    char advance() const {
        s.current = s.next;
        s.hasNext = 0;
        return peek();
    }
    bool isBlank(char character) const { return isOneOf(character, Source::blanks()); }
    void add(char character) const {                                      // memreview: a longer word (a text without its closing quote is one, too) ran on into token and behind it
        constexpr size_t kLetters = sizeof(WordScanner::word) - 1;
        const size_t length = std::strlen(s.word);
        if (character == 0 || length >= kLetters) return;                // the exe appends with strncat: the 0 at the end of a file adds nothing
        s.word[length] = character;
        s.word[length + 1] = 0;
        if (length + 1 == kLetters) x32::glog("text, line %d: a word of %u letters or more is cut there: \"%.40s...\"", s.line, static_cast<u32>(kLetters), s.word);
    }

    bool findWord() const {                                               // over blanks and comments; then s.current is the first character of the word
        do {
            for (peek(); isBlank(s.next); ) {
                advance();
                if (s.atEnd) break;
            }
            advance();
            if (s.current == '/' && s.next == '/') while (!s.atEnd && s.next != '\n') advance();
            else if (s.current == '/' && s.next == '*') while (!s.atEnd && !(s.current == '*' && s.next == '/')) advance();
            else return true;
            advance();
        } while (!s.atEnd);
        return false;
    }
    void readRest() const {
        if (isOneOf(s.current, s.delimiters.get())) return add(s.current);
        if (s.current == '"') {
            s.isQuoted = 1;
            for (; !s.atEnd; advance()) {
                if (peek() == '"') {
                    advance();
                    return;
                }
                add(s.next);
            }
            return;
        }
        add(s.current);
        for (; !s.atEnd && !isBlank(peek()) && !isOneOf(peek(), s.delimiters.get()); advance()) add(s.next);
    }
    char* peekWord() const {
        if (s.hasWord) return s.word;
        s.isQuoted = 0;
        s.wasAtEnd = s.atEnd;
        s.word[0] = 0;
        peek();
        if (!s.atEnd && findWord()) readRest();
        s.hasWord = 1;
        return s.word;
    }
    void takeWord() const {
        std::memcpy(s.token, s.word, std::strlen(s.word) + 1);
        s.hasWord = 0;
    }
    bool isMissing() const { return s.wasAtEnd || (!s.word[0] && !s.isQuoted); }
    void skipBlanks() const {                                             // after a word of the wrong kind
        if (!s.atEnd) do {
            peek();
            if (!isBlank(s.next) || !peek()) break;
            advance();
        } while (!s.atEnd);
        s.wasAtEnd = s.atEnd;
    }
    bool accept(const char* keyword) const {
        if (!sameWord(peekWord(), keyword)) return false;
        takeWord();
        return true;
    }
    char* readText(u8* ok) const {
        peekWord();
        *ok = !s.wasAtEnd && s.word[0];
        if (!*ok) {
            skipBlanks();
            return peekWord();
        }
        takeWord();
        return s.word;
    }
};
}  // namespace text
