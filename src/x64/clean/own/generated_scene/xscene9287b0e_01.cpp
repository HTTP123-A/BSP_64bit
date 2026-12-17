// xscene9287b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene9287b0e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_93CCC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Simple3dScene_Init;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word88 = ebx;
    word8C = ebp;
    word90 = esi;
    word94 = edi;
    ebx = 0;
    word98 = 0x24u;
    esi = ecx;
    word84 = ebx;
    enter(c, entry - 0x98, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Simple3dScene_Init + 0x2B);  // operator_new_00bf681b
    edi = eax;
    word7C = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at93CD2C;
    word98 = game::exe::var::text::Simple3dSceneHandler;  // "Simple3dSceneHandler"
    ecx = entry - 0x78;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Simple3dScene_Init + 0x4D);  // NativeString_Assign
    eax = entry - 0x78;
    ebx = 1;
    word98 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    word84 = ebx;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeScene_Construct, game::exe::fn::app::BSP_Simple3dScene_Init + 0x6A);  // NativeScene_Construct
    goto at93CD2E;
at93CD2C:
    eax = 0;
at93CD2E:
    ebp |= 0xFFFFFFFFu;
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esi + 4) = eax;
    word4 = ebp;
    if (zero) goto at93CD62;
    ecx = word74;
    ebx &= 0xFFFFFFFEu;
    if (ecx == 0) goto at93CD62;
    eax = word78;
    word98 = 1;
    eax += 1;
    word9C = eax;
    wordA0 = ecx;
    enter(c, entry - 0xA0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Simple3dScene_Init + 0x9B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Simple3dScene_Init + 0xA2);  // SizedStoragePool_ReturnBlock
at93CD62:
    ecx = 0x458u;
    enter(c, entry - 0x94, game::exe::fn::render::takeCamera, game::exe::fn::app::BSP_Simple3dScene_Init + 0xAC);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    word7C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 3;
    if (zero) goto at93CDAC;
    word98 = game::exe::var::text::SceneHandlerCamera;  // "SceneHandlerCamera"
    ecx = entry - 0x78;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Simple3dScene_Init + 0xCF);  // NativeString_Assign
    ecx = entry - 0x78;
    ebx |= 2;
    word98 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    word84 = ebx;
    enter(c, entry - 0x98, game::exe::fn::render::startCamera, game::exe::fn::app::BSP_Simple3dScene_Init + 0xEA);  // Camera_Construct
    goto at93CDAE;
at93CDAC:
    eax = 0;
at93CDAE:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    word4 = ebp;
    if (zero) goto at93CDDF;
    ecx = word74;
    ebx &= 0xFFFFFFFDu;
    if (ecx == 0) goto at93CDDF;
    eax = word78;
    word98 = 1;
    eax += 1;
    word9C = eax;
    wordA0 = ecx;
    enter(c, entry - 0xA0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Simple3dScene_Init + 0x118);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Simple3dScene_Init + 0x11F);  // SizedStoragePool_ReturnBlock
at93CDDF:
    eax = memory<u32>(esi + 0x24);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word7C = eax;
    fpu.push(part<s32>(word7C, 0));
    memory<u32>(esi + 0x18) = x0.u[0];
    memory<u32>(esi + 0x20) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    word98 = 0x34u;
    memory<float>(esi + 0x14) = float(fpu.pop());
    { const u32 bits = memory<u32>(eax * 4 + game::exe::var::data::data_E0CF40); x0 = {}; x0.u[0] = bits; }
    word7C = x0.u[0];
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    memory<u32>(esi + 0x28) = x0.u[0];
    memory<float>(esi + 0x2C) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Simple3dScene_Init + 0x16D);  // operator_new_00bf681b
    word7C = eax;
    edi = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 6;
    if (zero) goto at93CE52;
    ecx = eax;
    enter(c, entry - 0x94, game::exe::fn::render::startViewport, game::exe::fn::app::BSP_Simple3dScene_Init + 0x18C);  // Viewport_Construct
    word80 = eax;
    goto at93CE56;
