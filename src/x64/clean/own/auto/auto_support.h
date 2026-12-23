// auto_support.h - the few words generated code uses beyond own/shared. Nothing here knows an address of the game.
#pragma once
#include "../shared/strings.h"        // the containers and vector maths are in auto_containers.h (buildfarm 17/12): changes to them no longer recompile every generated unit
#include "../exe/addresses.h"         // game::exe::fn / var / vtable: the names of the game's addresses (src/game/exe/exe.tsv, tools/build/name_generated.py)
#include <cmath>
#include <cstring>

namespace game {
using x32::s64;
using s8 = int8_t;
// ---- numbers and pointers
template <class T> T* pointer(u32 address) { return reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
template <class T, class F> T* as(F* object) { return reinterpret_cast<T*>(const_cast<std::remove_const_t<F>*>(object)); }        // the same object seen as another class
template <class T> T* advance(T* object, s32 bytes) { return pointer<T>(addressOf(object) + bytes); }
template <class T> T* advance(Ref<T> object, s32 bytes) { return pointer<T>(object.address + bytes); }
template <class T, class F> T& at(F* object, s32 bytes) { return *pointer<T>(addressOf(object) + bytes); }        // a place nobody has named yet
template <class T, class F> T& at(Ref<F> object, s32 bytes) { return *pointer<T>(object.address + bytes); }
template <class T> T& at(u32 address, s32 bytes) { return *pointer<T>(address + bytes); }
template <class T, class F> T& part(F& field, s32 bytes) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(&field) + bytes); }  // a byte of a larger field
inline u32 bitsOf(float f) { return std::bit_cast<u32>(f); }
consteval u32 floatBits(float f) { return std::bit_cast<u32>(f); }       // a float the game passes in a word: floatBits(0.01f) (name_generated.py values)
consteval u32 maxItems(u32 bytes) { return 0xFFFFFFFFu / bytes; }      // max_size of the game's vectors of items `bytes` long: s32(maxItems(12))
inline float floatOf(u32 bits) { return std::bit_cast<float>(bits); }
inline u32 lowWord(double d) { return static_cast<u32>(std::bit_cast<u64>(d)); }
inline u32 highWord(double d) { return static_cast<u32>(std::bit_cast<u64>(d) >> 32); }
inline s32 highProduct(s32 a, s32 b) { return static_cast<s32>((static_cast<int64_t>(a) * b) >> 32); }
inline u32 highProductUnsigned(u32 a, u32 b) { return static_cast<u32>((static_cast<u64>(a) * b) >> 32); }

inline u64 wide(u32 low, u32 high) { return static_cast<u64>(high) << 32 | low; }
inline u64 divide(u64 a, u64 b) { return static_cast<u64>(static_cast<int64_t>(a) / static_cast<int64_t>(b)); }                  // with their signs
inline u64 shiftLeft(u64 a, s32 bits) { return static_cast<u8>(bits) < 64 ? a << static_cast<u8>(bits) : 0; }
inline u64 shiftRight(u64 a, s32 bits) { return static_cast<u8>(bits) < 64 ? a >> static_cast<u8>(bits) : 0; }

