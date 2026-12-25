// material_construct.cpp - a material on its effect (the shaders, class table D5E534 and its kinds), and the pictures an effect brings along for all its materials.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects_material_construct {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct Counted { u32 table; s32 users; };                                 // the last user deletes it through slot 0
template <class T, int ROOM> struct Slots {                               // a fixed row of the exe: to ask for a place behind the count makes the row longer
    T items[ROOM];
    s16 count;
    bool has(u32 i) const { return i < static_cast<u32>(count); }
    T& at(u32 i) {
        if (!has(i)) count = static_cast<s16>(i + 1);
        return items[i];
    }
};
struct Texture;
struct MaterialEffect : Counted {
    static constexpr int kMostTextures = 11;
    u32 unknown08;
    Slots<Ref<Texture>, kMostTextures> textures;
    Slots<String, kMostTextures> textureNames;                            // files, or names that the renderer's script turns into files
    u8 unknown98[0x1C];
    u8 isUsed;                                                            // ? a material stands on it; the device clears it when it forgets the sources (card.cpp)
};
AT(MaterialEffect, textures, 0x0C); AT(MaterialEffect, textureNames, 0x3C); AT(MaterialEffect, isUsed, 0xB4);
static_assert(offsetof(MaterialEffect, textures.count) == 0x38 && offsetof(MaterialEffect, textureNames.count) == 0x94);
struct Material : Counted {
    static constexpr int kMostTextures = 9;
    u32 unknown08, unknown0C;                                             // ? 0C: a counted object, shared by the copies of the material
    Slots<Ref<Texture>, kMostTextures> textures;
    u8 light[0x44];                                                       // its colours
    Ref<MaterialEffect> effect;
    Ref<void> parameters[32];                                             // values of its own for the shaders
    s32 parameterCount;
    s32 unknown104, unknown108;
    u8 unknown10C, unknown10D, unknown10E[2];                             // 10C: 1 in a copy
};
AT(Material, textures, 0x10); AT(Material, light, 0x38); AT(Material, effect, 0x7C); AT(Material, parameterCount, 0x100); AT(Material, unknown10C, 0x10C);
static_assert(offsetof(Material, textures.count) == 0x34 && sizeof(Material) == 0x110);

template <class T> void hold(T* object) {
    if (object) call(global<u32>(exe::var::imports::interlockedIncrement), 0, {&reinterpret_cast<Counted*>(object)->users});
}
template <class T> void letGo(T* object) {
    if (object && call<s32>(global<u32>(exe::var::imports::interlockedDecrement), 0, {&reinterpret_cast<Counted*>(object)->users}) == 0) callVirtual(object, 0);
}

// B18900
Material* construct(Material* self, MaterialEffect* effect) {
    self->table = exe::var::rdata::rdata_D5E520;
    self->users = 1;
    self->unknown08 = self->unknown0C = 0;
    for (Ref<Texture>& texture : self->textures.items) texture.address = 0;
    self->textures.count = 0;
    call(exe::fn::scene::beginLight, self->light);
    self->parameterCount = 0;
    self->unknown104 = self->unknown108 = -1;
    self->unknown10C = self->unknown10D = 0;
    setRef(self->effect, effect);
    hold(effect);
    if (MaterialEffect* used = self->effect.get()) used->isUsed = 1;
    return self;
}

// ---- pictures of an effect
void assign(String& to, const String& from) {
    call(exe::fn::other::BSP_NativeString_Resize, &to, {from.length, true});
    if (from.length != 0) call(exe::fn::other::memcpy, 0, {to.characters, from.characters, to.length});
}
void destroy(const String& text) {
    if (!text.characters) return;
    void* pool = call<void*>(exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
    call(exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {text.characters, text.length + 1, true});
}
Texture* loadTexture(const String& file) {                                // with a user: the caller
    constexpr int kLoadTexture = 25;
    return callVirtual<Texture*>(owners::renderer<Ref<void>>().get(), kLoadTexture, {&file, 0});
}
void replace(Ref<Texture>& place, Texture* with) {
    Texture* const before = place.get();
    if (before == with) return;
    setRef(place, with);
    hold(with);
    letGo(before);
}

// B19000
// loads the picture of every name again. The script of the renderer may name another file for it; a name without text leaves the picture as it is
void refreshTextures(MaterialEffect* self) {
    for (u32 i = 0; self->textureNames.has(i); ++i) {
        String file;
        file.construct();
        String fromScript;                                                // raw memory: the call constructs it
        const String& name = self->textureNames.at(i);
        call(exe::fn::render::BSP_RendererLua_ResolveStringOverride, global<u32>(owners::rendererLuaPlace()), {&fromScript, &name});
        assign(file, fromScript.isEmpty() ? self->textureNames.at(i) : fromScript);
        if (!file.isEmpty()) {
            Texture* const texture = loadTexture(file);
            replace(self->textures.at(i), texture);
            letGo(texture);
        }
        destroy(fromScript);
        destroy(file);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_Material_ConstructWithEffect), "effects_material_construct", "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::effects::MaterialEffectBase_RefreshTextures), "effects_material_construct", "refreshTextures", GAME_MEMBER(refreshTextures)},
};
extern "C" const x32::Fn k3a_00B18900 = GAME_MEMBER(construct); extern "C" void k3_00B18900(x32::Cpu& c) { k3a_00B18900(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects_material_construct
