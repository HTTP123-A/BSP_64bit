// hot_draw.cpp - draws the entries of a batch, and fills the shader constants and textures of one entry before its draw call.
#include "shared/owners.h"
#include "hot_entry.h"
#include <cstring>
#include "exe/addresses.h"

namespace {
using namespace hot;

constexpr u8 kNone = 0xFF;                                                // register numbers: the shader does not use it
struct ShaderConstant { s32 firstRegister, count; u8 unknown08[0x18]; };
struct RegisterMap {                                                      // which register of a shader takes what
    u8 unknown00[8], world, inverseWorld, unknown0A[0x16];
    u8 streamScale, streamShift, unknown22[0x0E];
    u8 bones, unknown31, skin, opacity, detailFade, lightCount, lights, colour;
    u8 unknown38[6], worldRows, inverseRows;
    u8 unknown40[0x38];
    Ref<ShaderConstant> constants;
    s32 constantCount;
};
AT(RegisterMap, streamScale, 0x20); AT(RegisterMap, bones, 0x30); AT(RegisterMap, worldRows, 0x3E); AT(RegisterMap, constants, 0x78);
struct PassTexture { u32 slot, source; };
struct MaterialPass {
    u8 unknown00[0x14];
    Ref<Shader> shader;
    u8 unknown18[0x44];
    Ref<PassTexture> textures[4];
    u32 textureCount;
    Ref<RegisterMap> vertex, pixel;
    s32 shadowSlot, sceneShadowSlot;                                      // -1 = not used
    u32 unknown80, noShadow;
};
AT(MaterialPass, textures, 0x5C); AT(MaterialPass, vertex, 0x70); AT(MaterialPass, noShadow, 0x84);

struct Light : Node { u8 unknown14C[0x28]; u32 shadowMap; u8 unknown178[0x0C]; float colour[4]; u8 unknown194[0x58]; Vec3 at; float radius; };
AT(Light, shadowMap, 0x174); AT(Light, colour, 0x184); AT(Light, at, 0x1EC);
struct LightList { Ref<LightList> next; u32 unknown04; Ref<Light> light; };
struct Lights { u8 unknown00[0x1C]; Ref<LightList> list; };
struct SkinBone { Ref<Node> node; u8 unknown04[0x1C]; Matrix fromModel; };
struct Animator { u32 table; u8 unknown04[0x30]; u32 skeleton; };
struct Model : Node {
    u8 unknown14C[0x18];
    Ref<Ref<Light>> lights;
    s32 lightCount;
    u32 unknown16C;
    Ref<Lights> allLights;
    u8 unknown174[0x10];
    u32 bones;                                                            // Ref<Node>[] of a rigid model, SkinBone[] of a skinned one
    s32 boneCount;
    u32 unknown18C;
    Ref<float> skin;                                                      // made beforehand by the animator
    Animator* animator() const { return x32::gp<Animator>(*reinterpret_cast<const u32*>(unknown130)); }
};
AT(Model, lights, 0x164); AT(Model, allLights, 0x170); AT(Model, bones, 0x184); AT(Model, skin, 0x190);
static_assert(sizeof(SkinBone) == 0x60);

struct Batch { u8 unknown00[0x0C]; Ref<Ref<DrawEntry>> entries; s32 count; };

constexpr int kDeviceReadySlot = 11, kSetTextureSlot = 76, kTextureSlot = 11, kPassConstantsSlot = 12, kDeclarationSlot = 9, kIsKindSlot = 3, kShadowTextureSlot = 2, kDrawSlot = 5;

using Register = float[4];
struct Constants {
    Register* r;
    explicit Constants(u32 block) : r(x32::gp<Register>(block + 4)) {}
    void set(u32 number, __m128 v) { _mm_storeu_ps(r[number], v); }
    void set(u32 number, float first) { set(number, _mm_set_ss(first)); }
    void setMatrix(u32 number, const Matrix& m, int rows) {               // the shaders want columns
        if (rows < 2 || rows > 4) return;
        Rows v = load(m);
        _MM_TRANSPOSE4_PS(v.r[0], v.r[1], v.r[2], v.r[3]);
        for (int i = 0; i < rows; ++i) set(number + i, v.r[i]);
    }
};
struct Draw { Cpu& c; const MaterialPass& pass; DrawEntry& entry; Constants vertex, pixel; const RegisterMap &vertexMap, &pixelMap; Model& model; };

void setTexture(Cpu& c, u32 slot, u32 texture) { callVirtual(c, x32::gp(owners::renderer<u32>()), kSetTextureSlot, {slot, texture}); }
const Matrix& inverseOf(Cpu& c, Node& node) {
    if ((node.flags & kInverseReady) == 0) callGame(c, ::game::exe::fn::physics::matrixToPart, {}, addressOf(&node));
    return node.inverseWorld;
}

void setPassTextures(const Draw& d) {
    for (u32 i = 0; i < d.pass.textureCount; ++i) {
        const PassTexture& texture = *d.pass.textures[i].get();
        const void* source = x32::gp(texture.source);
        setTexture(d.c, texture.slot, callVirtual(d.c, source, kTextureSlot));
        callVirtual(d.c, source, kPassConstantsSlot, {addressOf(&d.entry), d.pass.vertex.address, d.pass.pixel.address, ::game::exe::var::hotDraw::vertexBlock, ::game::exe::var::hotDraw::pixelBlock});
    }
}
int rowsOf(const RegisterMap& map, s32 number) {
    int rows = 0;
    for (s32 i = 0; i < map.constantCount; ++i)
        if (map.constants[i].firstRegister == number) rows = map.constants[i].count;
    return rows;
}
void setParameters(Draw& d) {
    const Material& material = *d.entry.surface->material.get();
    const u32 view = d.entry.camera->kind;
    for (s32 i = 0; i < material.parameterCount; ++i) {
        const Parameter& parameter = *material.parameters[i].get();
        const s32 vertex = parameter.vertexRegister[view], pixel = parameter.pixelRegister[view];
        const float* value = parameter.value.get();
        const Matrix& matrix = *reinterpret_cast<const Matrix*>(value);
        if (vertex > -1) {
            if (parameter.isMatrix) d.vertex.setMatrix(vertex, matrix, rowsOf(d.vertexMap, vertex));
            else std::memcpy(d.vertex.r[vertex], value, 4 * parameter.words);
        }
        if (pixel > -1) {
            if (parameter.isMatrix) d.pixel.setMatrix(pixel, matrix, 4);
            else std::memcpy(d.pixel.r[pixel], value, 4 * parameter.words);
        }
    }
}
// memreview: a bone takes three of the 256 registers of the block, a model file may have more bones than fit behind the first one; the rest would go over the data behind the block
s32 bonesThatFit(u32 first, s32 count) { return std::min(count, static_cast<s32>((256 - std::min(first, 256u)) / 3)); }
void setBones(Draw& d) {
    if (d.vertexMap.bones == kNone) return;
    const Ref<Node>* bones = x32::gp<Ref<Node>>(d.model.bones);
    const s32 count = bonesThatFit(d.vertexMap.bones, d.model.boneCount);
    for (s32 i = 0; i < count; ++i) {
        Node& bone = bones[i] ? *bones[i].get() : d.model;                // memreview: a name that the file or the parent of a copy has not: the part stays with the model
        refreshWorld(bone);
        d.vertex.setMatrix(d.vertexMap.bones + 3 * i, bone.world, 3);
    }
}
void setSkin(Draw& d) {
    if (d.vertexMap.skin == kNone) return;
    const Animator* animator = d.model.animator();
    if (animator && static_cast<u8>(callVirtual(d.c, animator, kIsKindSlot, {global<u32>(::game::exe::var::hotDraw::skinnedAnimator)}))) {
        if (d.model.skin) std::memcpy(d.vertex.r[d.vertexMap.skin], d.model.skin.get(), static_cast<size_t>(std::max(bonesThatFit(d.vertexMap.skin, static_cast<s32>(x32::m32(animator->skeleton + 8))), 0)) * 3 * sizeof(Register));
        return;
    }
    if (d.model.boneCount <= 0) return;
    const Matrix& toModel = inverseOf(d.c, d.model);
    const SkinBone* bones = x32::gp<SkinBone>(d.model.bones);
    const s32 count = bonesThatFit(d.vertexMap.skin, d.model.boneCount);
    for (s32 i = 0; i < count; ++i) {
        refreshWorld(*bones[i].node.get());
        Matrix inWorld, inModel;
        composeAffine(inWorld, bones[i].fromModel, bones[i].node->world);
        composeAffine(inModel, inWorld, toModel);
        d.vertex.setMatrix(d.vertexMap.skin + 3 * i, inModel, 3);
    }
}
// packed vertex data: scale and shift of every element
void setStreams(Draw& d) {
    if (d.vertexMap.streamScale == kNone) return;
    const ShaderParameters& shader = *d.pass.shader->parameters.get();
    const Surface& surface = *d.entry.surface.get();
    u32 scale = d.vertexMap.streamScale, shift = d.vertexMap.streamShift;
    const s32 room = static_cast<s32>(shift - scale);
    s32 left = d.entry.camera->kind == kShadow ? shader.shadowStreams : shader.streams, free = room;
    for (u32 i = 0; i < surface.streamCount && left != 0 && free != 0; ++i) {
        const VertexStream& stream = *surface.streams[i].get();
        const s32 count = std::min<s32>(x32::m32(callVirtual(d.c, &stream, kDeclarationSlot) + 0x10), room);
        for (s32 k = 0; k < count; ++k) {
            const StreamRecord* record = stream.records ? &stream.records[k] : nullptr;
            d.vertex.set(scale++, record ? _mm_loadu_ps(record->scale) : splat(1.0f));
            d.vertex.set(shift++, record ? _mm_loadu_ps(record->shift) : _mm_setzero_ps());
        }
        if (count > 0) {
            left -= count;
            free -= count;
        }
    }
}
void setPlace(Draw& d) {
    if (d.vertexMap.world != kNone || d.pixelMap.world != kNone) refreshWorld(d.model);
    if (d.vertexMap.world != kNone) d.vertex.setMatrix(d.vertexMap.world, d.model.world, d.vertexMap.worldRows);
    if (d.pixelMap.world != kNone) d.pixel.setMatrix(d.pixelMap.world, d.model.world, d.vertexMap.worldRows);
}
void setLookAndInverse(Draw& d) {
    if (d.vertexMap.opacity != kNone) d.vertex.set(d.vertexMap.opacity, d.entry.opacity);
    if (d.pixelMap.opacity != kNone) d.pixel.set(d.pixelMap.opacity, d.entry.opacity);
    if (d.pixelMap.detailFade != kNone) d.pixel.set(d.pixelMap.detailFade, fadeBySize(*d.entry.mesh.get(), d.entry.size, 0.01f));
    if (d.vertexMap.inverseWorld != kNone) d.vertex.setMatrix(d.vertexMap.inverseWorld, inverseOf(d.c, d.model), d.vertexMap.inverseRows);
    const __m128 colour = _mm_loadu_ps(d.entry.surface->material->colour);
    if (d.pixelMap.colour != kNone) d.pixel.set(d.pixelMap.colour, colour);
    if (d.vertexMap.colour != kNone) d.vertex.set(d.vertexMap.colour, colour);
}
void setShadowTextures(const Draw& d) {
    if (d.pass.sceneShadowSlot != -1) setTexture(d.c, d.pass.sceneShadowSlot, callGame(d.c, ::game::exe::fn::effects::shipShadow, {}, owners::renderService<u32>()));
    if (d.pass.shadowSlot == -1) return;
    const LightList& end = *d.model.allLights->list.get();
    const LightList& first = *end.next.get();                             // the sun
    const u32 map = &first == &end ? 0 : first.light->shadowMap;
    setTexture(d.c, d.pass.shadowSlot, map ? callVirtual(d.c, x32::gp(map), kShadowTextureSlot) : d.pass.noShadow);
}
void setPointLights(Draw& d) {
    if (d.vertexMap.lightCount == kNone) return;
    const s32 count = std::min(d.model.lightCount, 4);
    d.vertex.set(d.vertexMap.lightCount, static_cast<float>(count));
    if (d.vertexMap.lights == kNone) return;
    for (s32 i = 0; i < count; ++i) {
        const Light& light = *d.model.lights[i].get();
        d.vertex.set(d.vertexMap.lights + 2 * i, _mm_loadu_ps(&light.at.x));
        d.vertex.set(d.vertexMap.lights + 2 * i + 1, _mm_loadu_ps(light.colour));
    }
}

// ---- the replaced functions
void buildConstants(Cpu& c) {
    const MaterialPass& pass = *self<MaterialPass>(c);
    DrawEntry& entry = *pointer<DrawEntry>(c, 0);
    Draw d{c, pass, entry, Constants(::game::exe::var::hotDraw::vertexBlock), Constants(::game::exe::var::hotDraw::pixelBlock), *pass.vertex.get(), *pass.pixel.get(), static_cast<Model&>(*entry.node.get())};
    setPassTextures(d);
    setParameters(d);
    setBones(d);
    setSkin(d);
    setStreams(d);
    setPlace(d);
    setLookAndInverse(d);
    setShadowTextures(d);
    setPointLights(d);
    leave(c, 2);
}
void drawBatch(Cpu& c) {
    const Batch& batch = *self<Batch>(c);
    if (static_cast<u8>(callVirtual(c, x32::gp(owners::renderer<u32>()), kDeviceReadySlot))) {
        global<u32>(::game::exe::var::hotDraw::drawCounter) = 0;
        if (x32::draw_many && x32::draw_many(batch.entries.address, batch.count)) { leave(c, 2); return; }
        for (s32 i = 0; i < batch.count; ++i) {
            DrawEntry& entry = *batch.entries[i].get();
            callVirtual(c, entry.surface->material->shader.get(), kDrawSlot, {addressOf(&entry)});
        }
    }
    leave(c, 2);
}

x32::Rep replaced[] = {
    {0xB42350, "hot_draw", "buildConstants", buildConstants},
    {0xB55550, "hot_draw", "drawBatch", drawBatch},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_draw() { return registered; }
