// views.h - a view of a game object: all its known fields in one union, each at its offset in the disassembly.
//   struct Bomb { union { FIELD(0x3E4, u32, stepTable); FIELD(0x459, u8, isVisible); }; };   as<Bomb>(object).isVisible = 1;
// The fields stay where the exe has them; a view adds no bytes and no code (same object code as at<T>(object, offset)).
#pragma once
#include <cstdint>
#define FIELD(offset, type, name) struct { uint8_t before_##name[offset]; type name; }
