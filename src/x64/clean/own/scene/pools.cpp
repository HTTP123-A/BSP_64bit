// pools.cpp - taking and giving back nodes, models, groups ... from their pools, and the small functions around them. Which class has which pool: pool_rows.inc.
#include "pools.h"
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
