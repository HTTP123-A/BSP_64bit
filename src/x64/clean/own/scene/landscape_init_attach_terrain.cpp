// by hand: fix_scene, 15.12.2026; the judge: proven
#include "landscape_init_attach_terrain_calls.h"

namespace game::scene_landscape_init_attach_terrain {
namespace {
const Matrix& freshPose(Landscape* self) {
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self);
    return self->pose;
}
float numberOf(const SceneProperty* property) { return property->type != 0 ? property->x : float(s32(bitsOf(property->x))); }

// the terrain and the model of the same name, which has no path in the scene
void readFileNames(Landscape* self, s32 properties) {
    SceneProperty* path = exe::ScenePropertyBag_Find(properties, game::exe::var::text::FilePath);
    exe::NativeString_AssignCString(&self->field_3C4, exe::SceneProperty_GetStringValue(path));
    SceneProperty* model = exe::ScenePropertyBag_FindByCString_A(properties, game::exe::var::text::ModelPath);
    if (!model) return;
    exe::NativeString_AssignCString(&self->field_424, exe::SceneProperty_GetStringValue(model));
    OwnedString ending, name, folder, joined, full;
    exe::NativeString_Assign(&ending, game::exe::var::text::mmod);
    exe::NativeString_Assign(&name, exe::SceneProperty_GetStringValue(path));
    String* result = exe::NativeString_Concat(exe::NativeString_Assign(&folder, game::exe::var::text::models_terrain), &joined, &name);
    exe::NativeString_AssignHeader(&self->field_424, exe::NativeString_Concat(result, &full, &ending));
}

void readShallowWater(Landscape* self, s32 properties) {
    if (self->field_42C != 0) {
        auto* object = g_E188A8->field_19F0.get();
        if (object) callVirtual(object->field_A8.get(), 7, {self->field_42C});
        self->field_42C = 0;
    }
    if (!exe::ScenePropertyBag_Find(properties, game::exe::var::text::ShallowWater)) return;
    const s32 water = bitsOf(exe::ScenePropertyBag_Find(properties, game::exe::var::text::ShallowWater)->x);
    if (water == 0) return;
    OwnedString texture;
    exe::NativeString_Assign(&texture, exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_FindByCString_B(water, game::exe::var::text::Texture)));
    if (texture.length == 0) return;
    const SceneProperty* place = exe::ScenePropertyBag_Find(water, game::exe::var::text::Pos);
    Vec2 middle{};
    middle.y = place->z + freshPose(self).m[3][2];
    place = exe::ScenePropertyBag_Find(water, game::exe::var::text::Pos);
    middle.x = place->x + freshPose(self).m[3][0];
    Vec2 size{};
    size.y = numberOf(exe::ScenePropertyBag_Find(water, game::exe::var::text::Size));
    size.x = numberOf(exe::ScenePropertyBag_Find(water, game::exe::var::text::Size));
    self->field_42C = callVirtual<s32>(g_E188A8->field_19F0->field_A8.get(), 6, {&texture, &middle, &size});
}

// 883BB0
s32 Landscape_InitAttachTerrain(Landscape* self) {
    self->field_3CC = 0;
    self->field_3D4 = 0;
    self->field_3D8 = 0;
    self->field_3DC = 0.0f;
    self->field_418 = 0;
    self->field_41C = 0;
    self->field_420 = 0;
    self->worldMatrixCc = 0;
    exe::MissionEntity_CreateLuaSelfTable(self);
    exe::Landscape_ResetTerrainState(self);
    String* path = &self->field_3C4;
    if (const s32 length = path->length; length != 0) {                   // std::string::erase(0)
        const s32 count = u32(length) < 0x7FFFFFFFu ? length : 0x7FFFFFFF;
        char* text = path->characters.get();
        exe::memmove(text, text + count, length - count);
        exe::NativeString_Resize(path, path->length - count, 1);
    }
    if (self->definition->kind == 1) readFileNames(self, self->definition->properties);
    exe::Landscape_LoadTerrain(self, path);
    if (self->definition->kind == 1) readShallowWater(self, self->definition->properties);

    SpatialNode* node = &self->field_1E4;
    if (u32(node->matrixCount) < 10) {
        node->matrices[node->matrixCount].address = addressOf(&self->field_344);
        ++node->matrixCount;
    }
    node->owner.address = addressOf(self);
    Box box{};
    callVirtual(self->field_3D0.get(), 3 /* GetBounds */, {&box});
    box.high.y += 42.0f;
    exe::Matrix_Copy4x4X87(&self->field_384, &freshPose(self));
    Box own{};                                                            // around the landscape's own place
    const Matrix* pose = &freshPose(self);
    own.high.x = box.high.x - pose->m[3][0];
    own.high.y = box.high.y - pose->m[3][1];
    own.high.z = box.high.z - pose->m[3][2];
    pose = &freshPose(self);
    own.low.x = box.low.x - pose->m[3][0];
    own.low.y = box.low.y - pose->m[3][1];
    own.low.z = box.low.z - pose->m[3][2];
    exe::SpatialNode_SetLocalBounds(node, &own.low, &own.high);
    exe::SpatialIndex_AttachNode(exe::SpatialIndex_GetSingleton(), node, 0, &self->field_384, 1);
    self->field_168 = exe::DecalList_RegisterOwner(g_E1AEA0);
    return self->field_168;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Landscape_InitAttachTerrain), "scene_landscape_init_attach_terrain", "Landscape_InitAttachTerrain", GAME_MEMBER(Landscape_InitAttachTerrain)},
};
const bool installed = install(rows);
}  // namespace
}
