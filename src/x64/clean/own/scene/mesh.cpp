// mesh.cpp - a mesh: sections (triangles with one material), streams of vertices and indices, LOD levels. Reading it from a model file, copying it, its size.
#include "../shared/owners.h"
#include "../shared/mesh_levels.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "mesh.h"
#include "textures.h"
#include <cmath>

namespace game {
namespace {
using namespace scene;
// ---- LOD levels, see mesh_levels.h. These three are the only functions that write them
MeshLevels* copyLevels(MeshLevels* self, const MeshLevels* from) { self->copy(*from); return self; }
void appendLevel(Mesh* self, const MeshLevel* level) {
    const auto before = levelsOf(self);
    std::vector<MeshLevel> all(before.begin(), before.end());
    all.push_back(*level);
    MeshLevels::of(self).set(all);
}
u32 readCount(NodeFile* file) { return call(::game::exe::fn::scene::fileReadCount, file); }
void readLevels(Mesh* mesh, NodeFile* file) {                             // as B93710: the count read, then each level appended on its own (no levels: nothing changes)
    for (u32 left = readCount(file); left > 0; --left) {
        MeshLevel level;
        level.from = file->readFloat(); level.to = file->readFloat();
        level.firstSection = std::max(static_cast<s32>(file->readNumber()), 0); level.lastSection = static_cast<s32>(file->readNumber());
        appendLevel(mesh, &level);
    }
}
void setLodValue(Mesh* self, float value) { self->lodValue = value; }

// ---- streams
enum IndexStreamFunction { kLockIndices = 3, kUnlockIndices, kIndexUse = 6, kIndexCount, kIndexFormat };
enum VertexStreamFunction { kLockVertices = 4, kUnlockVertices, kVertexUse = 7, kVertexCount, kVertexLayout };
enum RendererFunction { kFindLayout = 14, kNewVertices = 23, kNewIndices = 24 };
s32 bytesOfVertex(u32 layout) { return layout ? x32::m32(layout + 0xCC) : 0; }
// 0xB729A0 / 0xB72A70: the exe asks the stream for its count again before each lock and for the size of one element before the copy
// (a stream answers the same each time; the test's streams do not). The exe copies even when a lock gave 0; here nothing is copied then.
template <class SizeOfOne> void copyContent(Stream* from, Stream* to, int lock, int unlock, int countSlot, SizeOfOne sizeOfOne) {
    const void* source = callVirtual<const void*>(from, lock, {callVirtual<s32>(from, countSlot), 0, 0});
    void* target = to ? callVirtual<void*>(to, lock, {callVirtual<s32>(from, countSlot), 0, 0}) : nullptr;
    const s32 bytesOfOne = sizeOfOne();
    const s32 count = callVirtual<s32>(from, countSlot);
    if (source && target) std::memcpy(target, source, static_cast<u32>(count) * static_cast<u32>(bytesOfOne));   // a 32-bit product, as in the exe
    callVirtual(from, unlock);
    if (to) callVirtual(to, unlock);
}
Stream* copyIndices(Stream* self) {
    constexpr u32 kShort = 101, kLong = 102;                              // D3DFORMAT
    const u32 format = callVirtual(self, kIndexFormat), use = callVirtual(self, kIndexUse);
    const s32 count = callVirtual<s32>(self, kIndexCount);
    auto* copy = callVirtual<Stream*>(owners::renderer<Ref<Renderer>>().get(), kNewIndices, {count, use, format});
    copyContent(self, copy, kLockIndices, kUnlockIndices, kIndexCount, [&] {
        const u32 now = callVirtual(self, kIndexFormat);
        return now == kShort ? 2 : now == kLong ? 4 : 0;
    });
    return copy;
}
Stream* copyVertices(Stream* self) {
    const u32 layout = callVirtual(self, kVertexLayout), use = callVirtual(self, kVertexUse);
    const s32 count = callVirtual<s32>(self, kVertexCount);
    auto* copy = callVirtual<Stream*>(owners::renderer<Ref<Renderer>>().get(), kNewVertices, {count, use, layout});
    copyContent(self, copy, kLockVertices, kUnlockVertices, kVertexCount, [&] { return bytesOfVertex(callVirtual(self, kVertexLayout)); });
    return copy;
}
void setIndices(Mesh* self, Stream* stream) { if (self->indices.get() != stream) self->indices.set(stream); }
// the stream readVertices read last was not kept (none made, or past limits::kMaxVertexStreams). Its CompressedVertexFormatData follows it in the
// file and must be skipped whole: readPackedLayout would read it with the size of the previous stream's layout (USN05, B20.8: a 7th stream of
// pssn4nubn4ussn2if41, 128 bytes, read as the 6th's pssn4nubn4ussn2, 96; the 32 bytes left were read as the next part's name: HeapAlloc of 0x3F800001)
thread_local bool lastStreamLeftOut = false;
void readVertices(void*, Mesh* mesh, NodeFile* file) {                    // the count, the name of the layout, the bytes
    constexpr u32 kOftenWritten = 1;
    const s32 count = static_cast<s32>(readCount(file));
    OwnedString name;
    call(::game::exe::fn::scene::fileReadText, file, {&name});
    auto* layout = callVirtual<CountedObject*>(owners::renderer<Ref<Renderer>>().get(), kFindLayout, {&name});
    const s32 bytes = count * bytesOfVertex(addressOf(layout));
    auto* stream = callVirtual<Stream*>(owners::renderer<Ref<Renderer>>().get(), kNewVertices, {count, kOftenWritten, layout});
    letGo(reinterpret_cast<ResourceItem*>(layout));
    void* place = stream ? callVirtual<void*>(stream, kLockVertices, {count, 0, 0}) : nullptr;
    if (place) call(::game::exe::fn::scene::readBytes, file, {place, bytes});
    if (!place || sameName(name, "rope.mvfm")) file->skip();              // a rope has more bytes than its layout says
    lastStreamLeftOut = true;
    if (!stream) return;
    callVirtual(stream, kUnlockVertices);
    lastStreamLeftOut = !mesh_streams::put(mesh, mesh->vertexStreams, stream);   // past limits::kMaxVertexStreams: logged and left out (the exe wrote over the count)
    letGo(reinterpret_cast<ResourceItem*>(stream));
}
void readPackedLayout(void*, Mesh* mesh, NodeFile* file) {                // how the numbers of the last stream were made smaller
    constexpr u32 kBytesOfElement = 32;
    // as the game: the last stream (guard: a mesh without one leaves this part out, the exe calls through address 0), new[] of the 32-byte elements (an overflow asks for all), the stream read again
    const auto lastStream = [mesh] { return call<Stream*>(::game::exe::fn::effects::vertexStream, mesh, {call(::game::exe::fn::scene::streamCount, mesh) - 1}); };
    if (lastStreamLeftOut) {                                              // its stream was left out: not the previous stream's packing, and read past whole
        lastStreamLeftOut = false;
        x32::glog("mesh streams: CompressedVertexFormatData of a stream left out is skipped (file %s)",
                  mesh_streams::ReadingFile::name() ? mesh_streams::ReadingFile::name() : "(not known)");
        return file->skip();
    }
    Stream* const stream = lastStream();
    if (!stream) return file->skip();
    const u32 elements = call(::game::exe::fn::scene::elements, callVirtual(stream, kVertexLayout));
    const u64 wanted = static_cast<u64>(elements) * kBytesOfElement;
    void* packing = call<void*>(::game::exe::fn::memory::takeBytes, 0, {wanted > 0xFFFFFFFFull ? 0xFFFFFFFFu : static_cast<u32>(wanted)});
    call(::game::exe::fn::scene::readBytes, file, {packing, elements * kBytesOfElement});
    call(::game::exe::fn::scene::setPacking, lastStream(), {packing});                           // the stream keeps it
}

// ---- materials
void readLight(void*, CountedObject* material, NodeFile* file) {
    for (u32 left = readCount(file); left > 0; --left) {
        const u32 place = readCount(file);
        float light[17];                                                  // B17840, B93390 and B179D0 use 68 bytes (four colours and a power)
        call(::game::exe::fn::scene::beginLight, light);
        callRegisters(::game::exe::fn::scene::readLight, file, light);
        call(::game::exe::fn::scene::setLight, material, {place, light});
    }
}
void readTexture(void*, CountedObject* material, NodeFile* file) {        // as B93D30: the game's reader all the way; the name read into a String that is freed at the end
    String name;
    call(::game::exe::fn::scene::fileReadText, file, {&name});
    Texture* texture = loadTexture(name);
    if (!texture) {                                                       // memreview: the file is there but is no picture (a missing one is error.tga already): the exe wrote at address 4
        x32::glog("texture \"%s\" is no picture that can be read, error.tga is shown", name.text());
        OwnedString missing{"error.tga"};
        texture = loadTexture(missing);
    }
    const u32 slot = readCount(file);
    call(::game::exe::fn::material::setTextureSlot, material, {slot, texture});
    while (call<bool>(::game::exe::fn::scene::fileHasMore, file)) {
        Ref<FilePart> part;                                               // the exe keeps the part in a word of its own (a NodeFile)
        call(::game::exe::fn::scene::fileOpenPart, file, {&part});
        if (part->name.characters && compareNames(part->name.characters.get(), "TextureAddress") == 0)
            for (int i = 0; i < 3; ++i) call(::game::exe::fn::scene::fileReadCount, &part);   // the game does not use them
        else call(::game::exe::fn::scene::fileSkip, &part);
        call(::game::exe::fn::scene::fileClosePart, &part);
    }
    Ref<CountedObject> used; used.address = addressOf(texture);
    if (texture && _InterlockedDecrement(reinterpret_cast<WinLong*>(&used->users)) == 0) callVirtual(used.get(), 0);
    name.destroy();
}

// ---- sections and other fields
template <class T> void keep(Counted<T>& place, const Counted<T>& from) { if (place.address != from.address) place.set(from.get()); }
Section* assignSection(Section* self, const Section* from) {
    self->isVisible = from->isVisible;
    std::copy(std::begin(from->numbers), std::end(from->numbers), self->numbers);
    keep(self->material, from->material);
    self->sphere = from->sphere;
    self->distance = from->distance;
    keep(self->next, from->next);
    self->unknown54 = from->unknown54;
    for (s32 i = 0; i < self->streamCount && i < 4; ++i) {
        auto& slot = self->streams[i];
        if (auto* stream = slot.get()) {
            if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&stream->users)) == 0) callVirtual(stream, 0);
            slot.address = 0;
        }
    }
    self->streamCount = 0;
    for (s32 i = 0; i < from->streamCount && i < 4; ++i) {
        auto* stream = from->streams[i].get();
        _InterlockedIncrement(reinterpret_cast<WinLong*>(&stream->users));
        setRef(self->streams[self->streamCount], stream);
        ++self->streamCount;
    }
    keep(self->layout, from->layout);
    keep(self->generator, from->generator);
    return self;
}
Section* beginSection(Section* self) {
    *self = {};
    self->table = ::game::exe::vtable::RenderSection;
    self->users = 1;
    return self;
}
Section* copySection(Section* self, const Section* from) { return assignSection(beginSection(self), from); }
Section* constructSection(Section* self, CountedObject* material, u32 t0, u32 t1, u32 t2, u32 t3, u32 t4, u32 t5, const Sphere* sphere, u32) {
    beginSection(self);
    const u32 triangles[] = {t0, t1, t2, t3, t4, t5};
    std::copy(std::begin(triangles), std::end(triangles), self->numbers);
    self->material.set(material);
    self->sphere = *sphere;
    self->isVisible = 1;
    return self;
}
void appendSection(Mesh* self, Section* section) {
    if (self->sections.count == self->sections.capacity) self->sections.reserve(std::max(4, 2 * self->sections.capacity));
    self->sections.append({addressOf(section)});
    _InterlockedIncrement(reinterpret_cast<WinLong*>(&section->users));
}
void appendWeightMap(Mesh* self, const String* name) { call(::game::exe::fn::stringArray::append, &self->weightMaps, {name}); }   // B73D50 jumps to the vector's append (4CDC20)

