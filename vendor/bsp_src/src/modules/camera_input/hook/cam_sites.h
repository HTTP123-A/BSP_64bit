#pragma once
#include <cstdint>

namespace ultra::camport {
constexpr int site_count = 166;
struct Site { int id; uint32_t address; void* entry; const char* name; };
extern const Site sites[];
// call counters: 4 bytes each (the asm of cam_game32.cpp steps 4 bytes per counter). Windows: long, as _InterlockedIncrement
// and HookJmpCounted take it; elsewhere long has 8 bytes, so int32_t
#if defined(_MSC_VER)
using CallCounter = long;
#else
using CallCounter = int32_t;
#endif
static_assert(sizeof(CallCounter) == 4);
extern volatile CallCounter calls[site_count];
void Install();
}