at93CE52:
    word80 = edi;
at93CE56:
    edx = word80;
    ecx = memory<u32>(esi + 8);
    word98 = edx;
    word4 = ebp;
    enter(c, entry - 0x98, game::exe::fn::render::setViewport, game::exe::fn::app::BSP_Simple3dScene_Init + 0x1AA);  // Camera_SetViewport
    ecx = memory<u32>(esi + 8);
    setLow(eax, 0x18u);
    part<u8>(word84, 1) = u8(u8(eax));
    part<u8>(word84, 0) = u8(u8(eax));
    part<u8>(word84, 2) = u8(8);
    part<u8>(word84, 3) = u8(1);
    eax = word84;
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::render::clearColour, game::exe::fn::app::BSP_Simple3dScene_Init + 0x1CB);  // Camera_SetClearColorWord
    ecx = memory<u32>(esi + 8);
    word98 = 7;
    enter(c, entry - 0x98, game::exe::fn::render::clearFlags, game::exe::fn::app::BSP_Simple3dScene_Init + 0x1D5);  // Camera_SetClearFlags
    word98 = 0x94u;
    enter(c, entry - 0x98, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Simple3dScene_Init + 0x1DF);  // operator_new_00bf681b
    word7C = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 7;
    if (zero) goto at93CEC4;
    ecx = eax;
    enter(c, entry - 0x94, game::exe::fn::ocean::startFog, game::exe::fn::app::BSP_Simple3dScene_Init + 0x1FC);  // SystemFogOwner_Construct
    edi = eax;
    word7C = edi;
    goto at93CEC8;
at93CEC4:
    word7C = edi;
at93CEC8:
    fpu.push(0.0);
    word98 = ecx;
    ecx = edi;
    part<float>(word98, 0) = float(fpu.pop());
    word4 = ebp;
    enter(c, entry - 0x98, game::exe::fn::ocean::fog68, game::exe::fn::app::BSP_Simple3dScene_Init + 0x21C);  // SystemFogOwner_SetScalar68
    fpu.push(0.0);
    word98 = ecx;
    part<float>(word98, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x98, game::exe::fn::ocean::fog78, game::exe::fn::app::BSP_Simple3dScene_Init + 0x229);  // SystemFogOwner_SetScalar78
    ecx = memory<u32>(esi + 8);
    word98 = edi;
    enter(c, entry - 0x98, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, game::exe::fn::app::BSP_Simple3dScene_Init + 0x232);  // Camera_SetSystemFogOwner
    ecx = memory<u32>(esi + 4);
    word98 = ecx;
    ecx = memory<u32>(esi + 8);
    enter(c, entry - 0x98, game::exe::fn::ship::initModel, game::exe::fn::app::BSP_Simple3dScene_Init + 0x23E);  // Node_PropagateRootRegistration
    ecx = memory<u32>(esi + 8);
    word98 = 7;
    enter(c, entry - 0x98, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, game::exe::fn::app::BSP_Simple3dScene_Init + 0x248);  // Camera_SetRenderModeAndMask
    word98 = 0x3Cu;
    enter(c, entry - 0x98, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Simple3dScene_Init + 0x24F);  // operator_new_00bf681b
    edi = eax;
    word78 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 8;
    if (zero) goto at93CF54;
    word98 = game::exe::var::text::MapLights;  // "MapLights"
    ecx = entry - 0x6C;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Simple3dScene_Init + 0x275);  // NativeString_Assign
    edx = entry - 0x6C;
    ebx |= 4;
    word98 = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(9);
    word84 = ebx;
    enter(c, entry - 0x98, game::exe::fn::files::BSP_SceneResource_Construct, game::exe::fn::app::BSP_Simple3dScene_Init + 0x290);  // SceneResource_Construct
    ebp = eax;
    goto at93CF56;
at93CF54:
    ebp = 0;
