// text_scanner.h - reads configuration files line by line and cuts them into tokens
#pragma once
#include "../gui_common.h"
#include "frame_box.h"
#include "font.h"

namespace gui::frame_font_scanner {

// ---- text of a file, read line by line
struct TextBuffer {
    uint32_t unknown00;
    int32_t position, size;          // +04, +08
    uint8_t unknown0C[8];
    Ptr32<const char> text;          // +14
};
static_assert(offsetof(TextBuffer, position) == 4 && offsetof(TextBuffer, text) == 0x14);

// the next line without leading white space and without control characters;
// char is signed, so characters from 80h on are dropped too. false = end of the text
inline bool __fastcall readNormalizedLine(TextBuffer* self, int /*edx*/, PooledText* line) {
    const char* const text = self->text;
    if (text == nullptr) return false;
    int32_t from = self->position;
    if (from >= self->size) return false;
    while (text[self->position] != '\n') {
        ++self->position;
        if (self->position >= self->size) break;
    }
    const int32_t lineEnd = self->position;
    while (from < lineEnd && text[from] <= ' ') ++from;
    char* const buffer = ptr<char>(game::kLineBuffer);
    uint32_t length = 0;
    for (uint32_t i = static_cast<uint32_t>(from); i < static_cast<uint32_t>(self->position); ++i) {
        const char c = static_cast<const char*>(self->text)[i];
        if (c >= ' ') buffer[length++] = c;
    }
    buffer[length] = 0;
    ++self->position;
    PooledText made;
    const PooledText* const source = game::nativePooledTextConstruct(&made, buffer);
    game::nativePooledTextAssign(line, source);
    releaseText(made.text);
    return true;
}

inline uint32_t __fastcall getNotificationContext(const SceneNode* self) { return self->notificationContext; }

// ---- text scanner: cuts a file of the game into tokens
struct ReferenceCounted { uint32_t vtable; int32_t references; };
struct TextScanner {
    uint8_t peekedIsQuoted;          // +000: the peeked token stood in quotation marks
    char peekedToken[0x400];         // +001
    char token[0x400];               // +401: the last token taken
    uint8_t tokenPeeked;             // +801: peekedToken holds the next token
    uint8_t unknown802[0x12];        // +802: read-ahead bytes and end flags of the scanner
    Ptr32<char> delimiters;          // +814: characters that are tokens of their own
    int32_t line;                    // +818: line feeds read
    NativeString fileName;           // +81C
    Ptr32<ReferenceCounted> file;    // +824
};
static_assert(offsetof(TextScanner, token) == 0x401 && offsetof(TextScanner, tokenPeeked) == 0x801 && offsetof(TextScanner, delimiters) == 0x814);
static_assert(offsetof(TextScanner, fileName) == 0x81C && offsetof(TextScanner, file) == 0x824 && sizeof(TextScanner) == 0x828);
inline char* defaultDelimiters() { return global<Ptr32<char>>(game::kDefaultDelimiters); }

// gives up the file; the last owner destroys it
inline void releaseFile(TextScanner* scanner) {
    ReferenceCounted* const file = scanner->file;
    if (file == nullptr) return;
    if (atomicDecrement(&file->references) == 0) vcall<void, 0>(file);
    scanner->file = nullptr;
}

// takes the next token if it is the keyword (any case); otherwise skips white space
// and answers false
inline bool __fastcall expectKeyword(TextScanner* self, int /*edx*/, const char* keyword) {
    const char* const next = game::textScannerPeekToken(self);
    if (compareIgnoringCase(next, keyword) != 0) {
        game::textScannerSkipWhitespace(self);
        return false;
    }
    copyText(self->token, self->peekedToken);
    self->tokenPeeked = 0;
    return true;
}

inline void __fastcall destructScanner(TextScanner* self) {
    char* const delimiters = self->delimiters;
    if (delimiters != defaultDelimiters() && delimiters != nullptr) {
        releaseObject(delimiters);
        self->delimiters = nullptr;
    }
    releaseFile(self);
    releaseString(self->fileName);
}

// the name comes by value (its length and text) and is released here;
// extraDelimiters (may be nullptr) are added to the default ones
inline TextScanner* __fastcall constructForFile(TextScanner* self, int /*edx*/, uint32_t nameLength, char* nameText, const char* extraDelimiters) {
    std::memset(self, 0, sizeof(TextScanner));
    resizeString(&self->fileName, nameLength, true);
    if (nameLength != 0) std::memcpy(self->fileName.text, nameText, self->fileName.length);

    void* const fileSystem = global<Ptr32<void>>(game::kFileSystem);
    auto* const file = vcall<ReferenceCounted*, 4>(fileSystem, &self->fileName, 0x32);     // opens the file
    releaseFile(self);
    self->file = file;

    if (extraDelimiters == nullptr) {
        self->delimiters = defaultDelimiters();
    } else {
        const uint32_t defaultLength = textLength(defaultDelimiters());
        char* const all = static_cast<char*>(allocate(defaultLength + textLength(extraDelimiters) + 2));
        self->delimiters = all;
        copyText(all, defaultDelimiters());
        copyText(all + textLength(all), extraDelimiters);
    }
    if (nameText != nullptr) game::sizedStoragePoolReturnBlock(stringPool(), nameText, nameLength + 1, 1);
    return self;
}

}  // namespace gui::frame_font_scanner
