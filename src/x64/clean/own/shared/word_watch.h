// word_watch.h - test builds only (tools/build/player.py --word-watch): finds every place in the program that still reads or writes a word that moved into a 64-bit owner.
// In that build the compiler (cl /fsanitize=kernel-address) puts a call in front of every load and store: our own code, the generated code and the translated code alike.
// src/x64/watch/word_watch.cpp answers these calls. Owners<T>::make marks the moved words of the new object's shell, drop takes the marks away; a touch of a marked word is
// written to word_watch.log once per place in the code, and the game plays on. A reader is worse when the owner holds another value than the old place: that is told, too. Reading the log: tools/native64/word_watch.py.
// In every other build this file is empty: nothing is marked, nothing is asked, no switch exists.
#pragma once
#include <cstdint>
#include <mutex>
#include <vector>

namespace game::watch {
struct Words { std::uint32_t offset, bytes; };
struct Layout {                                                      // the words of one shell type that live in the owner
    const char* type;
    std::vector<Words> words;
    int (*differs)(std::uint32_t shell, std::uint32_t offset, std::uint32_t bytes);   // is the old place behind the owner? 1 yes, 0 no, -1 not to be told
    int (*owned)(std::uint32_t shell, std::uint32_t offset, std::uint32_t bytes, unsigned char* out) = nullptr;   // the owner's bytes there (at most 16): 1, or -1 no owner
};
#if defined(BSP_WORD_WATCH)
using Mutex = std::recursive_mutex;                                  // the comparison may come while this thread holds the owners
void mark(std::uint32_t shell, const Layout& layout);
void unmark(std::uint32_t shell, const Layout& layout);
struct Pause { Pause(); ~Pause(); Pause(const Pause&) = delete; };
struct Lend { Lend(std::uint32_t shell, std::uint32_t bytes); ~Lend(); Lend(const Lend&) = delete; };   // a meeting: the exe gets this one shell, current by design; every other shell is still watched    // this thread may touch moved words: the import of a shell into its owner, and the way back
#else
using Mutex = std::mutex;
struct Pause {};
struct Lend { Lend(std::uint32_t, std::uint32_t) {} };
#endif
}  // namespace game::watch
