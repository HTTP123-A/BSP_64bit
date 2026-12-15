// anim_types.h - what every part of this module shares: model nodes, meshes, strings, reference counts.
// "unknown" = not looked at. Pointers inside structs are Ptr32 (gui_abi.h): four bytes in every build.
#pragma once
#include "game_calls.h"

namespace anim {

using namespace gui;   // Ptr32, ptr, thiscall, cdecl_, stdcall_, vcall, icall, global, field, squareRoot

// ------------------------------------------------------------------------------------------------ system calls through the import table of the game
inline uint32_t importedFunction(uint32_t slot) { return global<const uint32_t>(slot); }
template <class A> inline int32_t callImported(uint32_t slot, A* a) { return icall<int32_t>(importedFunction(slot), nullptr, a); }
inline void interlockedIncrement(int32_t* counter) { callImported(game::kImportInterlockedIncrement, counter); }
inline int32_t interlockedDecrement(int32_t* counter) { return callImported(game::kImportInterlockedDecrement, counter); }

// a CRITICAL_SECTION with the depth the game counts beside it
struct CountedSection {
    uint8_t criticalSection[0x18];
    int32_t depth;
    void enter() { callImported(game::kImportEnterCriticalSection, this); ++depth; }
    void leave() { --depth; callImported(game::kImportLeaveCriticalSection, this); }
};
static_assert(sizeof(CountedSection) == 0x1C);

// ------------------------------------------------------------------------------------------------ reference counted objects
struct RefCounted {
    uint32_t vtable;
    int32_t references;
};
inline void addReference(void* object) { interlockedIncrement(&static_cast<RefCounted*>(object)->references); }
// drops one reference; the last one destroys the object (slot 0)
inline void release(void* object) {
    if (interlockedDecrement(&static_cast<RefCounted*>(object)->references) == 0) vcall<uint32_t, 0>(object);
}
// the same, giving back what the game has in eax afterwards: the count left, or the answer of the destructor
inline uint32_t releaseAnswer(void* object) {
    const int32_t left = interlockedDecrement(&static_cast<RefCounted*>(object)->references);
    return left != 0 ? static_cast<uint32_t>(left) : vcall<uint32_t, 0>(object);
}

// ------------------------------------------------------------------------------------------------ memory and strings
inline void* operatorNew(uint32_t size) { return game::allocateArray(size); }
inline void* operatorNewItem(uint32_t size) { return game::allocate(size); }   // a second operator new of the game
inline void freeArray(void* block) { game::freeArray(block); }
inline void freeBlock(void* block) { game::freeObject(block); }

inline void* stringPool() { return game::sizedStoragePoolGetSingleton(); }
inline void freeString(const NativeString& s) {   // length and text are read before the pool is asked for
    if (char* const text = s.text) {
        const uint32_t size = s.length + 1;
        game::sizedStoragePoolReturnBlock(stringPool(), text, size, 1);
    }
}
inline void assignString(NativeString* to, const char* text) { game::nativeStringAssign(to, text); }   // the old text is not freed
inline void resizeString(NativeString* s, uint32_t length, uint32_t keep) { game::nativeStringResize(s, length, keep); }
inline void copyMemory(void* to, const void* from, uint32_t size) { std::memcpy(to, from, size); }

// growing array as the game's own code has it: data, size, capacity
template <class T> struct Array {
    Ptr32<T> data;
    int32_t size, capacity;
};
static_assert(sizeof(Array<int>) == 12);

// std::vector of the game's library: first word = proxy
template <class T> struct Vector {
    uint32_t unknown00;
    Ptr32<T> first, last, capacityEnd;
};
static_assert(sizeof(Vector<int>) == 16);

struct Vec4 { float x, y, z, w; };
struct Colour4 { float r, g, b, a; };
struct Sphere { Vec3 centre; float radius; };
static_assert(sizeof(Sphere) == 16);

// ------------------------------------------------------------------------------------------------ numbers
// the remainder of a / b with the sign of a, exact as the library's fmod
inline double remainder(double a, double b) {
    double left = a < 0 ? -a : a;
    const double step = b < 0 ? -b : b;
    if (!(step > 0) || !(left - left == 0)) return (a * b) / (a * b);   // not a number: division by zero, infinity
    if (left < step) return a;
    while (left >= step) {
        double part = step;
        while (part + part <= left) part += part;
        left -= part;
    }
    return a < 0 ? -left : left;
}
inline float absolute(float v) {
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    bits &= 0x7FFFFFFF;
    std::memcpy(&v, &bits, 4);
    return v;
}

// the game itself, as far as this module uses it
struct Game {
    uint8_t unknown0000[0x21D0];
    Ptr32<void> announcements;       // effects and sounds at a place
    uint8_t unknown21D4[0x1C];
    float stepTime;                  // seconds of this step
};
static_assert(offsetof(Game, announcements) == 0x21D0 && offsetof(Game, stepTime) == 0x21F0);
inline const Ptr32<Game>& theGame() { return global<const Ptr32<Game>>(game::kGame); }

// seconds since the mission began: the clock animations run by
inline float gameClock() { return global<const float>(game::kGameClock); }

}  // namespace anim
