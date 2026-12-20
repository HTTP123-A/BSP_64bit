// xscene470ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene470ba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene470ba0e {
namespace {
// 470BA0
Vec3* ClassEntity37_GetVelocityZero(Vec3* to) {
    to->x = g_F87574;
    to->y = g_F87578;
    to->z = g_F8757C;
    return to;
}

// 470C90
ClassEntity37* AnimClass_CreateEntity(AnimClass* self) {
    auto* new_ = exe::operator_new(404);
    std::memset(new_, 0, 404u);
    if (!new_) {
        new_ = nullptr;
    }
    else {
        exe::ClassEntity37_ConstructBase(new_);
        new_->field_0 = kTable_AnimEntity;
        new_->field_10 = kTable_AnimEntity_;
        new_->field_24 = kTable_AnimEntity__;
        new_->field_C4 = 62;
    }
    exe::ClassEntity_SetClass(new_, self);
    new_->animClass_188.address = addressOf(self);
    return new_;
}

// 471080
void AnimEntity_SEntityInit(AnimEntity* self) {
    exe::ClassEntity37_SEntityInitBase(self);
    const float result = exe::function_B6DC90(self->field_178->field_160->field_C, 0);
    self->field_18C = result;
    self->field_190 = exe::Random_UniformFloatRange(0, 0, result);
}

// 4710D0
s32 anim_entity_advance_time(BSP* self) {
    const float x = std::fmod(g_E188A8->field_21F0 + self->field_190, self->field_18C);
    self->field_190 = x;
    callVirtual(self->field_178->field_160->field_C.get(), 9, {0, x, 1});
    return exe::SceneEntity_RefreshVisibilityFactor(self);
}

// 472100
AnimClassRegistry* AnimClassRegistry_Construct(AnimClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_AnimClassRegistry;
    auto* result = exe::function_471210();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 472170
void AnimClassRegistry_DestructBody(AnimClassRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_471C50(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E18688 = 0;
    self->field_0 = kText_A;
}

// 4722D0
// to polish: 6 places without a name
NamedClassBase* AnimClass_GetOrCreate(AnimClass* self) {
    auto* index = exe::AnimClassRegistry_Index(&exe::AnimClassRegistry_GetSingleton(self)->field_4, self);
    auto* index2 = (*index).get();
    struct { LuaObject part; u8 rest[56]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    if (!index2) {
        exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, advance(&luaObject, 40));
        exe::LuaObject_GetByName(advance(&luaObject, 40), advance(&luaObject, 20), kText_AnimClass);
        s32 name = self->name;
        if (name == 0) name = game::exe::var::data::data_E1868C;
        exe::LuaObject_GetByName(advance(&luaObject, 20), &luaObject, name);
        index2 = as<NamedClassBase>(allocate(44u));
        if (!index2) {
            index2 = nullptr;
        }
        else {
            exe::NamedClassBase_Construct(index2);
            index2->table = kTable_AnimClass;
        }
        auto* string = &index2->field_4;
        string->assign(*as<String>(self));
        callVirtual(index2, 1 /* ReadLua */, {&luaObject});
        auto* index3 = exe::AnimClassRegistry_Index(&exe::AnimClassRegistry_GetSingleton(0)->field_4, self);
        (*index3).address = addressOf(index2);
        exe::LuaObject_Destruct(advance(&luaObject, 40), exe::LuaObject_Destruct(advance(&luaObject, 20), exe::LuaObject_Destruct(&luaObject, index3)));
    }
    callVirtual(index2, 3);
    return index2;
}

// 472420
void AnimClassRegistry_DeleteAllClasses(AnimClassRegistry* self) {
    auto* singleton = exe::AnimClassRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = &singleton->field_4;
    Object_19 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    for (;;) {
        auto* singleton2 = exe::AnimClassRegistry_GetSingleton(0);
        auto* child_42 = singleton2->field_4.field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(child_02), addressOf(&singleton2->field_4));
        if (child_0 == child_42) break;
        ::game::checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_470F30(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    auto* singleton3 = exe::AnimClassRegistry_GetSingleton(0);
    auto* object = &singleton3->field_4;
    exe::function_4718B0(object, singleton3->field_4.field_4->field_4);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    object->field_8 = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_8.address = addressOf(child_45);
}

// 4728F0
ClassEntity37* BulletVisualClass_CreateEntity(BulletVisualClass* self) {
    auto* new_ = exe::operator_new(396);
    std::memset(new_, 0, 396u);
    if (!new_) {
        new_ = nullptr;
    }
    else {
        exe::ClassEntity37_ConstructBase(new_);
        new_->field_0 = kTable_BulletVisualEntity;
        new_->field_10 = kText_P_G;
        new_->field_24 = kTable_BulletVisualEntity_;
        new_->field_C4 = 57;
    }
    exe::ClassEntity_SetClass(new_, self);
    new_->animClass_188.address = addressOf(self);
    exe::SEntity_PushPending(new_);
    return new_;
}

// 475E60
void Node_OrFlagsRecursive(Node* self, u32 flags) {
    auto* firstChild = self->firstChild.get();
    self->views |= flags;
    while (firstChild) {
        exe::Node_OrFlagsRecursive(firstChild, flags);
        firstChild = firstChild->next.get();
    }
}

// 476B90
s32 Entity_GetVisualClassField160(Entity* self) {
    auto* child_360 = self->field_360.get();
    if (!child_360) return 0;
    return child_360->field_160;
}

// 476BB0
s32 cloud_animation(CloudEntity* self) {
    auto* child_178 = self->field_178.get();
    if (!child_178) return 0;
    return child_178->field_160->field_C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ClassEntity37_GetVelocityZero), "auto_scene", "ClassEntity37_GetVelocityZero", GAME_STDCALL(ClassEntity37_GetVelocityZero)},
    {EXE_ROW(fn::scene::AnimClass_CreateEntity), "auto_scene", "AnimClass_CreateEntity", GAME_MEMBER(AnimClass_CreateEntity)},
    {EXE_ROW(fn::scene::AnimEntity_SEntityInit), "auto_scene", "AnimEntity_SEntityInit", GAME_MEMBER(AnimEntity_SEntityInit)},
    {EXE_ROW(fn::scene::anim_entity_advance_time), "auto_scene", "anim_entity_advance_time", GAME_MEMBER(anim_entity_advance_time)},
    {EXE_ROW(fn::scene::AnimClassRegistry_Construct), "auto_scene", "AnimClassRegistry_Construct", GAME_MEMBER(AnimClassRegistry_Construct)},
    {EXE_ROW(fn::scene::AnimClassRegistry_DestructBody), "auto_scene", "AnimClassRegistry_DestructBody", GAME_MEMBER(AnimClassRegistry_DestructBody)},
    {EXE_ROW(fn::models::BSP_AnimClass_GetOrCreate), "auto_scene", "AnimClass_GetOrCreate", GAME_MEMBER(AnimClass_GetOrCreate)},
    {EXE_ROW(fn::models::BSP_AnimClassRegistry_DeleteAllClasses), "auto_scene", "AnimClassRegistry_DeleteAllClasses", GAME_MEMBER(AnimClassRegistry_DeleteAllClasses)},
    {EXE_ROW(fn::scene::BulletVisualClass_CreateEntity), "auto_scene", "BulletVisualClass_CreateEntity", GAME_MEMBER(BulletVisualClass_CreateEntity)},
    {EXE_ROW(fn::node::setFlags), "auto_scene", "Node_OrFlagsRecursive", GAME_MEMBER(Node_OrFlagsRecursive)},
    {EXE_ROW(fn::entity::getVisualClassField160), "auto_scene", "Entity_GetVisualClassField160", GAME_MEMBER(Entity_GetVisualClassField160)},
    {EXE_ROW(fn::scene::cloud_animation), "auto_scene", "cloud_animation", GAME_MEMBER(cloud_animation)},
};
extern "C" const x32::Fn k3a_004722D0 = GAME_MEMBER(AnimClass_GetOrCreate); extern "C" void k3_004722D0(x32::Cpu& c) { k3a_004722D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00472420 = GAME_MEMBER(AnimClassRegistry_DeleteAllClasses); extern "C" void k3_00472420(x32::Cpu& c) { k3a_00472420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00475E60 = GAME_MEMBER(Node_OrFlagsRecursive); extern "C" void k3_00475E60(x32::Cpu& c) { k3a_00475E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00476B90 = GAME_MEMBER(Entity_GetVisualClassField160); extern "C" void k3_00476B90(x32::Cpu& c) { k3a_00476B90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
