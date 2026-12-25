// scene_tokenizer.cpp - cuts the text of a scene, effect or settings file into tokens: words, texts in quotes, and delimiters that are tokens of their own.
//   Blanks (space, tab, line ends, comma) and comments (// to the end of the line, /* */) lie between them. The readers of numbers, names and blocks (8D8E50 ...)
//   look at the coming token as often as they like (peekToken) and then take it (consumeToken).
#include "own/shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_tokenizer {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct SceneTokenizer {
    u32 table;
    u8 isQuoted;                                                          // the token stood in quotes
    char token[1024], lastToken[1024];                                    // 0-terminated
    u8 isTokenReady;                                                      // token holds the coming one
    char current, next;                                                   // the byte taken last and the one behind it
    u8 hasNext, isAtEnd;
    u8 wasAtEnd;                                                          // isAtEnd before the coming token was read
    u8 unknown80B[0xD];
    Ref<const char> delimiters;
    s32 line;
    String unknownName820;                                                // ?
    Ref<void> stream;
    Ref<const char> text;
    s32 length, position;
};
AT(SceneTokenizer, token, 0x5); AT(SceneTokenizer, isTokenReady, 0x805); AT(SceneTokenizer, next, 0x807); AT(SceneTokenizer, delimiters, 0x818);
AT(SceneTokenizer, line, 0x81C); AT(SceneTokenizer, text, 0x82C);
static_assert(sizeof(SceneTokenizer) == 0x838);

const char* blanks() { return global<Ref<const char>>(exe::var::text::blanksOfFiles).get(); }        // " \t\r\n,"
bool isOneOf(char c, const char* set) { return std::strchr(set, c) != nullptr; }                   // the 0 at the end of the set counts, too

// ---- bytes
char peekByte(SceneTokenizer* self) {                                     // 0 at the end
    if (self->hasNext) return self->next;
    if (self->position >= self->length) {
        self->isAtEnd = 1;
        self->next = 0;
        return 0;
    }
    self->next = self->text.get()[self->position++];
    self->hasNext = 1;
    if (self->next == '\n') ++self->line;
    return self->next;
}
char takeByte(SceneTokenizer* self) {                                     // answers the byte behind it
    self->current = self->next;
    self->hasNext = 0;
    return peekByte(self);
}

// ---- the token as it grows. The exe looks for its end anew for every byte (strncat), we remember where it is
// memreview: the exe does not look at the size. A longer word (a text without its closing quote is one, too) ran on into lastToken, and consumeToken, which copies
// token there up to its end, wrote over the end that it was looking for
class TokenWriter {
public:
    explicit TokenWriter(SceneTokenizer* self) : self_(self) {}
    void add(char c) {
        if (c == 0 || length_ >= kTokenLetters) return;
        self_->token[length_++] = c;
        self_->token[length_] = 0;
        if (length_ == kTokenLetters) x32::glog("scene text, line %d: a word of %u letters or more is cut there: \"%.40s...\"", self_->line, u32(kTokenLetters), self_->token);
    }
private:
    static constexpr size_t kTokenLetters = sizeof(SceneTokenizer::token) - 1;
    SceneTokenizer* self_;
    size_t length_ = 0;
};

// ---- tokens
// Takes blanks, comments and the first byte behind them; the byte to come is already there. false = the file ended with a comment
bool skipToToken(SceneTokenizer* self) {
    for (;;) {
        do {
            if (!isOneOf(self->next, blanks())) break;
            takeByte(self);
        } while (!self->isAtEnd);
        takeByte(self);
        if (self->current != '/') return true;
        if (self->next == '/') {
            while (!self->isAtEnd && self->next != '\n') takeByte(self);
        } else if (self->next == '*') {
            while (!self->isAtEnd && !(self->current == '*' && self->next == '/')) takeByte(self);
        } else {
            return true;
        }
        takeByte(self);
        if (self->isAtEnd) return false;
    }
}
void readToken(SceneTokenizer* self) {
    if (!skipToToken(self)) return;
    TokenWriter token(self);
    if (self->current == '"' && !isOneOf('"', self->delimiters.get())) {
        self->isQuoted = 1;
        while (!self->isAtEnd) {
            if (peekByte(self) == '"') {
                takeByte(self);
                return;
            }
            token.add(self->next);
            takeByte(self);
        }
        return;
    }
    token.add(self->current);
    if (isOneOf(self->current, self->delimiters.get())) return;           // a token of its own
    while (!self->isAtEnd) {
        const char c = peekByte(self);
        if (isOneOf(c, blanks()) || isOneOf(c, self->delimiters.get())) return;
        token.add(c);
        takeByte(self);
    }
}
char* peekToken(SceneTokenizer* self) {                                   // empty at the end of the file
    if (self->isTokenReady) return self->token;
    self->isQuoted = 0;
    self->wasAtEnd = self->isAtEnd;
    self->token[0] = 0;
    peekByte(self);
    if (!self->isAtEnd) readToken(self);
    self->isTokenReady = 1;
    return self->token;
}
void consumeToken(SceneTokenizer* self) {
    const char* from = self->token;
    char* to = self->lastToken;
    while ((*to++ = *from++) != 0) {}
    self->isTokenReady = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::text::peekCharacter), "scene_tokenizer", "peekByte", GAME_MEMBER(peekByte)},
    {EXE_ROW(fn::text::nextCharacter), "scene_tokenizer", "takeByte", GAME_MEMBER(takeByte)},
    {EXE_ROW(fn::text::peekWord), "scene_tokenizer", "peekToken", GAME_MEMBER(peekToken)},
    {EXE_ROW(fn::text::takeWord), "scene_tokenizer", "consumeToken", GAME_MEMBER(consumeToken)},
};
extern "C" const x32::Fn k3a_008D8900 = GAME_MEMBER(peekByte); extern "C" void k3_008D8900(x32::Cpu& c) { k3a_008D8900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8A50 = GAME_MEMBER(takeByte); extern "C" void k3_008D8A50(x32::Cpu& c) { k3a_008D8A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8A70 = GAME_MEMBER(peekToken); extern "C" void k3_008D8A70(x32::Cpu& c) { k3a_008D8A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D8960 = GAME_MEMBER(consumeToken); extern "C" void k3_008D8960(x32::Cpu& c) { k3a_008D8960(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace scene_tokenizer
