// under_water.cpp - what the camera sees below the surface: shafts of light that come and go, and floating dust.
#include "../shared/owners.h"
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ocean {
namespace {

float randomPart(u32 state = ::game::exe::var::ocean::randomState) {                       // 0 ... 1
    return static_cast<float>(call<u32>(::game::exe::fn::ocean::random, state)) * 2.3283064e-10f;
}

// ---- both: settings, four points and two triangles for each piece
void assignSettings(LayerSettings& to, const LayerSettings& from) {
    to.count = from.count;
    to.speed = from.speed;
    to.texture.assign(from.texture.view());
    to.colour = from.colour;
    std::copy(std::begin(from.values), std::end(from.values), to.values);
}
void firstSettings(LayerSettings& settings, u32 maker) {
    LayerSettings first;
    call(maker, &first);
    assignSettings(settings, first);
    first.texture.destroy();
}
void writeQuads(IndexStream* stream, u32 count) {
    u16* index = stream->lock();
    for (u32 i = 0; i < count; ++i)
        for (const int corner : {0, 1, 2, 1, 3, 2}) *index++ = static_cast<u16>(4 * i + static_cast<u32>(corner));
    stream->unlock();
}
void describeQuads(Section* section, u32 count) {
    section->primitive = kTriangleList;
    section->baseVertex = section->firstIndex = 0;
    section->vertexCount = 4 * count;
    section->primitiveCount = 2 * count;
}
Scene* sceneOf(const Counted<Handle>& handle) { return handle ? static_cast<Scene*>(handle->object.get()) : nullptr; }

// ---- light beams
struct BeamLook { float length, fromMiddle, around, halfWidth, bend, nearSquare, middleSquare, farSquare, stays[4], fadeIn, fadeOut; };
struct BeamPoint { Vec3 place; float u, v, strength; u32 colour; };
static_assert(sizeof(BeamPoint) == 28);
BeamLook& lookOf(Beams* self) { return *reinterpret_cast<BeamLook*>(self->settings.values); }

struct SunInWater { Vec3 direction, place; };                             // place: where the ray through the eye comes through the surface
SunInWater sunInWater(const Beams& beams, Vec3 eye) {
    struct Light { u8 a[0x1E0]; Vec3 direction; };
    struct LightNode { Ref<LightNode> next, previous; Ref<Light> light; };
    struct LightGroup { u8 a[0x1C]; Ref<LightNode> head; };
    const auto& group = *reinterpret_cast<const Ref<LightGroup>*>(reinterpret_cast<const u8*>(beams.model.get()) + 0x170);
    const Vec3 down = unit(group->head->next->light->direction);
    // Rebuild the two components from the rounded horizontal square.
    const float square = 1.0f - down.y * down.y;
    const float horizontal = std::sqrt(square);
    const float radius = std::sqrt(down.x * down.x + down.z * down.z);
    const float scale = radius != 0 ? 1.0f / radius : 0;
    const Vec3 direction{-down.x * scale * horizontal, -std::sqrt(1.0f - square), -down.z * scale * horizontal};
    const float way = eye.y / direction.y;
    return {direction, eye - direction * way};
}
void startBeam(Beams* self, Beam& beam, Vec3 middle) {
    const BeamLook& look = lookOf(self);
    beam.bornAt = self->now;
    beam.endsAt = -1;
    const float distance = randomPart() * look.around + look.fromMiddle, angle = randomPart() * 6.28318548f;
    beam.place = {middle.x + std::cos(angle) * distance, middle.y, middle.z + std::sin(angle) * distance};
}
void maybeEndBeam(Beams* self, Beam& beam, Vec3 middle, float passed) {   // the farther away, the sooner it goes
    const BeamLook& look = lookOf(self);
    const float x = beam.place.x - middle.x, z = beam.place.z - middle.z, square = x * x + z * z;
    const float goes = square < look.nearSquare ? look.stays[0] : square < look.middleSquare ? look.stays[1] : square < look.farSquare ? look.stays[2] : look.stays[3];
    if (randomPart() > std::exp(std::log(1 - goes) * passed)) beam.endsAt = self->now + self->fadeOut;
}
void writeBeam(Beams* self, const Beam& beam, const SunInWater& sun, u32 colour, BeamPoint* points) {
    const BeamLook& look = lookOf(self);
    const Vec3 at = beam.place;
    const float x = sun.place.x - at.x, z = sun.place.z - at.z, distance = std::sqrt(x * x + z * z);
    Vec3 side{1, 0, 0};                                                   // turned towards the middle
    if (distance > 0.05f) {
        const float inverse = 1.0f / distance;
        side = {z * inverse, 0, -x * inverse};
    }
    Vec3 ends[2] = {{at.x - side.x * look.halfWidth, 0, at.z - side.z * look.halfWidth}, {at.x + side.x * look.halfWidth, 0, at.z + side.z * look.halfWidth}};
    auto* field = static_cast<WaveField*>(nullptr);
    if (self->field->object) field = reinterpret_cast<WaveField*>(static_cast<u8*>(self->field->object.get()) - offsetof(WaveField, watched));
    Vec3 surface{0, 1, 0};
    if (field) {
        for (Vec3& end : ends) end.y = sampleHeight(field, end.x, end.z);
        const Vec2 slope = sampleSlope(*field, at.x, at.z);
        surface = unit({slope.x, 64, slope.y});
    }
    float strength = 1;
    const float age = self->now - beam.bornAt, left = beam.endsAt - self->now;
    if (age < self->fadeIn) strength = age * self->inverseFadeIn;
    if (beam.endsAt >= 0 && left < self->fadeOut) strength *= left * self->inverseFadeOut;
    const Vec3 way = unit(surface * look.bend + sun.direction) * look.length;
    for (int i = 0; i < 4; ++i) points[i] = {i < 2 ? ends[i] : ends[i - 2] + way, i % 2 == 0 ? 1.0f : 0.0f, i < 2 ? 0.0f : 1.0f, strength, colour};
}
void updateBeams(Beams* self, Camera* camera, float time) {
    if (self->settings.count == 0) return;
    const Vec3 eye = placeOf(camera);
    show(self->model.get(), eye.y < 0);
    if (!(eye.y < 0)) return;
    self->before = self->now;
    self->now = self->settings.speed * time;
    if (self->before < 0) self->before = self->now;
    const SunInWater sun = sunInWater(*self, eye);
    for (u32 i = 0; i < self->shown; ++i) {
        Beam& beam = *self->beams[i].get();
        // An unordered timestamp takes the same branch as a negative one.
        if (!(beam.bornAt >= 0)) startBeam(self, beam, sun.place);
        else if (!(beam.endsAt >= 0)) maybeEndBeam(self, beam, sun.place, self->now - self->before);
        else if (beam.endsAt < self->now) startBeam(self, beam, sun.place);
    }
    self->section->vertexCount = 4 * self->shown;
    self->section->primitiveCount = 2 * self->shown;
    if (self->shown == 0) { show(self->model.get(), false); return; }
    u32 memory;
    const u32 colour = *call<const u32*>(::game::exe::fn::ocean::packColour, &memory, {&self->settings.colour});
    auto* points = static_cast<BeamPoint*>(self->points->lock(0, 0, 0));
    for (u32 i = 0; i < self->shown; ++i, points += 4) writeBeam(self, *self->beams[i].get(), sun, colour, points);
    self->points->unlock();
}
void assignBeamSettings(Beams* self, const LayerSettings* settings) { assignSettings(self->settings, *settings); }
Beams* constructBeams(Beams* self, const Counted<Handle>* scene, const Counted<Handle>* field) {
    std::memset(static_cast<void*>(self), 0, sizeof(Beams));
    call(::game::exe::fn::render::startLinked, self);
    self->table = ::game::exe::vtable::OceanBeams;
    self->scene.set(scene->get());
    self->field.set(field->get());
    firstSettings(self->settings, ::game::exe::fn::ocean::firstSettingsBeams);
    return self;
}
void destructBeams(Beams* self) {
    self->table = ::game::exe::vtable::OceanBeams;
    self->section.set(nullptr);
    self->geometry.set(nullptr);
    release(self->beams.get());
    release(self->memory.get());
    self->beams.address = self->memory.address = 0;
    releaseNode(self->model);
    self->layout.set(nullptr);
    self->settings.texture.destroy();
    self->points.set(nullptr);
    self->indexes.set(nullptr);
    clearAll(self->field, self->scene);
    call(::game::exe::fn::render::endLinked, self);
}
void initializeBeams(Beams* self) {
    const u32 count = self->settings.count;
    if (count == 0) return;
    self->indexCount = 6 * count;
    self->pointCount = 4 * count;
    Renderer* r = owners::renderer<Ref<Renderer>>().get();
    Texture* picture = r->loadTexture(self->settings.texture);
    Material* material = newMaterial("beam.mshd");
    setTexture(material, 0, picture);
    letGo(picture);
    VertexLayout* format = r->vertexFormat("beam.mvfm");
    self->layout.address = addressOf(r->layoutOf(format));               // 0xBA3BD0 stores layout, section and geometry over the old ones (no let go)
    adopt(self->points, r->vertexStream(self->pointCount, 1, format));
    letGo(format);
    adopt(self->indexes, r->indexStream(self->indexCount, 1, kIndex16));
    self->section.address = addressOf(call<Section*>(::game::exe::fn::menu::createSection, 0));
    Section* section = self->section.get();
    call(::game::exe::fn::section::setMaterial, section, {material});
    letGo(material);
    describeQuads(section, count);
    setRef(self->model, newModel("UnderwaterBeam"));
    Model* model = self->model.get();
    setScene(model, sceneOf(self->scene));
    model->drawFlags &= ~3u;
    writeQuads(self->indexes.get(), count);
    self->geometry.address = addressOf(newGeometry());
    Geometry* geometry = self->geometry.get();
    call(::game::exe::fn::menu::setCorners, geometry, {0, self->points});
    call(::game::exe::fn::menu::setNumbers, geometry, {self->indexes});
    call(::game::exe::fn::render::addStream, section, {self->points});
    call(::game::exe::fn::render::setLayout, section, {self->layout});
    call(::game::exe::fn::menu::rebuildLayout, section, {geometry});
    call(::game::exe::fn::menu::appendSection, geometry, {section});
    call(::game::exe::fn::menu::setMesh, model, {0, geometry, -1.0f, -1.0f});
    self->count = self->shown = count;
    setRef(self->memory, allocateArray<Beam>(static_cast<s32>(count)));
    setRef(self->beams, allocateArray<Ref<Beam>>(static_cast<s32>(count)));
    for (u32 i = 0; i < count; ++i) {
        self->memory[i].bornAt = self->memory[i].endsAt = -1;              // the place stays as the allocation left it, as in the exe
        setRef(self->beams[i], &self->memory[i]);
    }
    BeamLook& look = lookOf(self);
    self->fadeIn = look.fadeIn;
    self->fadeOut = look.fadeOut;
    self->inverseFadeIn = look.fadeIn > 0 ? 1 / look.fadeIn : 0;
    self->inverseFadeOut = look.fadeOut > 0 ? 1 / look.fadeOut : 0;
    if (look.fromMiddle < 0) look.fromMiddle = 0.01f;
    self->before = self->now = -1;
}

// ---- dust: a box of points that the shader moves around the camera
struct DustLook { Vec4 firstTexture, secondTexture; Vec3 corner; float a; Vec3 size; };
void updateDust(Dust* self, Camera* camera, float time) {
    const auto& look = *reinterpret_cast<const DustLook*>(self->settings.values);
    const Vec3 eye = placeOf(camera);
    const auto withOne = [](Vec3 v) { return Vec4{v.x, v.y, v.z, 1}; };
    self->volumeSize = withOne(look.size);
    self->volumeCorner = withOne(look.corner + eye);
    self->eyeAndTime = {eye.x, eye.y, eye.z, self->settings.speed * self->now};
    self->firstTexture = look.firstTexture;
    self->secondTexture = look.secondTexture;
    if (self->settings.count == 0) return;
    self->now = time;
    show(self->model.get(), eye.y < 0);
}
void assignDustSettings(Dust* self, const LayerSettings* settings) { assignSettings(self->settings, *settings); }
Dust* constructDust(Dust* self, const Counted<Handle>* scene) {
    std::memset(static_cast<void*>(self), 0, sizeof(Dust));
    call(::game::exe::fn::render::startLinked, self);
    self->table = ::game::exe::vtable::OceanDust;
    self->scene.set(scene->get());
    firstSettings(self->settings, ::game::exe::fn::ocean::firstSettingsDust);
    return self;
}
void destructDust(Dust* self) {
    self->table = ::game::exe::vtable::OceanDust;
    releaseNode(self->model);
    self->layout.set(nullptr);
    self->settings.texture.destroy();
    self->points.set(nullptr);
    self->indexes.set(nullptr);
    self->scene.set(nullptr);
    call(::game::exe::fn::render::endLinked, self);
}
Material* dustMaterial(Dust* self) {
    Texture* picture = owners::renderer<Ref<Renderer>>().get()->loadTexture(self->settings.texture);
    Material* material = newMaterial("WaterParticle.mshd");
    setValues(material, "cVolumeSize", &self->volumeSize);
    setValues(material, "cVolumeCorner", &self->volumeCorner);
    setValues(material, "cTex1", &self->firstTexture);
    setValues(material, "cTex2", &self->secondTexture);
    setValues(material, "cMyTime", &self->eyeAndTime);
    const OwnedString colour("cColor");
    call(::game::exe::fn::effects::colourOfMaterial, material, {&colour, &self->settings.colour});
    call(::game::exe::fn::menu::setOwner, material, {self, 0});
    setTexture(material, 0, picture);
    setTexture(material, 1, nullptr);
    letGo(picture);
    return material;
}
// a point's place in the box is its colour, its corner the transparency
void writeDust(VertexStream* stream, u32 count) {
    stream->lock(0, 0, 0);
    for (u32 i = 0; i < count; ++i) {
        u32 place[3];
        for (u32& part : place) part = static_cast<u32>(randomPart(::game::exe::var::ocean::dustRandomState) * 255);
        for (u32 corner = 0; corner < 4; ++corner) {
            u8* point = stream->bytes.get() + (4 * i + corner) * stream->stride;
            const u32 transparency = corner << 6;
            if (stream->colourAt >= 0) {
                *reinterpret_cast<u32*>(point + stream->colourAt) = transparency << 24 | place[0] << 16 | place[1] << 8 | place[2];
                continue;
            }
            const auto write = [&](s32 at, u32 value) { *reinterpret_cast<float*>(point + at) = static_cast<float>(value) / 255; };
            write(stream->redAt, place[0]);
            write(stream->greenAt, place[1]);
            write(stream->blueAt, place[2]);
            write(stream->alphaAt, transparency);
        }
    }
    stream->unlock();
}
void initializeDust(Dust* self) {
    const u32 count = self->settings.count;
    if (count == 0) return;
    self->indexCount = 6 * count;
    self->pointCount = 4 * count;
    Renderer* r = owners::renderer<Ref<Renderer>>().get();
    Material* material = dustMaterial(self);
    VertexLayout* format = r->vertexFormat("WaterParticle.mvfm");
    self->layout.address = addressOf(r->layoutOf(format));               // 0xBA3BD0 stores layout, section and geometry over the old ones (no let go)
    adopt(self->points, r->vertexStream(self->pointCount, 1, format));
    std::memset(self->points->lock(0, 0, 0), 0, static_cast<size_t>(self->pointCount) * format->stride);
    self->points->unlock();
    letGo(format);
    adopt(self->indexes, r->indexStream(self->indexCount, 1, kIndex16));
    auto* section = call<Section*>(::game::exe::fn::menu::createSection, 0);
    call(::game::exe::fn::section::setMaterial, section, {material});
    letGo(material);
    describeQuads(section, count);
    setRef(self->model, newModel("WaterParticles"));
    setScene(self->model.get(), sceneOf(self->scene));
    writeQuads(self->indexes.get(), count);
    Geometry* geometry = newGeometry();
    call(::game::exe::fn::menu::setCorners, geometry, {0, self->points});
    call(::game::exe::fn::menu::setNumbers, geometry, {self->indexes});
    call(::game::exe::fn::render::addStream, section, {self->points});
    call(::game::exe::fn::render::setLayout, section, {self->layout});
    call(::game::exe::fn::menu::appendSection, geometry, {section});
    letGo(section);
    call(::game::exe::fn::menu::setMesh, self->model, {0, geometry, -1.0f, -1.0f});
    letGo(geometry);
    writeDust(self->points.get(), count);
}

LayerSettings* constructSettings(LayerSettings* self) {                             // the same for beams and dust: 500 of them, white
    constexpr u32 kCount = 500;
    std::memset(static_cast<void*>(self), 0, sizeof(LayerSettings));
    self->count = kCount;
    self->speed = 1;
    self->texture.construct("white.dds");
    self->colour = {1, 1, 1, 1};
    return self;
}

x32::Rep rows[] = {
    {0x4C62A0, "ocean_under_water", "constructDustSettings", GAME_MEMBER(constructSettings)},
    {0x4C63E0, "ocean_under_water", "constructBeamSettings", GAME_MEMBER(constructSettings)},
    {0xBA2FF0, "ocean_under_water", "updateBeams", GAME_MEMBER(updateBeams)},
    {0x78D9F0, "ocean_under_water", "assignBeamSettings", GAME_MEMBER(assignBeamSettings)},
    {0xBA3A60, "ocean_under_water", "constructBeams", GAME_MEMBER(constructBeams)},
    {0xBA2E60, "ocean_under_water", "destructBeams", GAME_MEMBER(destructBeams)},
    {0xBA3BD0, "ocean_under_water", "initializeBeams", GAME_MEMBER(initializeBeams)},
    {0xBA40F0, "ocean_under_water", "updateDust", GAME_MEMBER(updateDust)},
    {0x78D940, "ocean_under_water", "assignDustSettings", GAME_MEMBER(assignDustSettings)},
    {0xBA43B0, "ocean_under_water", "constructDust", GAME_MEMBER(constructDust)},
    {0xBA42A0, "ocean_under_water", "destructDust", GAME_MEMBER(destructDust)},
    {0xBA44F0, "ocean_under_water", "initializeDust", GAME_MEMBER(initializeDust)},
};
extern "C" const x32::Fn k3a_004C63E0 = GAME_MEMBER(constructSettings); extern "C" void k3_004C63E0(x32::Cpu& c) { k3a_004C63E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C62A0 = GAME_MEMBER(constructSettings); extern "C" void k3_004C62A0(x32::Cpu& c) { k3a_004C62A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ocean
