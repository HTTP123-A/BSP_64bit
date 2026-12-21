// streams.cpp - streams of vertices and indexes in buffers of the graphics card: making them, keeping them while the card is lost, copies.
#include "../shared/owners.h"
#include "streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
enum Kind : u32 { kVertices = 6, kIndexes = 7 };
namespace card { constexpr int kCreateVertexBuffer = 26, kCreateIndexBuffer = 27, kCreateDeclaration = 86; }
bool isForOneFrame(u32 usage) { return (usage & 0xF000) == kForOneFrame; }
u32 sizeOfIndex(u32 format) { return format == kIndex16 ? 2 : format == kIndex16 + 1 ? 4 : 0; }
Guard lockStreams() { return Guard(reinterpret_cast<Lock*>(owners::renderer<Ref<Device>>().get()->streamLock)); }

struct Answer { CardObject made; u32 error; };
Answer createBuffer(u32 size, u32 usage, Kind kind, u32 format) {
    u32 memory = 0;
    const u32 how = cardUsage(usage, kind, &memory);
    Answer answer{};
    const CardObject maker = owners::renderer<Ref<Device>>().get()->card;
    if (kind == kVertices) answer.error = tell(maker, card::kCreateVertexBuffer, size, how, 0u, memory, &answer.made, 0u);
    else answer.error = tell(maker, card::kCreateIndexBuffer, size, how, format, memory, &answer.made, 0u);
    return answer;
}
CardObject createBufferSurely(u32 size, u32 usage, Kind kind, u32 format) {                                                 // when the card is broken it is made new, once; not when only memory is short
    constexpr u32 kNoCardMemory = 0x8876017C, kNoMemory = 0x8007000E;
    const Answer first = createBuffer(size, usage, kind, format);
    if (first.made || first.error == 0 || first.error == kNoCardMemory || first.error == kNoMemory) return first.made;
    call(::game::exe::fn::render::recreate, owners::renderer<Ref<Device>>().get());
    return createBuffer(size, usage, kind, format).made;
}
// A buffer with memory of its own. Not the constructors B4BBB0 and B4BB60: theirs is the kind that lives in a pool and is given back to the pool at its end.
Buffer* newBuffer(u32 table) {
    auto* made = static_cast<Buffer*>(allocate(sizeof(Buffer)));
    std::memset(static_cast<void*>(made), 0, sizeof(Buffer));
    made->table = table;
    made->users = 1;
    return made;
}
void give(Buffer* to, CardObject made, u32 usage, u32 size) {
    callVirtual(to, buffer::kTake, {made, usage, size});
    letGoOfCard(made);
}
void replaceHandle(Buffer* self, CardObject made) {
    constexpr int kAddRef = 1;
    CardObject old = self->made;
    if (old.address == made.address) return;
    self->made = made;
    if (made) tell(made, kAddRef);
    letGoOfCard(old);
}
void take(Buffer* self, CardObject made, u32 usage, u32 size) {
    self->usage = usage;
    self->size = size;
    replaceHandle(self, made);
    OwnedString name("Vertex or Index Buffer");
    OwnedString copy(name.view());
    call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0);
}
template <Kind KIND> void createAgain(Buffer* self, CardObject maker) {
    u32 memory = maker.address;
    const u32 how = cardUsage(self->usage, KIND, &memory);
    CardObject made{};
    if (KIND == kVertices) tell(maker, card::kCreateVertexBuffer, self->size, how, 0u, memory, &made, 0u);
    else tell(maker, card::kCreateIndexBuffer, self->size, how, static_cast<u32>(kIndex16), memory, &made, 0u);
    replaceHandle(self, made);
    letGoOfCard(made);
}

// ---- the card is lost: what is in its buffers waits in memory
template <class STREAM> void keepBytes(STREAM* self) {
    Buffer* buffer = self->buffer.get();
    if (isForOneFrame(self->usage) || !buffer || callVirtual(buffer, buffer::kMadeOf) == 0) return;
    const u32 size = callVirtual(buffer, buffer::kSizeOf);
    setRef(self->kept, static_cast<u8*>(allocate(size)));
    std::memcpy(self->kept.get(), lockWhole(buffer), size);
    callVirtual(buffer, buffer::kUnlock);
    call(::game::exe::fn::render::lose, buffer);
}
template <class STREAM> void bringBack(STREAM* self, u32 size, Kind kind, u32 format) {
    Buffer* buffer = self->buffer.get();
    if (isForOneFrame(self->usage) || !buffer || callVirtual(buffer, buffer::kMadeOf) != 0) return;
    give(buffer, createBuffer(size, self->usage, kind, format).made, self->usage, size);
    if (void* bytes = lockWhole(buffer)) std::memcpy(bytes, self->kept.get(), callVirtual(buffer, buffer::kSizeOf));
    callVirtual(buffer, buffer::kUnlock);
    release(self->kept.get());
    self->kept.address = 0;
}
void bringBackVertices(CardVertices* self) { bringBack(self, self->buffer ? self->declaration->stride * self->count : 0, kVertices, 0); }
void bringBackIndexes(CardIndexes* self) { bringBack(self, self->count * sizeOfIndex(self->format), kIndexes, self->format); }

