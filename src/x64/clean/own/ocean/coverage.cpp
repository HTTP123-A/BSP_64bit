// coverage.cpp - where the sea is calm: coasts bring a grey picture of how high the waves may be (meshes whose effect is called "oceanwavedamp"), and the grids the heights are kept in.
#include "../shared/owners.h"
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <vector>
#include "../exe/addresses.h"

namespace game::ocean {
namespace {
// ---- how much of the wave height is left at a place, 0 ... 1
float coverageAt(WaveField* self, float x, float z) {
    for (u32 i = 0, count = static_cast<u32>(self->coverage.count); i < count; ++i) {   // as B9CF50: by index below the count (unsigned), 32-bit places
        Ref<Coverage> place; place.address = self->coverage.items.address + i * static_cast<u32>(sizeof(Coverage));
        const Coverage& c = *place.get();
        if (!(x >= c.low.x) || !(z >= c.low.y) || !(c.high.x >= x) || !(c.high.y >= z)) continue;      // x87 compares: a NaN is outside
        const auto cell = [](float at, float size) { return static_cast<s32>(std::min(static_cast<u32>(static_cast<long long>(at * size)), static_cast<u32>(static_cast<long long>(size - 1)))); };   // fistp qword, low half
        const s32 column = cell((x - c.low.x) * c.inverseSize.x, c.width);
        const s32 row = cell(1 - (z - c.low.y) * c.inverseSize.y, c.height);     // the picture's first row lies in the north
        return static_cast<float>(c.mask[row * static_cast<s32>(c.width) + column]) / 255;
    }
    return 1;
}

// ---- reading the picture: its first version that is at most 128 wide; only one colour counts
// Written as 0xB9E170 does it: the surface is asked for its height and width again at every step, and the locked pixels are read
// one after the other without the pitch (the readable copy is 32-bit and 128 or less wide, so rows have no padding in practice).
bool readMask(Texture* texture, Coverage* coverage) {
    constexpr u32 kLargest = 128;
    constexpr int kMiddleColour = 2, kPixel = 4;
    namespace text = ::game::exe::var;
    if (!texture) return false;
    const auto complain = [texture](u32 format) {                           // "Invalid Wave Damp texture ...: %s"
        const u32 name = texture->name.characters.address;
        call(::game::exe::fn::planes::complain, 0, {format, name ? name : text::data::data_1090498});
    };
    u32 level = 0, width = texture->width();
    for (; width > kLargest; width /= 2) ++level;
    if (width == 0) { complain(text::rdata::rdata_D63960); return false; }
    if (level >= texture->levels) { complain(text::rdata::rdata_D6392C); return false; }
    Surface* from = texture->surface(level);
    const u32 high = from->height();
    Texture* readable = owners::renderer<Ref<Renderer>>().get()->texture({from->width(), high}, 1, kColour8, kDynamic);
    Surface* pixels = readable->surface(0);
    pixels->copyFrom(from);
    const u32 rows = from->height();
    coverage->mask.resize(static_cast<s32>(rows * from->width()));
    const LockedPixels locked = pixels->lock(0);
    const u8* colour = locked.pixels.get() + kMiddleColour;
    for (u32 i = 0; i < from->height() * from->width(); ++i, colour += kPixel) coverage->mask[static_cast<s32>(i)] = *colour;
    pixels->unlock();
    coverage->width = static_cast<float>(from->width());
    coverage->height = static_cast<float>(from->height());
    letGo(pixels);
    letGo(readable);
    letGo(from);
    return true;
}

bool dampsWaves(const Section& section) {
    const String& path = *call<const String*>(::game::exe::fn::render::effectName, section.material->effect);
    const std::string_view name = path.view().substr(path.view().rfind('/') + 1);
    return name.find("oceanwavedamp") != name.npos;
}
Coverage areaOf(Node* owner, const Section& section) {
    constexpr float kFar = 1.0e10f;
    Coverage area{};
    setRef(area.owner, owner);
    area.low = {kFar, kFar};
    area.high = {-kFar, -kFar};
    VertexStream* points = section.streams[0].get();
    points->lock(0, 0, 1);
    for (u32 i = 0, count = points->count(); i < count; ++i) {
        Vec3 at;
        call(::game::exe::fn::render::readPosition, points, {&at, i});
        area.low = {std::min(area.low.x, at.x), std::min(area.low.y, at.z)};
        area.high = {std::max(area.high.x, at.x), std::max(area.high.y, at.z)};
    }
    points->unlock();
    const Vec3 place = placeOf(owner);
    area.low = {area.low.x + place.x, area.low.y + place.z};
    area.high = {area.high.x + place.x, area.high.y + place.z};
    area.inverseSize = {1 / (area.high.x - area.low.x), 1 / (area.high.y - area.low.y)};
    return area;
}
void addMesh(WaveField* self, Node* owner, Model* model) {
    Geometry* geometry = model->geometry.get();
    std::vector<Counted<Section>> damping;                                // the sections that stay: the others are drawn with the land
    for (u32 i = 0; i < geometry->sectionCount; ++i) {
        Section* section = geometry->sections[i].get();
        if (!dampsWaves(*section)) continue;
        damping.push_back({});
        damping.back().address = 0;
        damping.back().set(section);
    }
    if (damping.empty()) return;
    call(::game::exe::fn::mesh::forgetSections, geometry);
    setParent(model, nullptr);
    setScene(model, self->generator->wavesScene.get());
    self->floating.append({{addressOf(owner)}, {addressOf(model)}});
    for (Counted<Section>& section : damping) {
        Coverage area = areaOf(owner, *section.get());
        const Material& material = *section->material.get();
        if (readMask(material.textureCount > 0 ? material.firstTexture.get() : nullptr, &area)) self->coverage.append(area);
        call(::game::exe::fn::menu::appendSection, geometry, {section});
        section.set(nullptr);
        Element<Coverage>::end(area);
    }
}
void addNode(WaveField* self, Node* owner, Node* node) {
    constexpr int kIsKind = 3;
    const bool isModel = callVirtual<bool>(node, kIsKind, {call(::game::exe::fn::render::modelType, 0)});
    const u32 meshes = isModel ? call(::game::exe::fn::menu::hasGeometry, node) : 0;
    for (u32 i = 0; i < meshes; ++i) addMesh(self, owner, node);
    for (Node* child = node->firstChild.get(); child;) {
        Node* next = child->next.get();                                   // the child may leave its parent
        addNode(self, owner, child);
        child = next;
    }
}
void addTerrain(WaveField* self, Node* terrain) {
    addNode(self, terrain, terrain);
    self->terrains.append({addressOf(terrain)});
}
void removeTerrain(WaveField* self, Node* terrain) {
    for (s32 i = 0; i < self->terrains.count; ++i)
        if (self->terrains[i].get() == terrain) { self->terrains.removeUnordered(i); break; }
    for (s32 i = 0; i < self->floating.count;) {
        if (self->floating[i].owner.get() != terrain) { ++i; continue; }
        Ref<Node>& node = self->floating[i].node;
        setParent(node.get(), nullptr);
        setScene(node.get(), nullptr);
        releaseNode(node);
        self->floating.removeUnordered(i);
    }
    for (s32 i = 0; i < self->coverage.count;) {
        if (self->coverage[i].owner.get() == terrain) self->coverage.removeUnordered(i);
        else ++i;
    }
}

// ---- the arrays themselves
template <class T> void reserve(Array<T>* self, s32 count) { self->reserve(count); }
template <class T> void resize(Array<T>* self, s32 count) { self->resize(count); }
Array<u8>* assignMask(Array<u8>* self, const Array<u8>* from) { if (self != from) copyBytes(*self, *from); return self; }
void destroyCoverage(Coverage* self) { self->mask.destroy(); }
Coverage* copyCoverage(Coverage* self, const Coverage* from) { Element<Coverage>::copy(*self, *from); return self; }
Level* assignLevel(Level* self, const Level* from) { Element<Level>::assign(*self, *from); return self; }
void resizeLevelRow(Level* self, s32 width, s32 height) { resizeLevel(self, width, height); }

struct SurfacePoint { Vec3 place, up; };
void averageOfFour(SurfacePoint* out, const SurfacePoint* a, const SurfacePoint* b, const SurfacePoint* c, const SurfacePoint* d, float calm) {      // calm 1: straight up
    const Vec3 up = a->up + b->up + c->up + d->up;
    *out = {(a->place + b->place + c->place + d->place) * 0.25f, unit(up + (Vec3{0, 4, 0} - up) * calm)};
}

x32::Rep rows[] = {
    {0xB9A990, "ocean_coverage", "averageOfFour", GAME_MEMBER(averageOfFour)},
    {0xB9CF50, "ocean_coverage", "coverageAt", GAME_MEMBER(coverageAt)},
    {0xB9E170, "ocean_coverage", "readMask", GAME_STDCALL(readMask)},
    {0xBA0C00, "ocean_coverage", "addNode", GAME_MEMBER(addNode)},
    {0xBA1370, "ocean_coverage", "addTerrain", GAME_MEMBER(addTerrain)},
    {0xB9FE00, "ocean_coverage", "removeTerrain", GAME_MEMBER(removeTerrain)},
    {0xB9D2B0, "ocean_coverage", "reserveMask", GAME_MEMBER(reserve<u8>)},
    {0xB9DF80, "ocean_coverage", "resizeMask", GAME_MEMBER(resize<u8>)},
    {0xB9E5D0, "ocean_coverage", "assignMask", GAME_MEMBER(assignMask)},
    {0xB9E6B0, "ocean_coverage", "destroyCoverage", GAME_MEMBER(destroyCoverage)},
    {0xB9ED40, "ocean_coverage", "copyCoverage", GAME_MEMBER(copyCoverage)},
    {0xB9EDA0, "ocean_coverage", "reserveCoverage", GAME_MEMBER(reserve<Coverage>)},
    {0xB9EFA0, "ocean_coverage", "resizeCoverage", GAME_MEMBER(resize<Coverage>)},
    {0xB9D490, "ocean_coverage", "resizeLevel", GAME_MEMBER(resizeLevelRow)},
    {0xB9E0C0, "ocean_coverage", "assignLevel", GAME_MEMBER(assignLevel)},
    {0xB9E7A0, "ocean_coverage", "reserveLevels", GAME_MEMBER(reserve<Level>)},
    {0xB9EF20, "ocean_coverage", "resizeLevels", GAME_MEMBER(resize<Level>)},
};
extern "C" const x32::Fn k3a_00B9CF50 = GAME_MEMBER(coverageAt); extern "C" void k3_00B9CF50(x32::Cpu& c) { k3a_00B9CF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B9D490 = GAME_MEMBER(resizeLevelRow); extern "C" void k3_00B9D490(x32::Cpu& c) { k3a_00B9D490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B9ED40 = GAME_MEMBER(copyCoverage); extern "C" void k3_00B9ED40(x32::Cpu& c) { k3a_00B9ED40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA1370 = GAME_MEMBER(addTerrain); extern "C" void k3_00BA1370(x32::Cpu& c) { k3a_00BA1370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace

Level* resizeLevel(Level* self, s32 width, s32 height) {                  // keeps what fits; new cells are not set
    Cell* cells = allocateArray<Cell>(width * height);
    const s32 keptWidth = std::min(width, self->width), keptHeight = std::min(height, self->height);
    for (s32 row = 0; row < keptHeight; ++row)
        std::memcpy(cells + row * width, self->cells.get() + row * self->width, sizeof(Cell) * static_cast<size_t>(std::max(keptWidth, 0)));
    release(self->cells.get());
    self->width = width;
    self->height = height;
    setRef(self->cells, cells);
    return self;
}
}  // namespace game::ocean
extern "C" const x32::Fn k3a_00B9EDA0 = &x32::FnT<decltype(&::game::ocean::reserve<game::ocean::Coverage>)>::adapt<x32::CC_THISCALL, &::game::ocean::reserve<game::ocean::Coverage>>; extern "C" void k3_00B9EDA0(x32::Cpu& c) { k3a_00B9EDA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B9EF20 = &x32::FnT<decltype(&::game::ocean::resize<game::ocean::Level>)>::adapt<x32::CC_THISCALL, &::game::ocean::resize<game::ocean::Level>>; extern "C" void k3_00B9EF20(x32::Cpu& c) { k3a_00B9EF20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B9E170 = GAME_STDCALL(::game::ocean::readMask); extern "C" void k3_00B9E170(x32::Cpu& c) { k3a_00B9E170(c); }   // K3 direct target (17/12 lane A: rebound from generated_ocean/xoceanb9dc20y_01.cpp, the row replace_install uses since lane E2 pinned the auto text off)
extern "C" const x32::Fn k3a_00BA0C00 = GAME_MEMBER(::game::ocean::addNode); extern "C" void k3_00BA0C00(x32::Cpu& c) { k3a_00BA0C00(c); }   // K3 direct target (17/12 lane A: rebound from generated_ocean/xoceanba0c00y_01.cpp, the row replace_install uses since lane E2 pinned the auto text off)
