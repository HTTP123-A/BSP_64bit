// buffers.cpp - vertex declarations, layouts and the buffers in the graphics card behind the streams.
#include "../shared/owners.h"
#include "streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
namespace card { constexpr int kRelease = 2, kLock = 11, kUnlock = 12; }
// ---- what a vertex is made of
u32 sizeOfType(s32 type) { return global<u32>(::game::exe::var::render::sizeOfTypeValue + 4 * static_cast<u32>(type)); }
void resizeParts(Array<Part>* self, s32 count) {
    if (count > self->capacity) self->reserve(count);
    for (s32 i = self->count; i < count; ++i) (*self)[i] = Part{};
    self->count = count;
}
void clearDeclaration(Declaration* self) {
    self->parts.count = 0;
    for (auto& parts : self->byMeaning) parts.count = 0;
    self->stride = 0;
}
Declaration* constructDeclaration(Declaration* self) {
    std::memset(static_cast<void*>(self), 0, sizeof(Declaration));
    self->table = ::game::exe::vtable::RenderDeclaration;
    self->users = 1;
    return self;
}
void destructDeclaration(Declaration* self) {
    self->table = ::game::exe::vtable::RenderDeclaration;
    clearDeclaration(self);
    for (int i = kMeanings - 1; i >= 0; --i) release(self->byMeaning[i].items.get());
    release(self->parts.items.get());
    call(::game::exe::fn::counted::end, self);
}
void addPart(Declaration* self, s32 type, s32 meaning, s32 offset) {
    constexpr s32 kNext = -1;
    Part part;
    part.offset = offset != kNext ? offset : static_cast<s32>(self->size);
    part.type = type;
    part.meaning = meaning;
    self->size += sizeOfType(type);
    self->parts.append(part);
    self->byMeaning[meaning].append(part);
    self->stride = 0;
    for (const Part& p : self->parts) self->stride += sizeOfType(p.type);
}

// ---- layouts: up to four declarations, one for each stream
Layout* constructLayout(Layout* self) {
    std::memset(static_cast<void*>(self), 0, offsetof(Layout, made));
    for (LayoutStream& stream : self->streams) stream.repeats = 1;
    self->table = ::game::exe::vtable::RenderLayout;
    self->users = 1;
    return self;
}
void addDeclaration(Layout* self, Declaration* declaration) {
    Counted<Declaration> held{};
    held.set(declaration);
    LayoutStream& stream = self->streams[self->count++];
    stream.declaration.set(declaration);
    stream.repeats = 1;
    stream.unknown8 = 0;
    held.set(nullptr);
}
void destructLayout(Layout* self) {
    constexpr int kForgetLayout = 17;
    self->table = ::game::exe::vtable::RenderLayout;
    callVirtual(owners::renderer<Ref<Renderer>>().get(), kForgetLayout, {self});
    for (int i = 3; i >= 0; --i) self->streams[i].declaration.set(nullptr);
    call(::game::exe::fn::counted::end, self);
}
Layout* constructMadeLayout(Layout* self, Declaration* const* declarations) {
    constructLayout(self);
    self->made.address = 0;
    self->table = ::game::exe::vtable::MadeLayout;
    call(::game::exe::fn::render::make, self, {declarations});
    return self;
}
void destructMadeLayout(Layout* self) {
    self->table = ::game::exe::vtable::MadeLayout;
    letGoOfCard(self->made);
    call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0);   // B60741: the resource support (made on first use), the answer dropped
    destructLayout(self);
}

