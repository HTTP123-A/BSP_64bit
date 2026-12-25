// materials.cpp - copies of a material, and the values it has of its own for the shaders of its effect. How one is made: effects/material_construct.cpp
#include "render_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
namespace exe = ::game::exe;
template <class T> void share(Ref<T>& place, Ref<T> with) {               // place: raw memory
    place = with;
    if (with) _InterlockedIncrement(reinterpret_cast<WinLong*>(&reinterpret_cast<CountedObject*>(with.get())->users));
}

// B18B60
// the copy has the same pictures, colours and effect; values of its own for the shaders it has none yet
Material* copyConstruct(Material* self, const Material* from) {
    self->table = exe::var::rdata::rdata_D5E520;
    self->users = 1;
    self->unknown8 = from->unknown8;
    self->unknownC = from->unknownC;
    self->isUserOfC = from->isUserOfC;
    if (self->isUserOfC) share(self->unknownC, from->unknownC);
    for (Ref<Texture>& texture : self->textures) texture.address = 0;
    self->textureCount = std::max<s16>(from->textureCount, 0);
    for (s32 i = 0; i < self->textureCount; ++i) share(self->textures[i], from->textures[i]);
    std::memcpy(self->colours, from->colours, sizeof(self->colours));
    share(self->effect, from->effect);
    self->parameterCount = 0;
    self->unknown104 = from->unknown104;
    self->unknown108 = from->unknown108;
    self->isCopy = 1;
    return self;
}

// B17E10
// the effect keeps the value for its shaders: in the parameter of this name, or in a new one. Without an effect nothing happens; the answer is the effect's
u32 setParameter(Material* self, const String* name, const void* value, u32 words, u32 isMatrix) {
    constexpr int kSetParameter = 4;
    if (!self->effect) return 0;
    const MaterialParameter* known = nullptr;
    for (s32 i = 0; i < self->parameterCount && !known; ++i)
        if (sameName(self->parameters[i]->name, *name)) known = self->parameters[i].get();
    return callVirtual(self->effect.get(), kSetParameter, {self, known, name, value, words, isMatrix});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::material::copyConstruct), "render_materials", "copyConstruct", GAME_MEMBER(copyConstruct)},
    {EXE_ROW(fn::render::addParameter), "render_materials", "setParameter", GAME_MEMBER(setParameter)},
};
extern "C" const x32::Fn k3a_00B18B60 = GAME_MEMBER(copyConstruct); extern "C" void k3_00B18B60(x32::Cpu& c) { k3a_00B18B60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
