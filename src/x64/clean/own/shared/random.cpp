// random.cpp - the random numbers of the game. Every thread that draws has generators of its own (Mersenne Twister), so that no thread waits for another.
// `stream` says which generator of the thread: 0 or 1.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/exe/addresses.h"

namespace game::shared_random {
namespace {
struct Generator;
Generator* generatorOfThread(u32 stream) { return callVia<Generator*>(k3_00BD2ED0, ::game::exe::fn::other::BSP_RandomThreads_GetState, stream); }
u32 draw(Generator* generator) { return callVia<u32>(k3_00BA2C20, ::game::exe::fn::ocean::random, generator); }

// BD2FC0
// 32 random bits
u32 randomBits(u32 stream) { return draw(generatorOfThread(stream)); }

// BD2F40
// 0 .. 1; the highest 128 of the 2^32 draws are rounded up to 1 itself.
// The exe asks here whether this thread may use the generator, and ends the program if not; draw() asks the same before it does anything else
float randomShare(u32 stream) {
    constexpr float kShareOfOneDraw = 1.0f / 4294967296.0f;        // 2^-32: exact, so the only rounding is the one from u32 to float, as in the exe
    return static_cast<float>(randomBits(stream)) * kShareOfOneDraw;
}

extern "C" const x32::Fn k3a_00BD2F40 = GAME_MEMBER(randomShare); extern "C" void k3_00BD2F40(x32::Cpu& c) { k3a_00BD2F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD2FC0 = GAME_MEMBER(randomBits); extern "C" void k3_00BD2FC0(x32::Cpu& c) { k3a_00BD2FC0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::effects::randomFraction), "shared_random", "randomShare", k3a_00BD2F40},
    {EXE_ROW(fn::random::bits), "shared_random", "randomBits", k3a_00BD2FC0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::shared_random
