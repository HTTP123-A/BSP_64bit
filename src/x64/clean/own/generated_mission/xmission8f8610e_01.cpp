// xmission8f8610e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission8f8610e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission8f8610e {
namespace {
// 8F8610
SpawnRefFrame* SpawnRefFrame_CopyConstruct(SpawnRefFrame* self, Object_3* object) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_0 = kTable_SpawnRefFrame;
    auto* observer_14 = object->observer_14.get();
    self->observer_14.address = addressOf(observer_14);
    if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    exe::Matrix_Copy4x4X87(&self->field_18, &object->field_18);
    return self;
}

// 8F8680
Matrix* SpawnRefFrame_GetMatrix(SpawnRefFrame* self, s32 extra) {
    auto* observer_14 = self->observer_14.get();
    if (!observer_14) return &self->field_18;
    if (observer_14->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_14, extra);
    return &observer_14->field_CC;
}

// 9013D0
void register_robot_config(Object_5* self, LuaObject* luaObject) {
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = kText_unnamed_MBotClass;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject3, value_8);
    self->field_4 = 3.4028235e+38f;
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_GetByName(&luaObject3, &luaObject4, kText_NoTargetTimeUntilRest);
    if (!exe::LuaObject_IsNil(&luaObject4)) self->field_4 = exe::LuaObject_GetNumber(&luaObject4);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, callVirtual<s32>(self, 1, {exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_SPNormal), 1}));
    exe::LuaObject_Destruct(&luaObject2, callVirtual<s32>(self, 1, {exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_MPNormal), 3}));
    exe::LuaObject_Destruct(&luaObject2, callVirtual<s32>(self, 1, {exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_SPVeteran), 2}));
    exe::LuaObject_Destruct(&luaObject2, callVirtual<s32>(self, 1, {exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_MPVeteran), 4}));
    exe::LuaObject_Destruct(&luaObject2, callVirtual<s32>(self, 1, {exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_Elite), 5}));
    exe::LuaObject_Destruct(&luaObject2, callVirtual<s32>(self, 1, {exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_Stun), 0}));
    callVirtual(self, 2);
    s32 value_82 = self->field_8;
    if (value_82 == 0) value_82 = kText_unnamed_MBotClass;
    Object_7 local{};
    exe::construct_borrowed_cstring_key(&local, value_82);
    Object_7 local2{};
    exe::transfer_cstring_key(&local2, &local);
    local2.field_8.address = addressOf(self);
    exe::STL_robot_registry_insert_unique(game::exe::var::data::data_F89994, &luaObject2, &local2);
    exe::destroy_cstring_key(&local2);
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, exe::destroy_cstring_key(&local)));
}

