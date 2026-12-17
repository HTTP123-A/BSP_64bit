// xscript9292b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript9292b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript9292b0e {
namespace {
// 929800
// to polish: 4 places without a name
void MissionEntity_PublishLuaDead(MissionEntity* self) {
    auto* p = &self->field_178;
    if (self->field_178 != 0) {
        auto* get = exe::MissionEntityLock_Get(self);
        auto* child_4 = get->field_4.get();
        struct { MissionLua part; u8 rest[32]; } missionLua_{};
        MissionLua& missionLua = missionLua_.part;
        missionLua.field_14 = kTable_WarningManager;
        missionLua.field_18.address = addressOf(child_4);
        if (child_4) {
            call(imported(kImport_EnterCriticalSection), 0, {child_4});
            ++child_4->field_18;
        }
        exe::MissionEntity_LuaSelfObject(self, &missionLua.field_1C);
        struct { LuaVariantMap part; u8 rest[4]; } luaVariantMap_{};
        LuaVariantMap& luaVariantMap = luaVariantMap_.part;
        exe::NativeString_Assign(&luaVariantMap.field_18, kText_Dead);
        exe::LuaObject_SetBoolean(&missionLua.field_1C, &luaVariantMap.field_18, 1);
        luaVariantMap.field_18.destroy();
        exe::LuaObject_SetCString(&missionLua.field_1C, kText_KillReason, table_E0CF04[self->field_70]);
        if (self->field_1D8) {
            luaVariantMap.field_C.data = 0;
            luaVariantMap.field_10 = 0;
            luaVariantMap.field_14 = 0;
            auto* allocateLinkRecord = exe::MissionLuaVariant_AllocateLinkRecord();
            luaVariantMap.field_4.address = addressOf(allocateLinkRecord);
            allocateLinkRecord->field_31 = 1;
            auto* child_42 = luaVariantMap.field_4.get();
            child_42->field_4.address = addressOf(child_42);
            auto* child_43 = luaVariantMap.field_4.get();
            child_43->field_0.address = addressOf(child_43);
            auto* child_44 = luaVariantMap.field_4.get();
            child_44->field_8.address = addressOf(child_44);
            luaVariantMap.field_8 = 0;
            exe::lua_key_construct_text(&missionLua, 0, kText_Message);
            exe::LuaVariantMap_InsertUnique(&luaVariantMap, &luaVariantMap.field_18, exe::LuaVariantPair_Construct(&missionLua.field_44, &missionLua, exe::variant_construct_int(advance(&missionLua, 48), 0)));
            exe::MissionLuaVariantMap_DestroyNode(&missionLua.field_44);
            exe::variant_destruct(advance(&missionLua, 48));
            missionLua.tag.destroy();
            exe::lua_key_construct_text(&missionLua, 0, kText_ID);
            exe::LuaVariantMap_InsertUnique(&luaVariantMap, &luaVariantMap.field_18, exe::LuaVariantPair_Construct(&missionLua.field_44, &missionLua, exe::variant_construct_string(advance(&missionLua, 48), p)));
            exe::MissionLuaVariantMap_DestroyNode(&missionLua.field_44);
            exe::variant_destruct(advance(&missionLua, 48));
            missionLua.tag.destroy();
            exe::variant_construct_map(&missionLua, &luaVariantMap);
            exe::LuaVariantVector_PushBack(&luaVariantMap.field_C, &missionLua);
            exe::variant_destruct(&missionLua);
            exe::EntityInvokeThinkOnce(self, 0, &luaVariantMap.field_C);
            exe::EntityList_EraseByEntity(game::exe::var::data::data_F89AB0, self);
            exe::EntityList_EraseByEntity(game::exe::var::data::data_F89ABC, self);
            auto* child_45 = luaVariantMap.field_4.get();
            exe::function_6EE960(&luaVariantMap, &luaVariantMap.field_18, &luaVariantMap, child_45->field_0, &luaVariantMap, child_45);
            exe::free(luaVariantMap.field_4);
            luaVariantMap.field_4.address = 0;
            luaVariantMap.field_8 = 0;
            exe::LuaVariantVector_Resize(&luaVariantMap.field_C, 0);
            exe::free_BF6989(luaVariantMap.field_C.data);
        }
        auto* child_1D8 = self->field_1D8.get();
        if (child_1D8) {
            child_1D8 = pointer<char>(exe::free_BF6989(child_1D8));
            self->field_1D8.address = 0;
        }
        exe::LuaObject_Destruct(&missionLua.field_1C, child_1D8);
        if (child_4) {
            --child_4->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_4});
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionEntity_PublishLuaDead), "auto_script", "MissionEntity_PublishLuaDead", GAME_MEMBER(MissionEntity_PublishLuaDead)},
};
extern "C" const x32::Fn k3a_00929800 = GAME_MEMBER(MissionEntity_PublishLuaDead); extern "C" void k3_00929800(x32::Cpu& c) { k3a_00929800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
