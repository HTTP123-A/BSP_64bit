// bit_cursor_float_arrays.cpp - packed numbers of save games and network messages: an array of floats, read or written one
// after the other with the same packing (the game's own one-float functions do the work).
// Judge (17.12): equal except 2-3 of 40 made-up cases with a count in the millions, where the one-float function faults past
// the buffer; registers at that fault (ebx) and the last block written differ, nothing a finished call shows (gate known.tsv).
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace shared_bit_cursor_float_arrays {
namespace {
using namespace ::game;

// 4294F0
// reads count floats into items; bits, low, high and flags as the one-float reader takes them
void readFloats(void* self, float* items, u32 count, u32 bits, u32 low, float high, u32 flags) {
    for (u32 i = 0; i < count; ++i) call(::game::exe::fn::reader::float32, self, {&items[i], bits, low, high, flags});
}

// 429790
// writes count floats from items, the same way
void writeFloats(void* self, const float* items, u32 count, u32 bits, u32 low, float high, u32 flags) {
    for (u32 i = 0; i < count; ++i) call(::game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {items[i], bits, low, high, flags});
}

x32::Rep rows[] = {
    {0x4294F0, "shared_bit_cursor_float_arrays", "readFloats", GAME_MEMBER(readFloats)},
    {0x429790, "shared_bit_cursor_float_arrays", "writeFloats", GAME_MEMBER(writeFloats)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_004294F0 = GAME_MEMBER(readFloats); extern "C" void k3_004294F0(x32::Cpu& c) { k3a_004294F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429790 = GAME_MEMBER(writeFloats); extern "C" void k3_00429790(x32::Cpu& c) { k3a_00429790(c); }   // K3 direct target
}  // namespace
}  // namespace shared_bit_cursor_float_arrays