// 901610
// to polish: 17 places without a name
bool load_robot_config() {
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 65);
    struct { String part; u8 rest[48]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_Scripts_global_luaMW_init_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    advance(&string, 8)->construct(pointer<char>(kText_Scripts_datatables_Robots_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, advance(&string, 8), 0);
    advance(&string, 8)->destroy();
    exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 36));
    exe::LuaObject_GetByName(advance(&string, 36), advance(&string, 16), kText_Robots);
    auto* allocate2 = as<Object_5>(allocate(204u));
    string.length = addressOf(allocate2);
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->table = kTable_RobotConfig;
        allocate2->field_8 = exe::NativeString_Duplicate(kText_AAFlakBot);
        allocate2->table = kTable_RobotConfig_;
    }
    exe::register_robot_config(allocate2, advance(&string, 16));
    auto* allocate3 = as<Object_5>(allocate(228u));
    string.length = addressOf(allocate3);
    if (!allocate3) {
        allocate3 = nullptr;
    }
    else {
        allocate3->table = kTable_RobotConfig;
        allocate3->field_8 = exe::NativeString_Duplicate(kText_TailGunnerBot);
        allocate3->table = kTable_RobotConfig__;
    }
    exe::register_robot_config(allocate3, advance(&string, 16));
    auto* allocate4 = as<Object_5>(allocate(108u));
    string.length = addressOf(allocate4);
    if (!allocate4) {
        allocate4 = nullptr;
    }
    else {
        allocate4->table = kTable_RobotConfig;
        allocate4->field_8 = exe::NativeString_Duplicate(kText_AAGunnerBot);
        allocate4->table = kTable_RobotConfig___;
    }
    exe::register_robot_config(allocate4, advance(&string, 16));
    auto* allocate5 = as<Object_5>(allocate(3516u));
    string.length = addressOf(allocate5);
    if (!allocate5) {
        allocate5 = nullptr;
    }
    else {
        allocate5->table = kTable_RobotConfig;
        allocate5->field_8 = exe::NativeString_Duplicate(kText_PilotBot);
        allocate5->table = kTable_RobotConfig____;
    }
    exe::register_robot_config(allocate5, advance(&string, 16));
    auto* allocate6 = as<Object_5>(allocate(252u));
    string.length = addressOf(allocate6);
    if (!allocate6) {
        allocate6 = nullptr;
    }
    else {
        allocate6->table = kTable_RobotConfig;
        allocate6->field_8 = exe::NativeString_Duplicate(kText_ArtillerySubDirectorBot);
        allocate6->table = kTable_RobotConfig_____;
    }
    exe::register_robot_config(allocate6, advance(&string, 16));
    auto* allocate7 = as<Object_5>(allocate(180u));
    string.length = addressOf(allocate7);
    if (!allocate7) {
        allocate7 = nullptr;
    }
    else {
        allocate7->table = kTable_RobotConfig;
        allocate7->field_8 = exe::NativeString_Duplicate(kText_ArtilleryGunnerBot);
        allocate7->table = kTable_RobotConfig______;
    }
    exe::register_robot_config(allocate7, advance(&string, 16));
    auto* allocate8 = as<Object_5>(allocate(132u));
    string.length = addressOf(allocate8);
    if (!allocate8) {
        allocate8 = nullptr;
    }
    else {
        allocate8->table = kTable_RobotConfig;
        allocate8->field_8 = exe::NativeString_Duplicate(kText_TorpedoBot);
        allocate8->table = kTable_RobotConfig_______;
    }
    exe::register_robot_config(allocate8, advance(&string, 16));
    auto* allocate9 = as<Object_5>(allocate(132u));
    string.length = addressOf(allocate9);
    if (!allocate9) {
        allocate9 = nullptr;
    }
    else {
        allocate9->table = kTable_RobotConfig;
        allocate9->field_8 = exe::NativeString_Duplicate(kText_DepthChargeBot);
        allocate9->table = kTable_RobotConfig________;
    }
    exe::register_robot_config(allocate9, advance(&string, 16));
    exe::register_robot_config(exe::create_navigator_robot_config(), advance(&string, 16));
    g_F8A30C = exe::find_robot_config(kText_PilotBot);
    g_E199A0 = exe::find_robot_config(kText_TailGunnerBot);
    g_E1999C = exe::find_robot_config(kText_AAFlakBot);
    g_E19998 = exe::find_robot_config(kText_AAGunnerBot);
    g_E19994 = exe::find_robot_config(kText_ArtillerySubDirectorBot);
    g_E19990 = exe::find_robot_config(kText_ArtilleryGunnerBot);
    g_E1998C = exe::find_robot_config(kText_TorpedoBot);
    const s32 config = exe::find_robot_config(kText_DepthChargeBot);
    g_E19988 = config;
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Destruct(advance(&string, 16), config));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return true;
}