// ---- streams
VertexData* constructData(VertexData* self, Declaration* declaration) {
    enum Meaning { kPosition = 0, kNormal = 3, kPicture = 5, kColour = 10 };
    const auto find = [&](PartPlace& place, Meaning meaning) {
        place.offset = -1;
        place.part = 0;
        if ((call(::game::exe::fn::render::has, declaration, {meaning, 0}) & 0xFF) == 0) return;
        place = {static_cast<s32>(call(::game::exe::fn::render::offsetOf, declaration, {meaning, 0})), static_cast<s32>(call(::game::exe::fn::render::typeOf, declaration, {meaning, 0})), static_cast<s32>(call(::game::exe::fn::render::partOf, declaration, {meaning, 0}))};
    };
    self->table = ::game::exe::vtable::VertexBase;
    self->users = 1;
    self->number = global<u32>(::game::exe::var::render::numbers)++;
    self->ranges.address = self->bytes.address = self->unknown4C.address = 0;
    self->stride = declaration->stride;
    self->unknown54 = 2;
    find(self->place, kPosition);
    find(self->normal, kNormal);
    find(self->picture, kPicture);
    self->colour = -1;
    std::fill(std::begin(self->unknown38), std::end(self->unknown38), -1);
    if ((call(::game::exe::fn::render::has, declaration, {kColour, 0}) & 0xFF) != 0 && call(::game::exe::fn::render::sizeOf2, declaration, {kColour, 0}) == 4) self->colour = static_cast<s32>(call(::game::exe::fn::render::offsetOf, declaration, {kColour, 0}));
    return self;
}
void destructData(VertexData* self) {
    self->table = ::game::exe::vtable::VertexBase;
    self->unknown4C.set(nullptr);
    release(self->ranges.get());
    self->ranges.address = 0;
    call(::game::exe::fn::counted::end, self);
}
CardVertices* constructVertices(CardVertices* self, u32 count, Declaration* declaration, u32 usage) {
    constructData(self, declaration);
    self->table = ::game::exe::vtable::RenderVertex;
    self->buffer.address = self->declaration.address = self->kept.address = self->room = 0;
    const OptionalGuard guard(owners::renderer<Ref<Device>>().get());
    if (isForOneFrame(usage)) {
        constexpr s32 kNotYet = -1;
        self->buffer.set(reinterpret_cast<Buffer*>(owners::renderer<Ref<Device>>().get()->vertexBuffer.get()));
        const Guard streams = lockStreams();
        call(::game::exe::fn::render::addUser, self->buffer, {self});
        self->start = kNotYet;
    } else {
        const u32 size = declaration->stride * count;
        const CardObject made = createBufferSurely(size, usage, kVertices, 0);
        self->buffer.address = addressOf(newBuffer(::game::exe::vtable::VertexBuffer));
        give(self->buffer.get(), made, usage, size);
        self->start = 0;
    }
    self->count = count;
    self->usage = usage;
    self->declaration.set(declaration);
    return self;
}
CardVertices* constructSharing(CardVertices* self, u32 count, Declaration* declaration, Buffer* buffer, u32 start) {                // a part of a buffer that is there already
    constructData(self, declaration);
    self->table = ::game::exe::vtable::RenderVertex;
    self->buffer.address = self->declaration.address = self->kept.address = self->room = 0;
    self->count = count;
    self->usage = 1;
    self->declaration.set(declaration);
    self->buffer.set(buffer);
    self->start = static_cast<s32>(start);
    call(::game::exe::fn::render::remember2, owners::renderer<Ref<Device>>().get(), {self});
    return self;
}
void destructVertices(CardVertices* self) {
    self->table = ::game::exe::vtable::RenderVertex;
    {
        const OptionalGuard guard(owners::renderer<Ref<Device>>().get());
        if (isForOneFrame(self->usage)) {
            const Guard streams = lockStreams();
            call(::game::exe::fn::render::removeUser, self->buffer, {self});
        }
        call(::game::exe::fn::render::forget2, owners::renderer<Ref<Device>>().get(), {self});
        self->declaration.set(nullptr);
        self->buffer.set(nullptr);
    }
    destructData(self);
}
void unlockVertices(CardVertices* self) {
    const OptionalGuard guard(owners::renderer<Ref<Device>>().get());
    if (self->buffer) callVirtual(self->buffer.get(), buffer::kUnlock);
    self->bytes.address = 0;
}
CardIndexes* constructIndexes(CardIndexes* self, u32 count, u32 format, u32 usage) {
    self->table = ::game::exe::vtable::RenderIndex;
    self->users = 1;
    self->buffer.address = self->kept.address = self->unknown20 = 0;
    const OptionalGuard guard(owners::renderer<Ref<Device>>().get());
    const u32 size = count * sizeOfIndex(format);
    const CardObject made = createBufferSurely(size, usage, kIndexes, format);
    self->buffer.address = addressOf(newBuffer(::game::exe::vtable::IndexBuffer));
    give(self->buffer.get(), made, usage, size);
    self->unknownC = 0;
    self->usage = usage;
    self->count = count;
    self->format = format;
    return self;
}

