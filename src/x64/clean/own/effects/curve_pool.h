// curve_pool.h - the fixed pool of the particle curves as a native 64-bit pool (Bước 2a S4, pool 1 of 2; recipe: agents/sub/step2a/S3a_pilot_ocean_life/PATTERN.md).
//
// The exe had one object for it at a fixed address (F8D344, "Pool128x16": 128 places of 16 bytes per block, ParticleParameterPool). The pool's book now lies in owner memory,
// held by the effects owner (effectsOwner().curves): which blocks there are, which places of each are free (the game's own free stack, so the order in which places come
// out is the exe's), the game's room for its list of blocks, and a generation for every place.
//
// The PLACES stay in the game's heap, below 4 GB: a curve is an exe-layout object (effects::Curve, 12 bytes + the number of its block) that particle kinds point to with
// 32-bit words, and lifted code reads it. So a place cannot lie in owner memory; the pool hands out the shell's address, and a native holder keeps a Handle.
// Not ported: the exe's trim (B003A0, asked of every pool of the game's list at the end of a mission load) and end (B002C0, at exit). A block is 128 curves of 12 bytes: a mission's few
// thousand curves are a few blocks, and the program's exit frees the heap anyway. The pool keeps its blocks for the life of the program.
// One block = 0x904 bytes of the game's heap as in the exe: the places, and behind them the room that the free stack and its count had there. Only the twin judge
// writes that room (export, native64/curve_pool_twin.h); the game never reads it.
//
// Native code: no exe address, no call by address, no 32-bit pointer field; tools/checks/native64_done.tsv keeps it so. The 32-bit side comes in through effects::bridge.
#pragma once
#include "own/shared/place_pool.h"
#include <cstdint>
#include <mutex>

namespace effects {
namespace bridge {                                                        // what the pool asks of the 32-bit game (curves.cpp)
void* makeSlab();                                                         // a block of 0x904 bytes of the game's heap (null: none)
void numberSlab(void* slab, std::uint32_t number);                        // every place of the block holds the number of its block, behind the object (the exe's PoolBlock::start)
std::uint32_t blockNumberOf(const void* place);                           // the number of its block, as the place holds it
}  // namespace bridge

std::uint32_t curvePoolShell();                                           // where the exe's pool object lay (F8D344, retired): the twin judge and retire() name it, curves.cpp answers

struct CurvePool : game::PlacePool {
    CurvePool() : PlacePool({"curve pool", bridge::makeSlab, bridge::numberSlab, bridge::blockNumberOf}) {}
};

// The effects owner: what the particle system keeps out of the 32-bit game's fixed data. Made on its first use, in owner memory.
struct EffectsOwner {
    CurvePool curves;                                                     // F8D344, the curves of particle kinds
};
EffectsOwner& effectsOwner();
bool effectsOwnerMade();                                                  // false until something asked for it (the twin judge: the pool of this run was imported or not)
void effectsOwnerForget();                                                // the judge's and the tests' "forget every owner": the book is gone, the blocks are left alone (they belong to a made-up state)
}  // namespace effects
