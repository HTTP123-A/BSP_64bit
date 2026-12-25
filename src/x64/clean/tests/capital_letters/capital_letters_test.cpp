// capital_letters_test.cpp - prints "small capital" (hex) for every 16-bit letter that own/text/capital_letters.h changes; run.py judges the list.
#include "../../own/text/capital_letters.h"
#include <cstdio>

int main() {
    for (unsigned c = 0; c < 0x10000; ++c)
        if (const unsigned k = text::latinCapital(static_cast<std::uint16_t>(c)); k != c) std::printf("%04X %04X\n", c, k);
}
