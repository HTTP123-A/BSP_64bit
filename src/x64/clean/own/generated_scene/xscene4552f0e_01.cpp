// xscene4552f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4552f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4552f0e {
namespace {
// 4552F0
Object_2* function_4552F0(Object_1* self, Object_2* object, u32) {
    const s32 value_0 = self->field_0;
    auto* child_4 = self->field_4.get();
    object->field_0 = value_0;
    object->field_4.address = addressOf(child_4);
    ::game::checked::checkIterator(value_0 != 0);
    ::game::checked::checkIterator(self->field_4.address != at<u32>(u32(self->field_0), 4));
    self->field_4.address = self->field_4->field_0.address;
    return object;
}

// 455BC0
Object_7* EntityTrack_FindSampleBefore(EntityTrack* self, Object_7* object, float x2) {
    auto* child_0 = self->field_F4.field_4->field_0.get();
    auto* object2 = &self->field_F4;
    self->field_100.address = addressOf(object2);
    self->field_104.address = addressOf(child_0);
    bool leave = false;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        ::game::checked::checkIteratorOwner(self->field_100.address, addressOf(object2));
        if (self->field_104.get() == child_4) {
            leave = true;
            break;
        }
        ::game::checked::checkIteratorNode(self->field_100.address, self->field_104.address);
        if (self->field_104->field_8.field_0 > x2) break;
        ::game::checked::checkIteratorNode(self->field_100.address, self->field_104.address);
        self->field_104.address = self->field_104->field_0.address;
    }
    if (leave) {
        auto* child_42 = object2->field_4.get();
        self->field_100.address = addressOf(object2);
        self->field_104.address = addressOf(child_42);
    }
    ::game::checked::checkIterator(self->field_100.address != 0);
    auto* child_43 = self->field_104->field_4.get();
    self->field_104.address = addressOf(child_43);
    ::game::checked::checkIterator(self->field_104.address != at<u32>(self->field_100.address, 4));
    auto* child_100 = self->field_100.get();
    object->field_4.address = self->field_104.address;
    object->field_0.address = addressOf(child_100);
    return object;
}

// 455E30
Object_11* EntityTrack_FindActionBefore(EntityTrack* self, Object_11* object, float x2) {
    auto* child_0 = self->field_108.field_4->field_0.get();
    auto* object2 = &self->field_108;
    self->field_114.address = addressOf(object2);
    self->field_118.address = addressOf(child_0);
    bool leave = false;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        ::game::checked::checkIteratorOwner(self->field_114.address, addressOf(object2));
        if (self->field_118.get() == child_4) {
            leave = true;
            break;
        }
        ::game::checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        if (self->field_118->field_8->field_4 > x2) break;
        ::game::checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        self->field_118.address = self->field_118->field_0.address;
    }
    Object_12* child_42{};
    if (!leave) {
        ::game::checked::checkIterator(self->field_114.address != 0);
        child_42 = self->field_118->field_4.get();
    }
    else {
        auto* child_43 = object2->field_4.get();
        self->field_114.address = addressOf(object2);
        self->field_118.address = addressOf(child_43);
        ::game::checked::checkIterator(self->field_114.address != 0);
        child_42 = self->field_118->field_4.get();
    }
    self->field_118.address = addressOf(child_42);
    ::game::checked::checkIterator(self->field_118.address != at<u32>(self->field_114.address, 4));
    auto* child_114 = self->field_114.get();
    object->field_4.address = self->field_118.address;
    object->field_0.address = addressOf(child_114);
    return object;
}

// 456D30
Object_14* function_456D30(Object_14* self, Object_9* object) {
    auto* string = &self->field_4;
    self->field_0 = object->field_0;
    auto* string2 = &object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return self;
}

// 457FF0
Object_14* function_457FF0(Object_14* self, Object_9* object) {
    exe::function_456D30(self, object);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    return self;
}

// 458160
float EntityTrack_LastSampleTime(EntityTrack* self) {
    auto* object = &self->field_F4;
    auto* child_4 = object->field_4.get();
    auto* child_0 = child_4->field_0.get();
    ::game::checked::checkIterator(addressOf(object) == addressOf(object));
    if (child_0 == child_4) return 0.0f;
    auto* child_42 = object->field_4.get();
    auto* child_43 = child_42->field_4.get();
    ::game::checked::checkIterator(child_43 != child_42);
    ::game::checked::checkIterator(child_43 != object->field_4.get());
    Object_14 local{};
    exe::function_457FF0(&local, &child_43->field_8);
    local.field_4.destroy();
    return local.field_0;
}

// 45C440
u8 SceneToken_Equals(SceneToken* self, s32 arg1) {
    return u8(u8(exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(self), arg1) != 0 ? -1 : 0) + 1);
}

// 464F70
void CommandTarget_FromEntityVoid(CommandTarget* self, Object_18* object, float x2) {
    self->place = g_F87574;
    self->field_C = g_F87578;
    self->field_10 = g_F8757C;
    at<u16>(self, 0) = 0;
    self->unit.address = addressOf(object);
    if (object) {
        self->isUnit = 1;
        self->unitId = object->field_174;
        self->radius = x2;
        return;
    }
    self->isUnit = addressOf(object);
    self->unitId = addressOf(object);
    self->radius = x2;
}

