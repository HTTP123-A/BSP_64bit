// call_check.h - argcheck=1 in replace.ini: every call of our C++ into the game is held against the argument bytes of the exe's function (tests/argcount/argcheck.h, set in replace.cpp). Off: one look at a null pointer.
#pragma once
#include <initializer_list>
namespace x32 { inline void (*call_check)(unsigned target, unsigned ecx, int words) = nullptr; }
namespace x32 {
// looked at by hand: one word more than the function takes does no harm there. The exe has the first argument of the NEXT call on the stack already (and our text hands it to that call, too), or the function is cdecl
inline bool spare_word_is_known(unsigned target, int words) {
    if (words != 1) return false;
    for (const unsigned known : {0x42E950u, 0x815850u, 0x852300u, 0x9A1A20u, 0xBF681Bu /* operator new */, 0xBF65ACu /* delete */}) if ((target & 0x0FFFFFFF) == known) return true;
    return false;
}
}
