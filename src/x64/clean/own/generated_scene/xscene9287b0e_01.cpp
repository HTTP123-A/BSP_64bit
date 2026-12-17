// xscene9287b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene9287b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene9287b0e {
namespace {
// 9287B0
void GameEntity_Destruct(GameEntity* self) {
    self->field_0 = kTable_GameEntity;
    self->field_10 = kTable_GameEntity_;
    self->field_24 = kTable_GameEntity__;
    self->field_170 = kTable_GameEntity___;
    const s32 value_174 = self->field_174;
    auto* entityIdTable = u16(value_174) < g_F89A10 ? pointer<EntityIdTable>(game::exe::var::mission::entityIds) : pointer<EntityIdTable>(game::exe::var::mission::otherEntityIds);
    exe::EntityIdTable_Release(entityIdTable, value_174);
    self->field_178.destroy();
    exe::Entity_DestructBase(self);
}

// 9291D0
void EntityInvokeThinkOnce(BSP* self, s32 extra, s32 arg1) {
    const bool result = callVirtual<bool>(self, 23, {2});
    const s32 value_1D8 = self->field_1D8;
    String string{};
    String string2{};
    s32 characters{};
    s32 length2{};
    if (!result) {
        if (value_1D8 == 0) return;
        exe::NativeString_Assign(&string2, value_1D8);
        exe::MissionEntity_RegisterLuaScript(self, extra, &string2, arg1, 0, -1);
        characters = string2.characters.address;
        if (characters == 0) return;
        length2 = string2.length;
    }
    else {
        if (value_1D8 == 0) return;
        exe::NativeString_Assign(&string, value_1D8);
        exe::MissionEntity_RegisterLuaScript(self, extra, &string, arg1, 0, -1);
        characters = string.characters.address;
        if (characters == 0) return;
        length2 = string.length;
    }
    const s32 value = length2 + 1;
    auto* singleton = exe::SizedStoragePool_GetSingleton(value);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
}

// 9295B0
void SEntity_DefaultInitSlotA4(Landscape* self) {
    exe::function_923860();
    auto* spatialMatrix384 = self->spatialMatrix384.get();
    if (!spatialMatrix384 || spatialMatrix384->field_4 != 3) {
        exe::SEntity_MirrorIdentityToThisTable(self);
        return;
    }
    OnGameStack<Object_7, 20> local_;
    Object_7& local = *local_.get();
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    struct { LuaReader part; u8 rest[12]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &local);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_gameEntity);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_thinkFunction, 0, &string2, 0, s32(game::exe::var::strings::empty));
    if (string2.length != 0) {
        s32 characters = string2.characters.address;
        if (characters == 0) characters = game::exe::var::data::data_F89AC8;
        exe::Entity_SetThinkScriptName(self, characters);
    }
    local.field_10 = bitsOf(0.0f);
    String string{};
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_timing, 2, &string, 2, local.field_10);
    const float length2 = floatOf(string.length);
    if (length2 != 0.0f) {
        self->field_1E0 = length2;
        self->field_1DC = 1;
    }
    callVirtual(self, 82 /* SetRoleAvailability */, {511, 9});
    Ref<s32> local2[2]{};
    (*local2).address = addressOf(&local.field_C);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_roleAvailable);
    auto* object = &self->field_188;
    s32 value = 0;
    do {
        if (exe::LuaReader_HasKey(&luaReader, 1, value)) {
            callVirtual(&luaReader, 4, {1, value, 1, local2});
            object->field_0.address = (*local2).address;
        }
        ++value;
        object = advance(object, 4);
    } while (value < 9);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    string2.destroy();
    luaReader.table = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&luaReader.field_4);
}

// 929C80
s32 EntityAttachAndRegister(BSP* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::SceneNode_AttachToParents(self, arg1, arg2, arg3);
    return exe::UnitList_PushBack(&self->field_30->field_438, self);
}

// 929CB0
void TickableGameEntity_PlaceStepPose(TickableGameEntity* self, float x1) {
    const s32 value_1E4 = self->field_1E4;
    if (value_1E4 == 0) return;
    u32 local[12]{};
    struct { Object_15 part; u8 rest[4]; } local2_{};
    Object_15& local2 = local2_.part;
    exe::Dyn_Transform_Expand3x4To4x4(exe::function_C43EA0(value_1E4, local, x1 / 0.05f), &local2);
    Vector3f vector3f{};
    exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &self->field_1F4, &local2, 0);
    local2.field_30 -= vector3f.field_0;
    local2.field_34 -= vector3f.field_4;
    local2.field_38 -= vector3f.field_8;
    exe::Entity_SetWorldPoseMatrix(advance(self, -368), &local2);
    callVirtual(self->field_1E0.get(), 13, {&local2});
}

