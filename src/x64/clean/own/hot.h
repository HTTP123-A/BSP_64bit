// hot.h - base of the x64 replacements for the hot spots of a battle (hot_*.cpp): the game's objects as structs whose pointers are 32 bits wide.
#pragma once
#include <cstdio>
#include <cstdlib>
#include "../clean.h"
#include <bit>
#include <cmath>
#include <algorithm>
#include <cstddef>
#include <emmintrin.h>
#define AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)

namespace hot {
using x32::Cpu;
using x32::u8; using x32::u16; using x32::u32; using x32::s32;

// a pointer inside a game object
template <class T> struct Ref {
    u32 address;
    T* get() const { return reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
    T* operator->() const { return get(); }
    template <class I> T& operator[](I i) const { return get()[i]; }
    explicit operator bool() const { return address != 0; }
};
static_assert(sizeof(Ref<int>) == 4);

struct Vec3 { float x, y, z; };
template <class T> T& global(u32 address) { return *x32::gp<T>(address); }
#if defined(BSP_CHECK_ADDRESSES)                                            // debug only (judge, test builds): a pointer above 4 GB handed to the game stops at once
[[noreturn]] inline void addressAbove4GB(const void* object) {
    std::fprintf(stderr, "addressOf: %p lies above 4 GB; the game would get a cut pointer\n", object);
    std::fflush(stderr);
    std::abort();
}
inline u32 addressOf(const void* object) {
    const uintptr_t at = reinterpret_cast<uintptr_t>(object);
    if (at >> 32) [[unlikely]] addressAbove4GB(object);
    return static_cast<u32>(at);
}
#else
inline u32 addressOf(const void* object) { return static_cast<u32>(reinterpret_cast<uintptr_t>(object)); }   // game memory and the stack lie below 4 GB
#endif

// ---- arguments and results of the replaced functions
template <class T = void> T* self(const Cpu& c) { return x32::gp<T>(c.ecx); }
template <class T> T& argument(const Cpu& c, int i) { return *x32::gp<T>(c.esp + 4 + 4 * i); }
template <class T> T* pointer(const Cpu& c, int i) { return x32::gp<T>(argument<u32>(c, i)); }
inline void leave(Cpu& c, int arguments) { c.esp += 4 + 4 * arguments; }
inline void leave(Cpu& c, int arguments, u32 result) { c.eax = result; leave(c, arguments); }
inline void leaveFloat(Cpu& c, int arguments, double result) {
    c.top = (c.top - 1) & 7;
    c.st[c.top] = result;
    leave(c, arguments);
}

// ---- calls of the game's functions, thiscall or stdcall
template <class Run> void enter(Cpu& c, std::initializer_list<u32> words, u32 self, Run&& run) {
    const u32 stack = c.esp;
    c.esp -= 4 + 4 * static_cast<u32>(words.size());
    x32::m32(c.esp) = 0xC0DE;
    u32 at = c.esp;
    for (u32 word : words) x32::m32(at += 4) = word;
    c.ecx = self;
    run();
    c.esp = stack;
}
inline void enter(Cpu& c, u32 function, std::initializer_list<u32> words, u32 self) {
    enter(c, words, self, [&] { x32::call(c, function); });
}
// the game's own version of a function replaced here, for the rare case
inline void callReplaced(Cpu& c, u32 function, std::initializer_list<u32> words, u32 self) {
    enter(c, words, self, [&] { x32::core_fn(function)(c); });
}
inline u32 callGame(Cpu& c, u32 function, std::initializer_list<u32> words, u32 self = 0) {
    enter(c, function, words, self);
    return c.eax;
}
inline float callFloat(Cpu& c, u32 function, std::initializer_list<u32> words, u32 self = 0) {
    enter(c, function, words, self);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return static_cast<float>(result);
}
// function number slot of the object's table
inline u32 virtualFunction(const void* object, int slot) { return x32::m32(*static_cast<const u32*>(object) + 4 * slot); }
inline u32 callVirtual(Cpu& c, const void* object, int slot, std::initializer_list<u32> words = {}) {
    return callGame(c, virtualFunction(object, slot), words, addressOf(object));
}
inline u32 bitsOf(float f) { return std::bit_cast<u32>(f); }
// eax after the exe's lahf following an fucompi a, b: the compare's flags in ah (the lifter: SF 0, ZF 40h, PF 4, bit 1 set, CF 1)
enum CompareFlags : u32 { kFlagCarry = 0x1, kFlagAlwaysSet = 0x2, kFlagParity = 0x4, kFlagZero = 0x40 };
inline u32 withCompareFlags(u32 eax, double a, double b) {
    u32 flags = kFlagAlwaysSet;
    if (a != a || b != b) flags |= kFlagZero | kFlagParity | kFlagCarry;
    else if (a == b) flags |= kFlagZero;
    else if (a < b) flags |= kFlagCarry;
    return (eax & ~0xFF00u) | (flags << 8);
}

// ---- vectors. The fourth lane is loaded as 0 and never stored
inline __m128 load3(const void* p) {
    return _mm_movelh_ps(_mm_castsi128_ps(_mm_loadl_epi64(static_cast<const __m128i*>(p))), _mm_load_ss(static_cast<const float*>(p) + 2));
}
inline void store3(void* p, __m128 v) {
    _mm_storel_epi64(static_cast<__m128i*>(p), _mm_castps_si128(v));
    _mm_store_ss(static_cast<float*>(p) + 2, _mm_movehl_ps(v, v));
}
inline __m128 splat(float f) { return _mm_set1_ps(f); }
inline float first(__m128 v) { return _mm_cvtss_f32(v); }
inline __m128 magnitude(__m128 v) { return _mm_andnot_ps(_mm_set1_ps(-0.0f), v); }
inline float dot3(__m128 a, __m128 b) {
    const __m128 p = _mm_mul_ps(a, b);
    return first(_mm_add_ss(_mm_add_ss(p, _mm_shuffle_ps(p, p, 1)), _mm_movehl_ps(p, p)));
}
inline __m128 cross(__m128 a, __m128 b) {
    const __m128 t = _mm_sub_ps(_mm_mul_ps(a, _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1))), _mm_mul_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)), b));
    return _mm_shuffle_ps(t, t, _MM_SHUFFLE(3, 0, 2, 1));
}
constexpr float kShortest = 1e-10f;                                       // squared: below it a vector has no direction
inline __m128 unitOrShorter(__m128 v) {                                   // a vector without length stays 0
    const float square = dot3(v, v);
    return _mm_div_ps(v, splat(square > kShortest ? std::sqrt(square) : 1e-5f));
}
}  // namespace hot