// ---- copies, through the functions every stream has
struct StreamSlots { int make, lock, unlock, usage, count, format; };
constexpr StreamSlots kVertexSlots{23, 4, 5, 7, 8, 9}, kIndexSlots{24, 3, 4, 6, 7, 8};
template <const StreamSlots& SLOTS> CountedObject* copy(CountedObject* self) {
    const u32 count = callVirtual(self, SLOTS.count), format = callVirtual(self, SLOTS.format);
    auto* made = callVirtual<CountedObject*>(owners::renderer<Ref<Renderer>>().get(), SLOTS.make, {count, callVirtual(self, SLOTS.usage), format});
    const void* from = callVirtual<const void*>(self, SLOTS.lock, {count, 0, 0});
    void* to = callVirtual<void*>(made, SLOTS.lock, {count, 0, 0});
    const u32 size = SLOTS.make == kVertexSlots.make ? Ref<Declaration>{format}->stride : sizeOfIndex(format);
    std::memcpy(to, from, static_cast<size_t>(size) * count);
    callVirtual(self, SLOTS.unlock);
    callVirtual(made, SLOTS.unlock);
    return made;
}

// ---- layouts on the card
struct CardPart { u16 stream, offset; u8 type, method, meaning, which; };
static_assert(sizeof(CardPart) == 8);
void createLayout(Layout* self, const Declaration* const* declarations, s32 count) {
    constexpr int kMostParts = 64;
    constexpr CardPart kEnd{0xFF, 0, 17, 0, 0, 0};
    CardPart parts[kMostParts + 1];
    int made = 0;
    u8 whichOf[kMeanings] = {};
    for (s32 i = 0; i < count; ++i) for (const Part& part : declarations[i]->parts) {
        if (made < kMostParts) parts[made++] = {static_cast<u16>(i), static_cast<u16>(part.offset), static_cast<u8>(part.type), static_cast<u8>(part.method), static_cast<u8>(part.meaning), whichOf[part.meaning]++};
    }
    parts[made] = kEnd;
    tell(owners::renderer<Ref<Device>>().get()->card, card::kCreateDeclaration, parts, &self->made);
    call(::game::exe::fn::render::strideOf, self);
}
struct Declarations { Ref<Declaration> all[4]; s32 count; };
void createFrom(Layout* self, const Declarations* from) {
    if (u32(self->count) > kCardStreams) return;
    const s32 count = std::min(from->count, kCardStreams - self->count);
    const Declaration* all[kCardStreams] = {};
    for (s32 i = 0; i < count; ++i) {
        call(::game::exe::fn::render::add2, self, {from->all[i]});
        all[i] = from->all[i].get();
        call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0);   // B60912: the game names each part for its debug tools; only the support object is made
    }
    createLayout(self, all, count);
}
void createIfMissing(Layout* self) {
    if (self->made || u32(self->count) > kCardStreams) return;
    const Declaration* all[kCardStreams] = {};
    for (s32 i = 0; i < self->count; ++i) all[i] = self->streams[i].declaration.get();
    createLayout(self, all, self->count);
}
void loseLayout(Layout* self) {                                          // B600B0: AddRef + Release of a copy first, then the release (as dropHandle B3D7C0)
    constexpr int kAddRef = 1, kRelease = 2;
    if (self->made) { tell(self->made, kAddRef); tell(self->made, kRelease); }
    letGoOfCard(self->made);
}
LayoutStream* constructLayoutStream(LayoutStream* self) { return self->declaration.address = 0, self->repeats = 1, self->unknown8 = 0, self; }