// ---- buffers shared by many streams
template <u32 TABLE> Buffer* constructBuffer(Buffer* self) {
    std::memset(static_cast<void*>(self), 0, sizeof(Buffer));
    self->table = TABLE;
    self->users = 1;
    return self;
}
void destructBufferBase(Buffer* self) {
    self->streams.destroy();
    call(::game::exe::fn::counted::end, self);
}
template <u32 TABLE> void destructBuffer(Buffer* self) {
    self->table = TABLE;
    call(::game::exe::fn::files::bsp_resource_support_get_singleton, 0);   // B4BADB: as when it was named
    letGoOfCard(self->made);
    destructBufferBase(self);
}
// buffers of vertices and of indexes lock alike: the exe has this twice (B4BA00, B4B850), as it has unlockBuffer (B4B9D0, B4B820)
void* lockBuffer(Buffer* self, u32 size, u32 from, u32, u32* place, bool isReadOnly) {
    constexpr u32 kNoDirtyUpdate = 0x800, kReadOnly = 0x10, kNoOverwrite = 0x1000, kDiscard = 0x2000;
    const auto touchDiagnostics = [] { call(::game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, 0); };   // the game's debug checks (B4B863, B4B89F): they only make the sink
    if (static_cast<s32>(self->used + from) > static_cast<s32>(self->size)) touchDiagnostics();
    const bool isForOneFrame = (self->usage & kForOneFrame) != 0;
    u32 how = isReadOnly ? kNoDirtyUpdate | kReadOnly : kNoDirtyUpdate;
    if (isForOneFrame) {
        how = self->used != 0 ? kNoOverwrite : kDiscard;
        if (from) touchDiagnostics();
        ++self->isFull;
    }
    u32 memory = 0;
    if (self->made) tell(self->made, card::kLock, self->used + from, size, &memory, how);
    else { self->used = 0; memory = ::game::exe::var::render::nowhere; }
    *place = self->used;
    if (isForOneFrame) self->used += size + from;
    ++self->locks;
    return Ref<void>{memory}.get();
}
void unlockBuffer(Buffer* self) {
    if (!self->made) return;
    tell(self->made, card::kUnlock);
    --self->locks;
}

x32::Rep rows[] = {
    {0xB480F0, "render_buffers", "resizeParts", GAME_MEMBER(resizeParts)},
    {0xB488E0, "render_buffers", "clearDeclaration", GAME_MEMBER(clearDeclaration)},
    {0xB48AF0, "render_buffers", "constructDeclaration", GAME_MEMBER(constructDeclaration)},
    {0xB48B70, "render_buffers", "destructDeclaration", GAME_MEMBER(destructDeclaration)},
    {0xB48330, "render_buffers", "addPart", GAME_MEMBER(addPart)},
    {0xB48C00, "render_buffers", "constructLayout", GAME_MEMBER(constructLayout)},
    {0xB48A00, "render_buffers", "addDeclaration", GAME_MEMBER(addDeclaration)},
    {0xB48960, "render_buffers", "destructLayout", GAME_MEMBER(destructLayout)},
    {0xB60CB0, "render_buffers", "constructMadeLayout", GAME_MEMBER(constructMadeLayout)},
    {0xB60700, "render_buffers", "destructMadeLayout", GAME_MEMBER(destructMadeLayout)},
    {0xB4BB60, "render_buffers", "constructIndexBuffer", GAME_MEMBER(constructBuffer<0xD61E58>)},
    {0xB4BBB0, "render_buffers", "constructVertexBuffer", GAME_MEMBER(constructBuffer<0xD61E7C>)},
    {0xB4B530, "render_buffers", "destructBufferBase", GAME_MEMBER(destructBufferBase)},
    {0xB4B900, "render_buffers", "destructIndexBuffer", GAME_MEMBER(destructBuffer<0xD61E10>)},
    {0xB4BAB0, "render_buffers", "destructVertexBuffer", GAME_MEMBER(destructBuffer<0xD61E34>)},
    {0xB4B850, "render_buffers", "lockBuffer", GAME_MEMBER(lockBuffer)},
    {0xB4B820, "render_buffers", "unlockBuffer", GAME_MEMBER(unlockBuffer)},
    {0xB4BA00, "render_buffers", "lockVertexBuffer", GAME_MEMBER(lockBuffer)},
    {0xB4B9D0, "render_buffers", "unlockVertexBuffer", GAME_MEMBER(unlockBuffer)},
};
extern "C" const x32::Fn k3a_00B48330 = GAME_MEMBER(addPart); extern "C" void k3_00B48330(x32::Cpu& c) { k3a_00B48330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B48AF0 = GAME_MEMBER(constructDeclaration); extern "C" void k3_00B48AF0(x32::Cpu& c) { k3a_00B48AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B60CB0 = GAME_MEMBER(constructMadeLayout); extern "C" void k3_00B60CB0(x32::Cpu& c) { k3a_00B60CB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B4BB60 = &x32::FnT<decltype(&::game::render::constructBuffer<14032472>)>::adapt<x32::CC_THISCALL, &::game::render::constructBuffer<14032472>>; extern "C" void k3_00B4BB60(x32::Cpu& c) { k3a_00B4BB60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B4BBB0 = &x32::FnT<decltype(&::game::render::constructBuffer<14032508>)>::adapt<x32::CC_THISCALL, &::game::render::constructBuffer<14032508>>; extern "C" void k3_00B4BBB0(x32::Cpu& c) { k3a_00B4BBB0(c); }   // K3 direct target (batch 6: adapter of this module)