// 929D70
// to polish: block left with break
void EntityDetachAndKill(BSP* self) {
    void* p = !self ? nullptr : &self->field_1C4;
    do {
        exe::SpatialIndex_DetachNode(exe::SpatialIndex_GetSingleton(self), p);
        auto* child_30 = self->field_30.get();
        auto* child_43C = child_30->field_43C.get();
        auto* unitList = &child_30->field_438;
        s32 value_354{};
        if (!child_43C) {
            value_354 = self->field_354;
            if (value_354 == 0) break;
        }
        else {
            bool leave = false;
            do {
                if (child_43C->bsp_8.get() == self) {
                    leave = true;
                    break;
                }
                child_43C = child_43C->field_4.get();
            } while (child_43C);
            if (!leave) {
                value_354 = self->field_354;
                if (value_354 == 0) break;
            }
            else {
                exe::UnitList_EraseNode(unitList, child_43C);
                value_354 = self->field_354;
                if (value_354 == 0) break;
            }
        }
        exe::DYN_QueueBodyRelease_Provisional(g_E188A8->dyn_18, value_354);
    } while (false);
    auto* child_33C = self->field_33C.get();
    self->field_354 = 0;
    self->field_2BC = 0;
    if (child_33C) {
        child_33C->field_33C = 0;
        exe::MissionEntity_Kill(self, 1);
        self->field_384 = 1;
        return;
    }
    auto* node_34C = self->node_34C.get();
    if (node_34C) {
        exe::Node_UnlinkAndRelease(node_34C);
        self->node_34C.address = 0;
    }
    exe::MissionEntity_Kill(self, 1);
    self->field_384 = 1;
}

// 929E30
void EntityShutdownOnce(BSP* self) {
    if (self->field_384 == 0) exe::EntityDetachAndKill(self);
}

// 92D620
void MotionProxySyncTransform(BSP* self, s32 arg1) {
    u32 local[12]{};
    exe::function_C336C0(local, arg1);
    exe::function_C56CF0(self->field_2C, local);
}

