// terrain_tile_float_block.cpp - a terrain tile gets a new block of heights (33 x 33 floats) loaded from a file; the tile
// keeps its own reference, the one of the making is given back.
#include "own/shared/game.h"
#include "own/auto/auto_support.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_terrain_tile_float_block {
namespace {
using namespace ::game;

struct FloatBlock { u32 table; s32 references; };
static_assert(offsetof(FloatBlock, references) == 0x4);
constexpr u32 kBlockBytes = 56, kSide = 33;
constexpr int kDestroy = 0, kLoad = 4;                         // table slots of the block
constexpr u32 kFrameBytes = 24;                                // the exe's exception record (12), ecx, esi, edi

// ADF960
void createFloatBlock(void* self, void* file) {
    ExeFrame frame(kFrameBytes);                               // the allocator sees the stack as under the exe
    const u32 memory = call(::game::exe::fn::crt::newMemory, 0, {kBlockBytes});
    FloatBlock* block = memory ? call<FloatBlock*>(::game::exe::fn::ocean::BSP_TerrainFloatBlock_Construct, memory, {kSide, kSide}) : nullptr;
    callVirtual(block, kLoad, {file});
    call(::game::exe::fn::ocean::BSP_TerrainTile_SetBlock, self, {block});
    if (call<s32>(imported(::game::exe::var::imports::interlockedDecrement), 0, {&block->references}) == 0) callVirtual(block, kDestroy);
}

x32::Rep rows[] = {
    {0xADF960, "scene_terrain_tile_float_block", "createFloatBlock", GAME_MEMBER(createFloatBlock)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00ADF960 = GAME_MEMBER(createFloatBlock); extern "C" void k3_00ADF960(x32::Cpu& c) { k3a_00ADF960(c); }   // K3 direct target
}  // namespace
}  // namespace scene_terrain_tile_float_block