// ---- size
void findSphere(Mesh* self) {                                             // around the box of all vertices
    constexpr int kPosition = 0, kThreeFloats = 2;
    constexpr float kFarOut = 1.0e11f;
    if (self->sphereKnown) return;
    Box size{{kFarOut, kFarOut, kFarOut}, {-kFarOut, -kFarOut, -kFarOut}};
    for (s32 i = 0; i < self->vertexStreams; ++i) {
        auto* stream = static_cast<Stream*>(mesh_streams::at(self, i));
        if (!stream) continue;
        const u32 layout = callVirtual(stream, kVertexLayout);
        if (call(::game::exe::fn::render::typeOf, layout, {kPosition, 0}) != kThreeFloats) continue;
        const s32 offset = call<s32>(::game::exe::fn::render::offsetOf, layout, {kPosition, 0}), bytes = bytesOfVertex(layout);
        const u8* vertex = callVirtual<const u8*>(stream, kLockVertices, {0, 0, 0});
        if (!vertex) continue;
        vertex += offset;
        for (s32 corner = 0; corner < callVirtual<s32>(stream, kVertexCount); ++corner, vertex += bytes) include(size, *reinterpret_cast<const Vec3*>(vertex));
        callVirtual(stream, kUnlockVertices);
    }
    const Vec3 half{(size.high.x - size.low.x) * 0.5f, (size.high.y - size.low.y) * 0.5f, (size.high.z - size.low.z) * 0.5f};
    self->sphere = {{size.low.x + half.x, size.low.y + half.y, size.low.z + half.z}, std::sqrt(half.x * half.x + half.y * half.y + half.z * half.z)};
    self->sphereKnown = 1;
}

