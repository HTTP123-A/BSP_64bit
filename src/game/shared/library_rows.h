// library_rows.h - short forms for the generated tables library_*.inc
#pragma once
#define MEMBER(ADDRESS, NAME, ...) {ADDRESS, "shared_library", NAME, game::entryOf<x32::CC_THISCALL, &__VA_ARGS__>()},
#define REGISTERS(ADDRESS, NAME, ...) {ADDRESS, "shared_library", NAME, game::entryOf<x32::CC_FASTCALL, &__VA_ARGS__>()},
#define STDCALL(ADDRESS, NAME, ...) {ADDRESS, "shared_library", NAME, game::entryOf<x32::CC_STDCALL, &__VA_ARGS__>()},
#define CDECL(ADDRESS, NAME, ...) {ADDRESS, "shared_library", NAME, game::entryOf<x32::CC_CDECL, &__VA_ARGS__>()},
