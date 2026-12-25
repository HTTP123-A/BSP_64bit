// geometry.cpp - sections (one draw call each) and geometry: what they are made of; materials and their numbers; targets of a camera.
#include "../shared/owners.h"
#include "render_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/mesh_streams.h"
#include "../exe/addresses.h"

namespace game::render {
namespace {
// ---- sections
struct WholeSection : Section { u32 unknown54; u8 isIndexed, a[3]; Counted<CountedObject> unknown5C; Counted<CountedObject>& unknown38() { return *reinterpret_cast<Counted<CountedObject>*>(&bounds[5]); } };
AT(WholeSection, isIndexed, 0x58);
Section* constructSection(WholeSection* self) {
    constexpr u32 kSize = 0x60;
    std::memset(static_cast<void*>(self), 0, kSize);
    self->table = ::game::exe::vtable::RenderSection;
    self->users = 1;
    self->primitive = kTriangleList;
    self->bounds[0] = self->bounds[1] = self->bounds[2] = self->bounds[4] = 0;
    self->bounds[3] = 1e10f;
    self->isIndexed = 1;
    return self;
}
Section* createSection() {
    auto* section = call<WholeSection*>(::game::exe::fn::section::take, 0);
    return section ? constructSection(section) : nullptr;
}
void setMaterial(Section* self, Material* material) { self->material.set(material); }
void setLayout(Section* self, VertexLayout* layout) { self->layout.set(layout); }
void setSectionStream(Section* self, s32 i, VertexStream* stream) { self->streams[i].set(stream); }
void addStream(Section* self, VertexStream* stream) {                    // a missing stream (mesh_streams logged it) or a fifth one is left out
    if (!stream) return;
    if (self->streamCount < 0 || self->streamCount >= limits::kMaxSectionStreams) {
        x32::glog("mesh streams: a drawn part names more than %d streams; the stream is left out", limits::kMaxSectionStreams);
        return;
    }
    Counted<VertexStream>& place = self->streams[self->streamCount++];
    place.address = 0;                                                    // the game does not let go of what stood here
    place.set(stream);
}
void clearStreams(Section* self) {
    for (s32 i = 0; i < self->streamCount; ++i) self->streams[i].set(nullptr);
    self->streamCount = 0;
}
void emptySection(Section* self) {
    self->material.set(nullptr);
    for (u32 i = 0; i < self->streamCount; ++i) self->streams[i].set(nullptr);                                               // the number stays: the section is at its end
    self->layout.set(nullptr);
}
void destructSection(WholeSection* self) {
    self->table = ::game::exe::vtable::RenderSection;
    self->unknown38().set(nullptr);
    self->unknown5C.set(nullptr);
    emptySection(self);
    call(::game::exe::fn::counted::end, self);
}
void rebuildLayout(Section* self, Geometry* from) {                       // after the streams of the geometry changed
    constexpr int kDeclarationOf = 9;
    if (self->layout) {
        clearStreams(self);
        self->layout.set(nullptr);
    }
    if (self->streamCount == 0 && mesh_streams::count(from) > 0) addStream(self, static_cast<VertexStream*>(mesh_streams::at(from, 0)));
    // the exe's frame: four declarations, then the counter of its loop, which the renderer reads as their count (B8661D); a count
    // below 1 asks for none, more than four (never in the game's data) stop at four instead of writing over the frame
    u32 declarations[5] = {};
    for (s32 i = 0; i < self->streamCount && i < limits::kMaxSectionStreams; ++i) {
        declarations[i] = callVirtual(self->streams[i].get(), kDeclarationOf);
        declarations[4] = static_cast<u32>(i + 1);
    }
    self->layout.address = callVirtual(owners::renderer<Ref<Renderer>>().get(), 16, {declarations});
}
u8 isIndexed(WholeSection* self) { return self->isIndexed; }

// ---- geometry
struct WholeGeometry : Geometry {
    struct Bounds { u8 isKnown, a[3]; Vec4 sphere; };
    Bounds& bounds() { return *reinterpret_cast<Bounds*>(reinterpret_cast<u8*>(this) + 0x80); }
};
void setStream(WholeGeometry* self, s32 i, VertexStream* stream) { mesh_streams::put(self, i, stream); }
VertexStream* streamOf(Geometry* self, s32 i) { return static_cast<VertexStream*>(mesh_streams::at(self, i)); }      // the game read the count as a pointer at i = 6
s32 streamCountOf(WholeGeometry* self) { return mesh_streams::count(self); }
void forgetBounds(WholeGeometry* self) {
    self->bounds().isKnown = 0;
    self->bounds().sphere = {0, 0, 0, 0};
}
void forgetSections(Geometry* self) {                                     // as B73C10: each section has one user less, the list keeps its words, its count goes to 0
    for (s32 i = 0; i < static_cast<s32>(self->sectionCount); ++i) {
        Section* section = self->sections[i].get();
        if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&section->users)) == 0) callVirtual(section, 0);
    }
    call(::game::exe::fn::sectionArray::resize, &self->sections, {0});  // the array's resize(0), as the exe (a capacity below 0 first makes room)
}

