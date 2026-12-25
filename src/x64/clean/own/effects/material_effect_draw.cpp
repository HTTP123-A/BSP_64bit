// material_effect_draw.cpp - the effect of a material (class table D61A00): which of its passes draws a surface in which view, the registers its
// shaders give to a parameter of the material, and the generator of the instances of a mesh section.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"
#include "own/hot_entry.h"

namespace effects_material_effect_draw {
namespace {
using namespace ::game;
namespace exe = ::game::exe;
using hot::DrawEntry;

constexpr int kViewKinds = 14;                                            // hot::ViewKind and more
constexpr u32 kMainView = 0, kGeometryView = 6;                           // 6: the pass of the scene into three targets at once (B156C0)
constexpr float kSolid = 1.0f;                                            // the opacity from which a surface is not faded
constexpr s32 kNoRegister = -1;                                           // the shader does not use the parameter

struct ShaderConstant { s32 registerIndex; u8 unknown04[0x10]; String name; u8 unknown1C[4]; };
static_assert(sizeof(ShaderConstant) == 0x20 && offsetof(ShaderConstant, name) == 0x14);
struct RegisterMap { u8 unknown00[0x78]; Ref<ShaderConstant> constants; s32 constantCount; };
static_assert(offsetof(RegisterMap, constants) == 0x78);
struct MaterialPass { u8 unknown00[0x70]; Ref<RegisterMap> vertex, pixel; };
static_assert(offsetof(MaterialPass, vertex) == 0x70 && offsetof(MaterialPass, pixel) == 0x74);
struct EffectParameters : hot::ShaderParameters { String instanceGenerator; };        // its name: "building", "generic" or none
static_assert(offsetof(hot::ShaderParameters, fades) == 0x16 && sizeof(hot::ShaderParameters) == 0x28);
struct MaterialEffect {
    u8 unknown00[8];
    u8 showsBounds;                                                       // debug: a sphere around what is drawn; the constructor clears it
    u8 unknown09[0xBB];
    Ref<EffectParameters> parameters;
    Ref<MaterialPass> passes[kViewKinds];                                 // by view kind
    Ref<MaterialPass> fadedPass;                                          // the main view of a surface that fades out
    u8 unknown104[0x34];
    Ref<MaterialPass> shadowPass;                                         // instead of passes[kShadow]
};
static_assert(offsetof(MaterialEffect, showsBounds) == 0x08 && offsetof(MaterialEffect, parameters) == 0xC4 && offsetof(MaterialEffect, passes) == 0xC8);
static_assert(offsetof(MaterialEffect, fadedPass) == 0x100 && offsetof(MaterialEffect, shadowPass) == 0x138);

// ---- drawing
struct Light { u32 table; };
struct LightLink { Ref<LightLink> next, previous; Ref<Light> light; };
struct LightList { u8 unknown00[0x1C]; Ref<LightLink> end; u32 count; };   // std::list; end->next is the first
static_assert(offsetof(LightLink, light) == 0x08 && offsetof(LightList, end) == 0x1C && offsetof(LightList, count) == 0x20);
struct DrawnNode : hot::Node { u8 unknown14C[0x24]; Ref<LightList> lights; };
static_assert(offsetof(DrawnNode, lights) == 0x170);

constexpr int kBoundsSlot = 18, kIsKindSlot = 3, kShowSphereSlot = 50;    // table slots of a node, a light, the renderer

void draw(MaterialPass* pass, DrawEntry* entry, Light* light) { call(exe::fn::materialPass::bindGeometryAndDraw, pass, {entry, light}); }

// the first light of a list, as the exe's checked iterator reads it
Light* firstLight(const LightList& lights) {
    const LightLink* end = lights.end.get();
    const LightLink* first = end->next.get();
    if (first == end) call(exe::fn::crt::invalidParameter, 0);
    return first->light.get();
}
bool isSun(const Light* light) { return callVirtual<bool>(light, kIsKindSlot, {call(exe::fn::render::BSP_Render_GetOverrideContextWord, 0)}); }

bool isFaded(const DrawEntry& entry) { return kSolid > entry.opacity; }
// asked for anew before each draw, as the exe does: a draw may change the camera or the entry
MaterialPass* passFor(const MaterialEffect& effect, const DrawEntry& entry) {
    const u32 view = entry.camera->kind;
    return (isFaded(entry) && view == kMainView ? effect.fadedPass : effect.passes[view]).get();
}

// B45360
// draws one surface with the pass for this view: once without a light, or for the lights of its node when that is the sun.
// sic: every turn of the loop looks at the first light of the list, so a second light draws the surface with the sun again.
void drawEntry(MaterialEffect* self, DrawEntry* entry) {
    const u32 view = entry->camera->kind;
    if (view == hot::kShadow && self->shadowPass) return draw(self->shadowPass.get(), entry, nullptr);
    if (self->parameters->fades && isFaded(*entry) && view == kGeometryView) return;

    DrawnNode* node = static_cast<DrawnNode*>(entry->node.get());
    const LightList* lights = node->lights.get();
    if (self->showsBounds && view == kMainView) {
        void* renderer = owners::renderer<Ref<void>>().get();
        callVirtual(renderer, kShowSphereSlot, {callVirtual(node, kBoundsSlot), entry->camera, entry->sides});
    }

    if (!lights) {
        if (MaterialPass* pass = passFor(*self, *entry)) draw(pass, entry, nullptr);
        return;
    }
    for (u32 i = 0; i < lights->count; ++i) {
        Light* light = firstLight(*lights);
        if (!isSun(light)) continue;
        if (MaterialPass* pass = passFor(*self, *entry)) draw(pass, entry, light);
    }
}

// ---- parameters
struct Parameter {                                                        // a value of the material's own for its shaders
    String name;
    Ref<float> value;
    u32 words;
    u8 isMatrix, unknown11[3];
    s32 vertexRegister[kViewKinds], pixelRegister[kViewKinds];            // by view kind
};
static_assert(offsetof(Parameter, vertexRegister) == 0x14 && offsetof(Parameter, pixelRegister) == 0x4C && sizeof(Parameter) == 0x84);
struct Material { u8 unknown00[0x80]; Ref<Parameter> parameters[32]; s32 parameterCount; };
static_assert(offsetof(Material, parameters) == 0x80 && offsetof(Material, parameterCount) == 0x100);

bool sameText(const String& a, const String& b) {
    return a.length == b.length && (a.length == 0 || call<s32>(exe::fn::other::stricmp, 0, {a.characters, b.characters}) == 0);
}
s32 registerOf(const RegisterMap& map, const String& name) {
    for (s32 i = 0; i != map.constantCount; ++i) {
        const ShaderConstant* constant = &map.constants[i];
        const String* itsName = call<const String*>(exe::fn::render::BSP_ShaderConstant_GetNameHeader, constant);
        if (sameText(*itsName, name)) return call<s32>(exe::fn::render::BSP_ShaderConstant_GetRegisterIndex, constant);
    }
    return kNoRegister;
}
Parameter* addParameter(Material& material) {
    Parameter* made = call<Parameter*>(exe::fn::render::BSP_MaterialParameter_Allocate, static_cast<u32>(sizeof(Parameter)));
    if (made) {
        made->name.construct();
        std::fill_n(made->vertexRegister, kViewKinds, kNoRegister);
        std::fill_n(made->pixelRegister, kViewKinds, kNoRegister);
        made->value.address = 0;
        made->isMatrix = 0;
    }
    material.parameters[material.parameterCount++].address = addressOf(made);
    return made;
}
void assignName(String& to, const String& from) {
    if (&to == &from) return;
    call(exe::fn::other::BSP_NativeString_Resize, &to, {from.length, true});
    if (from.length != 0) call(exe::fn::other::memcpy, 0, {to.characters, from.characters, to.length});
}

// B44D60
// writes down where the shaders of every pass take the value called `name`. The parameter is filled (and made, when the caller has none yet) only
// if a shader uses it; views whose shaders do not use it keep what they had. Answers the parameter
Parameter* bindParameter(MaterialEffect* self, Material* material, Parameter* parameter, const String* name, float* value, u32 words, u8 isMatrix) {
    bool filled = false;
    for (int view = 0; view < kViewKinds; ++view) {
        const MaterialPass* pass = self->passes[view].get();
        if (!pass) continue;
        const s32 vertex = registerOf(*pass->vertex.get(), *name);
        const s32 pixel = registerOf(*pass->pixel.get(), *name);
        if (vertex <= kNoRegister && pixel <= kNoRegister) continue;
        if (!filled) {
            if (!parameter) parameter = addParameter(*material);
            assignName(parameter->name, *name);
            parameter->value.address = addressOf(value);
            parameter->words = words;
            parameter->isMatrix = isMatrix;
            filled = true;
        }
        parameter->vertexRegister[view] = vertex;
        parameter->pixelRegister[view] = pixel;
    }
    return parameter;
}

// ---- instances
struct Counted { u32 table; s32 users; };                                 // the last user deletes it through slot 0
struct InstanceGenerator : Counted { u8 unknown08[0x14]; };
struct GeneratorBinding : Counted { s32 number; Ref<InstanceGenerator> generator; };
static_assert(sizeof(InstanceGenerator) == 0x1C && offsetof(GeneratorBinding, number) == 8 && sizeof(GeneratorBinding) == 0x10);
struct MeshSection;

void letGo(Counted* object) {
    if (call<s32>(global<u32>(exe::var::imports::interlockedDecrement), 0, {&object->users}) == 0) callVirtual(object, 0);
}
bool isCalled(const String& name, u32 text) { return call<bool>(exe::fn::nativeString::equalsCStringInsensitive, &name, {text}); }
template <class T> T* newObject() { return call<T*>(exe::fn::crt::newMemory, 0, {static_cast<u32>(sizeof(T))}); }
InstanceGenerator* newGenerator(u32 constructor, MeshSection* section, u32 source) {
    InstanceGenerator* memory = newObject<InstanceGenerator>();
    return memory ? call<InstanceGenerator*>(constructor, memory, {section, source}) : nullptr;
}
GeneratorBinding* newBinding() {
    GeneratorBinding* made = newObject<GeneratorBinding>();
    if (!made) return nullptr;
    made->table = exe::var::rdata::rdata_D619F8;
    made->users = 1;
    made->generator.address = 0;
    made->number = global<s32>(exe::var::data::data_108FD30)++;
    return made;
}

// B451D0
// gives a mesh section the instance generator its material's effect asks for by name. source: ? what the generator is made from
void attachGenerator(MaterialEffect* self, MeshSection* section, u32 source) {
    const String& name = self->parameters->instanceGenerator;
    if (name.isEmpty()) return;
    InstanceGenerator* generator;
    if (isCalled(name, exe::var::text::building)) generator = newGenerator(exe::fn::other::BSP_BuildingInstanceGenerator_Construct, section, source);
    else if (isCalled(name, exe::var::text::generic)) generator = newGenerator(exe::fn::other::BSP_ConstructNativeGenericInstanceGenerator_00b4, section, source);
    else return;
    if (!generator) return;

    GeneratorBinding* binding = newBinding();                             // sic: used without a check when there is no memory
    call(exe::fn::camera::BSP_InstanceGeneratorBinding_SetGenerator, binding, {generator});
    letGo(generator);                                                     // the binding holds it now, and the section the binding
    call(exe::fn::render::BSP_DrawSection_SetInstanceGeneratorBinding, section, {binding});
    if (binding) letGo(binding);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MaterialEffect_DispatchEntry), "effects_material_effect_draw", "drawEntry", GAME_MEMBER(drawEntry)},
    {EXE_ROW(fn::effects::MaterialEffect_BindParameterRegisters), "effects_material_effect_draw", "bindParameter", GAME_MEMBER(bindParameter)},
    {EXE_ROW(fn::scene::attachGenerator), "effects_material_effect_draw", "attachGenerator", GAME_MEMBER(attachGenerator)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects_material_effect_draw