// ---- a model from code: its vertices are written later
Model* makeModel(const String* name, const String* format, const String* effect, u32 kind, u32 vertices, u32 triangles, u32 indexes) {
    constexpr int kMakeIndexes = 24, kNameFormat = 14;
    constexpr u32 kManyVertices = 0xFFFF;
    void* memory = call<void*>(::game::exe::fn::menu::allocateNode, 0x184);
    auto* model = memory ? call<Model*>(::game::exe::fn::effects::generatedModel, memory, {name}) : nullptr;
    Geometry* geometry = newGeometry();
    call(::game::exe::fn::menu::setMesh, model, {0, geometry, -1.0f, -1.0f});
    auto* parts = callVirtual<CountedObject*>(owners::renderer<Ref<Renderer>>().get(), kNameFormat, {format});
    auto* stream = callVirtual<CountedObject*>(owners::renderer<Ref<Renderer>>().get(), 23, {vertices, vertices != 0 ? 1u : static_cast<u32>(kForOneFrame), parts});
    if (--parts->users == 0) callVirtual(parts, 0);
    call(::game::exe::fn::menu::setCorners, geometry, {0, stream});
    if (--stream->users == 0) callVirtual(stream, 0);
    auto* material = call<Material*>(::game::exe::fn::menu::createMaterial, effect);
    if (indexes != 0) call(::game::exe::fn::menu::setNumbers, geometry, {callVirtual(owners::renderer<Ref<Renderer>>().get(), kMakeIndexes, {indexes, 1, vertices > kManyVertices ? kIndex16 + 1 : kIndex16})});
    Section* section = call<Section*>(::game::exe::fn::menu::createSection, 0);
    auto* numbers = reinterpret_cast<u32*>(section);
    numbers[2] = kind; numbers[3] = 0; numbers[4] = vertices; numbers[5] = 0; numbers[6] = triangles;
    call(::game::exe::fn::menu::rebuildLayout, section, {geometry});
    call(::game::exe::fn::section::setMaterial, section, {material});
    call(::game::exe::fn::menu::appendSection, geometry, {section});
    for (CountedObject* one : {static_cast<CountedObject*>(material), static_cast<CountedObject*>(section), static_cast<CountedObject*>(geometry)}) if (one && --one->users == 0) callVirtual(one, 0);
    return model;
}

x32::Rep rows[] = {
    {0xB49180, "render_streams", "createIndexBufferAgain", GAME_MEMBER(createAgain<kIndexes>)},
    {0xB492B0, "render_streams", "createVertexBufferAgain", GAME_MEMBER(createAgain<kVertices>)},
    {0xB4C250, "render_streams", "takeIndexBuffer", GAME_MEMBER(take)},
    {0xB4C370, "render_streams", "takeVertexBuffer", GAME_MEMBER(take)},
    {0xB49D00, "render_streams", "keepVertices", GAME_MEMBER(keepBytes<CardVertices>)},
    {0xB49F80, "render_streams", "keepIndexes", GAME_MEMBER(keepBytes<CardIndexes>)},
    {0xB49DC0, "render_streams", "bringBackVertices", GAME_MEMBER(bringBackVertices)},
    {0xB4A040, "render_streams", "bringBackIndexes", GAME_MEMBER(bringBackIndexes)},
    {0xB61E20, "render_streams", "constructData", GAME_MEMBER(constructData)},
    {0xB62010, "render_streams", "destructData", GAME_MEMBER(destructData)},
    {0xB4BC00, "render_streams", "constructVertices", GAME_MEMBER(constructVertices)},
    {0xB4A9B0, "render_streams", "constructSharing", GAME_MEMBER(constructSharing)},
    {0xB4B5D0, "render_streams", "destructVertices", GAME_MEMBER(destructVertices)},
    {0xB49A80, "render_streams", "unlockVertices", GAME_MEMBER(unlockVertices)},
    {0xB4BF30, "render_streams", "constructIndexes", GAME_MEMBER(constructIndexes)},
    {0xB72A70, "render_streams", "copyVertices", GAME_MEMBER(copy<kVertexSlots>)},
    {0xB729A0, "render_streams", "copyIndexes", GAME_MEMBER(copy<kIndexSlots>)},
    {0xB60790, "render_streams", "createFrom", GAME_MEMBER(createFrom)},
    {0xB60A10, "render_streams", "createIfMissing", GAME_MEMBER(createIfMissing)},
    {0xB600B0, "render_streams", "loseLayout", GAME_MEMBER(loseLayout)},
    {0xB47640, "render_streams", "constructLayoutStream", GAME_MEMBER(constructLayoutStream)},
    {0xB4C700, "render_streams", "makeModel", GAME_REGISTERS(makeModel)},
};
extern "C" const x32::Fn k3a_00B4A9B0 = GAME_MEMBER(constructSharing); extern "C" void k3_00B4A9B0(x32::Cpu& c) { k3a_00B4A9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B600B0 = GAME_MEMBER(loseLayout); extern "C" void k3_00B600B0(x32::Cpu& c) { k3a_00B600B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
