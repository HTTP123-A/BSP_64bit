// by hand: fix_scene, 15.12.2026. Since 24.12.2026 the streaks are ours (effects/rain_streaks.h says what was wrong with the game's): the drops
// are moved here and only what is in the picture is written, every time the model is drawn; the game's shader rain.mshd still draws them.
#include "h8023b0_calls.h"
#include "own/camera_input/lens.h"
#include "own/effects/rain_streaks.h"
#include "../../../renderer/src/host_dx11/weather_fx_packet.h"   // the flash of the storm, for the light on the streaks
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h8023b0 {
namespace {
// 8023B0
constexpr u32 kPool = game::exe::var::data::data_F87478;
enum DeviceFunction { kGetDeclaration = 14, kGetLayout = 16, kMakeVertexBuffer = 23, kMakeIndexBuffer = 24, kGetTexture = 25 };
enum VertexBufferFunction { kLockVertices = 4, kUnlockVertices = 5 };
enum IndexBufferFunction { kLockIndices = 3, kUnlockIndices = 4 };
constexpr s32 kFormatIndex16 = 101, kTriangles = 4, kThunder = 75;
constexpr float kEverywhere[4] = {0.0f, 0.0f, 0.0f, 300000.0f};            // a ball

const char* textAt(u32 address) { return pointer<char>(address); }

RainModel* newModel() {
    void* room = exe::RainModelPool_Allocate(kPool);
    if (!room) return nullptr;
    OwnedString name;
    exe::NativeString_AssignText(&name, kText_RainModel);
    return exe::RainModel_Construct(room, &name);
}

struct Rain {                                                             // there is one at a time
    const RainModel* model;
    VertexBuffer* corners;
    DrawSection* section;
    float lastTime;
    rain_streaks::Shower shower;
    u32 times, streaks, most;
};
Rain g_rain;

IndexBuffer* makeIndices(Geometry* geometry, s32 count) {
    auto* buffer = callVirtual<IndexBuffer*>(g_device.get(), kMakeIndexBuffer, {count * 2 * 3, 1, kFormatIndex16});
    exe::Geometry_SetIndexStream(geometry, buffer);
    auto* index = callVirtual<u16*>(buffer, kLockIndices, {0, 0, 0});
    for (s32 i = 0; i < count; ++i) {
        for (const s32 corner : {0, 1, 2, 0, 2, 3}) *index++ = u16(4 * i + corner);
    }
    callVirtual(buffer, kUnlockIndices);
    return buffer;
}

// the picture of a drop, drawn out to a streak: the shader puts width across the way and height against it. Returns how many streaks there are.
s32 fillVertices(const Rain& rain, const rain_streaks::View& view, float share, const rain_streaks::Light& light) {
    const auto& drops = rain.shower.drops;
    const size_t wanted = static_cast<size_t>(static_cast<float>(drops.size()) * std::clamp(share, 0.0f, 1.0f));
    auto* vertex = callVirtual<RainVertex*>(rain.corners, kLockVertices, {0, 0, 0});
    if (!vertex) return 0;
    constexpr float kCorners[4][2] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};
    s32 made = 0;
    rain_streaks::Streak streak;
    for (size_t i = 0; i < wanted; ++i) {
        if (!rain.shower.streak(drops[i], view, streak)) continue;
        ++made;
        const u32 color = u32(streak.opacity * 255.0f + 0.5f) << 24 | u32(light.red) << 16 | u32(light.green) << 8 | light.blue;
        for (const auto& corner : kCorners)
            *vertex++ = {{streak.tail.x, streak.tail.y, streak.tail.z}, s32(color), corner[0], corner[1], (corner[0] - 0.5f) * streak.width, -corner[1] * streak.length, {streak.way.x, streak.way.y, streak.way.z}};
    }
    callVirtual(rain.corners, kUnlockVertices);
    return made;
}

void registerValue(Material* material, u32 name, Word value) {
    const OwnedString text(textAt(name));
    exe::Material_RegisterFloatParameter(material, &text, value);
}
void registerVector(Material* material, u32 name, const float* values) {
    const OwnedString text(textAt(name));
    exe::Material_RegisterFloat3Parameter(material, &text, values);
}

Material* makeMaterial(RainModel* model, const RainParameters& rain) {
    Material* material{};
    {
        const OwnedString name(textAt(kText_rain_mshd));
        material = exe::Material_CreateForEffectName(&name);
    }
    registerValue(material, kText_cLightningIntensity, &model->parameters.light);   // the game: its lightning, up to 51 times as bright
    registerVector(material, kText_unitspeed, model->unitSpeed);
    registerValue(material, kText_time, &model->time);
    registerVector(material, kText_box_center, model->boxCenter);
    registerValue(material, kText_box_radius, &model->parameters.boxRadius);
    if (rain.texture.length != 0) {
        auto* texture = callVirtual<Texture*>(g_device.get(), kGetTexture, {&rain.texture, 0});
        exe::Material_SetTextureSlot(material, 0, texture);
        letGo(texture);
    }
    return material;
}

DrawSection* addSection(Geometry* geometry, Declaration* declaration, Material* material, s32 dropCount) {
    void* room = exe::DrawSectionPool_AllocateStaticSlot();
    DrawSection* section = room ? exe::DrawSection_Construct(room) : nullptr;
    VertexStreams streams{};
    streams.declarations[0].address = addressOf(declaration);
    streams.count = 1;
    auto* layout = callVirtual<VertexLayout*>(g_device.get(), kGetLayout, {&streams});
    exe::DrawSection_AppendVertexStream(section, exe::Geometry_GetVertexStream(geometry, 0));
    exe::DrawSection_SetVertexLayout(section, layout);
    letGo(layout);
    letGo(declaration);
    exe::DrawSection_SetMaterial(section, material);
    letGo(material);
    exe::Geometry_AppendDrawSection(geometry, section);
    section->primitiveType = kTriangles;
    section->firstVertex = 0;
    section->firstIndex = 0;
    section->primitiveCount = dropCount * 2;
    section->vertexCount = s32(s64(float(g_vertexCount >> 2) * g_unitsPerDrop * 4.0));
    exe::MeshElement_SetBounds(section, kEverywhere);
    exe::MeshObject_ClearDrawSectionOwners(geometry);
    exe::Geometry_AppendDrawSection(geometry, section);
    letGo(section);
    letGo(geometry);
    return section;                                                       // the geometry holds it
}

void moveToCamera(RainModel* model) {
    model->cameraWay = {};
    PlayerCamera* camera = g_game->playerCamera.get();
    if ((camera->flags & 2) == 0) exe::Transform_RefreshWorldMatrix(camera);
    model->cameraPlace = camera->place;
}

void assign(Ref<Effect>& to, Ref<Effect> from) {
    Effect* before = to.get();
    if (before == from.get()) return;
    to = from;
    hold(from.get());
    letGo(before);
}
void acquire(Ref<Effect>& to, u32 name) {
    const OwnedString text(textAt(name));
    Ref<Effect> handle{};
    assign(to, *exe::EffectHandle_AcquireByName(&handle, &text, 1));
    letGo(handle.get());
}

RainModel* RainEmitter_Build(const RainParameters* self) {
    RainModel* model = newModel();
    exe::RainModelParams_Assign(&model->parameters, self);
    model->parameters.boxRadius = 2.0f * rain_streaks::kHalfBox;          // the shader's own box: larger than ours, it moves nothing
    model->parameters.light = 0.0f;
    for (float& f : model->unitSpeed) f = 0.0f;
    model->time = 0.0f;
    g_rain.shower.start(self->dropCount, {self->wind.x, self->wind.y, self->wind.z});
    weatherfx::g_sceneRain = weatherfx::sceneRain(self->dropCount);       // the sea's rings go with it
    const s32 count = s32(g_rain.shower.drops.size());

    void* room = exe::MeshObject_AllocationContextEntry();
    Geometry* geometry = room ? exe::MeshObject_Construct(room) : nullptr;
    exe::GeneratedModel_SetGeometry(model, 0, geometry, -1.0f, -1.0f);
    exe::NativeParticleGeometry_SetBounds(geometry, kEverywhere);
    Declaration* declaration{};
    {
        const OwnedString name(textAt(kText_pf43ccuf42uf42uf43_mvfm));
        declaration = callVirtual<Declaration*>(g_device.get(), kGetDeclaration, {&name});
    }
    g_vertexCount = count * 4;
    g_unitsPerDrop = 1.0f;
    auto* vertexBuffer = callVirtual<VertexBuffer*>(g_device.get(), kMakeVertexBuffer, {g_vertexCount, 1, declaration});
    exe::Geometry_SetVertexStream(geometry, 0, vertexBuffer);
    auto* indexBuffer = makeIndices(geometry, count);
    letGo(indexBuffer);
    letGo(vertexBuffer);
    g_rain.section = addSection(geometry, declaration, makeMaterial(model, *self), count);
    g_rain.model = model;
    g_rain.corners = vertexBuffer;                                        // the geometry holds it
    g_rain.lastTime = g_gameTime;
    g_rain.times = g_rain.streaks = g_rain.most = 0;
    x32::glog("rain: the scene asks for %.0f drops, wind %.0f %.0f %.0f: %d streaks around the camera, %.1f %.1f %.1f m/s", self->dropCount, self->wind.x, self->wind.y, self->wind.z, count,
              g_rain.shower.wind.x, g_rain.shower.wind.y, g_rain.shower.wind.z);

    exe::Node_PropagateRootRegistration(model, g_game->scene);
    moveToCamera(model);
    Ref<Effect> thunder{};
    assign(model->thunder, *exe::EffectHandle_Acquire(&thunder, kThunder, 1));
    letGo(thunder.get());
    acquire(model->cloud, kText_RainCloud);
    acquire(model->splashes, kText_RainSplashes);
    return model;
}

// 800B20: the rain is drawn for a camera
void RainModel_SubmitDrawSections(RainModel* self, RainView* scene, float x2, s32 arg3, s32 arg4) {
    PlayerCamera* camera = scene->camera.get();
    if (camera->isSpecial != 0 || g_rain.model != self) return;
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    const Vec3 eye = camera->place, front = camera->front;
    const float now = g_gameTime, seconds = now - g_rain.lastTime;
    if (seconds != 0.0f && camera == g_game->playerCamera.get()) {        // once for each picture: other cameras see the same drops
        g_rain.shower.step(seconds, {eye.x, eye.y, eye.z});
        g_rain.lastTime = now;
    }
    const float half = std::tan(0.5f * std::clamp(optics::camera(camera).angle, 0.02f, 2.6f)), aspect = std::clamp(camera->aspect, 1.0f, 4.0f);
    const float lines = std::clamp(static_cast<float>(g_screenHeight), 480.0f, 8640.0f);
    const rain_streaks::View view{{eye.x, eye.y, eye.z}, {front.x, front.y, front.z}, 0.5f * lines / half, half * std::sqrt(1.0f + aspect * aspect)};
    const auto& flash = weatherfx::g_flash;
    float air[3]{};                                                       // the light of the scene, as its ships get it
    for (int i = 0; i < 3; ++i) air[i] = (g_game->ambient ? g_game->ambient->colour[i] : 0.0f) + rain_streaks::kOfSun * (g_game->sun ? g_game->sun->diffuse[i] : 0.0f);
    const rain_streaks::Light light = rain_streaks::lightOf(air, weatherfx::flashLevel(flash.peak, flash.age));
    const s32 made = fillVertices(g_rain, view, g_unitsPerDrop, light);
    g_rain.streaks = u32(made);
    g_rain.most = std::max(g_rain.most, u32(made));
    if (g_rain.times++ == 600) {
        x32::glog("rain: %d streaks in the picture (most %u), light %.3f %.3f %.3f (sun %.3f), corner colour %u %u %u x %.3f, focal %.0f", made, g_rain.most, air[0], air[1], air[2], g_game->sun ? g_game->sun->diffuse[1] : 0.0f, light.red, light.green, light.blue, 1.0f + 50.0f * light.shader, view.focal);
    }
    if (made == 0) return;
    self->parameters.light = light.shader;
    self->boxCenter[0] = eye.x + front.x * rain_streaks::kAhead;
    self->boxCenter[1] = eye.y + front.y * rain_streaks::kAhead;
    self->boxCenter[2] = eye.z + front.z * rain_streaks::kAhead;
    g_rain.section->vertexCount = made * 4;
    g_rain.section->primitiveCount = made * 2;
    constexpr int kSetWorldMatrix = 13;
    callVirtual(self, kSetWorldMatrix, {&camera->world});
    exe::NativeGeneratedModel_Render(self, scene, x2, arg3, arg4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::RainModel_SubmitDrawSections), "auto_effects", "RainModel_SubmitDrawSections", GAME_MEMBER(RainModel_SubmitDrawSections)},
    {EXE_ROW(fn::effects::BSP_RainEmitter_Build), "auto_effects", "RainEmitter_Build", GAME_MEMBER(RainEmitter_Build)},
};
extern "C" const x32::Fn k3a_008023B0 = GAME_MEMBER(RainEmitter_Build); extern "C" void k3_008023B0(x32::Cpu& c) { k3a_008023B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
