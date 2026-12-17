// by hand: fix_scene, 15.12.2026; the judge: proven
#include "record_destruct_calls.h"

namespace game::scene_record_destruct {
namespace {
// 4D74E0
void SceneRecord_Destruct(SceneRecord* self) {
    self->missionId = game::exe::var::rdata::rdata_CE7950;
    if (auto* owned = self->field_C18.get()) {
        owned->name.destroy();
        exe::free(owned);
    }
    if (auto* owned = self->field_C1C.get()) {
        owned->name.destroy();
        exe::free(owned);
    }
    exe::SoundRecordSet_Destruct(&self->field_1064);
    auto* podPointerArray = &self->field_1058;
    exe::PodPointerArray_Resize(podPointerArray, 0);
    exe::free_BF6989(podPointerArray->data);
    self->field_104C.destroy();
    self->field_1044.destroy();
    exe::Unknown_Dtor(&self->field_D5C);
    auto* effectHandleVector = &self->field_D50;
    exe::EffectHandleVector_Resize(effectHandleVector, 0);
    exe::free_BF6989(effectHandleVector->field_0);
    auto* child_4 = self->field_C78.field_4.get();
    auto* rawStringTree = &self->field_C78;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, *child_4, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* p = &self->field_C6C;
    exe::NativeStringVector_Resize(p, 0);
    exe::free_BF6989(*p);
    self->field_C64.destroy();
    self->field_C54.destroy();
    self->field_C3C.destroy();
    self->field_C34.destroy();
    self->field_C2C.destroy();
    self->field_C24.destroy();
    exe::SceneRecordHeader_Destruct(&self->field_990);
    self->localeTableList.destroy();
    exe::function_BF7C6E(&self->scriptNames, 8, 11, game::exe::fn::other::BSP_NativeString_DestroyStorage);
    self->field_920.destroy();
    self->field_918.destroy();
    self->scenePath.destroy();
    exe::function_BF7C6E(&self->field_4, 288, 8, game::exe::fn::other::BSP_SceneRecordPlayerSlot_Destroy);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SceneRecord_Destruct), "scene_record_destruct", "SceneRecord_Destruct", GAME_MEMBER(SceneRecord_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
