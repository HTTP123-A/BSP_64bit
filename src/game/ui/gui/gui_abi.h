// gui_abi.h - how the readable menu / HUD code (modules/gui) reaches the game's objects and functions, the same source for x86 and x64
//
// The objects are the game's: 32-bit layout, 32-bit addresses. Ptr32<T> is such an address inside a struct, so every struct keeps its size and
// offsets in both builds (static_assert them). In x86 it is just the pointer; in x64 the game's memory is seen at the same addresses (below 4 GB).
//
// Calls of game functions that are not rewritten yet:
//   thiscall<R, 0xAA6750>(self, args...)   cdecl<R, 0xBF7FBF>(args...)   stdcall<R, VA>(args...)
//   fastcall<R, VA>(self, second, args...) second = the edx argument of a two-register function
//   vcall<R, 0x34>(self, args...)          virtual function at BYTE offset 34h of self's vtable; icall<R>(address, self, args...) = thiscall by address
// x86: a direct call at the game's address, a hook there still works. x64: gui_game_call, given by the host program (BSP.exe) or by the test.
// Argument types are what the game pushes: pass int32_t / uint32_t / float / double / bool / pointers. R: void, bool (al), integers, pointers, float or double (st0).
// A pointer to a local may be passed in x86; in x64 the host must run this code on a stack below 4 GB (the test does).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <emmintrin.h>

namespace gui {

#if defined(_M_IX86)
template <class T> using Ptr32 = T*;
template <class T> inline T* ptr(uint32_t address) { return reinterpret_cast<T*>(address); }
inline uint32_t addressOf(const void* p) { return reinterpret_cast<uint32_t>(p); }
#else
template <class T> inline T* ptr(uint32_t address) { return reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
inline uint32_t addressOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
template <class T> struct Ptr32 {
    uint32_t address;
    Ptr32() = default;
    Ptr32(T* p) : address(addressOf(p)) {}
    operator T*() const { return ptr<T>(address); }
    T* operator->() const { return ptr<T>(address); }
    Ptr32& operator++() { address += static_cast<uint32_t>(sizeof(T)); return *this; }
};
static_assert(sizeof(Ptr32<int>) == 4);
// target, ecx, edx, stack arguments (32-bit words), their number, what comes back: 0 = eax (low half), 1 = float bits of st0, 2 = double bits of st0
uint64_t gui_game_call(uint32_t target, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t count, uint32_t result);
#endif

// one 32-bit register: a number or an address
struct Word {
    uint32_t value;
    Word(uint32_t v) : value(v) {}
    Word(int32_t v) : value(static_cast<uint32_t>(v)) {}
    Word(const void* p) : value(addressOf(p)) {}
#if !defined(_M_IX86)
    template <class T> Word(Ptr32<T> p) : value(p.address) {}
#endif
};

// a global variable of the game / a field by offset (only where no struct is worth it)
template <class T> inline T& global(uint32_t address) { return *ptr<T>(address); }
template <class T> inline T& field(void* object, uint32_t offset) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(object) + offset); }
template <class T> inline const T& field(const void* object, uint32_t offset) { return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(object) + offset); }