// ---- end and copy (0xB73E60, 0xB73F50: they walked the stream slots by the count, so they had to become C++ for limits::kMaxVertexStreams)
template <class T> void release(Counted<T>& place) { place.set(nullptr); }
void destructMesh(Mesh* self) {
    self->table = ::game::exe::vtable::Mesh;
    release(self->indices);
    mesh_streams::releaseAll(self);
    call(::game::exe::fn::mesh::forgetSections, self);
    call(::game::exe::fn::stringArray::resize, &self->weightMaps, {0});
    call(::game::exe::fn::crt::free, 0, {self->weightMaps.items});
    call(::game::exe::fn::sectionArray::resize, &self->sections, {0});
    call(::game::exe::fn::crt::free, 0, {self->sections.items});
    self->table = ::game::exe::vtable::CountedObject;
    call(::game::exe::fn::counted::end, self);
}
void copyMesh(const Mesh* self, Mesh* to, u32 flags) {                    // into a mesh just made; flags: MeshCopy, a part that is not copied is shared
    to->lodValue = self->lodValue;
    copyLevels(&MeshLevels::of(to), &MeshLevels::of(const_cast<Mesh*>(self)));
    if (flags & kCopyIndices) {
        if (self->indices) {
            Stream* copy = copyIndices(self->indices.get());
            setIndices(to, copy);
            letGo(copy);
        } else release(to->indices);
    } else to->indices.set(self->indices.get());
    for (s32 i = 0; i < self->vertexStreams; ++i) {
        auto* stream = static_cast<Stream*>(mesh_streams::at(self, i));
        if (flags & kCopyVertices) {
            Stream* copy = stream ? copyVertices(stream) : nullptr;
            mesh_streams::put(to, i, copy);
            letGo(copy);
        } else mesh_streams::put(to, i, stream);
    }
    for (s32 k = 0; k < self->sections.count; ++k) {
        void* memory = call<void*>(::game::exe::fn::section::take, 0x60);
        Section* section = memory ? copySection(static_cast<Section*>(memory), self->sections[k].get()) : nullptr;
        if (!section) continue;                                           // the exe went on with a null section and crashed
        if (flags & kCopyMaterials) {
            void* place = call<void*>(::game::exe::fn::material::take, 0x110);
            auto* material = place ? call<CountedObject*>(::game::exe::fn::material::copyConstruct, place, {section->material.get()}) : nullptr;
            call(::game::exe::fn::section::setMaterial, section, {material});
            letGo(material);
        }
        appendSection(to, section);
        letGo(reinterpret_cast<CountedObject*>(section));
    }
    to->sphereKnown = self->sphereKnown;
    if (self->sphereKnown) to->sphere = self->sphere;
    to->boxKnown = self->boxKnown;
    if (self->boxKnown) to->box = self->box;
    call(::game::exe::fn::stringArray::resize, &to->weightMaps, {0});
    call(::game::exe::fn::stringArray::reserve, &to->weightMaps, {self->weightMaps.count});
    for (s32 i = 0; i < self->weightMaps.count; ++i) call(::game::exe::fn::stringArray::append, &to->weightMaps, {&self->weightMaps[i]});
}