// 930150
void function_930150() {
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

// 93CB10
Simple3dScene* Simple3dScene_Construct(Simple3dScene* self) {
    self->field_0 = kTable_Simple3dScene;
    self->scene_4.address = 0;
    self->node_8.address = 0;
    self->lighting_C.address = 0;
    self->node_10.address = 0;
    self->field_24 = 0;
    return self;
}

// 93CC20
void Simple3dScene_Release(Simple3dScene* self) {
    auto* lighting_C = self->lighting_C.get();
    if (lighting_C) {
        letGo(lighting_C);
        self->lighting_C.address = 0;
    }
    auto* node_10 = self->node_10.get();
    if (node_10) {
        exe::Node_UnlinkAndRelease(node_10);
        self->node_10.address = 0;
    }
    auto* node_8 = self->node_8.get();
    if (node_8) {
        exe::Node_UnlinkAndRelease(node_8);
        self->node_8.address = 0;
    }
    auto* scene_4 = self->scene_4.get();
    if (scene_4) {
        exe::NativeScene_Release(scene_4);
        self->scene_4.address = 0;
    }
}

// 93CCC0
// to polish: long
void Simple3dScene_Init(Simple3dScene* self) {
    auto* allocate2 = as<RefCounted>(allocate(36u));
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    Scene* construct{};
    u32 value{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, kText_Simple3dSceneHandler);
        construct = exe::NativeScene_Construct(allocate2, &string);
        value = 1u;
    }
    self->scene_4.address = addressOf(construct);
    u32 value2{};
    if (!(value & 1)) {
        value2 = value;
    }
    else {
        const s32 characters = string.characters.address;
        value2 = value & 0xFEu;
        if (characters != 0) {
            const s32 value3 = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
        }
    }
    auto* allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    Node* construct2{};
    if (!allocateStaticRawSlot) {
        construct2 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, kText_SceneHandlerCamera);
        value2 = u8(value2 | 2);
        construct2 = exe::Camera_Construct(allocateStaticRawSlot, &string);
        value = value2;
    }
    self->node_8.address = addressOf(construct2);
    if (value2 & 2) {
        const s32 characters2 = string.characters.address;
        value2 &= 0xFDu;
        if (characters2 != 0) {
            const s32 value4 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value4, 1);
        }
    }
    const s32 value_24 = self->field_24;
    self->field_18 = 1.0f;
    self->field_20 = 1.0f;
    self->field_14 = float(value_24) + 1.0f;
    const float entry_E0CF40 = table_E0CF40[value_24];
    self->field_28 = entry_E0CF40;
    self->field_2C = entry_E0CF40 * 0.75f;
    auto* allocate3 = as<Viewport>(allocate(52u));
    Object_31* construct3{};
    if (!allocate3) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::Viewport_Construct(allocate3);
    }
    exe::Camera_SetViewport(self->node_8, construct3);
    const u32 value5 = (((u16((value & 0xFFFF00FFu) | 0x1800u) & 0xFFFFFF00u) | 0x18u) & 0xFF00FFFFu) | 0x80000u;
    exe::Camera_SetClearColorWord(self->node_8, (value5 & 0xFFFFFFu) | 0x1000000u);
    exe::Camera_SetClearFlags(self->node_8, 7);
    auto* allocate4 = as<SystemFogOwner>(allocate(148u));
    SystemFogOwner* construct4{};
    if (!allocate4) {
        construct4 = nullptr;
    }
    else {
        construct4 = exe::SystemFogOwner_Construct(allocate4);
    }
    exe::SystemFogOwner_SetScalar68(construct4, 0);
    exe::SystemFogOwner_SetScalar78(construct4, 0);
    auto* setSystemFogOwner = exe::Camera_SetSystemFogOwner(self->node_8, construct4);
    exe::Node_PropagateRootRegistration(self->node_8, setSystemFogOwner, self->scene_4);
    exe::Camera_SetRenderModeAndMask(self->node_8, 7);
    const s32 allocate5 = addressOf(allocate(60u));
    string.length = allocate5;
    String string2{};
    SceneResource* construct5{};
    if (allocate5 == 0) {
        construct5 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string2, kText_MapLights);
        value2 = u8(value2 | 4);
        construct5 = exe::SceneResource_Construct(allocate5, &string2);
    }
    if (value2 & 4) {
        const s32 characters3 = string2.characters.address;
        value2 &= 0xFBu;
        if (characters3 != 0) {
            const s32 value6 = string2.length + 1;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value6, 1);
        }
    }
    const s32 allocate6 = addressOf(allocate(152u));
    string.length = allocate6;
    Lighting* construct6{};
    if (allocate6 == 0) {
        construct6 = nullptr;
    }
    else {
        construct6 = exe::AmbientLight_Construct(allocate6);
    }
    self->lighting_C.address = addressOf(construct6);
    const s32 allocateStaticSlot = exe::DirectionalLightPool_AllocateStaticSlot();
    string.length = allocateStaticSlot;
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    Node* construct7{};
    if (allocateStaticSlot == 0) {
        construct7 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string3, kText_TestDirectionalLight);
        value2 = u8(value2 | 8);
        construct7 = exe::DirectionalLight_Construct(allocateStaticSlot, &string3);
    }
    self->node_10.address = addressOf(construct7);
    if (value2 & 8) string3.destroy();
    auto* node_10 = self->node_10.get();
    Object_27 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    callVirtual(node_10, 14 /* SetLocalMatrix */, {&local});
    exe::Lighting_ApplyConfiguration(self->lighting_C, self->node_10, g_E188A8->field_5FC);
    exe::SceneResource_SetAmbientLight(construct5, self->lighting_C);
    callVirtual(self->node_10.get(), 20 /* SetScene */, {construct5, 1});
    exe::Scene_SetSceneResource(self->scene_4, construct5);
    auto* vector3f2 = &self->node_10->field_1E0;
    const float length2 = exe::Vector3f_Length(vector3f2);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    string3.length = bitsOf(x * vector3f2->field_0);
    string3.characters.address = bitsOf(vector3f2->field_4 * x);
    at<float>(&string3, 8) = x * vector3f2->field_8;
    float tangentX87Float{};
    float characters4{};
    float characters5{};
    if (floatOf(string3.characters.address) >= 0.0f) {
        tangentX87Float = exe::Math_TangentX87Float(0x3fa78d36);
        characters4 = floatOf(string3.characters.address);
        characters5 = tangentX87Float;
    }
    else {
        characters4 = -exe::Math_TangentX87Float(0x3fa78d36);
        tangentX87Float = floatOf(string3.characters.address);
        characters5 = characters4;
    }
    if (characters4 > tangentX87Float) characters5 = floatOf(string3.characters.address);
    string.characters.address = bitsOf(characters5);
    string.length = string3.length;
    at<float>(&string, 8) = at<float>(&string3, 8);
    Vector3f vector3f{};
    auto* normalize = exe::Vector3f_Normalize(&vector3f, &string);
    const float z = normalize->z;
    const float y = normalize->y;
    auto* vector3f3 = &self->node_10->field_1E0;
    vector3f3->field_0 = normalize->x;
    vector3f3->field_4 = y;
    vector3f3->field_8 = z;
    auto* scene_4 = self->scene_4.get();
    exe::Node_PropagateRootRegistration(self->node_10, scene_4, scene_4);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(construct3, 4)}) == 0) callVirtual(construct3, 0);
    if (call<s32>(u32(global_CE2220), 0, {&construct5->field_1 + 3}) == 0) callVirtual(construct5, 0 /* InvokeDeletingDestructor */);
    if (call<s32>(u32(global_CE2220), 0, {&construct4->field_4}) == 0) callVirtual(construct4, 0 /* InvokeDeletingDestructor */);
}

