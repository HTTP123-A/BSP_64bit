// common.h - strings, shared calls
#pragma once
#include "../gui_common.h"

namespace gui::library_hints {

// ---------------------------------------------------------------- strings

// inlined copy constructor: `to` is raw memory
inline NativeString* constructCopy(NativeString* to, const NativeString* from) {
    to->length = 0;
    to->text = nullptr;
    if (to != from) assignString(to, from);
    return to;
}

struct CopiedString : TempString {
    explicit CopiedString(const NativeString* from) { assignString(this, from); }
};

// temporary made by the game's constructor function instead of inlined code
struct ConstructedString : NativeString {
    explicit ConstructedString(const char* from) { game::nativeStringAssign<void*>(this, from); }
    ~ConstructedString() { releaseString(*this); }
    ConstructedString(const ConstructedString&) = delete;
    ConstructedString& operator=(const ConstructedString&) = delete;
};

// result of a + b, given back at the end of the block
struct JoinedString : NativeString {
    const NativeString* result;   // what the game function returned (this string)
    JoinedString(const NativeString* a, const NativeString* b) { result = game::nativeStringConcat<const NativeString*>(a, static_cast<NativeString*>(this), b); }
    ~JoinedString() { releaseString(*this); }
    JoinedString(const JoinedString&) = delete;
    JoinedString& operator=(const JoinedString&) = delete;
};

inline bool equalIgnoringCase(const NativeString& a, const NativeString& b) {
    const uint32_t length = b.length;
    if (a.length != length) return false;
    return length == 0 || compareIgnoringCase(a.text, b.text) == 0;
}

// ---------------------------------------------------------------- shared calls and globals
inline void release(void* memory) { game::freeObject(memory); }

inline int32_t effectiveGameMode() { return game::gameGetEffectiveGameMode<int32_t>(theGame()); }
constexpr int32_t GAME_MODE_WITHOUT_HINTS = 9;   // meaning not proven

}  // namespace gui::library_hints