// 9063C0
s32 function_9063C0(Object_10* self, s32 extra, s32 arg1, float x2) {
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31);
    s32 value3 = value2 >> 1;
    if (arg1 < extra) {
        for (;;) {
            const float x_0 = self->items_0[value3];
            if (!(x2 > x_0)) break;
            const s32 value4 = value3 - 1;
            self->items_0[extra] = x_0;
            value2 = value4 - (value4 >> 31) >> 1;
            if (arg1 >= value3) {
                self->items_0[value3] = x2;
                return value2;
            }
            extra = value3;
            value3 = value2;
        }
    }
    value3 = extra;
    self->items_0[value3] = x2;
    return value2;
}

// 9076B0
void function_9076B0(Object_11* self, Object_11* object, Object_11* object2) {
    const float x_0 = object->field_0;
    const float x_02 = self->field_0;
    if (x_02 > x_0) {
        object->field_0 = x_02;
        self->field_0 = x_0;
    }
    const float x_03 = object2->field_0;
    const float x_04 = object->field_0;
    if (x_04 > x_03) {
        object2->field_0 = x_04;
        object->field_0 = x_03;
    }
    const float x_05 = object->field_0;
    const float x_06 = self->field_0;
    if (x_06 > x_05) {
        object->field_0 = x_06;
        self->field_0 = x_05;
    }
}

// 907750
// to polish: 2 places without a name
s32 function_907750(Object_10* self, s32 extra, s32 arg1, float x2) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            if (at<float>(self, value * 4 + -4) > self->items_0[value]) {
                value2 = value - 1;
            }
            else {
                value2 = value;
            }
            self->items_0[value3] = self->items_0[value2];
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        self->items_0[value2] = at<float>(self, arg1 * 4 + -4);
        value2 = arg1 - 1;
    }
    return exe::function_9063C0(self, value2, extra, x2);
}

// 907EB0
// to polish: 3 places without a name
void function_907EB0(Object_11* self, Object_11* object, Object_11* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) >> 2;
    if (value <= 40) {
        exe::function_9076B0(self, object, object2);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 8;
    const s32 value5 = value3 * 4;
    auto* object3 = advance(self, value5);
    exe::function_9076B0(self, object3, advance(self, value4));
    exe::function_9076B0(s32(addressOf(object)) - value5, object, advance(object, value5));
    Object_11* object4 = pointer<Object_11>(s32(addressOf(object2)) - value5);
    exe::function_9076B0(s32(addressOf(object2)) - value4, object4, object2);
    exe::function_9076B0(object3, object, object4);
}

// 907F40
void function_907F40(Object_10* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        for (;;) {
            const s32 value3 = value2 - 1;
            exe::function_907750(self, value3, value, at<s32>(self, value2 * 4 + -4));
            if (value3 <= 0) break;
            value2 = value3;
        }
    }
}

// 907F80
// to polish: 8 places without a name
void function_907F80(Object_12* self, Object_12* object, u32) {
    if (self != object) {
        const s32 value = 4 - s32(addressOf(self));
        Object_12* object2{};
        for (auto* object3 = advance(self, 4); object3 != object; ++object3) {
            const float x_0 = object3->field_0;
            if (self->field_0 > x_0) {
                const s32 value2 = s32(addressOf(advance(object3, value + -4))) >> 2;
                if (value2 > 0) {
                    const s32 value3 = value2 * 4;
                    exe::memmove_s(s32(addressOf(object3)) - value3 + 4, value3, self, value3);
                }
                self->field_0 = x_0;
            }
            else {
                auto* object4 = advance(object3, -4);
                float x = at<float>(object3, -4);
                if (x > x_0) {
                    auto* object5 = object3;
                    for (;;) {
                        object5->field_0 = x;
                        x = at<float>(object4, -4);
                        object2 = advance(object4, -4);
                        if (!(x > x_0)) break;
                        object5 = object4;
                        object4 = object2;
                    }
                }
                else {
                    object4 = object3;
                }
                object4->field_0 = x_0;
            }
        }
    }
}