#if defined(_M_IX86)
namespace detail {
// nullptr and Ptr32 arrive as their pointer type; everything else as it is
template <class A> using Pushed = std::decay_t<A>;
}
template <class R, class... A> inline R icall(uint32_t target, const void* self, A... a) { return x32::fn_cast<x32::GuestFn<x32::CC_THISCALL, R(const void*, A...)>>(target)(self, a...); }
template <class R, uint32_t VA, class... A> inline R thiscall(const void* self, A... a) { return x32::fn_cast<x32::GuestFn<x32::CC_THISCALL, R(const void*, A...)>>(VA)(self, a...); }
template <class R, uint32_t VA, class... A> inline R fastcall(const void* self, Word second, A... a) { return x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, R(const void*, uint32_t, A...)>>(VA)(self, second.value, a...); }
template <class R, uint32_t VA, class... A> inline R cdecl_(A... a) { return x32::fn_cast<x32::GuestFn<x32::CC_CDECL, R(A...)>>(VA)(a...); }
template <class R, uint32_t VA, class... A> inline R stdcall_(A... a) { return x32::fn_cast<x32::GuestFn<x32::CC_STDCALL, R(A...)>>(VA)(a...); }
#else
namespace detail {
struct Words {
    uint32_t w[40];
    uint32_t n = 0;
    template <class A> void push(const A& a) {
        if constexpr (std::is_same_v<A, float>) { std::memcpy(&w[n++], &a, 4); }
        else if constexpr (std::is_same_v<A, double>) { std::memcpy(&w[n], &a, 8); n += 2; }
        else if constexpr (std::is_null_pointer_v<A>) w[n++] = 0;
        else if constexpr (std::is_pointer_v<A>) w[n++] = addressOf(a);
        else if constexpr (std::is_integral_v<A> || std::is_enum_v<A>) w[n++] = static_cast<uint32_t>(a);
        else { static_assert(sizeof(A) % 4 == 0); std::memcpy(&w[n], &a, sizeof(A)); n += sizeof(A) / 4; }   // Ptr32 or a small struct by value
    }
};
template <class R> inline R back(uint64_t v) {
    if constexpr (std::is_void_v<R>) return;
    else if constexpr (std::is_same_v<R, float>) { const uint32_t b = static_cast<uint32_t>(v); float f; std::memcpy(&f, &b, 4); return f; }
    else if constexpr (std::is_same_v<R, double>) { double d; std::memcpy(&d, &v, 8); return d; }
    else if constexpr (std::is_same_v<R, bool>) return (v & 0xFF) != 0;
    else if constexpr (std::is_pointer_v<R>) return ptr<std::remove_pointer_t<R>>(static_cast<uint32_t>(v));
    else if constexpr (std::is_same_v<R, uint64_t>) return v;             // edx:eax
    else return static_cast<R>(static_cast<uint32_t>(v));
}
template <class R> inline constexpr uint32_t kind = std::is_same_v<R, float> ? 1u : std::is_same_v<R, double> ? 2u : 0u;
template <class R, class... A> inline R call(uint32_t target, uint32_t ecx, uint32_t edx, const A&... a) {
    Words s;
    (s.push(a), ...);
    return back<R>(gui_game_call(target, ecx, edx, s.w, s.n, kind<R>));
}
}  // namespace detail
template <class R, class... A> inline R icall(uint32_t target, const void* self, A... a) { return detail::call<R>(target, addressOf(self), 0, a...); }
template <class R, uint32_t VA, class... A> inline R thiscall(const void* self, A... a) { return detail::call<R>(VA, addressOf(self), 0, a...); }
template <class R, uint32_t VA, class... A> inline R fastcall(const void* self, Word second, A... a) { return detail::call<R>(VA, addressOf(self), second.value, a...); }
template <class R, uint32_t VA, class... A> inline R cdecl_(A... a) { return detail::call<R>(VA, 0, 0, a...); }
template <class R, uint32_t VA, class... A> inline R stdcall_(A... a) { return detail::call<R>(VA, 0, 0, a...); }
#endif
// virtual call: the vtable is read, then the slot, then the call, as the game does
template <class R, uint32_t OFFSET, class... A> inline R vcall(const void* self, A... a) {
    const uint32_t vtable = *static_cast<const uint32_t*>(self);
    return icall<R>(*ptr<const uint32_t>(vtable + OFFSET), self, a...);
}

// mathematics the game takes from its library (_CIsqrt 0xBF7030, _CIatan2 0xBF701A): argument and result in double, rounded where the game stores a float.
// _ftol (0xBF7420) is a plain static_cast<int32_t>.
inline double squareRoot(double v) { return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_set_sd(v))); }
#if defined(_M_IX86)
#pragma warning(push)
#pragma warning(disable: 4725)
inline double arcTangent2(double y, double x) {
    return x32::asm_patan(y, x);




}
#pragma warning(pop)
#elif defined(GUI_FUZZ)
extern "C" double gui_test_atan2(double y, double x);
inline double arcTangent2(double y, double x) { return gui_test_atan2(y, x); }
#else
extern "C" double __cdecl atan2(double y, double x);
inline double arcTangent2(double y, double x) { return atan2(y, x); }
#endif

// the game's strings: length without the 0 and the text (nullptr when empty)
struct NativeString {
    uint32_t length;
    Ptr32<char> text;
};
static_assert(sizeof(NativeString) == 8);

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
static_assert(sizeof(Vec2) == 8 && sizeof(Vec3) == 12);

}  // namespace gui