at93CF56:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(u8(ebx) & 4); zero = result == 0; }
    word4 = edi;
    if (zero) goto at93CF87;
    ecx = word68;
    ebx &= 0xFFFFFFFBu;
    if (ecx == 0) goto at93CF87;
    eax = word6C;
    word98 = 1;
    eax += 1;
    word9C = eax;
    wordA0 = ecx;
    enter(c, entry - 0xA0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Simple3dScene_Init + 0x2C0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Simple3dScene_Init + 0x2C7);  // SizedStoragePool_ReturnBlock
at93CF87:
    word98 = 0x98u;
    enter(c, entry - 0x98, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Simple3dScene_Init + 0x2D1);  // operator_new_00bf681b
    word78 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xBu;
    if (zero) goto at93CFB0;
    ecx = eax;
    enter(c, entry - 0x94, game::exe::fn::render::BSP_AmbientLight_Construct, game::exe::fn::app::BSP_Simple3dScene_Init + 0x2EE);  // AmbientLight_Construct
    goto at93CFB2;
at93CFB0:
    eax = 0;
at93CFB2:
    ecx = 0x1ECu;
    word4 = edi;
    memory<u32>(esi + 0xC) = eax;
    enter(c, entry - 0x94, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, game::exe::fn::app::BSP_Simple3dScene_Init + 0x306);  // DirectionalLightPool_AllocateStaticSlot
    edi = eax;
    word78 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xCu;
    if (zero) goto at93D006;
    word98 = game::exe::var::text::TestDirectionalLight;  // "TestDirectionalLight"
    ecx = entry - 0x64;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Simple3dScene_Init + 0x329);  // NativeString_Assign
    eax = entry - 0x64;
    ebx |= 8;
    word98 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(0xDu);
    word84 = ebx;
    enter(c, entry - 0x98, game::exe::fn::render::BSP_DirectionalLight_Construct, game::exe::fn::app::BSP_Simple3dScene_Init + 0x344);  // DirectionalLight_Construct
    goto at93D008;
at93D006:
    eax = 0;
at93D008:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto at93D03A;
    ecx = word60;
    if (ecx == 0) goto at93D03A;
    eax = word64;
    word98 = 1;
    eax += 1;
    word9C = eax;
    wordA0 = ecx;
    enter(c, entry - 0xA0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Simple3dScene_Init + 0x373);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Simple3dScene_Init + 0x37A);  // SizedStoragePool_ReturnBlock
at93D03A:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x10);
    word4C = x1.u[0];
    word48 = x0.u[0];
    word44 = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x1.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    word24 = x1.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x0.u[0];
    word14 = x0.u[0];
    word10 = x1.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = entry - 0x4C;
    word98 = eax;
    enter(c, entry - 0x98, edx, game::exe::fn::app::BSP_Simple3dScene_Init + 0x3FA);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x5FC);
    edx = memory<u32>(esi + 0x10);
    word98 = ecx;
    ecx = memory<u32>(esi + 0xC);
    enter(c, entry - 0x98, game::exe::fn::render::BSP_Lighting_ApplyConfiguration, game::exe::fn::app::BSP_Simple3dScene_Init + 0x411);  // Lighting_ApplyConfiguration
    edx = memory<u32>(esi + 0xC);
    word98 = edx;
    ecx = ebp;
    enter(c, entry - 0x98, game::exe::fn::render::BSP_SceneResource_SetAmbientLight, game::exe::fn::app::BSP_Simple3dScene_Init + 0x41C);  // SceneResource_SetAmbientLight
    ecx = memory<u32>(esi + 0x10);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    word98 = 1;
    word9C = ebp;
    enter(c, entry - 0x9C, edx, game::exe::fn::app::BSP_Simple3dScene_Init + 0x429);
    ecx = memory<u32>(esi + 4);
    word98 = ebp;
    enter(c, entry - 0x98, game::exe::fn::files::BSP_Scene_SetSceneResource, game::exe::fn::app::BSP_Simple3dScene_Init + 0x432);  // Scene_SetSceneResource
    edi = memory<u32>(esi + 0x10);
    edi += 0x1E0u;
    ecx = edi;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::app::BSP_Simple3dScene_Init + 0x442);  // Vector3f_Length
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word84, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at93D11A;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word84, 0) = float(fpu.pop());
    goto at93D125;
