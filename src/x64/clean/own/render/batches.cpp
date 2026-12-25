// batches.cpp - every frame: entries of what is to be drawn, their order, and the states that are told to the graphics card when they change.
#include <vector>
#include "../shared/owners.h"
#include "scene_command.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
void setCardState(Device* self, u32 state, u32 value) { call(::game::exe::fn::d3D9Renderer::setRenderStateCached, self, {state, value}); }
void setSamplerState(Device* self, u32 sampler, u32 state, u32 value) { call(::game::exe::fn::d3D9Renderer::setSamplerStateCached, self, {sampler, state, value}); }
void bindColour(Device* self, u32 place, CardSurface* surface) {
    constexpr int kSetRenderTarget = 37;
    constexpr u32 kChanges = 0x1BA0;
    const OptionalGuard guard(self);
    if (surface) {
        tell(self->card, kSetRenderTarget, place, surface->made);
        ++self->counter(kChanges);
    } else {                                                              // the first place always has something: the screen
        tell(self->card, kSetRenderTarget, place, place == 0 ? self->colours[0]->made.address : 0u);
    }
}
void bindDepth(Device* self, CardSurface* surface) {
    constexpr int kSetDepthStencilSurface = 39;
    constexpr u32 kChanges = 0x1BCC;
    const OptionalGuard guard(self);
    tell(self->card, kSetDepthStencilSurface, surface ? surface->made.address : 0u);
    if (surface) ++self->counter(kChanges);
}
namespace {
void constructEntry(Entry* self, float unknown0, Section* section, u32 unknown8, Node* model, Camera* camera, float unknown18, float distance, u32 unknown1C) {
    constexpr int kCentre = 18;
    self->unknown0 = unknown0; self->unknown18 = unknown18; self->unknown1C = unknown1C; self->unknown8 = unknown8;
    self->section.address = addressOf(section); self->model.address = addressOf(model); self->camera.address = addressOf(camera);
    if (!(distance > 0)) {                                                // nobody knows it: the depth of the centre as the camera sees it
        const auto* view = call<const Matrix*>(::game::exe::fn::cameraInput::viewOfCamera, camera);
        const auto* centre = callVirtual<const Vec3*>(model, kCentre);
        distance = section->bounds[4] + (centre->x * view->right.v.z + centre->y * view->up.v.z + centre->z * view->front.v.z + view->place.v.z);
    }
    self->distance = distance;
}
Batch* constructBatch(Batch* self) {
    *self = {{::game::exe::var::render::constructBatchValue, 1}, self->unknown8, {}};
    return self;
}
void addEntry(Batch* self, Entry* entry) {
    constexpr s32 kFirstRoom = 0x100;
    if (self->entries.count == self->entries.capacity) self->entries.reserve(std::max(2 * self->entries.capacity, kFirstRoom));
    self->entries.append({addressOf(entry)});
}
void destructBatch(Batch* self) {                                         // B51D50: the entries' own resize (B51C60) to 0 twice, then the block back
    constexpr s32 kFirstRoom = 256;                                       // B51B50: the entries' reserve takes at least 256 (a capacity below 0 gets a block of 256)
    self->table = ::game::exe::vtable::DestructBatchTable;
    for (int pass = 0; pass < 2; ++pass) {
        if (self->entries.capacity < 0) self->entries.reserve(kFirstRoom);
        self->entries.resize(0);
    }
    release(self->entries.items.get());
    call(::game::exe::fn::counted::end, self);
}
void sortEntries(Ref<Entry>* first, Ref<Entry>* last, s32, u32 isBefore) {                                                   // equal entries stay in the order they came: nothing flickers
    if (isBefore == ::game::exe::fn::render::byOrder) std::stable_sort(first, last, [](const Ref<Entry>& a, const Ref<Entry>& b) { return isBeforeByOrder(a.get(), b.get()); });
    else if (isBefore == ::game::exe::fn::render::byDistance) std::stable_sort(first, last, [](const Ref<Entry>& a, const Ref<Entry>& b) { return isBeforeByDistance(a.get(), b.get()); });
    else std::stable_sort(first, last, [=](const Ref<Entry>& a, const Ref<Entry>& b) { return (callRegisters(isBefore, a, b.address) & 0xFF) != 0; });
}
struct BatchLock { u32 table; Ref<Lock> lock; };
Lock* lockOfBatches() {
    if (const auto* made = owners::slot<Ref<BatchLock>>(owners::renderBatchLockPlace()).get()) return made->lock.get();
    return call<BatchLock*>(::game::exe::fn::render::lockOf, 0)->lock.get();
}
void keepBatch(Array<Ref<Batch>>* unused, Batch* batch) {                 // batches nobody uses now are kept for the next picture
    const Guard guard(lockOfBatches());
    unused->append({addressOf(batch)});
}
// Each entry is looked at once, for its key; then only keys are compared. A list in order of keys stays as it is.
void sortBatch(Batch* self, s32 kind) {
    struct Keyed { u64 key; u32 place; Ref<Entry> entry; };               // the place keeps equal entries in the order they came
    thread_local std::vector<Keyed> keys;                                 // the game may sort two lists on two threads
    if (!isSorted(kind)) return;
    keys.clear();
    for (s32 i = 0; i < self->entries.count; ++i) {
        const Ref<Entry> entry = self->entries[i];
        if (kind == kSolid) setOrder(*entry.get());
        keys.push_back({kind == kSolid ? keyByOrder(*entry.get()) : keyByDistance(*entry.get()), static_cast<u32>(i), entry});
    }
    const auto isBefore = [](const Keyed& a, const Keyed& b) { return a.key != b.key ? a.key < b.key : a.place < b.place; };
    if (std::is_sorted(keys.begin(), keys.end(), isBefore)) return;
    std::sort(keys.begin(), keys.end(), isBefore);
    std::transform(keys.begin(), keys.end(), self->entries.begin(), [](const Keyed& k) { return k.entry; });
}

}  // namespace
// B1E870
BatchPool* batchPool() {
    Ref<BatchPool>& place = owners::slot<Ref<BatchPool>>(owners::renderCacheClientPlace());
    if (place) return place.get();
    const Guard guard(singletons().lock.get());
    if (!place) {                                                         // another thread may have been faster
        auto* made = static_cast<BatchPool*>(allocate(sizeof(BatchPool)));
        if (made) *made = {::game::exe::var::rdata::rdata_D5E5DC, {}};
        setRef(place, made);
        call(::game::exe::fn::scene::endSingleton, &singletons(), {place});
    }
    return place.get();
}
// B1D5B0
Batch* takeBatch(Array<Ref<Batch>>* unused) {
    const Guard guard(lockOfBatches());
    Batch* batch = unused->isEmpty() ? static_cast<Batch*>(allocate(sizeof(Batch))) : (*unused)[--unused->count].get();
    if (!batch) return nullptr;
    constructBatch(batch);
    batch->table = ::game::exe::var::rdata::rdata_D5E5AC;                 // this kind goes back to the unused ones when its last user lets go (B1D8F0, keepBatch)
    return batch;
}
namespace {

// ---- states: told only when they differ
void bindStates(Device* self, StateBlock* block) {
    constexpr u32 kChanges = 0x1B94;
    if (self->known.states.get() == block) return;
    self->known.states.set(block);
    for (s32 i = 0; block && i < block->count; ++i) setCardState(self, block->numbers[2 * i], block->numbers[2 * i + 1]);
    ++self->counter(kChanges);
}
void bindSamplers(Device* self, StateBlock* block) {
    constexpr u32 kChanges = 0x1B9C;
    if (self->known.samplerStates.get() == block) return;
    self->known.samplerStates.set(block);
    for (s32 i = 0; block && i < block->count; ++i) setSamplerState(self, block->numbers[3 * i], block->numbers[3 * i + 1], block->numbers[3 * i + 2]);
    ++self->counter(kChanges);
}
void setStreamRepeats(Device* self, u32 stream, u32 repeats) {
    constexpr int kSetStreamSourceFreq = 102;
    const OptionalGuard guard(self);
    u32& known = self->known.streams[stream].repeats;
    if (known == repeats) return;
    known = repeats;
    tell(self->card, kSetStreamSourceFreq, stream, repeats);
}
template <int SLOT, Ref<CardShader> KnownCard::*BOUND, u32 CHANGES> void bindShader(Device* self, CardShader* shader) {
    const OptionalGuard guard(self);
    Ref<CardShader>& bound = self->known.*BOUND;
    if (bound && shader && bound->made == shader->made) return;
    const bool hadShader = static_cast<bool>(bound);
    bound.address = addressOf(shader);
    if (!shader && !hadShader) return;
    tell(self->card, SLOT, shader ? shader->made : 0u);
    ++self->counter(CHANGES);
}
struct ViewportFields : CountedObject { Size corner, size; float nearest, farthest; u8 isCut, a[3]; u32 cut[4]; };
void bindViewport(Device* self, ViewportFields* viewport) {
    constexpr int kSetViewport = 47, kSetScissorRect = 75;
    constexpr u32 kChanges = 0x1BD0, kScissorState = 0xAE;
    struct { Size corner, size; float nearest, farthest; } place{viewport->corner, viewport->size, 0, 1};
    const OptionalGuard guard(self);
    tell(self->card, kSetViewport, &place);
    ++self->counter(kChanges);
    self->known.viewport = addressOf(viewport);
    setCardState(self, kScissorState, static_cast<u32>(viewport->isCut));
    if (viewport->isCut) tell(self->card, kSetScissorRect, call(::game::exe::fn::render::cutOf, viewport));
}
void clear(Device* self, u32 count, u32 areas, u32 what, const u32* colour, float depth, u32 stencil) {
    constexpr int kClear = 43;
    constexpr u32 kChanges = 0x1BD4;
    if (what == 0) return;
    const OptionalGuard guard(self);
    tell(self->card, kClear, count, areas, what, *colour, depth, stencil);
    ++self->counter(kChanges);
}
void writeTransposed(float* out, const float* m) { for (int i = 0; i < 16; ++i) out[i] = m[4 * (i % 4) + i / 4]; }        // shaders want their matrices in columns

// ---- streams in shared buffers
struct SharedBuffer : CountedObject { Ref<Ref<CountedObject>> users; s32 count; u8 a[0xC]; u32 used; u32 unknown20, isFull; };
AT(SharedBuffer, used, 0x1C); AT(SharedBuffer, isFull, 0x24);
void rewind(SharedBuffer* self) {
    constexpr int kForgetPlace = 2;
    const OptionalGuard guard(owners::renderer<Ref<Device>>().get());
    for (s32 i = 0; i < self->count; ++i) callVirtual(self->users[i].get(), kForgetPlace);
    self->used = self->isFull = 0;
}
struct SharedStream {
    u8 a[8]; Ref<void> bytes; u8 b[0x58 - 0xC]; Ref<CountedObject> buffer; s32 place; u32 usage, count; Ref<VertexLayout> layout; u8 c[4]; u32 room;
};
AT(SharedStream, buffer, 0x58); AT(SharedStream, count, 0x64); AT(SharedStream, room, 0x70);
void* lockStream(SharedStream* self, u32 count, u32 first, u32 flags) {
    constexpr int kLock = 2;
    constexpr u32 kUsageMask = 0xF000, kForOneFrame = 0x1000;
    const OptionalGuard guard(owners::renderer<Ref<Device>>().get());
    if (!self->buffer) return self->bytes.get();
    const u32 stride = self->layout->stride;
    const bool isForOneFrame = (self->usage & kUsageMask) == kForOneFrame;
    u32 size = stride * count, from = stride * first;
    u32 unused = count;                                                   // the place in the buffer only matters to streams that live for one frame
    if (isForOneFrame) {
        self->count = count;
        flags = 0;
    } else {
        if (size == 0) size = self->count * stride;
        from = (self->room + first) * stride;
    }
    const void* place = isForOneFrame ? static_cast<const void*>(&self->place) : &unused;
    self->bytes.address = callVirtual(self->buffer.get(), kLock, {size, from, 1, place, flags});
    return self->bytes.get();
}

x32::Rep rows[] = {
    {0xB51A20, "render_batches", "constructEntry", GAME_MEMBER(constructEntry)},
    {0xB51D20, "render_batches", "constructBatch", GAME_MEMBER(constructBatch)},
    {0xB51CB0, "render_batches", "addEntry", GAME_MEMBER(addEntry)},
    {0xB51D50, "render_batches", "destructBatch", GAME_MEMBER(destructBatch)},
    {0xB51B00, "render_batches", "isBeforeByOrder", GAME_REGISTERS(isBeforeByOrder)},
    {0xB51AB0, "render_batches", "isBeforeByDistance", GAME_REGISTERS(isBeforeByDistance)},
    {0xB51DF0, "render_batches", "sortBatch", GAME_MEMBER(sortBatch)},
    {0xB27A80, "render_states", "bindStates", GAME_MEMBER(bindStates)},
    {0xB27B90, "render_states", "bindSamplers", GAME_MEMBER(bindSamplers)},
    {0xB24A40, "render_states", "setStreamRepeats", GAME_MEMBER(setStreamRepeats)},
    {0xB21D10, "render_states", "bindVertexShader", GAME_MEMBER((bindShader<92, &KnownCard::vertexShader, 0x1BC0>))},
    {0xB21C20, "render_states", "bindPixelShader", GAME_MEMBER((bindShader<107, &KnownCard::pixelShader, 0x1BBC>))},
    {0xB23D80, "render_states", "bindColour", GAME_MEMBER(bindColour)},
    {0xB21690, "render_states", "bindDepth", GAME_MEMBER(bindDepth)},
    {0xB21430, "render_states", "clear", GAME_MEMBER(clear)},
    {0xB1DCE0, "render_sort", "sortEntries", GAME_REGISTERS(sortEntries)},
    {0xB555E0, "render_batches", "keepBatch", GAME_MEMBER(keepBatch)},
    {EXE_ROW(fn::render::BSP_RenderBatchPool_GetSingleton), "render_batches", "batchPool", GAME_STDCALL(batchPool)},
    {EXE_ROW(fn::render::BSP_RenderBatchPool_Acquire), "render_batches", "takeBatch", GAME_MEMBER(takeBatch)},
    {0xB26770, "render_states", "bindViewport", GAME_MEMBER(bindViewport)},
    {0xB404A0, "render_states", "writeTransposed", GAME_MEMBER(writeTransposed)},
    {0xB232B0, "render_states", "rewind", GAME_MEMBER(rewind)},
    {0xB49980, "render_states", "lockStream", GAME_MEMBER(lockStream)},
};
extern "C" const x32::Fn k3a_00B24A40 = GAME_MEMBER(setStreamRepeats); extern "C" void k3_00B24A40(x32::Cpu& c) { k3a_00B24A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B404A0 = GAME_MEMBER(writeTransposed); extern "C" void k3_00B404A0(x32::Cpu& c) { k3a_00B404A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B51A20 = GAME_MEMBER(constructEntry); extern "C" void k3_00B51A20(x32::Cpu& c) { k3a_00B51A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B555E0 = GAME_MEMBER(keepBatch); extern "C" void k3_00B555E0(x32::Cpu& c) { k3a_00B555E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1E870 = GAME_STDCALL(batchPool); extern "C" void k3_00B1E870(x32::Cpu& c) { k3a_00B1E870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1D5B0 = GAME_MEMBER(takeBatch); extern "C" void k3_00B1D5B0(x32::Cpu& c) { k3a_00B1D5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B51D20 = GAME_MEMBER(constructBatch); extern "C" void k3_00B51D20(x32::Cpu& c) { k3a_00B51D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B21C20 = GAME_MEMBER((::game::render::bindShader<107, &::game::render::KnownCard::pixelShader, 0x1BBC>));   /* the row's own adapter (the undecorated MSVC name is not C++: g++ refuses it) */ extern "C" void k3_00B21C20(x32::Cpu& c) { k3a_00B21C20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B21D10 = GAME_MEMBER((::game::render::bindShader<92, &::game::render::KnownCard::vertexShader, 0x1BC0>));   /* the row's own adapter (the undecorated MSVC name is not C++: g++ refuses it) */ extern "C" void k3_00B21D10(x32::Cpu& c) { k3a_00B21D10(c); }   // K3 direct target (batch 6: adapter of this module)
