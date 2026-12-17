// by hand: fix_scene, 15.12.2026; the judge: weak
#include "had7b90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::had7b90 {
namespace {
bool hasName(const LandscapeModel* model, const String& name) {
    const String& own = model->name;
    return own.length == name.length && (own.length == 0 || exe::stricmp(own.characters, name.characters) == 0);
}
template <class T> void eraseAt(PointerVector<T>& list, u32 i) {
    Ref<T>* place = list.first.get() + i;
    const s32 behind = s32(list.last.get() - (place + 1));
    if (behind > 0) exe::memmove_s(place, behind * 4, place + 1, behind * 4);
    list.last.address -= 4;
}

// AD7B90
// without a landscape only the textures go
void FoliageSystem_RemoveLandscape(FoliageSystem* self, const LandscapeModel* landscape) {
    if (landscape) {
        for (u32 i = 0; i < self->bushes.size(); ++i) {
            BushGroup* group = self->bushes.first.get()[i].get();
            if (!hasName(group->landscape.get(), landscape->name) || group->field_14 == 0) continue;
            exe::BushGroup_Remove(group, &self->field_30);
            group = self->bushes.first.get()[i].get();
            if (group) {
                exe::BushGroup_Destruct(group);
                exe::free(group);
            }
            eraseAt(self->bushes, i--);
        }
        for (u32 i = 0; i < self->trees.size(); ++i) {
            TreeGroup* group = self->trees.first.get()[i].get();
            if (!hasName(group->landscape.get(), landscape->name) || group->field_8 == 0) continue;
            exe::TreeGroup_Remove(group, &self->field_24);
            group = self->trees.first.get()[i].get();
            if (group) {
                exe::TreeGroup_Destruct(group);
                exe::free(group);
            }
            eraseAt(self->trees, i--);
        }
        for (s32 i = 0; i < self->objectCount; ++i) {                     // models that no group uses any more
            Ref<FoliageRefObject>& place = self->objects.get()[i];
            FoliageRefObject* object = place.get();
            if (object->users != 0) continue;
            exe::FoliageRefObject_Destroy_Provisional(object);
            exe::free(object);
            place.address = 0;
            for (s32 k = i; k < self->objectCount - 1; ++k) self->objects.get()[k] = self->objects.get()[k + 1];
            --self->objectCount;
            --i;
        }
    }
    for (s32 i = 0; i < 2; ++i) {
        if (self->isLoaded[i] == 0) continue;
        self->isLoaded[i] = 0;
        exe::TextureAtlas_Unload(g_F8C26C, &self->loadedNames[i]);
        self->names[i].resize(0, false);
        self->loadedNames[i].assign(self->names[i]);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_RemoveLandscape), "auto_scene", "FoliageSystem_RemoveLandscape", GAME_MEMBER(FoliageSystem_RemoveLandscape)},
};
extern "C" const x32::Fn k3a_00AD7B90 = GAME_MEMBER(FoliageSystem_RemoveLandscape); extern "C" void k3_00AD7B90(x32::Cpu& c) { k3a_00AD7B90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