// 465080
CommandTarget* CommandTarget_FromEntity(CommandTarget* self, Object_18* object, float x2) {
    self->place = g_F87574;
    self->field_C = g_F87578;
    self->field_10 = g_F8757C;
    at<u16>(self, 0) = 0;
    self->unit.address = addressOf(object);
    if (object) {
        self->isUnit = 1;
        self->unitId = object->field_174;
        self->radius = x2;
        return self;
    }
    self->isUnit = addressOf(object);
    self->unitId = addressOf(object);
    self->radius = x2;
    return self;
}

// 466BB0
void SceneNameHash_IteratorBegin(SceneNameHash* self) {
    auto* next0c = self->next0c.get();
    if (next0c->field_4 == 0) {
        self->field_4.address = 0;
        return;
    }
    self->field_8 = 0u;
    if (!next0c->items_8[0]) {
        u32 value{};
        do {
            const u32 value_8 = self->field_8;
            if (value_8 >= 64u) break;
            value = value_8 + 1;
            self->field_8 = value;
        } while (!next0c->items_8[s32(value)]);
    }
    self->field_4.address = next0c->items_8[s32(self->field_8)].address;
}

// 466C00
bool SceneNameHash_IteratorNext(SceneNameHash* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_C = child_4->field_C.get();
        if (!child_C) {
            ++self->field_8;
            u32 value_8 = self->field_8;
            if (value_8 < 64u) {
                auto* next0c = self->next0c.get();
                while (!next0c->items_8[s32(value_8)]) {
                    ++value_8;
                    self->field_8 = value_8;
                    if (value_8 >= 64u) break;
                }
            }
            const u32 value_82 = self->field_8;
            if (value_82 >= 64u) {
                self->field_4.address = 0;
                return self->field_4.address != 0;
            }
            child_C = self->next0c->items_8[s32(value_82)].get();
        }
        self->field_4.address = addressOf(child_C);
    }
    return self->field_4.address != 0;
}

// 467C80
void ScenePropertyValue_ConstructVector3(ScenePropertyValue* self, Vec3* vec, float w) {
    self->kind = 0;
    part<u8>(self->kind, 1) = 1;
    self->floatValue = vec->x;
    self->field_C = vec->y;
    self->field_10 = vec->z;
    self->intValue = 0;
    part<u8>(self->kind, 0) = 0;
    self->field_2 = 0;
    self->field_14 = w;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_4552F0), "auto_scene", "function_4552F0", GAME_MEMBER(function_4552F0)},
    {EXE_ROW(fn::scene::EntityTrack_FindSampleBefore), "auto_scene", "EntityTrack_FindSampleBefore", GAME_MEMBER(EntityTrack_FindSampleBefore)},
    {EXE_ROW(fn::other::BSP_EntityTrack_FindActionBefore), "auto_scene", "EntityTrack_FindActionBefore", GAME_MEMBER(EntityTrack_FindActionBefore)},
    {EXE_ROW(fn::scene::fn_456D30), "auto_scene", "function_456D30", GAME_MEMBER(function_456D30)},
    {EXE_ROW(fn::scene::fn_457FF0), "auto_scene", "function_457FF0", GAME_MEMBER(function_457FF0)},
    {EXE_ROW(fn::other::BSP_EntityTrack_LastSampleTime), "auto_scene", "EntityTrack_LastSampleTime", GAME_MEMBER(EntityTrack_LastSampleTime)},
    {EXE_ROW(fn::scene::SceneToken_Equals), "auto_scene", "SceneToken_Equals", GAME_MEMBER(SceneToken_Equals)},
    {EXE_ROW(fn::scene::CommandTarget_FromEntityVoid), "auto_scene", "CommandTarget_FromEntityVoid", GAME_MEMBER(CommandTarget_FromEntityVoid)},
    {EXE_ROW(fn::planes::targetOfUnit), "auto_scene", "CommandTarget_FromEntity", GAME_MEMBER(CommandTarget_FromEntity)},
    {EXE_ROW(fn::other::BSP_SceneNameHash_IteratorBegin), "auto_scene", "SceneNameHash_IteratorBegin", GAME_MEMBER(SceneNameHash_IteratorBegin)},
    {EXE_ROW(fn::other::BSP_SceneNameHash_IteratorNext), "auto_scene", "SceneNameHash_IteratorNext", GAME_MEMBER(SceneNameHash_IteratorNext)},
    {EXE_ROW(fn::other::BSP_ScenePropertyValue_ConstructVector3), "auto_scene", "ScenePropertyValue_ConstructVector3", GAME_MEMBER(ScenePropertyValue_ConstructVector3)},
};
extern "C" const x32::Fn k3a_00455E30 = GAME_MEMBER(EntityTrack_FindActionBefore); extern "C" void k3_00455E30(x32::Cpu& c) { k3a_00455E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00456D30 = GAME_MEMBER(function_456D30); extern "C" void k3_00456D30(x32::Cpu& c) { k3a_00456D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00457FF0 = GAME_MEMBER(function_457FF0); extern "C" void k3_00457FF0(x32::Cpu& c) { k3a_00457FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00465080 = GAME_MEMBER(CommandTarget_FromEntity); extern "C" void k3_00465080(x32::Cpu& c) { k3a_00465080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00466BB0 = GAME_MEMBER(SceneNameHash_IteratorBegin); extern "C" void k3_00466BB0(x32::Cpu& c) { k3a_00466BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00466C00 = GAME_MEMBER(SceneNameHash_IteratorNext); extern "C" void k3_00466C00(x32::Cpu& c) { k3a_00466C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467C80 = GAME_MEMBER(ScenePropertyValue_ConstructVector3); extern "C" void k3_00467C80(x32::Cpu& c) { k3a_00467C80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
