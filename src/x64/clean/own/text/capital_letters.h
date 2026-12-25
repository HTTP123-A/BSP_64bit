// capital_letters.h - the capital of a letter that neither the language's own table nor the runtime's towupper knows. The runtime of the game only
// changes a..z, and the tables of the languages are those of the sold game, so "^" texts came out as "HOàN THàNH" (result page) while the fonts
// with capitals only (Viper19) had a rule of their own. This is the one rule for both: Latin-1, Latin Extended-A, o and u with horn, and Latin
// Extended Additional, that is every Vietnamese letter. Letters without a capital stay (sharp s, y with diaeresis, dotless i, 0x138, 0x149).
// tools/loc/layout.py upper_latin is the same rule for the offline pictures and the fonts; tests/capital_letters holds the two together.
// Plain C++: the test compiles it alone.
#pragma once
#include <cstdint>

namespace text {
constexpr std::uint16_t latinCapital(std::uint16_t c) {
    constexpr int kCapitalBefore = 32;                                                                                    // letters between a Latin-1 letter and its capital
    if (c >= u'\u00E0' && c <= u'\u00FE' && c != u'\u00F7') return static_cast<std::uint16_t>(c - kCapitalBefore);                         // Latin-1 without the division sign
    if ((c >= u'\u0100' && c <= u'\u012F') || (c >= u'\u0132' && c <= u'\u0137') || (c >= u'\u014A' && c <= u'\u0177') || (c >= u'\u1EA0' && c <= u'\u1EFF'))
        return static_cast<std::uint16_t>(c & ~1u);                                                                      // pairs: the capital is even
    if (((c >= u'\u0139' && c <= u'\u0148') || (c >= u'\u0179' && c <= u'\u017E')) && (c & 1) == 0) return static_cast<std::uint16_t>(c - 1);   // the capital is odd
    if (c == u'\u01A1' || c == u'\u01B0') return static_cast<std::uint16_t>(c - 1);                                            // o, u with horn
    return c;
}
}  // namespace text