// 908190
Object_14* function_908190(Object_13* self, Object_14* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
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
    Object_15 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_15 local2{};
    Object_15* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 908500
Object_17* function_908500(Object_17* self, u16* to, s32 arg1, Object_18* object, u32, Object_18* object2) {
    if (object != object2) {
        const s32 to2 = *to;
        while (object->field_0 != u16(to2)) {
            object = advance(object, 2);
            if (object == object2) break;
        }
    }
    self->field_4.address = addressOf(object);
    self->field_0 = arg1;
    return self;
}

// ---- functions whose arguments come in registers
void enter_8F8680(Cpu& c) { enterPrivate(c, 0, [&] { return SpawnRefFrame_GetMatrix(incoming<SpawnRefFrame*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_SpawnRefFrame_CopyConstruct), "auto_mission", "SpawnRefFrame_CopyConstruct", GAME_MEMBER(SpawnRefFrame_CopyConstruct)},
    {s32(game::exe::fn::spawnRefFrame::getMatrix), "auto_mission", "SpawnRefFrame_GetMatrix", enter_8F8680},
    {EXE_ROW(fn::ai::register_robot_config_009013d0), "auto_mission", "register_robot_config", GAME_REGISTERS(register_robot_config)},
    {EXE_ROW(fn::mission::load_robot_config), "auto_mission", "load_robot_config", GAME_STDCALL(load_robot_config)},
    {EXE_ROW(fn::mission::fn_9063C0), "auto_mission", "function_9063C0", GAME_REGISTERS(function_9063C0)},
    {EXE_ROW(fn::mission::fn_9076B0), "auto_mission", "function_9076B0", GAME_REGISTERS(function_9076B0)},
    {EXE_ROW(fn::mission::fn_907750), "auto_mission", "function_907750", GAME_REGISTERS(function_907750)},
    {EXE_ROW(fn::mission::fn_907EB0), "auto_mission", "function_907EB0", GAME_REGISTERS(function_907EB0)},
    {EXE_ROW(fn::mission::fn_907F40), "auto_mission", "function_907F40", GAME_REGISTERS(function_907F40)},
    {EXE_ROW(fn::mission::fn_907F80), "auto_mission", "function_907F80", GAME_REGISTERS(function_907F80)},
    {EXE_ROW(fn::mission::function_908190), "auto_mission", "function_908190", GAME_MEMBER(function_908190)},
    {EXE_ROW(fn::mission::function_908500), "auto_mission", "function_908500", GAME_REGISTERS(function_908500)},
};
extern "C" const x32::Fn k3a_009013D0 = GAME_REGISTERS(register_robot_config); extern "C" void k3_009013D0(x32::Cpu& c) { k3a_009013D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F8610 = GAME_MEMBER(SpawnRefFrame_CopyConstruct); extern "C" void k3_008F8610(x32::Cpu& c) { k3a_008F8610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00907750 = GAME_REGISTERS(function_907750); extern "C" void k3_00907750(x32::Cpu& c) { k3a_00907750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00907EB0 = GAME_REGISTERS(function_907EB0); extern "C" void k3_00907EB0(x32::Cpu& c) { k3a_00907EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00907F40 = GAME_REGISTERS(function_907F40); extern "C" void k3_00907F40(x32::Cpu& c) { k3a_00907F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00907F80 = GAME_REGISTERS(function_907F80); extern "C" void k3_00907F80(x32::Cpu& c) { k3a_00907F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009063C0 = GAME_REGISTERS(function_9063C0); extern "C" void k3_009063C0(x32::Cpu& c) { k3a_009063C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009076B0 = GAME_REGISTERS(function_9076B0); extern "C" void k3_009076B0(x32::Cpu& c) { k3a_009076B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008F8680 = &::game::xmission8f8610e::enter_8F8680; extern "C" void k3_008F8680(x32::Cpu& c) { k3a_008F8680(c); }   // K3 direct target (batch 6: adapter of this module)