// ---- materials
struct Lighting { u32 numbers[17]; };
struct MaterialFields : CountedObject {
    u32 unknown8; Counted<CountedObject> owner; Counted<Texture> textures[9];
    s16 textureCount, a; Lighting lighting;
    u8 b[0x104 - 0x7C]; u32 alphaLimit; u8 c[4]; u8 hasLighting, countsOwner;
};
AT(MaterialFields, textures, 0x10); AT(MaterialFields, textureCount, 0x34); AT(MaterialFields, lighting, 0x38); AT(MaterialFields, alphaLimit, 0x104); AT(MaterialFields, countsOwner, 0x10D);
struct Effect { u8 a[0xB0]; s32 order; u8 b[4]; String name; u8 group; };
AT(Effect, order, 0xB0); AT(Effect, group, 0xC0);
void setTexture(MaterialFields* self, u32 i, Texture* texture) {
    if (i >= std::size(self->textures)) {                                 // memreview: the number comes from the model file (scene/mesh.cpp readTexture); behind the places stand their count and the colours of the light
        x32::glog("material: there is no texture place %u", i);
        return;
    }
    if (i >= static_cast<u32>(static_cast<s32>(self->textureCount))) self->textureCount = static_cast<s16>(i + 1);
    self->textures[i].set(texture);
}
void setOwner(MaterialFields* self, CountedObject* owner, bool counts) {
    if (self->countsOwner) self->owner.set(nullptr);
    self->owner.address = 0;
    self->countsOwner = counts;
    if (counts) self->owner.set(owner); else self->owner.address = addressOf(owner);
}
s32 textureCountOf(MaterialFields* self) { return self->textureCount; }
void setAlphaLimit(MaterialFields* self, u32 limit) { self->alphaLimit = limit; }
void setLighting(MaterialFields* self, u32, const Lighting* lighting) { self->hasLighting = 1; self->lighting = *lighting; }
Lighting* lightingOf(MaterialFields* self, u32) { return &self->lighting; }
String* effectName(Effect* self) { return &self->name; }
void setEffectOrder(Effect* self, s32 order) { self->order = order; }
// a number of a shader by name: the material is told where its value stands
template <u32 FLOATS, bool IS_MATRIX = false> u32 addNumber(Material* self, const String* name, const void* value) { return call(::game::exe::fn::render::addParameter, self, {name, value, FLOATS, static_cast<u32>(IS_MATRIX)}); }
u32 addList(Material* self, const String* name, const Vec4* values, u32 count) { return call(::game::exe::fn::render::addParameter, self, {name, values, 4 * count, 0}); }

// ---- where a camera draws to
struct TargetFields : CountedObject { Counted<Surface> colours[4]; Counted<Surface> depth; u32 sizes[7], unknown38; u8 hasGamma; };
AT(TargetFields, depth, 0x18); AT(TargetFields, hasGamma, 0x3C);
TargetFields* constructTargets(TargetFields* self) {
    self->table = ::game::exe::vtable::FrameTargets;
    self->users = 1;
    std::memset(self->colours, 0, 0x38 - 8);
    self->unknown38 = 0;
    self->hasGamma = 0;
    return self;
}
void setColourTarget(TargetFields* self, s32 i, Surface* surface) { self->colours[i].set(surface); }
void setDepthTarget(TargetFields* self, Surface* surface) { self->depth.set(surface); }
Surface* colourTarget(TargetFields* self, s32 i) { return self->colours[i].get(); }
u8 hasGamma(TargetFields* self) { return self->hasGamma; }
struct ViewportFields : CountedObject { Size corner, size; float nearest, farthest; u8 isCut; };
void setCorner(ViewportFields* self, const Size* corner) { self->corner = *corner; }
void setSize(ViewportFields* self, const Size* size) { self->size = *size; }
void setNearest(ViewportFields* self, float depth) { self->nearest = depth; }
void setFarthest(ViewportFields* self, float depth) { self->farthest = depth; }
u8 isCut(ViewportFields* self) { return self->isCut; }

