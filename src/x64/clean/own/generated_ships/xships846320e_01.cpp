// xships846320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships846320e_calls.h"

namespace game::xships846320e {
namespace {
// 846320
void Shipyard_TickAdvance(Shipyard* self, float x1) {
    exe::UnitGameObject_TickAdvance(self, x1);
    if (at<u8>(self, -691) == 0) {
        auto* object = &self->field_470;
        auto* child_4 = object->field_4.get();
        s32 value = 0;
        Object_4 local{};
        Object_4 local2{};
        Object_4 local3{};
        for (;;) {
            auto* child_8 = object->field_8.get();
            if (child_4 == child_8) break;
            if (!child_4->entityPose_C) {
                auto* child_42 = child_4->field_4.get();
                if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) ++value;
            }
            else {
                auto* transformPointToWorld = exe::ScenePath_TransformPointToWorld(child_4->field_8 + 484, &local, 0);
                auto* transformPointToWorld2 = exe::ScenePath_TransformPointToWorld(child_4->field_8 + 484, &local2, 1);
                auto* entityPose_C = child_4->entityPose_C.get();
                const float x = transformPointToWorld2->y - transformPointToWorld->y;
                const float x2 = transformPointToWorld2->x - transformPointToWorld->x;
                const float x3 = transformPointToWorld2->z - transformPointToWorld->z;
                const float x4 = x * x + x2 * x2 + x3 * x3;
                if (entityPose_C->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_C, transformPointToWorld2);
                auto* transformPointToWorld3 = exe::ScenePath_TransformPointToWorld(child_4->field_8 + 484, &local3, 0);
                const float x5 = entityPose_C->field_100 - transformPointToWorld3->y;
                const float x6 = entityPose_C->field_FC - transformPointToWorld3->x;
                const float x7 = entityPose_C->field_104 - transformPointToWorld3->z;
                if (x5 * x5 + x6 * x6 + x7 * x7 > x4) child_4->entityPose_C.address = 0;
            }
            child_4 = advance(child_4, 16);
        }
        auto* child_43 = self->field_480.field_4.get();
        auto* object2 = &self->field_480;
        for (;;) {
            auto* child_82 = object2->field_8.get();
            if (child_43 == child_82) break;
            if (child_43->field_4 == 3 && child_43->field_2C->field_C == 0) {
                child_43->field_4 = 4;
                child_43->field_2C.address = 0;
                if (g_E188A8->field_1FE4 != 2 && child_43->field_48) {
                    const bool result = callVirtual<bool>(child_43->entity_30.get(), 23 /* IsKindOf */, {6});
                    local3.field_8 = g_F87574;
                    auto* child_48 = child_43->field_48.get();
                    local3.field_C = g_F87578;
                    at<u16>(&local3, 0) = 0;
                    local3.field_10 = g_F8757C;
                    local3.field_4.address = addressOf(child_48);
                    s32 value2{};
                    if (!result) {
                        if (!child_48) {
                            local3.field_0 = 0;
                            local3.field_2 = 0;
                        }
                        else {
                            local3.field_0 = 1;
                            local3.field_2 = child_48->field_174;
                        }
                        value2 = game::exe::var::orders;
                    }
                    else if (!child_48) {
                        local3.field_0 = 0;
                        local3.field_2 = 0;
                        value2 = game::exe::var::attackMoveOrder;
                    }
                    else {
                        local3.field_0 = 1;
                        local3.field_2 = child_48->field_174;
                        value2 = game::exe::var::attackMoveOrder;
                    }
                    auto* entity_30 = child_43->entity_30.get();
                    local3.field_14 = 0.0f;
                    exe::Entity_IssueCommand(entity_30, value2, &local3, 1);
                }
                ++value;
            }
            if (child_43->field_4 == 2 && value > 0) {
                exe::Shipyard_CreateLaunchedUnit(advance(self, -784), child_43);
                --value;
            }
            child_43 = advance(child_43, 76);
        }
    }
}

// 846640
// to polish: 4 places without a name
u8 Shipyard_ReadStockProperties(Shipyard* self, LuaObject* luaObject, Object_14* object) {
    exe::Unit_GetPropertyReconLevel(self, luaObject, object);
    s32 value_4 = object->field_4;
    String string{};
    String string2{};
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    if (value_4 != 0) {
        value_4 = exe::stricmp(value_4, kText_stock) == 0;
        if (u8(value_4) != 0) {
            exe::LuaObject_NewTable(luaObject, &luaObject3);
            auto* p = &self->field_770;
            Object_16* object2 = pointer<Object_16>(at<s32>(p, 4));
            s32 value = 1;
            for (;;) {
                Object_16* object3 = pointer<Object_16>(at<s32>(p, 8));
                if (object2 == object3) break;
                exe::LuaObject_SetNewTableAtIndex(&luaObject3, value);
                exe::LuaObject_GetByIndex(&luaObject3, &luaObject2, value);
                ++value;
                string.construct(pointer<char>(kText_classid));
                exe::LuaObject_SetNativeStringInteger(&luaObject2, &string, object2->field_4->field_70);
                string.destroy();
                string2.construct(pointer<char>(kText_count));
                exe::LuaObject_SetNativeStringInteger(&luaObject2, &string2, object2->field_8);
                auto* characters = string2.characters.get();
                if (characters) {
                    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                }
                exe::LuaObject_Destruct(&luaObject2, characters);
                object2 = advance(object2, 32);
            }
            value_4 = exe::LuaObject_Destruct(&luaObject3, p);
        }
    }
    return u8(value_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Shipyard_TickAdvance), "auto_ships", "Shipyard_TickAdvance", GAME_MEMBER(Shipyard_TickAdvance)},
    {EXE_ROW(fn::ships::Shipyard_ReadStockProperties), "auto_ships", "Shipyard_ReadStockProperties", GAME_MEMBER(Shipyard_ReadStockProperties)},
};
const bool installed = install(rows);
}  // namespace
}