// ---- calls
inline u64 bothWords() { return wide(cpu().eax, cpu().edx); }             // right behind a call: a result of 64 bits
inline u32 imported(u32 place) { return x32::m32(place); }                // a function of Windows or another library
template <class R = u32> R callInterface(const void* object, int slot, std::initializer_list<Word> arguments) {                   // the object is the first argument (Direct3D and the like)
    Cpu& c = cpu();
    const u32 stack = c.esp;
    c.esp -= 8 + 4 * static_cast<u32>(arguments.size());
    x32::m32(c.esp) = 0xC0DE;
    x32::m32(c.esp + 4) = addressOf(object);
    u32 to = c.esp + 4;
    for (const Word& argument : arguments) x32::m32(to += 4) = argument.value;
    c.ecx = 0;
    x32::call(c, x32::m32(*static_cast<const u32*>(object) + 4 * slot));
    c.esp = stack;
    return resultOf<R>(c.eax);
}
// ---- objects with a count of their users at +4; their table's function 0 deletes them
template <class T> void hold(T* object) { if (object) _InterlockedIncrement(&at<WinLong>(object, 4)); }
template <class T> void letGo(T* object) { if (object && _InterlockedDecrement(&at<WinLong>(object, 4)) == 0) callVirtual(object, 0); }
// an object passed by value, at the place where the caller has built it: argument number `first` (from 1) is its first word
template <class T> T& argumentObject(u32 first) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(cpu().esp + 4 * first)); }
struct InRegister { u32 Cpu::*place; Word value; };                       // the compiler of the game passed some arguments in registers of its choice
inline void enterWith(u32 function, std::initializer_list<InRegister> registers, std::initializer_list<Word> arguments) {
    Cpu& c = cpu();
    const u32 stack = c.esp, ebx = c.ebx, esi = c.esi, edi = c.edi, ebp = c.ebp;
    c.esp -= 4 + 4 * static_cast<u32>(arguments.size());
    x32::m32(c.esp) = 0xC0DE;
    u32 to = c.esp;
    for (const Word& argument : arguments) x32::m32(to += 4) = argument.value;
    for (const InRegister& r : registers) c.*r.place = r.value;
    x32::call(c, function);
    c.esp = stack, c.ebx = ebx, c.esi = esi, c.edi = edi, c.ebp = ebp;
}
template <class R = u32> R callWith(u32 function, std::initializer_list<InRegister> registers, std::initializer_list<Word> arguments) {
    enterWith(function, registers, arguments);
    return resultOf<R>(cpu().eax);
}
inline float callWithFloat(u32 function, std::initializer_list<InRegister> registers, std::initializer_list<Word> arguments) {
    enterWith(function, registers, arguments);
    Cpu& c = cpu();
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return static_cast<float>(result);
}
// ---- objects that are handed over by value and must not move: their neighbours point at them. They are built where the called function finds its arguments
template <class T, u32 SIZE> class OnGameStack {
    const u32 stack = cpu().esp;
public:
    OnGameStack() { cpu().esp -= (SIZE + 3) & ~3u; std::memset(get(), 0, SIZE); }
    ~OnGameStack() { cpu().esp = stack; }
    OnGameStack(const OnGameStack&) = delete;
    OnGameStack& operator=(const OnGameStack&) = delete;
    T* get() const { return pointer<T>(stack - ((SIZE + 3) & ~3u)); }
};
template <class R = u32> R callPlaced(u32 function, std::initializer_list<InRegister> registers, std::initializer_list<Word> before, const void* arguments) {        // the arguments already stand on the game's stack, but for some before them
    Cpu& c = cpu();
    const u32 stack = c.esp;
    c.esp = addressOf(arguments);
    enterWith(function, registers, before);
    c.esp = stack;
    return resultOf<R>(c.eax);
}
inline float callPlacedFloat(u32 function, std::initializer_list<InRegister> registers, std::initializer_list<Word> before, const void* arguments) {
    Cpu& c = cpu();
    callPlaced(function, registers, before, arguments);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return static_cast<float>(result);
}
// ---- the other way round: the game calls us with arguments in registers
template <class T> T incoming(u32 word) { if constexpr (std::is_pointer_v<T>) return pointer<std::remove_pointer_t<T>>(word); else if constexpr (std::is_same_v<T, float>) return floatOf(word); else return static_cast<T>(word); }
template <class T> T incomingArgument(const Cpu& c, int i) { return incoming<T>(x32::m32(c.esp + 4 + 4 * i)); }
template <class F> void enterPrivate(Cpu& c, int popped, F&& run) {
    const u32 stack = c.esp, ecx = c.ecx, edx = c.edx;
    using R = decltype(run());
    if constexpr (std::is_void_v<R>) run();
    else {
        const R result = run();
        if constexpr (std::is_same_v<R, float>) { c.top = (c.top - 1) & 7; c.st[c.top] = result; }
        else if constexpr (std::is_pointer_v<R>) c.eax = addressOf(result);
        else if constexpr (sizeof(R) == 8) { c.eax = static_cast<u32>(result), c.ecx = ecx, c.edx = static_cast<u32>(result >> 32), c.esp = stack + 4 + 4 * popped; return; }
        else c.eax = static_cast<u32>(result);
    }
    c.ecx = ecx, c.edx = edx, c.esp = stack + 4 + 4 * popped;
}
}  // namespace game