// ---- the item of a model file that holds a mesh
struct MeshItem : ResourceItem { Counted<Mesh> mesh; u32 use; };
template <u32 TABLE> MeshItem* constructItem(MeshItem* self, Mesh* mesh, u32 use) {
    call(::game::exe::fn::physics::startResource, self);
    self->table = TABLE;
    self->mesh.address = 0;
    self->mesh.set(mesh);
    self->use = use;
    return self;
}
template <u32 TYPES> bool isItemKind(void*, u32 type) {                   // its own type and the three it is built on
    const u32* types = x32::gp<u32>(TYPES);
    return std::find(types, types + 4, type) != types + 4;
}

#define ROW(VA, NAME, ...) {VA, "scene_mesh", NAME, GAME_MEMBER((__VA_ARGS__))},
x32::Rep rows[] = {
    ROW(0xB72BD0, "copyLevels", copyLevels)
    ROW(0xB73270, "appendLevel", appendLevel)
    {0xB93710, "scene_mesh", "readLevels", GAME_STDCALL(readLevels)},
    ROW(0xB72710, "setLodValue", setLodValue)
    ROW(0xB729A0, "copyIndices", copyIndices)
    ROW(0xB72A70, "copyVertices", copyVertices)
    ROW(0xB73B70, "setIndices", setIndices)
    ROW(0xB93E60, "readVertices", readVertices)
    ROW(0xB93800, "readPackedLayout", readPackedLayout)
    ROW(0xB937A0, "readLight", readLight)
    ROW(0xB93D30, "readTexture", readTexture)
    ROW(0xB861D0, "assignSection", assignSection)
    ROW(0xB85EF0, "copySection", copySection)
    ROW(0xB860E0, "constructSection", constructSection)
    ROW(0xB73C60, "appendSection", appendSection)
    ROW(0xB73D50, "appendWeightMap", appendWeightMap)
    ROW(0xB734D0, "findSphere", findSphere)
    ROW(0xB73E60, "destructMesh", destructMesh)
    ROW(0xB73F50, "copyMesh", copyMesh)
    ROW(0xB93980, "constructItem", constructItem<0xD6375C>)
    ROW(0xB93A00, "constructItem", constructItem<0xD63780>)
    ROW(0xB939C0, "isItemKind", isItemKind<0x1090454>)
    ROW(0xB93A40, "isItemKind", isItemKind<0x1090468>)
};
extern "C" const x32::Fn k3a_00B73B70 = (GAME_MEMBER((setIndices))); extern "C" void k3_00B73B70(x32::Cpu& c) { k3a_00B73B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B73C60 = (GAME_MEMBER((appendSection))); extern "C" void k3_00B73C60(x32::Cpu& c) { k3a_00B73C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B93D30 = (GAME_MEMBER((readTexture))); extern "C" void k3_00B93D30(x32::Cpu& c) { k3a_00B93D30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
extern "C" const x32::Fn k3a_00B937A0 = GAME_MEMBER((game::readLight)); extern "C" void k3_00B937A0(x32::Cpu& c) { k3a_00B937A0(c); }   // K3 direct target (17/12 lane B: rebound from generated_render/xrenderb61c70e_01.cpp, the row replace_install uses since lane E2 pinned the auto text off)