// ---- functions whose arguments come in registers
void enter_9291D0(Cpu& c) { enterPrivate(c, 1, [&] { return EntityInvokeThinkOnce(incoming<BSP*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::units::endEntity), "auto_scene", "GameEntity_Destruct", GAME_MEMBER(GameEntity_Destruct)},
    {s32(game::exe::fn::script::thinkCall), "auto_scene", "EntityInvokeThinkOnce", enter_9291D0},
    {EXE_ROW(fn::app::SEntity_DefaultInitSlotA4), "auto_scene", "SEntity_DefaultInitSlotA4", GAME_MEMBER(SEntity_DefaultInitSlotA4)},
    {EXE_ROW(fn::scene::EntityAttachAndRegister), "auto_scene", "EntityAttachAndRegister", GAME_MEMBER(EntityAttachAndRegister)},
    {EXE_ROW(fn::scene::TickableGameEntity_PlaceStepPose), "auto_scene", "TickableGameEntity_PlaceStepPose", GAME_MEMBER(TickableGameEntity_PlaceStepPose)},
    {EXE_ROW(fn::other::BSP_EntityDetachAndKill), "auto_scene", "EntityDetachAndKill", GAME_MEMBER(EntityDetachAndKill)},
    {EXE_ROW(fn::scene::EntityShutdownOnce), "auto_scene", "EntityShutdownOnce", GAME_MEMBER(EntityShutdownOnce)},
    {EXE_ROW(fn::hullBody::movePart), "auto_scene", "MotionProxySyncTransform", GAME_MEMBER(MotionProxySyncTransform)},
    {EXE_ROW(fn::scene::function_930150), "auto_scene", "function_930150", GAME_STDCALL(function_930150)},
    {EXE_ROW(fn::other::BSP_Simple3dScene_Construct), "auto_scene", "Simple3dScene_Construct", GAME_MEMBER(Simple3dScene_Construct)},
    {EXE_ROW(fn::simple3dScene::release), "auto_scene", "Simple3dScene_Release", GAME_MEMBER(Simple3dScene_Release)},
    {EXE_ROW(fn::app::BSP_Simple3dScene_Init), "auto_scene", "Simple3dScene_Init", GAME_MEMBER(Simple3dScene_Init)},
};
extern "C" const x32::Fn k3a_009295B0 = GAME_MEMBER(SEntity_DefaultInitSlotA4); extern "C" void k3_009295B0(x32::Cpu& c) { k3a_009295B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093CCC0 = GAME_MEMBER(Simple3dScene_Init); extern "C" void k3_0093CCC0(x32::Cpu& c) { k3a_0093CCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00929D70 = GAME_MEMBER(EntityDetachAndKill); extern "C" void k3_00929D70(x32::Cpu& c) { k3a_00929D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093CB10 = GAME_MEMBER(Simple3dScene_Construct); extern "C" void k3_0093CB10(x32::Cpu& c) { k3a_0093CB10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
