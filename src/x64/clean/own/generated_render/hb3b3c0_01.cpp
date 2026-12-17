// by hand: fix_scene, 15.12.2026; the judge: weak
#include "hb3b3c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb3b3c0 {
namespace {
// B3B3C0
enum CodeFunction { kRelease = 2, kGetBufferSize = 4 };
enum DeviceFunction { kCreateVertexShader = 91, kCreatePixelShader = 106 };
enum FileFunction { kWrite = 10, kWriteNumber = 21, kWriteName = 25 };
constexpr s32 kGetCapabilities = 65;
constexpr s32 kFormatR16F = 113;
constexpr s32 kStatePointSize = 154, kStateAdaptiveTessY = 181;            // the two makers took these for alpha to coverage
constexpr s32 kA2M1 = 0x314D3241, kATOC = 0x434F5441;
constexpr s32 kSamplerStates = 16;
constexpr s32 kUsageNotWanted = 500;
enum SamplerState { kAddressU = 1, kAddressV, kMagFilter = 5, kMinFilter, kMipFilter };
enum { kClamp = 3, kPoint = 1, kLinear = 2 };

const char* textAt(u32 address) { return pointer<char>(address); }
u32 textOf(const String& text) { return text.characters ? text.characters.address : kText_nothing; }

template <class T> void resize(Array<T>& array, s32 count, s32 atLeast) {
    if (array.capacity < count && array.capacity < atLeast) {
        T* items = static_cast<T*>(exe::operator_new(atLeast * s32(sizeof(T))));
        for (s32 i = 0; i < array.count; ++i) items[i] = array.items.get()[i];
        exe::free(array.items);
        array.items.address = addressOf(items);
        array.capacity = atLeast;
    }
    for (s32 i = array.count; i < count; ++i) array.items.get()[i] = T{};
    array.count = count;
}

ShaderConstants* newConstants() {
    auto* constants = as<ShaderConstants>(allocate(sizeof(ShaderConstants)));
    if (!constants) return nullptr;
    constants->table = kTable_ShaderBuilder;
    constants->references = 1;
    constants->field_74 = 0;
    constants->field_78 = 0;
    constants->field_7C = 0;
    constants->field_80 = 0;
    constants->usedSamplers = 0;
    std::memset(constants->registers, 0xFF, sizeof(constants->registers));
    return constants;
}
MaterialPass* newPass() {
    void* room = exe::MaterialPassPool_AllocateGlobalSlot();
    MaterialPass* pass = room ? exe::MaterialPass_Construct(room) : nullptr;
    pass->vertexConstants.address = addressOf(newConstants());
    pass->pixelConstants.address = addressOf(newConstants());
    return pass;
}

bool readsInVertexShader(const ShaderDescriptor* descriptor) {
    for (u32 i = 0; i < descriptor->samplerCount; ++i) {
        if (descriptor->samplers.get()[i]->isForVertices) return true;
    }
    return false;
}

Ref<Compiled> loadShader(ShaderBuilder* self, const String& name, u32 ending, ShaderConstants* constants, DeviceFunction create) {
    CachedShader* cached{};
    {
        OwnedString end(textAt(ending)), fileName;
        cached = exe::ShaderBinaryCache_FindNextName(g_shaderCache, exe::NativeString_Concat(&name, &fileName, &end));
    }
    exe::Shader_ReflectConstantBindings(self, cached->code, constants);
    Ref<Compiled> shader{};
    callInterface(exe::D3D9Renderer_GetDevice(g_renderer), create, {cached->code, &shader});
    return shader;
}

void keepShader(ShaderBuilder* self, Compiled* shader, const String& name, u32 ending, ShaderConstants* constants) {
    s32 size = 0;
    callInterface(shader, kGetBufferSize, {0, &size});
    void* code = exe::operator_new(size);
    callInterface(shader, kGetBufferSize, {code, &size});
    exe::Shader_ReflectConstantBindings(self, code, constants);
    if (!g_compilesWithoutCache) {
        OwnedString end(textAt(ending)), fileName;
        const String* full = exe::NativeString_Concat(&name, &fileName, &end);
        ShaderBinaryCache* cache = g_shaderCache.get();
        callVirtual(cache->file.get(), kWriteName, {full, 0});
        callVirtual(cache->file.get(), kWriteNumber, {size, 0});
        callVirtual(cache->file.get(), kWrite, {code, size, 0});
        ++cache->count;
    }
    exe::free(code);
}

Ref<Compiled> compileVertexShader(ShaderBuilder* self, const s32* usedTexCoords, const s32* usedColors) {
    resize(self->usedFields, 0, 10);
    exe::ShaderBuilder_SelectInterpolatorFields(self, usedTexCoords, usedColors, &self->usedFields);
    resize(self->texCoords, 0, 1);
    resize(self->colors, 0, 1);
    exe::ShaderBuilder_AppendInterpolatorMapping(self, &self->usedFields);
    resize(self->allFields, 0, 10);
    exe::ShaderBuilder_SelectInterpolatorFields(self, 0, 0, &self->allFields);
    exe::ShaderBuilder_GenerateVertexSource(self);
    Ref<Compiled> shader{};
    exe::VertexShader_CompileWithDiagnostics(&self->name, textOf(self->surface->vertexMain), textOf(self->source), &shader);
    return shader;
}

void setVertexShader(MaterialPass* pass, Ref<Compiled> compiled) {
    void* room = allocate(16);
    void* shader = room ? exe::construct_native_vertex_shader(room, compiled) : nullptr;
    if (compiled) callInterface(compiled.get(), kRelease, {});
    exe::MaterialPass_SetVertexShader(pass, shader);
    letGo(shader);
}
void setPixelShader(MaterialPass* pass, Ref<Compiled> compiled) {
    void* room = allocate(16);
    void* shader = room ? exe::construct_native_pixel_shader(room, compiled) : nullptr;
    if (compiled) callInterface(compiled.get(), kRelease, {});
    exe::MaterialPass_SetPixelShader(pass, shader);
    letGo(shader);
}

// the samplers of the surface come before those of the light
void findLightSampler(const ShaderBuilder* self, u32 name, s32& sampler) {
    {
        const OwnedString text(textAt(name));
        if (exe::ShaderDescriptor_FindSamplerByName(self->light, &text) == -1) return;
    }
    const OwnedString text(textAt(name));
    s32 before = 0;
    for (u32 i = 0; i < self->surface->samplerCount; ++i) {
        if (!self->surface->samplers.get()[i]->isForVertices) ++before;
    }
    sampler = exe::ShaderDescriptor_FindSamplerByName(self->light, &text) + before;
}

void setSamplersAndStates(ShaderBuilder* self, MaterialPass* pass) {
    for (s32& count : self->samplerCounts) count = 0;
    exe::ShaderBuilder_AddDescriptorSamplers(self, pass, self->surface);
    exe::ShaderBuilder_AddDescriptorSamplers(self, pass, self->light);
    exe::ShaderBuilder_ApplyDescriptorRenderStates(self, pass, self->surface);
    exe::ShaderBuilder_ApplyDescriptorRenderStates(self, pass, self->light);
    const u32 usedSamplers = pass->pixelConstants->usedSamplers;
    for (s32 i = 0; i < kSamplerStates; ++i) {
        if ((usedSamplers & (1u << i)) == 0) exe::MaterialPass_RemoveSamplerSlot(pass, i);
    }
    if (self->surface->hasAlphaTest && !self->light->withoutCoverage) {
        if (callVirtual<Capabilities*>(g_renderer.get(), kGetCapabilities)->isNvidia) {
            exe::MaterialPass_SetRenderState(pass, kStateAdaptiveTessY, kATOC);
        }
        else {
            exe::MaterialPass_SetRenderState(pass, kStatePointSize, kA2M1);
        }
    }
    findLightSampler(self, kText_ShadowMap, pass->shadowMap);
    findLightSampler(self, kText_ShadowTexture, pass->shadowTexture);
    if (pass->shadowMap == -1) return;
    const s32 filter = self->hasSmoothShadows ? kLinear : kPoint;
    exe::MaterialPass_SetSamplerState(pass, pass->shadowMap, kMinFilter, filter);
    exe::MaterialPass_SetSamplerState(pass, pass->shadowMap, kMagFilter, filter);
    exe::MaterialPass_SetSamplerState(pass, pass->shadowMap, kMipFilter, 0);
    exe::MaterialPass_SetSamplerState(pass, pass->shadowMap, kAddressU, kClamp);
    exe::MaterialPass_SetSamplerState(pass, pass->shadowMap, kAddressV, kClamp);
}

MaterialPass* ShaderBuilder_CompileMaterialPass(ShaderBuilder* self, s32 arg1, ShaderDescriptor* surface, ShaderDescriptor* light) {
    self->field_78 = arg1;
    self->surface.address = addressOf(surface);
    self->light.address = addressOf(light);
    OwnedString name;
    name.assign(self->name);
    if (g_compilesShaders) exe::log(kText_s, textOf(self->name));
    const s32 pathEnd = exe::NativeString_ReverseFindAnyByte(&self->name, kText_slash, 0x7FFFFFFF);
    if (pathEnd != -1) {
        OwnedString fileName;
        name.assign(*exe::NativeString_Substring(&self->name, &fileName, pathEnd + 1, self->name.length));
    }
    const bool compiles = g_compilesShaders || g_compilesWithoutCache;
    if (compiles) {
        exe::ShaderBuilder_AppendVertexInputs(self);
        exe::ShaderBuilder_AppendVertexSystemFields(self);
        exe::ShaderBuilder_SelectInterpolatorFields(self, 0, 0, &self->allFields);
        exe::ShaderBuilder_AppendInterpolatorMapping(self, &self->allFields);
        exe::ShaderBuilder_AppendPixelSystemFields(self);
    }
    MaterialPass* pass = newPass();

    // compiled once only to learn which interpolators the pixel shader reads
    s32 usedTexCoords[10]{}, usedColors[2]{};
    if (compiles) {
        exe::ShaderBuilder_GeneratePixelSource(self, &self->allFields, &self->allFields);
        Ref<Compiled> trial{};
        exe::PixelShader_CompileAndCollectInputUsage(&self->name, textOf(surface->pixelMain), textOf(self->source), &trial, usedTexCoords, usedColors);
        if (!trial) return nullptr;
    }
    const bool readsTextures = readsInVertexShader(self->surface.get()) || readsInVertexShader(self->light.get());
    const bool isPossible = exe::D3D9Renderer_CheckVertexTextureRenderTargetFormat(g_renderer, kFormatR16F) || !readsTextures;

    Ref<Compiled> vertexShader{};
    if (isPossible && !compiles) {
        vertexShader = loadShader(self, name, kText_vso, pass->vertexConstants.get(), kCreateVertexShader);
    }
    else if (isPossible) {
        vertexShader = compileVertexShader(self, usedTexCoords, usedColors);
        if (!vertexShader) return nullptr;
        keepShader(self, vertexShader.get(), name, kText_vso, pass->vertexConstants.get());
    }
    setVertexShader(pass, vertexShader);

    Ref<Compiled> pixelShader{};
    if (isPossible && !compiles) {
        pixelShader = loadShader(self, name, kText_pso, pass->pixelConstants.get(), kCreatePixelShader);
    }
    else if (isPossible) {
        exe::ShaderBuilder_GeneratePixelSource(self, &self->allFields, &self->usedFields);
        const s32 usage = kUsageNotWanted;
        exe::PixelShader_CompileAndCollectInputUsage(&self->name, textOf(surface->pixelMain), textOf(self->source), &pixelShader, &usage, &usage);
        if (!pixelShader) return nullptr;
        keepShader(self, pixelShader.get(), name, kText_pso, pass->pixelConstants.get());
    }
    setPixelShader(pass, pixelShader);
    setSamplersAndStates(self, pass);
    return pass;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_CompileMaterialPass), "auto_render", "ShaderBuilder_CompileMaterialPass", GAME_MEMBER(ShaderBuilder_CompileMaterialPass)},
};
extern "C" const x32::Fn k3a_00B3B3C0 = GAME_MEMBER(ShaderBuilder_CompileMaterialPass); extern "C" void k3_00B3B3C0(x32::Cpu& c) { k3a_00B3B3C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
