#pragma once
#include <cstdint>

namespace ultra::camport {
constexpr int site_count = 166;
struct Site { int id; uint32_t address; void* entry; const char* name; };
extern const Site sites[];
extern volatile long calls[site_count];
void Install();
}
