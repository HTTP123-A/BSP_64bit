// font.h - animations of widgets, the glyphs of a font, pooled texts
#pragma once
#include "../gui_common.h"
#include "frame_box.h"

namespace gui::frame_font_scanner {

// ---- timed entries (animations) of widgets

// 0 and 1 = alpha entry (the game makes the same class for both), 2 = section entry,
// others nullptr
inline TimedEntry* __fastcall createTimedEntry(int32_t kind, uint32_t parameter) {
    if (kind < 0 || kind > 2) return nullptr;
    auto* const entry = static_cast<TimedEntry*>(allocateObject(sizeof(TimedEntry)));
    if (entry == nullptr) return nullptr;
    if (kind != 2) return game::guiAlphaTimedEntryConstruct<TimedEntry*>(entry, parameter);
    entry->vtable = game::kGuiTimedEntryVtable;
    entry->value04 = 0.0f;
    entry->parameter = parameter;
    entry->value0C = 0.0f;
    entry->value10 = 0.0f;
    return entry;
}

// ---- font
struct GlyphIterator { uint32_t map, node; };
struct GlyphEntry { uint32_t character; Ptr32<Glyph> glyph; };

// the glyph of a character
inline Glyph* __fastcall selectGlyph(Font* self, int /*edx*/, uint16_t character) {
    if (character == ' ' || character == '\n') return &self->space;
    if (character == '\r') return &self->carriageReturn;
    GlyphIterator found;
    game::treeLboundU16(self, &found, &character);                             // map::find
    if (found.map != addressOf(self)) invalidParameter();                            // the library's check
    if (found.node == self->glyphMapHead) return &self->missing;
    return game::glyphIteratorValue(&found)->glyph;                           // iterator::operator->
}

// ---- pooled text: one pointer to a text of the game's string memory, nullptr = empty
struct PooledText { Ptr32<char> text; };
static_assert(sizeof(PooledText) == 4);

inline uint32_t textLength(const char* text) { return static_cast<uint32_t>(std::strlen(text)); }
inline char* allocateText(uint32_t bytes) { return game::sizedStoragePoolAllocateBlock(stringPool(), bytes, 1); }
inline void releaseText(char* text) {
    if (text == nullptr) return;
    const uint32_t bytes = textLength(text) + 1;
    game::sizedStoragePoolReturnBlock(stringPool(), text, bytes, 1);
}

inline bool __fastcall equalsIgnoringCase(const PooledText* self, int /*edx*/, const char* other) {
    return compareIgnoringCase(self->text, other) == 0;
}

inline void __fastcall clearText(PooledText* self) {
    releaseText(self->text);
    self->text = nullptr;
}

inline PooledText* __fastcall copyConstructText(PooledText* self, int /*edx*/, const PooledText* other) {
    if (other->text == nullptr) {
        self->text = nullptr;
        return self;
    }
    char* const memory = allocateText(textLength(other->text) + 1);
    self->text = memory;
    copyText(memory, other->text);
    return self;
}

// 7-bit characters with a picture, and the space (char is signed: everything from 80h on is out)
inline bool isPrintable(char c) { return c >= ' ' && c < 0x7F; }

// takes over the printable beginning of a text (tabs too); gives its length, 0 = unchanged
inline uint32_t __fastcall assignSuffix(PooledText* self, int /*edx*/, const char* from) {
    if (from == nullptr) return 0;
    uint32_t length = 0;
    while (from[length] == '\t' || isPrintable(from[length])) ++length;
    if (length == 0) return 0;
    if (self->text != nullptr) game::nativePooledTextReleaseBytes(static_cast<char*>(self->text));
    char* const memory = allocateText(length + 1);
    self->text = memory;
    game::strncpy(memory, from, length);
    static_cast<char*>(self->text)[length] = 0;
    return length;
}

// the text from word 'wordIndex' on (words are separated by spaces), empty when there are fewer
inline PooledText* __fastcall getSuffix(const PooledText* self, int /*edx*/, PooledText* out, int32_t wordIndex) {
    PooledText suffix{nullptr};
    const char* const text = self->text;
    if (text != nullptr) {
        const int32_t length = static_cast<int32_t>(textLength(text));
        int32_t position = 0;
        int32_t word = length > 0 && isPrintable(text[0]) ? 0 : -1;
        while (position < length && isPrintable(text[position])) {
            if (word == wordIndex) {
                game::nativePooledTextAssignSuffix(&suffix, text + position);
                game::nativePooledTextCopyConstruct(out, &suffix);                              // copyConstructText
                game::nativePooledTextClear(&suffix);                                   // clearText
                return out;
            }
            if (text[position] == ' ') {
                ++word;
                while (position < length && text[position] == ' ') ++position;
            } else {
                ++position;
            }
        }
    }
    game::nativePooledTextCopyConstruct(out, &suffix);
    return out;
}

}  // namespace gui::frame_font_scanner
