// xmission985920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission985920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission985920e {
namespace {
// 985920
// to polish: 51 places without a name
void WarningManager_DispatchPlayerChannel(WarningManager* self, s32 arg1, String* string) {
    Ref<String> local{};
    local.address = addressOf(string);
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[60]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 8) = kTable_WarningManager;
    at<s32>(&string3, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    self->field_104 = 0;
    self->field_105 = 0;
    string3.length = 0;
    string3.characters.address = 0;
    exe::NativeString_Resize(&string3, 6, 1);
    auto* characters = string3.characters.get();
    WarningEventRecord* length2 = pointer<WarningEventRecord>(string3.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_player), addressOf(&length2->field_1));
    auto* channelIndex = exe::WarningManager_ChannelIndex(advance(self, 248), &string3);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
    if (channelIndex->field_8 != 0) {
        at<s32>(&string3, 36) = 0;
        at<s32>(&string3, 40) = 0;
        at<s32>(&string3, 44) = 0;
        auto* allocate2 = as<WarningEventRecord>(allocate(8u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            at<s32>(allocate2, 0) = kTable_WarningManager_;
            at<s32>(&allocate2->field_1, 3) = arg1;
        }
        string3.length = addressOf(allocate2);
        exe::function_975EA0(advance(&string3, 32), &string3);
        auto* allocate3 = as<WarningEventRecord>(allocate(12u));
        string3.length = addressOf(allocate3);
        auto* local2 = local.get();
        String string2{};
        String* construct{};
        if (!allocate3) {
            construct = nullptr;
        }
        else {
            local.address = addressOf(&string2);
            exe::NativeString_CopyConstruct(&string2, local2);
            construct = exe::WarningEventRecord_Construct(allocate3, string2.length, string2.characters);
        }
        local.address = addressOf(construct);
        exe::function_975EA0(advance(&string3, 32), &local);
        at<s32>(&string3, 20) = 0;
        at<s32>(&string3, 24) = 0;
        at<s32>(&string3, 28) = 0;
        exe::WarningChannel_Evaluate(channelIndex, advance(&string3, 32), advance(&string3, 16));
        Ref<Object_7>* p = pointer<Ref<Object_7>>(at<s32>(&string3, 36));
        for (u32 i = 0u; p && i < u32(at<s32>(&string3, 40) - s32(addressOf(p)) >> 2); ++i) {
            auto* p2 = p[i].get();
            auto* p3 = as<s32>(p + i);
            if (p2) {
                callVirtual(p2, 0, {1});
                *p3 = 0;
                p = pointer<Ref<Object_7>>(at<s32>(&string3, 36));
            }
        }
        String* string4 = pointer<String>(at<s32>(&string3, 20));
        if (string4 && at<s32>(&string3, 24) - s32(addressOf(string4)) >> 3 != 0) {
            auto* allocate4 = as<LuaVariantVector>(allocate(12u));
            if (!allocate4) {
                allocate4 = nullptr;
            }
            else {
                allocate4->data = 0;
                allocate4->size = 0;
                allocate4->capacity = 0;
            }
            exe::variant_construct_int(advance(&string3, 48), arg1);
            exe::LuaVariantVector_PushBack(allocate4, advance(&string3, 48));
            exe::variant_destruct(advance(&string3, 48));
            exe::variant_construct_string(advance(&string3, 48), local2);
            exe::LuaVariantVector_PushBack(allocate4, advance(&string3, 48));
            exe::variant_destruct(advance(&string3, 48));
            u32 value = 0u;
            for (;;) {
                string4 = pointer<String>(at<s32>(&string3, 20));
                if (!string4 || value >= u32(at<s32>(&string3, 24) - s32(addressOf(string4)) >> 3)) break;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, string4 + s32(value), allocate4, 0, -1);
                ++value;
            }
            if (allocate4) {
                exe::LuaVariantVector_Resize(allocate4, 0);
                exe::free(allocate4->data);
                exe::free_BF65AC(allocate4);
                string4 = pointer<String>(at<s32>(&string3, 20));
            }
            p = pointer<Ref<Object_7>>(at<s32>(&string3, 36));
            self->field_105 = 1;
        }
        if (string4) {
            String* string5 = pointer<String>(at<s32>(&string3, 24));
            if (string4 != string5) {
                do {
                    string4->destroy();
                    ++string4;
                } while (string4 != string5);
                string4 = pointer<String>(at<s32>(&string3, 20));
            }
            exe::free_BF65AC(string4);
            p = pointer<Ref<Object_7>>(at<s32>(&string3, 36));
        }
        at<s32>(&string3, 20) = 0;
        at<s32>(&string3, 24) = 0;
        at<s32>(&string3, 28) = 0;
        if (p) exe::free_BF65AC(p);
    }
    if (child_24) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

// 987080
void WarningHook_ForwardEcx(WarningHook* self) {
    exe::WarningManager_DispatchMusicOverChannel(g_F8A0C4, self);
}

// 987090
void WarningHook_ForwardEcxEdx(WarningHook* self, s32 extra) {
    exe::WarningManager_DispatchGuiChannel(g_F8A0C4, self, extra);
}

// 9870A0
// to polish: 10 places without a name
void WarningManager_Init(WarningManager* self) {
    g_F8A0C4.address = addressOf(self);
    self->field_174 = 0.0f;
    self->field_178 = 0;
    self->field_17C = 0.0f;
    self->field_180 = 0;
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    struct { String part; u8 rest[20]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_Scripts_datatables_Warnings_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string2, 0);
    string2.destroy();
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject4), &luaObject3, kText_Warnings));
    exe::WarningManager_RebuildRoster(self);
    self->field_D0 = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(&luaObject3, &luaObject2, kText_escapecharacters);
    exe::LuaObject_Construct(advance(&string2, 8));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Assign(advance(&string2, 8), exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_entity)));
    exe::WarningManager_LoadEscapeSection(self, &self->field_11C, advance(&string2, 8));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Assign(advance(&string2, 8), exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_playerunit_section)));
    exe::WarningManager_LoadEscapeSection(self, &self->field_130, advance(&string2, 8));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Assign(advance(&string2, 8), exe::LuaObject_GetByName(&luaObject3, &luaObject, kText_messages)));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 0, 1);
    auto* characters = string.characters.get();
    WarningEventRecord* length2 = pointer<WarningEventRecord>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), addressOf(&length2->field_1));
    exe::WarningManager_LoadMessageTree(self, 0, &self->field_108, advance(&string2, 8), &string);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
    string.construct(pointer<char>(kText_EnvironmentUSHorn));
    auto* acquireByName = exe::EffectHandle_AcquireByName(&string2, &string, 1);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_190 = self->field_190.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_190 != acquireByName2) {
        self->field_190.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_190 && call<s32>(u32(global_CE2220), 0, {&child_190->field_4}) == 0) callVirtual(child_190, 0);
    }
    WarningEventRecord* length3 = pointer<WarningEventRecord>(string2.length);
    if (length3) {
        if (call<s32>(u32(global_CE2220), 0, {advance(&length3->field_1, 3)}) == 0) callVirtual(length3, 0);
        string2.length = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_EnvironmentAirRaid));
    auto* acquireByName3 = exe::EffectHandle_AcquireByName(&string2, &string, 1);
    auto* acquireByName32 = (*acquireByName3).get();
    auto* child_194 = self->field_194.get();
    if (child_194 != acquireByName32) {
        self->field_194.address = addressOf(acquireByName32);
        hold(acquireByName32);
        if (child_194 && call<s32>(u32(global_CE2220), 0, {&child_194->field_4}) == 0) callVirtual(child_194, 0);
    }
    WarningEventRecord* length4 = pointer<WarningEventRecord>(string2.length);
    if (length4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(&length4->field_1, 3)}) == 0) callVirtual(length4, 0);
        string2.length = 0;
    }
    string.destroy();
    self->field_198 = 0.0f;
    auto* object_13 = g_F8BBCC.get();
    object_13->field_230 = kFunction_WarningHook_ForwardEcx;
    g_F8BF4C = kFunction_WarningHook_ForwardEcxEdx;
    self->field_4 = 0.0f;
    self->airRaidDeadline = 0.0f;
    self->field_C = 0.0f;
    self->collisionDeadline = 0.0f;
    self->field_14 = 0.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->construction = 0.0f;
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&string2, 8), object_13)));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 9879E0
Object_18* function_9879E0(s32 arg1, s32 arg2, s32 arg3, Object_15* object, s32 arg5) {
    auto* allocate2 = as<Object_18>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_986FF0(&allocate2->field_10, &object->field_4);
    allocate2->field_10.field_C.field_0 = u8(arg5);
    allocate2->field_10.field_C.field_1 = 0;
    return allocate2;
}

