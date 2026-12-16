// physics_entry.h - functions of the engine take arguments in any register: the table row names them.
//   PHYSICS_ENTRY(&insertPoint, In::ecx, In::eax)        first argument in ecx, second in eax, more on the stack (the function pops them)
// All registers but the answer stay as they were; some callers count on it.
#pragma once
#include "../shared/game.h"

namespace game::physics {
enum class In { eax, ebx, ecx, edx, esi, edi };
inline u32& registerOf(Cpu& c, In r) {
    switch (r) {
    case In::eax: return c.eax;
    case In::ebx: return c.ebx;
    case In::ecx: return c.ecx;
    case In::edx: return c.edx;
    case In::esi: return c.esi;
    default: return c.edi;
    }
}
// calls a function of the engine that takes its object in a register (put back afterwards)
inline void callEngine(u32 function, In place, const void* object, std::initializer_list<Word> arguments = {}) {
    Cpu& c = cpu();
    u32& r = registerOf(c, place);
    const u32 before = r;
    r = addressOf(object);
    call(function, 0, arguments);
    r = before;
}
template <class T> T argumentOf(u32 word) {
    if constexpr (std::is_reference_v<T>) return *reinterpret_cast<std::remove_reference_t<T>*>(static_cast<uintptr_t>(word));
    else if constexpr (std::is_pointer_v<T>) return reinterpret_cast<T>(static_cast<uintptr_t>(word));
    else if constexpr (std::is_same_v<T, float>) return std::bit_cast<float>(word);
    else if constexpr (std::is_same_v<T, bool>) return (word & 0xFF) != 0;
    else return static_cast<T>(word);
}
template <auto F, In... R> struct Entry;
template <class A, class... P, A (*F)(P...), In... R> struct Entry<F, R...> {
    static constexpr size_t kInRegisters = sizeof...(R);
    template <size_t I> static u32 wordOf(const Cpu& c) {
        constexpr In places[] = {R..., In::eax};
        if constexpr (I < kInRegisters) return registerOf(const_cast<Cpu&>(c), places[I]);
        else return x32::m32(c.esp + 4 + 4 * static_cast<u32>(I - kInRegisters));
    }
    template <size_t... I> static void run(Cpu& c, std::index_sequence<I...>) {
        const u32 ebx = c.ebx, ecx = c.ecx, edx = c.edx, esi = c.esi, edi = c.edi, ebp = c.ebp, esp = c.esp, eax = c.eax;
        const u32 words[] = {wordOf<I>(c)..., 0};
        u32 answer = eax;
        c.esp -= 0x20;                                                    // calls of ours go below the arguments
        if constexpr (std::is_void_v<A>) F(argumentOf<P>(words[I])...);
        else answer = Word(F(argumentOf<P>(words[I])...));
        c.eax = answer; c.ebx = ebx; c.ecx = ecx; c.edx = edx; c.esi = esi; c.edi = edi; c.ebp = ebp;
        c.esp = esp + 4 + 4 * static_cast<u32>(sizeof...(P) - kInRegisters);
    }
    static void entry(Cpu& c) { run(c, std::make_index_sequence<sizeof...(P)>()); }
};
template <auto F, In... R> using EntryOf = Entry<F, R...>;
}  // namespace game::physics
#define PHYSICS_ENTRY(...) &game::physics::EntryOf<__VA_ARGS__>::entry
