// pools.cpp - taking and giving back nodes, models, groups ... from their pools, and the small functions around them. Which class has which pool: pool_rows.inc.
#include "pools.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"

namespace game {
namespace {
using namespace scene;
struct AnyBlock {};
using AnyPool = Pool<AnyBlock>;

template <u32 TABLE> AnyPool* construct(AnyPool* self) {
    auto& newest = global<Ref<PoolHead>>(::game::exe::var::scene::newestPool);
    self->newer.address = 0;
    self->older = newest;
    if (newest) newest->newer.address = addressOf(self);
    newest.address = addressOf(self);
    self->table = TABLE;
    call(global<u32>(::game::exe::var::scene::startLock), 0, {&self->lock});
    self->lock.depth = 0;
    self->blocks = {};
    self->firstWithSpace = AnyPool::kNone;
    self->blocks.reserve(32);
    return self;
}
void destroy(AnyPool* self) {
    for (Ref<AnyBlock>& block : self->blocks) release(block.get());
    release(self->blocks.items.get());
    while (self->lock.depth > 0) leave(self->lock);
    call(global<u32>(::game::exe::var::scene::endLock), 0, {&self->lock});
    self->table = ::game::exe::var::scene::poolBase;
    if (self->newer) self->newer->older = self->older;
    else global<Ref<PoolHead>>(::game::exe::var::scene::newestPool) = self->older;
    if (self->older) self->older->newer = self->newer;
}
template <class BLOCK> BLOCK* startBlock(BLOCK* self, u32 number) { self->start(number); return self; }
template <class BLOCK> void* take(Pool<BLOCK>* self) { return self->take(); }
template <class BLOCK> void give(Pool<BLOCK>* self, void* object) { self->give(object); }
template <class BLOCK> void trim(Pool<BLOCK>* self) { self->trim(); }
template <u32 POOL, u32 GIVE> void giveTo(void* object) { call(GIVE, POOL, {object}); }
template <u32 END, u32 POOL, u32 GIVE> void* deleteToPool(void* object, u32 flags) {
    call(END, object);
    if (flags & 1) call(GIVE, POOL, {object});
    return object;
}
template <u32 POOL, u32 AT_END> void startPool() {
    call(::game::exe::fn::scene::startNamePool, POOL);
    call(::game::exe::fn::scene::atEnd, 0, {AT_END});
}
// the arguments stay where they are; only the object is set or moved to the start of the whole object
template <u32 OBJECT, u32 FUNCTION> void callFor(Cpu& c) { c.ecx = OBJECT; x32::call(c, FUNCTION); }
template <u32 BYTES, u32 FUNCTION> void callShifted(Cpu& c) { c.ecx -= BYTES; x32::call(c, FUNCTION); }

#define ROW(VA, NAME, ENTRY) {VA, "scene_pools", NAME, ENTRY},
#define POOL_CONSTRUCT(VA, TABLE) ROW(VA, "construct", GAME_MEMBER(construct<TABLE>))
#define POOL_DESTROY(VA, TABLE) ROW(VA, "destroy", GAME_MEMBER(destroy))
#define POOL_START_BLOCK(VA, ...) ROW(VA, "startBlock", GAME_MEMBER((startBlock<PoolBlock<__VA_ARGS__>>)))
#define POOL_TRIM(VA, ...) ROW(VA, "trim", GAME_MEMBER((trim<PoolBlock<__VA_ARGS__>>)))
#define POOL_TAKE(VA, ...) ROW(VA, "take", GAME_MEMBER((take<PoolBlock<__VA_ARGS__>>)))
#define POOL_GIVE(VA, ...) ROW(VA, "give", GAME_MEMBER((give<PoolBlock<__VA_ARGS__>>)))
#define POOL_GIVE_TO(VA, ...) ROW(VA, "giveTo", GAME_MEMBER((giveTo<__VA_ARGS__>)))
#define DELETE_TO_POOL(VA, ...) ROW(VA, "deleteToPool", GAME_MEMBER((deleteToPool<__VA_ARGS__>)))
#define START_POOL(VA, ...) ROW(VA, "startPool", GAME_STDCALL((startPool<__VA_ARGS__>)))
#define CALL_FOR(VA, ...) ROW(VA, "callFor", (&callFor<__VA_ARGS__>))
#define CALL_SHIFTED(VA, ...) ROW(VA, "callShifted", (&callShifted<__VA_ARGS__>))
x32::Rep rows[] = {
#include "pool_rows.inc"
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00410A60 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00410A60(x32::Cpu& c) { k3a_00410A60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0057D0C0 = &::game::callFor<14714780,5754864>; extern "C" void k3_0057D0C0(x32::Cpu& c) { k3a_0057D0C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE12F0 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00AE12F0(x32::Cpu& c) { k3a_00AE12F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6E3D0 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00B6E3D0(x32::Cpu& c) { k3a_00B6E3D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6ED70 = &::game::callFor<17366872,11987712>; extern "C" void k3_00B6ED70(x32::Cpu& c) { k3a_00B6ED70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B71930 = &::game::callFor<17366960,11999088>; extern "C" void k3_00B71930(x32::Cpu& c) { k3a_00B71930(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B72CE0 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00B72CE0(x32::Cpu& c) { k3a_00B72CE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B74690 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00B74690(x32::Cpu& c) { k3a_00B74690(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B74EB0 = &::game::callFor<17367124,12012800>; extern "C" void k3_00B74EB0(x32::Cpu& c) { k3a_00B74EB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B8EC80 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00B8EC80(x32::Cpu& c) { k3a_00B8EC80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B8F450 = &::game::callFor<17367796,12120848>; extern "C" void k3_00B8F450(x32::Cpu& c) { k3a_00B8F450(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B8FF60 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00B8FF60(x32::Cpu& c) { k3a_00B8FF60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B90090 = &x32::FnT<decltype(&::game::destroy)>::adapt<x32::CC_THISCALL, &::game::destroy>; extern "C" void k3_00B90090(x32::Cpu& c) { k3a_00B90090(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00411050 = &x32::FnT<decltype(&::game::construct<13514660>)>::adapt<x32::CC_THISCALL, &::game::construct<13514660>>; extern "C" void k3_00411050(x32::Cpu& c) { k3a_00411050(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE16F0 = &x32::FnT<decltype(&::game::construct<14013692>)>::adapt<x32::CC_THISCALL, &::game::construct<14013692>>; extern "C" void k3_00AE16F0(x32::Cpu& c) { k3a_00AE16F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6E980 = &x32::FnT<decltype(&::game::construct<14036088>)>::adapt<x32::CC_THISCALL, &::game::construct<14036088>>; extern "C" void k3_00B6E980(x32::Cpu& c) { k3a_00B6E980(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B73890 = &x32::FnT<decltype(&::game::construct<14036304>)>::adapt<x32::CC_THISCALL, &::game::construct<14036304>>; extern "C" void k3_00B73890(x32::Cpu& c) { k3a_00B73890(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B748C0 = &x32::FnT<decltype(&::game::giveTo<17367124,12011344>)>::adapt<x32::CC_THISCALL, &::game::giveTo<17367124,12011344>>; extern "C" void k3_00B748C0(x32::Cpu& c) { k3a_00B748C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B74B80 = &x32::FnT<decltype(&::game::construct<14036432>)>::adapt<x32::CC_THISCALL, &::game::construct<14036432>>; extern "C" void k3_00B74B80(x32::Cpu& c) { k3a_00B74B80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B8F190 = &x32::FnT<decltype(&::game::construct<14038228>)>::adapt<x32::CC_THISCALL, &::game::construct<14038228>>; extern "C" void k3_00B8F190(x32::Cpu& c) { k3a_00B8F190(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B90680 = &x32::FnT<decltype(&::game::construct<14038364>)>::adapt<x32::CC_THISCALL, &::game::construct<14038364>>; extern "C" void k3_00B90680(x32::Cpu& c) { k3a_00B90680(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B90940 = &x32::FnT<decltype(&::game::construct<14038368>)>::adapt<x32::CC_THISCALL, &::game::construct<14038368>>; extern "C" void k3_00B90940(x32::Cpu& c) { k3a_00B90940(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF3250 = &x32::FnT<decltype(&::game::construct<14061160>)>::adapt<x32::CC_THISCALL, &::game::construct<14061160>>; extern "C" void k3_00BF3250(x32::Cpu& c) { k3a_00BF3250(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0043B0A0 = &x32::FnT<decltype(&::game::give<game::PoolBlock<16,64> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<16,64> >>; extern "C" void k3_0043B0A0(x32::Cpu& c) { k3a_0043B0A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004E6370 = &x32::FnT<decltype(&::game::startBlock<game::PoolBlock<16,64> >)>::adapt<x32::CC_THISCALL, &::game::startBlock<game::PoolBlock<16,64> >>; extern "C" void k3_004E6370(x32::Cpu& c) { k3a_004E6370(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007079A0 = &x32::FnT<decltype(&::game::give<game::PoolBlock<392,2> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<392,2> >>; extern "C" void k3_007079A0(x32::Cpu& c) { k3a_007079A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00708920 = &x32::FnT<decltype(&::game::take<game::PoolBlock<392,2> >)>::adapt<x32::CC_THISCALL, &::game::take<game::PoolBlock<392,2> >>; extern "C" void k3_00708920(x32::Cpu& c) { k3a_00708920(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0070ACB0 = &x32::FnT<decltype(&::game::give<game::PoolBlock<412,32> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<412,32> >>; extern "C" void k3_0070ACB0(x32::Cpu& c) { k3a_0070ACB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A9E970 = &x32::FnT<decltype(&::game::startBlock<game::PoolBlock<24,1024> >)>::adapt<x32::CC_THISCALL, &::game::startBlock<game::PoolBlock<24,1024> >>; extern "C" void k3_00A9E970(x32::Cpu& c) { k3a_00A9E970(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE13D0 = &x32::FnT<decltype(&::game::give<game::PoolBlock<392,8> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<392,8> >>; extern "C" void k3_00AE13D0(x32::Cpu& c) { k3a_00AE13D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AE1870 = &x32::FnT<decltype(&::game::take<game::PoolBlock<392,8> >)>::adapt<x32::CC_THISCALL, &::game::take<game::PoolBlock<392,8> >>; extern "C" void k3_00AE1870(x32::Cpu& c) { k3a_00AE1870(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6E490 = &x32::FnT<decltype(&::game::give<game::PoolBlock<372,32> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<372,32> >>; extern "C" void k3_00B6E490(x32::Cpu& c) { k3a_00B6E490(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B8ED40 = &x32::FnT<decltype(&::game::give<game::PoolBlock<392,32> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<392,32> >>; extern "C" void k3_00B8ED40(x32::Cpu& c) { k3a_00B8ED40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B90020 = &x32::FnT<decltype(&::game::give<game::PoolBlock<404,32> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<404,32> >>; extern "C" void k3_00B90020(x32::Cpu& c) { k3a_00B90020(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B90150 = &x32::FnT<decltype(&::game::give<game::PoolBlock<400,32> >)>::adapt<x32::CC_THISCALL, &::game::give<game::PoolBlock<400,32> >>; extern "C" void k3_00B90150(x32::Cpu& c) { k3a_00B90150(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BF2D50 = &x32::FnT<decltype(&::game::startBlock<game::PoolBlock<56,8> >)>::adapt<x32::CC_THISCALL, &::game::startBlock<game::PoolBlock<56,8> >>; extern "C" void k3_00BF2D50(x32::Cpu& c) { k3a_00BF2D50(c); }   // K3 direct target (batch 6: adapter of this module)
