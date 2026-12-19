// utf8_widen.h - how a byte string becomes the 16-bit characters the game draws.
// The game reads text one byte per character; the community mods write UTF-8 (curly quotes, dashes, "..."). So a valid UTF-8 multi-byte
// sequence is decoded to its character; a decoded character the font cannot draw (above FF) is folded to a drawable one (putDrawable); every other byte (plain ASCII, a lone Latin-1 byte such as E9, the font's icon codes 80..9F, a broken or
// cut-off sequence) stays one character with the value of the byte, as the exe always did. No game types here: the unit test compiles it alone.
#pragma once
#include <cstddef>
#include <cstdint>

namespace text {

// Byte values of UTF-8 (decimal; the hex of the standard is in the comments).
constexpr uint8_t kContinuationLowest = 128, kContinuationHighest = 191;      // 80..BF
constexpr uint8_t kTwoByteLeadLowest = 194, kTwoByteLeadHighest = 223;        // C2..DF (C0 and C1 would be overlong)
constexpr uint8_t kThreeByteLeadLowest = 224, kThreeByteLeadHighest = 239;    // E0..EF
constexpr uint8_t kFourByteLeadLowest = 240, kFourByteLeadHighest = 244;      // F0..F4
constexpr uint8_t kThreeByteLeadOverlong = 224, kThreeByteSecondLowest = 160; // E0 needs a second byte from A0
constexpr uint8_t kThreeByteLeadSurrogate = 237, kThreeByteSecondHighest = 159;   // ED needs a second byte up to 9F (D800..DFFF are no characters)
constexpr uint8_t kFourByteLeadOverlong = 240, kFourByteSecondLowest = 144;   // F0 needs a second byte from 90
constexpr uint8_t kFourByteLeadLast = 244, kFourByteSecondHighest = 143;      // F4 needs a second byte up to 8F (nothing above 10FFFF)
constexpr uint32_t kSixBits = 63;                                             // 3F: payload of a continuation byte
constexpr uint32_t kFiveBits = 31, kFourBits = 15, kThreeBits = 7;            // payload of a lead byte of 2, 3, 4 bytes (1F, 0F, 07)

// Bytes of the valid UTF-8 multi-byte sequence that begins at `at` (2..4), or 0 when the bytes there are not one: a lone lead or continuation
// byte, a cut-off sequence (the terminator is no continuation byte), an overlong form, a surrogate, or a value above 10FFFF.
inline int utf8SequenceLength(const uint8_t* at) {
    const uint8_t lead = at[0];
    auto continuation = [&](int i, uint8_t lowest = kContinuationLowest, uint8_t highest = kContinuationHighest) { return at[i] >= lowest && at[i] <= highest; };
    if (lead >= kTwoByteLeadLowest && lead <= kTwoByteLeadHighest) return continuation(1) ? 2 : 0;
    if (lead >= kThreeByteLeadLowest && lead <= kThreeByteLeadHighest) {
        const uint8_t lowest = lead == kThreeByteLeadOverlong ? kThreeByteSecondLowest : kContinuationLowest;
        const uint8_t highest = lead == kThreeByteLeadSurrogate ? kThreeByteSecondHighest : kContinuationHighest;
        return continuation(1, lowest, highest) && continuation(2) ? 3 : 0;
    }
    if (lead >= kFourByteLeadLowest && lead <= kFourByteLeadHighest) {
        const uint8_t lowest = lead == kFourByteLeadOverlong ? kFourByteSecondLowest : kContinuationLowest;
        const uint8_t highest = lead == kFourByteLeadLast ? kFourByteSecondHighest : kContinuationHighest;
        return continuation(1, lowest, highest) && continuation(2) && continuation(3) ? 4 : 0;
    }
    return 0;
}

// The game font draws U+0000..U+00FF only (Latin-1; 80..9F are its icons). A decoded character above that is folded to the nearest drawable one,
// so a curly quote shows as an apostrophe and not as an icon (Lenovo 18/12: U+2019 drew a castle icon). Returns how many characters were put (1..3).
constexpr uint32_t kLastDrawable = 255;                                        // FF
constexpr char kFoldFallback = '?';
template <typename Put>
inline void putDrawable(uint32_t c, Put&& put) {
    if (c <= kLastDrawable && c != 160) { put(c); return; }                    // Latin-1 stays (a lone icon code 80..9F too); A0 no-break space -> space below
    switch (c) {
        case 160: put(' '); return;
        case 8216: case 8217: case 8218: case 8242: put('\''); return; // 2018 2019 201A 2032
        case 8220: case 8221: case 8222: case 8243: put('"'); return; // 201C 201D 201E 2033
        case 8211: case 8212: case 8722: put('-'); return; // 2013 2014 2212
        case 8230: put('.'); put('.'); put('.'); return; // 2026
        default: put(kFoldFallback); return;
    }
}

// Turns the zero-terminated bytes `from` into 16-bit characters. Writes them and the terminator to `to` unless `to` is null.
// Returns how many characters there are before the terminator. Every character written is <= FF (see putDrawable).
// A lone byte (not a valid sequence) is one character with its byte value, as the exe always did (A0 as a lone byte too: only decoded text is folded).
inline size_t widenText(const uint8_t* from, uint16_t* to) {
    size_t count = 0;
    auto put = [&](uint32_t character) { if (to) to[count] = static_cast<uint16_t>(character); ++count; };
    while (*from) {
        const int length = utf8SequenceLength(from);
        if (length == 0) { put(*from++); continue; }
        uint32_t character = from[0] & (length == 2 ? kFiveBits : length == 3 ? kFourBits : kThreeBits);
        for (int i = 1; i < length; ++i) character = character << 6 | (from[i] & kSixBits);
        from += length;
        putDrawable(character, put);
    }
    if (to) to[count] = 0;
    return count;
}

}  // namespace text