at93D11A:
    x0 = {};
     fpu.drop();
    word84 = x0.u[0];
at93D125:
    fpu.push(part<float>(word84, 0));
    word98 = ecx;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word60, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D19728));
    part<float>(word98, 0) = float(fpu.pop());
    if (carry) goto at93D168;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::app::BSP_Simple3dScene_Init + 0x49A);  // Math_TangentX87Float
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word60, 0));
    goto at93D17B;
at93D168:
    enter(c, entry - 0x98, game::exe::fn::other::BSP_Math_TangentX87Float, game::exe::fn::app::BSP_Simple3dScene_Init + 0x4AD);  // Math_TangentX87Float
    fpu[0] = -fpu[0];
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    fpu.push(part<float>(word84, 0));
at93D17B:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at93D189;
    { const u32 bits = word60; x0 = {}; x0.u[0] = bits; }
    goto at93D18F;
at93D189:
    { const u32 bits = word84; x0 = {}; x0.u[0] = bits; }
at93D18F:
    { const u32 bits = word64; x1 = {}; x1.u[0] = bits; }
    word74 = x0.u[0];
    { const u32 bits = word5C; x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x78;
    ecx = entry - 0x58;
    word78 = x1.u[0];
    word70 = x0.u[0];
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Vector3f_Normalize, game::exe::fn::app::BSP_Simple3dScene_Init + 0x4FA);  // Vector3f_Normalize
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x10);
    eax += 0x1E0u;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    memory<u32>(eax + 8) = x2.u[0];
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi + 0x10);
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::ship::initModel, game::exe::fn::app::BSP_Simple3dScene_Init + 0x52A);  // Node_PropagateRootRegistration
    edi = word80;
    esi = memory<u32>(game::exe::var::imports::interlockedDecrement);
    ecx = edi + 4;
    word98 = ecx;
    enter(c, entry - 0x98, esi, game::exe::fn::app::BSP_Simple3dScene_Init + 0x53A);
    if (eax != 0) goto at93D206;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x94, eax, game::exe::fn::app::BSP_Simple3dScene_Init + 0x546);
at93D206:
    ecx = ebp + 4;
    word98 = ecx;
    enter(c, entry - 0x98, esi, game::exe::fn::app::BSP_Simple3dScene_Init + 0x54C);
    if (eax != 0) goto at93D219;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x94, eax, game::exe::fn::app::BSP_Simple3dScene_Init + 0x559);
at93D219:
    edi = word7C;
    ecx = edi + 4;
    word98 = ecx;
    enter(c, entry - 0x98, esi, game::exe::fn::app::BSP_Simple3dScene_Init + 0x563);
    if (eax != 0) goto at93D22F;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x94, eax, game::exe::fn::app::BSP_Simple3dScene_Init + 0x56F);
at93D22F:
    ecx = wordC;
    edi = word94;
    esi = word90;
    ebp = word8C;
    ebx = word88;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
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
    {EXE_ROW(fn::app::BSP_Simple3dScene_Init), "auto_scene", "Simple3dScene_Init", enter_93CCC0},
};
extern "C" const x32::Fn k3a_009295B0 = GAME_MEMBER(SEntity_DefaultInitSlotA4); extern "C" void k3_009295B0(x32::Cpu& c) { k3a_009295B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093CCC0 = enter_93CCC0; extern "C" void k3_0093CCC0(x32::Cpu& c) { k3a_0093CCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00929D70 = GAME_MEMBER(EntityDetachAndKill); extern "C" void k3_00929D70(x32::Cpu& c) { k3a_00929D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093CB10 = GAME_MEMBER(Simple3dScene_Construct); extern "C" void k3_0093CB10(x32::Cpu& c) { k3a_0093CB10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
