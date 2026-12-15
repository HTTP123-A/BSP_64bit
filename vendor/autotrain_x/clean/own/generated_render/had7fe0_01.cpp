// by hand: fix_scene, 15.12.2026; the judge: proven
#include "had7fe0_calls.h"

namespace game::had7fe0 {
namespace {
// AD7FE0
// bush.dds -> bushnormal.dds, Effects\\Foliage\\bush.ats, Effects\\Foliage\\bushnormal.ats
void nameBeside(String& to, const String& texture, u32 ending) {
    OwnedString suffix, stem, joined;
    exe::NativeString_Assign(&suffix, ending);
    to.assign(*exe::NativeString_Concat(exe::NativeString_Substring(&texture, &stem, 0, texture.length - 4), &joined, &suffix));
}
void nameInEffects(String& to, const String& texture, u32 ending) {
    OwnedString suffix, stem, path, joined;
    exe::NativeString_Assign(&suffix, ending);
    const String* start = exe::NativeString_ConstructPrefixedHeader(&path, kText_Effects_Foliage, exe::NativeString_Substring(&texture, &stem, 0, texture.length - 4));
    to.assign(*exe::NativeString_Concat(start, &joined, &suffix));
}

// length and characters are a String by value, which is freed here
void FoliageSystem_SetBushTextureName(FoliageSystem* self, s32 length, char* characters) {
    String& name = argumentObject<String>(1);
    const bool isEmpty = !name.characters || exe::stricmp(name.characters, 0xCE3A0C /* "" */) == 0;
    if (!isEmpty && !exe::NativeString_EqualsInsensitive(&name, &self->bushTexture)) {
        self->field_4 = 1;
        self->bushTexture.assign(name);
        nameBeside(self->bushNormalTexture, name, kText_normal_dds);
        nameInEffects(self->bushAtlas, name, kText_ats);
        nameInEffects(self->bushNormalAtlas, name, kText_normal_ats);
    }
    name.destroy();
}

x32::Rep rows[] = {
    {0xAD7FE0, "auto_render", "FoliageSystem_SetBushTextureName", GAME_MEMBER(FoliageSystem_SetBushTextureName)},
};
const bool installed = install(rows);
}  // namespace
}
