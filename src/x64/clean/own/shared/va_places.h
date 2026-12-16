// va_places.h - a va_list over an array of 8-byte argument places (the guest's printf arguments, one per place: what an MSVC x64 va_list is).
// MSVC x64: the va_list is a pointer to the places. System V x86-64 (gcc/clang on Linux): a va_list is {gp_offset, fp_offset, overflow area,
// register area}; with both register areas marked used up (gp_offset 48, fp_offset 304, psABI 3.5.7) va_arg reads every int, pointer and double
// from the overflow area, 8 bytes each: the same places. Holder: the va_list storage of System V must outlive the call.
#pragma once
#include <cstdarg>
#include <cstring>
#include <type_traits>
struct VaPlaces {
#if defined(_MSC_VER)
    std::decay_t<va_list> over(void* places) { return reinterpret_cast<va_list>(places); }
#elif defined(__x86_64__) && defined(__GNUC__)
    va_list list;
    std::decay_t<va_list> over(void* places) {
        struct Tag { unsigned gpOffset, fpOffset; void* overflowArea; void* registerArea; };   // the psABI's __va_list_tag (its fields have no C++ names)
        static_assert(sizeof(Tag) == sizeof(list[0]));
        const Tag tag{48, 304, places, nullptr};
        std::memcpy(&list[0], &tag, sizeof tag);
        return list;
    }
#else
#error "va_places.h: a va_list over 8-byte places is not written for this compiler/CPU"
#endif
};
