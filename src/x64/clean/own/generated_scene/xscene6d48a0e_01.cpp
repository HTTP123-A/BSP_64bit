// xscene6d48a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene6d48a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene6d48a0e {
namespace {
// 6D48A0
void function_6D48A0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6D6010
// to polish: 2 places without a name
void MarkerGroupVector_Clear(MarkerGroupVector* self, Object_4* object) {
    const s32 value_8 = object->field_8;
    ::game::checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const s32 value_4 = object->field_4;
    ::game::checked::checkIteratorRange(value_4, at<u32>(object, 8));
    u32 local[2]{};
    exe::function_6D3A50(object, local, object, value_4, object, value_8);
    auto* child_830 = self->field_830.get();
    if (child_830 != advance(child_830, self->field_834 * 12)) {
        do {
            auto* child_0 = child_830->field_0.get();
            if (child_0->field_5C != 0 && child_0->field_5D == 0 && child_0->field_60 == 0 && child_0->field_5E == 0) {
                exe::function_6D4E40(object, child_830);
            }
            child_830 = advance(child_830, 12);
        } while (child_830 != advance(self->field_830.get(), self->field_834 * 12));
    }
}

// 6D8D10
Object_8* function_6D8D10(Object_7* self, Object_8* outIterPair, u32* keyPtr) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const u32 keyPtr2 = *keyPtr;
        do {
            if (child_42->field_C >= keyPtr2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_9 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_9 local2{};
    Object_9* object{};
    if (child_4 != child_43 && *keyPtr >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIterPair->field_0.address = object->field_0.address;
    outIterPair->field_4.address = addressOf(child_44);
    return outIterPair;
}

// 6DECA0
MarkerManager* MarkerManager_Construct(MarkerManager* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    auto* object = &self->lists;
    self->vtable = kTable_MarkerManager;
    auto* result = exe::function_6D8590();
    object->field_4.address = addressOf(result);
    result->field_1D = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->positionMarkerGroups;
    auto* result2 = exe::function_6D85E0();
    object2->field_4.address = addressOf(result2);
    result2->field_25 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->guiHighlights;
    auto* result3 = exe::function_6D8660();
    object3->field_4.address = addressOf(result3);
    result3->field_11 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* object4 = &self->recursiveGuiHighlights;
    auto* result4 = exe::function_6D8660();
    object4->field_4.address = addressOf(result4);
    result4->field_11 = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    auto* object5 = &self->tintedHighlights;
    auto* result5 = exe::function_6D8660();
    object5->field_4.address = addressOf(result5);
    result5->field_11 = 1;
    auto* child_413 = object5->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object5->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object5->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object5->field_8 = 0;
    return self;
}

// 6DFE40
void GameEntity_PlaceInWorld(SubmarineUnit* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::GameEntity_PlaceInWorld(self, arg1, arg2, arg3);
}

// 6E0010
s32 Battleship_RegisterInWorldLists(Battleship* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(self->field_30 + 48, self);
    exe::UnitList_PushBack(self->field_30 + 72, self);
    exe::UnitList_PushBack(self->field_30 + 84, self);
    exe::UnitList_PushBack(self->field_30 + 96, self);
    return exe::UnitList_PushBack(self->field_30 + 180, self);
}

// 6E00A0
s32 Entity_SetLocalMatrixAndNotify(SubmarineUnit* self, s32 arg1) {
    exe::Matrix_Copy4x4X87(&self->field_74, arg1);
    auto* sceneNode_48 = self->sceneNode_48.get();
    self->field_C8 = 0;
    self->field_10C = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    return call<s32>(u32(self->field_310->field_C), &self->field_310);
}

// 6E0EA0
Matrix* Transform_SetIdentity(Transform* self, Matrix* matrix) {
    matrix->row = 1.0f;
    matrix->field_4 = 0.0f;
    matrix->field_8 = 0.0f;
    matrix->w0 = 0.0f;
    matrix->up = 0.0f;
    matrix->field_14 = 1.0f;
    matrix->field_18 = 0.0f;
    matrix->w1 = 0.0f;
    matrix->forward = 0.0f;
    matrix->field_24 = 0.0f;
    matrix->field_28 = 1.0f;
    matrix->w2 = 0.0f;
    matrix->place = 0.0f;
    matrix->field_34 = 0.0f;
    matrix->field_38 = 0.0f;
    matrix->one = 1.0f;
    exe::Matrix_SetRotationFromEuler(matrix, self->parent, self->firstChild, self->field_38);
    matrix->place = self->field_24;
    matrix->field_34 = self->field_28;
    matrix->field_38 = self->field_2C;
    return matrix;
}

// 6E8040
void Entity_SetWorldPositionDirect(Entity* self, Vec3* position) {
    self->worldIsFresh = 1;
    self->inverseIsFresh = 0;
    self->worldPosition = position->x;
    self->field_100 = position->y;
    self->field_104 = position->z;
}

// 6E8400
bool BulletClass_IsKindOf(s32 kind) {
    return kind == 41;
}

// 6EB7C0
void DamageableClass_BindModelPoints(BSP* self) {
    exe::DamageableClass_BindModelPoints(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_6D48A0), "auto_scene", "function_6D48A0", GAME_STDCALL(function_6D48A0)},
    {EXE_ROW(fn::other::BSP_MarkerGroupVector_Clear), "auto_scene", "MarkerGroupVector_Clear", GAME_MEMBER(MarkerGroupVector_Clear)},
    {EXE_ROW(fn::scene::function_6D8D10), "auto_scene", "function_6D8D10", GAME_MEMBER(function_6D8D10)},
    {EXE_ROW(fn::scene::MarkerManager_Construct), "auto_scene", "MarkerManager_Construct", GAME_MEMBER(MarkerManager_Construct)},
    {EXE_ROW(fn::scene::GameEntity_PlaceInWorld), "auto_scene", "GameEntity_PlaceInWorld", GAME_MEMBER(GameEntity_PlaceInWorld)},
    {EXE_ROW(fn::scene::Battleship_RegisterInWorldLists), "auto_scene", "Battleship_RegisterInWorldLists", GAME_MEMBER(Battleship_RegisterInWorldLists)},
    {EXE_ROW(fn::scene::Entity_SetLocalMatrixAndNotify), "auto_scene", "Entity_SetLocalMatrixAndNotify", GAME_MEMBER(Entity_SetLocalMatrixAndNotify)},
    {EXE_ROW(fn::shot::launchMatrix), "auto_scene", "Transform_SetIdentity", GAME_MEMBER(Transform_SetIdentity)},
    {EXE_ROW(fn::other::BSP_Entity_SetWorldPositionDirect), "auto_scene", "Entity_SetWorldPositionDirect", GAME_MEMBER(Entity_SetWorldPositionDirect)},
    {EXE_ROW(fn::scene::BulletClass_IsKindOf), "auto_scene", "BulletClass_IsKindOf", GAME_STDCALL(BulletClass_IsKindOf)},
    {EXE_ROW(fn::scene::DamageableClass_BindModelPoints), "auto_scene", "DamageableClass_BindModelPoints", GAME_MEMBER(DamageableClass_BindModelPoints)},
};
extern "C" const x32::Fn k3a_006D6010 = GAME_MEMBER(MarkerGroupVector_Clear); extern "C" void k3_006D6010(x32::Cpu& c) { k3a_006D6010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E8040 = GAME_MEMBER(Entity_SetWorldPositionDirect); extern "C" void k3_006E8040(x32::Cpu& c) { k3a_006E8040(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