// 988090
void function_988090(s32 value, Object_19* object) {
    u32 local[2]{};
    if (object->field_10.field_C.field_1 == 0) {
        for (;;) {
            exe::function_988090(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_97F320(object2, local, object2, child_4->field_0, object2, child_4);
            exe::free_BF65AC(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free_BF65AC(object);
            if (child_0->field_10.field_C.field_1 != 0) break;
            object = child_0;
        }
    }
}

// 992A50
u8 OnlineSystem_Create() {
    s32 value{};
    if (!g_F8A300) {
        auto* allocate2 = as<XLiveSystem>(allocate(8728u));
        Object_25* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::XLiveSystem_Construct(allocate2);
        }
        g_F8A300.address = addressOf(construct);
        g_F8A2FC.address = addressOf(construct);
        value = 1;
    }
    else {
        value = 0;
    }
    return u8(value);
}

// 992AC0
u8 OnlineSystem_Destroy() {
    auto* object_25 = g_F8A300.get();
    s32 value{};
    if (!object_25) {
        value = 0;
    }
    else {
        callVirtual(object_25, 105, {1});
        g_F8A300.address = 0;
        g_F8A2FC.address = 0;
        value = 1;
    }
    return u8(value);
}

// 99B630
float PilotCommand_GetPitchTargetOrLive(PilotCommand* self) {
    if (self->field_2D0 == 0) return self->field_2F0->field_C64;
    return self->field_2BC;
}

// 9BE310
Object_29* MoveToTarget_CreateFromCommand(MoveToTarget* self) {
    if (self->field_0 == 0) {
        auto* allocate2 = as<Object_29>(allocate(16u));
        if (allocate2) {
            auto* p = &self->field_8;
            if (self->field_1 == 0) p = pointer<Vec3>(game::exe::var::nowhere);
            const float x = p->x;
            const float y = p->y;
            const float z = p->z;
            allocate2->field_0 = kTable_MoveToTarget;
            allocate2->field_4 = x;
            allocate2->field_8 = y;
            allocate2->field_C = z;
            return allocate2;
        }
    }
    else {
        auto* allocate3 = as<MoveToTarget>(allocate(20u));
        if (allocate3) return exe::MoveToTarget_ConstructFromEntity(allocate3, exe::CommandTarget_ResolveObject(self));
    }
    return nullptr;
}

// 9DBFE0
Object_30* create_navigator_robot_config() {
    auto* allocate2 = as<Object_30>(allocate(228u));
    if (!allocate2) {
        g_F8A688.address = 0;
        return nullptr;
    }
    allocate2->field_0 = kTable_RobotConfig;
    allocate2->field_8 = exe::NativeString_Duplicate(kText_NavigatorBot);
    allocate2->field_0 = kTable_NamedObject;
    g_F8A688.address = addressOf(allocate2);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_WarningManager_DispatchPlayerChannel), "auto_mission", "WarningManager_DispatchPlayerChannel", GAME_MEMBER(WarningManager_DispatchPlayerChannel)},
    {EXE_ROW(fn::other::BSP_WarningHook_ForwardEcx), "auto_mission", "WarningHook_ForwardEcx", GAME_MEMBER(WarningHook_ForwardEcx)},
    {EXE_ROW(fn::other::BSP_WarningHook_ForwardEcxEdx), "auto_mission", "WarningHook_ForwardEcxEdx", GAME_REGISTERS(WarningHook_ForwardEcxEdx)},
    {EXE_ROW(fn::mission::WarningManager_Init), "auto_mission", "WarningManager_Init", GAME_MEMBER(WarningManager_Init)},
    {EXE_ROW(fn::mission::function_9879E0), "auto_mission", "function_9879E0", GAME_STDCALL(function_9879E0)},
    {EXE_ROW(fn::mission::fn_988090), "auto_mission", "function_988090", GAME_MEMBER(function_988090)},
    {EXE_ROW(fn::other::BSP_OnlineSystem_Create), "auto_mission", "OnlineSystem_Create", GAME_STDCALL(OnlineSystem_Create)},
    {EXE_ROW(fn::other::BSP_OnlineSystem_Destroy), "auto_mission", "OnlineSystem_Destroy", GAME_STDCALL(OnlineSystem_Destroy)},
    {EXE_ROW(fn::planes::BSP_PilotCommand_GetPitchTargetOrLive), "auto_mission", "PilotCommand_GetPitchTargetOrLive", GAME_MEMBER(PilotCommand_GetPitchTargetOrLive)},
    {EXE_ROW(fn::ai::BSP_MoveToTarget_CreateFromCommand), "auto_mission", "MoveToTarget_CreateFromCommand", GAME_MEMBER(MoveToTarget_CreateFromCommand)},
    {EXE_ROW(fn::ai::create_navigator_robot_config_009dbfe0), "auto_mission", "create_navigator_robot_config", GAME_STDCALL(create_navigator_robot_config)},
};
extern "C" const x32::Fn k3a_009DBFE0 = GAME_STDCALL(create_navigator_robot_config); extern "C" void k3_009DBFE0(x32::Cpu& c) { k3a_009DBFE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00985920 = GAME_MEMBER(WarningManager_DispatchPlayerChannel); extern "C" void k3_00985920(x32::Cpu& c) { k3a_00985920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00988090 = GAME_MEMBER(function_988090); extern "C" void k3_00988090(x32::Cpu& c) { k3a_00988090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992A50 = GAME_STDCALL(OnlineSystem_Create); extern "C" void k3_00992A50(x32::Cpu& c) { k3a_00992A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992AC0 = GAME_STDCALL(OnlineSystem_Destroy); extern "C" void k3_00992AC0(x32::Cpu& c) { k3a_00992AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BE310 = GAME_MEMBER(MoveToTarget_CreateFromCommand); extern "C" void k3_009BE310(x32::Cpu& c) { k3a_009BE310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099B630 = GAME_MEMBER(PilotCommand_GetPitchTargetOrLive); extern "C" void k3_0099B630(x32::Cpu& c) { k3a_0099B630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