x32::Rep rows[] = {
    {0xB857F0, "render_geometry", "constructSection", GAME_MEMBER(constructSection)},
    {0x533FA0, "render_geometry", "createSection", GAME_STDCALL(createSection)},
    {0xB864C0, "render_geometry", "setMaterial", GAME_MEMBER(setMaterial)},
    {0xB86650, "render_geometry", "setLayout", GAME_MEMBER(setLayout)},
    {0xB86500, "render_geometry", "setSectionStream", GAME_MEMBER(setSectionStream)},
    {0xB85B80, "render_geometry", "addStream", GAME_MEMBER(addStream)},
    {0xB86550, "render_geometry", "clearStreams", GAME_MEMBER(clearStreams)},
    {0xB86390, "render_geometry", "emptySection", GAME_MEMBER(emptySection)},
    {0xB86420, "render_geometry", "destructSection", GAME_MEMBER(destructSection)},
    {0xB865A0, "render_geometry", "rebuildLayout", GAME_MEMBER(rebuildLayout)},
    {0xB855F0, "render_geometry", "isIndexed", GAME_MEMBER(isIndexed)},
    {0xB73BB0, "render_geometry", "setStream", GAME_MEMBER(setStream)},
    {0xB73260, "render_geometry", "streamOf", GAME_MEMBER(streamOf)},
    {0xB72B20, "render_geometry", "streamCountOf", GAME_MEMBER(streamCountOf)},
    {0xB72B50, "render_geometry", "forgetBounds", GAME_MEMBER(forgetBounds)},
    {0xB73C10, "render_geometry", "forgetSections", GAME_MEMBER(forgetSections)},
    {0xB189F0, "render_materials", "setTexture", GAME_MEMBER(setTexture)},
    {0xB18A40, "render_materials", "setOwner", GAME_MEMBER(setOwner)},
    {0xB179C0, "render_materials", "textureCountOf", GAME_MEMBER(textureCountOf)},
    {0xB17310, "render_materials", "setAlphaLimit", GAME_MEMBER(setAlphaLimit)},
    {0xB179D0, "render_materials", "setLighting", GAME_MEMBER(setLighting)},
    {0xB179F0, "render_materials", "lightingOf", GAME_MEMBER(lightingOf)},
    {0xB172D0, "render_materials", "effectName", GAME_MEMBER(effectName)},
    {0xB172E0, "render_materials", "setEffectOrder", GAME_MEMBER(setEffectOrder)},
    {0xB18B20, "render_materials", "addFloat", GAME_MEMBER(addNumber<1>)},
    {0xB18B00, "render_materials", "addFloat2", GAME_MEMBER(addNumber<2>)},
    {0xB18AE0, "render_materials", "addFloat3", GAME_MEMBER(addNumber<3>)},
    {0xB18AA0, "render_materials", "addFloat4", GAME_MEMBER(addNumber<4>)},
    {0xB18B40, "render_materials", "addMatrix", GAME_MEMBER((addNumber<16, true>))},
    {0xB18AC0, "render_materials", "addList", GAME_MEMBER(addList)},
    {0xB1FBB0, "render_targets", "constructTargets", GAME_MEMBER(constructTargets)},
    {0xB1FAB0, "render_targets", "setColourTarget", GAME_MEMBER(setColourTarget)},
    {0xB1FB00, "render_targets", "setDepthTarget", GAME_MEMBER(setDepthTarget)},
    {0xB1F6D0, "render_targets", "colourTarget", GAME_MEMBER(colourTarget)},
    {0xB1F710, "render_targets", "hasGamma", GAME_MEMBER(hasGamma)},
    {0xB1F920, "render_targets", "setCorner", GAME_MEMBER(setCorner)},
    {0xB1F940, "render_targets", "setSize", GAME_MEMBER(setSize)},
    {0xB1F750, "render_targets", "setNearest", GAME_MEMBER(setNearest)},
    {0xB1F760, "render_targets", "setFarthest", GAME_MEMBER(setFarthest)},
    {0xB1F7D0, "render_targets", "isCut", GAME_MEMBER(isCut)},
};
extern "C" const x32::Fn k3a_00533FA0 = GAME_STDCALL(createSection); extern "C" void k3_00533FA0(x32::Cpu& c) { k3a_00533FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B179F0 = GAME_MEMBER(lightingOf); extern "C" void k3_00B179F0(x32::Cpu& c) { k3a_00B179F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B189F0 = GAME_MEMBER(setTexture); extern "C" void k3_00B189F0(x32::Cpu& c) { k3a_00B189F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B18A40 = GAME_MEMBER(setOwner); extern "C" void k3_00B18A40(x32::Cpu& c) { k3a_00B18A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B18AC0 = GAME_MEMBER(addList); extern "C" void k3_00B18AC0(x32::Cpu& c) { k3a_00B18AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F6D0 = GAME_MEMBER(colourTarget); extern "C" void k3_00B1F6D0(x32::Cpu& c) { k3a_00B1F6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1FAB0 = GAME_MEMBER(setColourTarget); extern "C" void k3_00B1FAB0(x32::Cpu& c) { k3a_00B1FAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B72B20 = GAME_MEMBER(streamCountOf); extern "C" void k3_00B72B20(x32::Cpu& c) { k3a_00B72B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B73260 = GAME_MEMBER(streamOf); extern "C" void k3_00B73260(x32::Cpu& c) { k3a_00B73260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B73BB0 = GAME_MEMBER(setStream); extern "C" void k3_00B73BB0(x32::Cpu& c) { k3a_00B73BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B73C10 = GAME_MEMBER(forgetSections); extern "C" void k3_00B73C10(x32::Cpu& c) { k3a_00B73C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B857F0 = GAME_MEMBER(constructSection); extern "C" void k3_00B857F0(x32::Cpu& c) { k3a_00B857F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85B80 = GAME_MEMBER(addStream); extern "C" void k3_00B85B80(x32::Cpu& c) { k3a_00B85B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B864C0 = GAME_MEMBER(setMaterial); extern "C" void k3_00B864C0(x32::Cpu& c) { k3a_00B864C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B86550 = GAME_MEMBER(clearStreams); extern "C" void k3_00B86550(x32::Cpu& c) { k3a_00B86550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B865A0 = GAME_MEMBER(rebuildLayout); extern "C" void k3_00B865A0(x32::Cpu& c) { k3a_00B865A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B86650 = GAME_MEMBER(setLayout); extern "C" void k3_00B86650(x32::Cpu& c) { k3a_00B86650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1FB00 = GAME_MEMBER(setDepthTarget); extern "C" void k3_00B1FB00(x32::Cpu& c) { k3a_00B1FB00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B172D0 = GAME_MEMBER(effectName); extern "C" void k3_00B172D0(x32::Cpu& c) { k3a_00B172D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B172E0 = GAME_MEMBER(setEffectOrder); extern "C" void k3_00B172E0(x32::Cpu& c) { k3a_00B172E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B17310 = GAME_MEMBER(setAlphaLimit); extern "C" void k3_00B17310(x32::Cpu& c) { k3a_00B17310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B179C0 = GAME_MEMBER(textureCountOf); extern "C" void k3_00B179C0(x32::Cpu& c) { k3a_00B179C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B179D0 = GAME_MEMBER(setLighting); extern "C" void k3_00B179D0(x32::Cpu& c) { k3a_00B179D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F750 = GAME_MEMBER(setNearest); extern "C" void k3_00B1F750(x32::Cpu& c) { k3a_00B1F750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F760 = GAME_MEMBER(setFarthest); extern "C" void k3_00B1F760(x32::Cpu& c) { k3a_00B1F760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F920 = GAME_MEMBER(setCorner); extern "C" void k3_00B1F920(x32::Cpu& c) { k3a_00B1F920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F940 = GAME_MEMBER(setSize); extern "C" void k3_00B1F940(x32::Cpu& c) { k3a_00B1F940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1FBB0 = GAME_MEMBER(constructTargets); extern "C" void k3_00B1FBB0(x32::Cpu& c) { k3a_00B1FBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B72B50 = GAME_MEMBER(forgetBounds); extern "C" void k3_00B72B50(x32::Cpu& c) { k3a_00B72B50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
extern "C" const x32::Fn k3a_00B18AA0 = &x32::FnT<decltype(&::game::render::addNumber<4,0>)>::adapt<x32::CC_THISCALL, &::game::render::addNumber<4,0>>; extern "C" void k3_00B18AA0(x32::Cpu& c) { k3a_00B18AA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B18AE0 = &x32::FnT<decltype(&::game::render::addNumber<3,0>)>::adapt<x32::CC_THISCALL, &::game::render::addNumber<3,0>>; extern "C" void k3_00B18AE0(x32::Cpu& c) { k3a_00B18AE0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B18B00 = &x32::FnT<decltype(&::game::render::addNumber<2,0>)>::adapt<x32::CC_THISCALL, &::game::render::addNumber<2,0>>; extern "C" void k3_00B18B00(x32::Cpu& c) { k3a_00B18B00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B18B20 = &x32::FnT<decltype(&::game::render::addNumber<1,0>)>::adapt<x32::CC_THISCALL, &::game::render::addNumber<1,0>>; extern "C" void k3_00B18B20(x32::Cpu& c) { k3a_00B18B20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B18B40 = &x32::FnT<decltype(&::game::render::addNumber<16,1>)>::adapt<x32::CC_THISCALL, &::game::render::addNumber<16,1>>; extern "C" void k3_00B18B40(x32::Cpu& c) { k3a_00B18B40(c); }   // K3 direct target (batch 6: adapter of this module)
