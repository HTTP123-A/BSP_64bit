// batches.cpp - every frame: entries of what is to be drawn, their order, and the states that are told to the graphics card when they change.
#include "render_calls.h"

namespace game::render {
namespace {
struct Entry {
    float unknown0; Ref<Section> section; u32 unknown8; Ref<Node> model; Ref<Camera> camera;
    float distance, unknown18; u32 unknown1C; u32 orderLow, orderHigh;
};
static_assert(sizeof(Entry) == 0x28);
struct EffectOrder { u8 a[0xB0]; s32 order; u8 b[0xC0 - 0xB4]; u8 group; };
struct Batch : CountedObject { u32 unknown8; Array<Ref<Entry>> entries; };
AT(Batch, entries, 0xC);

void constructEntry(Entry* self, float unknown0, Section* section, u32 unknown8, Node* model, Camera* camera, float unknown18, float distance, u32 unknown1C) {
    constexpr int kCentre = 18;
    self->unknown0 = unknown0; self->unknown18 = unknown18; self->unknown1C = unknown1C; self->unknown8 = unknown8;
    self->section.address = addressOf(section); self->model.address = addressOf(model); self->camera.address = addressOf(camera);
    if (distance <= 0) {                                                  // nobody knows it: the depth of the centre as the camera sees it
        const auto* view = call<const Matrix*>(calls::kView, camera);
        const auto* centre = callVirtual<const Vec3*>(model, kCentre);
        distance = section->bounds[4] + (centre->x * view->right.v.z + centre->y * view->up.v.z + centre->z * view->front.v.z + view->place.v.z);
    }
    self->distance = distance;
}
Batch* constructBatch(Batch* self) {
    *self = {{0xD62064, 1}, self->unknown8, {}};
    return self;
}
void addEntry(Batch* self, Entry* entry) {
    constexpr s32 kFirstRoom = 0x100;
    if (self->entries.count == self->entries.capacity) self->entries.reserve(std::max(2 * self->entries.capacity, kFirstRoom));
    self->entries.append({addressOf(entry)});
}
void destructBatch(Batch* self) {
    self->table = 0xD62064;
    self->entries.destroy();
    call(calls::kEndCounted, self);
}
const EffectOrder& effectOf(const Entry& entry) { return *reinterpret_cast<const EffectOrder*>(entry.section->material->effect.get()); }
bool isBeforeByOrder(const Entry* a, const Entry* b) { return a->orderHigh != b->orderHigh ? a->orderHigh < b->orderHigh : a->orderLow < b->orderLow; }
bool isBeforeByDistance(const Entry* a, const Entry* b) {                 // the far ones first
    const s32 x = effectOf(*a).order, y = effectOf(*b).order;
    return x != y ? x < y : a->distance > b->distance;
}
void setOrder(Entry& entry) {                                             // effect, then texture, then group: fewest changes of state; then near to far
    constexpr u32 kNumberAt = 0x20;
    const Material& material = *entry.section->material.get();
    const u32 texture = material.textureCount > 0 && material.firstTexture ? global<u32>(material.firstTexture.address + kNumberAt) : 0;
    const EffectOrder& effect = effectOf(entry);
    const u64 order = ((static_cast<u64>(effect.order & 0x3F) << 12 | (texture & 0xFFF)) << 8) + effect.group;
    entry.orderLow = static_cast<u32>(static_cast<long long>(entry.distance));
    entry.orderHigh = static_cast<u32>(order << 5);
}
void sortBatch(Batch* self, s32 kind) {
    constexpr u32 kHowToSort = 0xB1CB30, kSort = 0xB1DCE0, kByOrder = 0xB51B00, kByDistance = 0xB51AB0;                     // the sort of the game: equal entries keep the order it gives them
    u8 isSorted[4] = {};
    u32 unknown = 0;
    call(kHowToSort, call<void*>(calls::kCommandQueue, 0), {kind, isSorted, &unknown});
    if (!isSorted[0]) return;
    if (kind == 0) for (const Ref<Entry>& entry : self->entries) setOrder(*entry.get());
    callRegisters(kSort, self->entries.begin(), self->entries.end(), {self->entries.count, kind == 0 ? kByOrder : kByDistance});
}

// ---- states: told only when they differ
struct StateBlock : CountedObject { Ref<u32> numbers; s32 count; };
struct Device {                                                           // the renderer, as these functions see it
    u8 a[0x34]; Counted<StateBlock> states; u32 b; Counted<StateBlock> samplers;
};
AT(Device, samplers, 0x3C);
template <class T> T& fieldOf(Device* self, u32 place) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(self) + place); }
constexpr u32 kGraphicsCard = 0x1A10, kSetState = 0xB24460;
template <class... A> void tellCard(Device* self, int slot, A... a) {
    const Ref<void> card = fieldOf<Ref<void>>(self, kGraphicsCard);
    callVirtual(card.get(), slot, {card, a...});
}
class OptionalGuard {                                                     // the renderer is only locked when a second thread draws
public:
    explicit OptionalGuard(Device* owner) : owner_(owner) { if (isUsed()) entered_ = call(0xB33AD0, owner) & 0xFF; }
    ~OptionalGuard() { if (isUsed()) call(0xB33B00, owner_, {entered_}); }
    OptionalGuard(const OptionalGuard&) = delete;
    OptionalGuard& operator=(const OptionalGuard&) = delete;
private:
    static bool isUsed() { return global<u8>(0x108D6DC) != 0; }
    Device* owner_;
    u32 entered_ = 0;
};
void bindStates(Device* self, StateBlock* block) {
    constexpr u32 kChanges = 0x1B94;
    if (self->states.get() == block) return;
    self->states.set(block);
    for (s32 i = 0; block && i < block->count; ++i) call(kSetState, self, {block->numbers[2 * i], block->numbers[2 * i + 1]});
    ++fieldOf<u32>(self, kChanges);
}
void bindSamplers(Device* self, StateBlock* block) {
    constexpr u32 kChanges = 0x1B9C, kSetSampler = 0xB24610;
    if (self->samplers.get() == block) return;
    self->samplers.set(block);
    for (s32 i = 0; block && i < block->count; ++i) call(kSetSampler, self, {block->numbers[3 * i], block->numbers[3 * i + 1], block->numbers[3 * i + 2]});
    ++fieldOf<u32>(self, kChanges);
}
void setStreamRepeats(Device* self, u32 stream, u32 repeats) {
    constexpr int kSetStreamSourceFreq = 102;
    const OptionalGuard guard(self);
    u32& known = fieldOf<u32>(self, 0x1780 + 16 * stream);
    if (known == repeats) return;
    known = repeats;
    tellCard(self, kSetStreamSourceFreq, stream, repeats);
}
struct Shader { u8 a[8]; u32 made; };
void bindVertexShader(Device* self, Shader* shader) {
    constexpr int kSetVertexShader = 92;
    constexpr u32 kBound = 0x1770, kChanges = 0x1BC0;
    const OptionalGuard guard(self);
    auto& bound = fieldOf<Ref<Shader>>(self, kBound);
    if (bound && shader && bound->made == shader->made) return;
    const bool hadShader = static_cast<bool>(bound);
    bound.address = addressOf(shader);
    if (!shader && !hadShader) return;
    tellCard(self, kSetVertexShader, shader ? shader->made : 0u);
    ++fieldOf<u32>(self, kChanges);
}
struct ViewportFields : CountedObject { Size corner, size; float nearest, farthest; u8 isCut, a[3]; u32 cut[4]; };
void bindViewport(Device* self, ViewportFields* viewport) {
    constexpr int kSetViewport = 47, kSetScissorRect = 75;
    constexpr u32 kBound = 0x1904, kChanges = 0x1BD0, kScissorState = 0xAE, kCutOf = 0xB1F7B0;
    struct { Size corner, size; float nearest, farthest; } place{viewport->corner, viewport->size, 0, 1};
    const OptionalGuard guard(self);
    tellCard(self, kSetViewport, &place);
    ++fieldOf<u32>(self, kChanges);
    fieldOf<u32>(self, kBound) = addressOf(viewport);
    call(kSetState, self, {kScissorState, static_cast<u32>(viewport->isCut)});
    if (viewport->isCut) tellCard(self, kSetScissorRect, call(kCutOf, viewport));
}
void writeTransposed(float* out, const float* m) { for (int i = 0; i < 16; ++i) out[i] = m[4 * (i % 4) + i / 4]; }        // shaders want their matrices in columns

// ---- streams in shared buffers
constexpr u32 kRendererAt = 0xF8D394;
struct SharedBuffer : CountedObject { Ref<Ref<CountedObject>> users; s32 count; u8 a[0xC]; u32 used; u32 unknown20, isFull; };
AT(SharedBuffer, used, 0x1C); AT(SharedBuffer, isFull, 0x24);
void rewind(SharedBuffer* self) {
    constexpr int kForgetPlace = 2;
    const OptionalGuard guard(global<Ref<Device>>(kRendererAt).get());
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
    const OptionalGuard guard(global<Ref<Device>>(kRendererAt).get());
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
    {0xB21D10, "render_states", "bindVertexShader", GAME_MEMBER(bindVertexShader)},
    {0xB26770, "render_states", "bindViewport", GAME_MEMBER(bindViewport)},
    {0xB404A0, "render_states", "writeTransposed", GAME_MEMBER(writeTransposed)},
    {0xB232B0, "render_states", "rewind", GAME_MEMBER(rewind)},
    {0xB49980, "render_states", "lockStream", GAME_MEMBER(lockStream)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
