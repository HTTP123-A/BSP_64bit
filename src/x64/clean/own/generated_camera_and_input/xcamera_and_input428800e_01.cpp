// xcamera_and_input428800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input428800e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input428800e {
namespace {
// 428800
void Explosion_NotifyBlastSites(Explosion* self, float x1, u32) {
    Object_17* object = pointer<Object_17>(g_E188A8->field_21D0 + 40);
    if (object->field_8 != 0) {
        auto* child_0 = object->field_4->field_0.get();
        const float x = x1 * x1;
        Object_15 local{};
        local.field_4.address = addressOf(child_0);
        local.field_0.address = addressOf(object);
        u32 local2[16]{};
        Object_19* child_8{};
        SceneEntity* sceneEntity_C{};
        Matrix* multiply4x4{};
        Object_20* object3{};
        Object_22* child_4{};
        s32 result{};
        Object_19* child_82{};
        s32 value_4{};
        Object_20* object4{};
        s32 value{};
        EntityPose* entityPose_3C{};
        s32 value2{};
        float x_C{};
        u32 value3{};
        float x_8{};
        Object_22* child_02{};
        float x_10{};
        EntityPose* entityPose_3C2{};
        s32 value4{};
        for (;;) {
            auto* child_42 = object->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object));
            if (child_0 == child_42) break;
            checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
            auto* sceneEntity_10 = child_0->sceneEntity_10.get();
            if (x > exe::Aabb_PointDistanceSquared(self, &sceneEntity_10->field_74.field_28, &sceneEntity_10->field_74.field_34)) {
                auto* object2 = as<Object_21>(advance(sceneEntity_10, 180));
                s32 value5 = 3;
                for (;;) {
                    child_02 = object2->field_4->field_0.get();
                    for (;;) {
                        child_4 = object2->field_4.get();
                        checked::checkIteratorOwner(addressOf(object2), addressOf(object2));
                        if (child_02 == child_4) break;
                        checked::checkIteratorNode(addressOf(object2), addressOf(child_02));
                        sceneEntity_C = child_02->sceneEntity_C.get();
                        result = callVirtual<s32>(sceneEntity_C, 23, {58});
                        if (u8(result) != 0) checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                        if (u8(result) != 0 && child_02->field_34 != 3) {
                            if (sceneEntity_C->field_C8 == 0) {
                                entityPose_3C = sceneEntity_C->entityPose_3C.get();
                                if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, result);
                                entityPose_3C2 = sceneEntity_C->entityPose_3C.get();
                                if (!entityPose_3C2) {
                                    multiply4x4 = &sceneEntity_C->field_74;
                                }
                                else {
                                    multiply4x4 = exe::Matrix_Multiply4x4(&sceneEntity_C->field_74, local2, &entityPose_3C2->world);
                                }
                                sceneEntity_C->field_CC = multiply4x4->row;
                                sceneEntity_C->field_D0 = multiply4x4->field_4;
                                sceneEntity_C->field_D4 = multiply4x4->field_8;
                                sceneEntity_C->field_D8 = multiply4x4->w0;
                                sceneEntity_C->field_DC = multiply4x4->up;
                                sceneEntity_C->field_E0 = multiply4x4->field_14;
                                sceneEntity_C->field_E4 = multiply4x4->field_18;
                                sceneEntity_C->field_E8 = multiply4x4->w1;
                                sceneEntity_C->field_EC = multiply4x4->forward;
                                sceneEntity_C->field_F0 = multiply4x4->field_24;
                                sceneEntity_C->field_F4 = multiply4x4->field_28;
                                sceneEntity_C->field_F8 = multiply4x4->w2;
                                sceneEntity_C->field_FC = multiply4x4->place;
                                sceneEntity_C->field_100 = multiply4x4->field_34;
                                sceneEntity_C->field_104 = multiply4x4->field_38;
                                sceneEntity_C->field_108 = multiply4x4->one;
                                sceneEntity_C->field_C8 = 1;
                                sceneEntity_C->field_10C = 0;
                            }
                            local.field_8 = sceneEntity_C->field_FC - self->field_0;
                            local.field_C = sceneEntity_C->field_100 - self->field_4;
                            local.field_10 = sceneEntity_C->field_104 - self->ignoreFalloff;
                            x_C = local.field_C;
                            x_8 = local.field_8;
                            x_10 = local.field_10;
                            if (x > x_C * x_C + x_8 * x_8 + x_10 * x_10) {
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                child_02->field_34 = 3;
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                child_02->field_38 = 2e+01f;
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                exe::SceneEntity_StopBlastEffect(child_02->sceneEntity_C);
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                child_82 = child_02->field_8.get();
                                value_4 = child_82->field_5C.field_4;
                                object4 = &child_82->field_5C;
                                value3 = value_4 != 0 ? u32(object4->field_8 - value_4 >> 3) : 0u;
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                value4 = exe::RandomThreads_NextU32(0) % value3;
                                child_8 = child_02->field_8.get();
                                object3 = &child_8->field_5C;
                                checked::checkIndexShift<3>(object3, value4);
                                value2 = s32(u32(object3->field_4) + u32(value4) * 8);
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                exe::Soldier_StartAnimation(child_02->sceneEntity_C, value2, 0, 0);
                                checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                if (child_02->field_8->field_39 == 0) {
                                    checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                                    exe::SceneEntity_ForwardBlastNotify(sceneEntity_10, child_02->field_8->field_1C);
                                }
                            }
                        }
                        checked::checkIterator(addressOf(child_02) != at<u32>(object2, 4));
                        child_02 = child_02->field_0.get();
                    }
                    object2 = advance(object2, 12);
                    value = value5 - 1;
                    if (value5 == 1) break;
                    value5 = value;
                }
            }
            exe::function_427FE0(&local);
            child_0 = local.field_4.get();
        }
    }
}

// B7DE00
CameraParser* CG_scalar_deleting_dtor(CameraParser* self, u32 arg1) {
    auto* p = !self ? nullptr : &self->field_4;
    g_10902A0 = 0;
    *p = kText_A;
    self->field_0 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B8A1F0
s32 function_B8A1F0() {
    return g_1090294.field_0;
}

// B8A200
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_B8A200(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::CameraPool_CreateCamera;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    ecx = 0x458u;
    enter(c, entry - 0x10, game::exe::fn::render::takeCamera, game::exe::fn::camera_and_input::CameraPool_CreateCamera + 0x20);  // CameraPool_AllocateStaticRawSlot
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto atB8A24C;
    ecx = arg1;
    word14 = ecx;
    ecx = eax;
    enter(c, entry - 0x14, game::exe::fn::render::startCamera, game::exe::fn::camera_and_input::CameraPool_CreateCamera + 0x3B);  // Camera_Construct
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
atB8A24C:
    ecx = wordC;
    eax = 0;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}


// B8B210
String* CameraParser_GetTypeName(String* string) {
    exe::NativeString_Assign(string, kText_Camera);
    return string;
}

// B8B240
ResourceItem* ParseNativeCameraItem(s32 arg1) {
    auto* allocate2 = as<ResourceItem>(allocate(24u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::ResourceItem_ConstructReferenceBase(allocate2);
        allocate2->table = kTable_ResourceItem;
        allocate2->field_10 = 0;
        allocate2->field_14 = 0;
    }
    exe::ReadNativeCameraItem(allocate2, arg1);
    return allocate2;
}

// BECA40
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_BECA40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::inputDevices);
    if (ecx == 0) goto atBECB13;
    eax = memory<u32>(ecx + 0x94);
    { const u32 result = u32(eax); zero = result == 0; }
    word8 = esi;
    esi = ecx + 0x90;
    if (zero) goto atBECA6A;
    edx = memory<u32>(esi + 8);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto atBECA6E;
atBECA6A:
    eax = 0;
    goto atBECA8C;
atBECA6E:
    if (eax == 0) goto atBECA7C;
    edx = memory<u32>(esi + 8);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto atBECA87;
atBECA7C:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0x41);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(game::exe::var::inputDevices);
atBECA87:
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax);
atBECA8C:
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::camera::BSP_InputBackend_RemoveActiveDevice_Provisional, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0x52);  // InputBackend_RemoveActiveDevice_Provisional
    ecx = memory<u32>(game::exe::var::inputDevices);
    wordC = 1;
    enter(c, entry - 0xC, game::exe::fn::weapons::BSP_InputBackend_DeleteDeviceClass_Provisional, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0x5F);  // InputBackend_DeleteDeviceClass_Provisional
    ecx = memory<u32>(game::exe::var::inputDevices);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0xC);
    enter(c, entry - 8, eax, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0x6C);
    ecx = memory<u32>(game::exe::var::inputDevices);
    wordC = 0;
    word10 = 1;
    enter(c, entry - 0x10, game::exe::fn::inputDevices::takeInUse, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0x7B);  // InputBackend_ActivateDeviceSlot_Provisional
    esi = memory<u32>(game::exe::var::inputDevices);
    eax = memory<u32>(esi + 0x94);
    esi += 0x90u;
    if (eax == 0) goto atBECADB;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto atBECAED;
atBECADB:
    eax = 0;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::input::get, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0xA3);  // InputManager_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, game::exe::fn::ai::BSP_InputActions_RetargetMouseBindings_Provision, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0xAA);  // InputActions_RetargetMouseBindings_Provisional
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
atBECAED:
    if (eax == 0) goto atBECAFB;
    edx = memory<u32>(esi + 8);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto atBECB00;
atBECAFB:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0xC0);  // LIBCRT_unmatched_00bf6713
atBECB00:
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax);
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::input::get, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0xCB);  // InputManager_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC, game::exe::fn::ai::BSP_InputActions_RetargetMouseBindings_Provision, game::exe::fn::camera_and_input::Platform_ResetMouseFocus_Provisional + 0xD2);  // InputActions_RetargetMouseBindings_Provisional
    esi = word8;
atBECB13:
    ecx = word4;
    c.esp = entry + 4; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_Explosion_NotifyBlastSites), "auto_camera_and_input", "Explosion_NotifyBlastSites", GAME_MEMBER(Explosion_NotifyBlastSites)},
    {EXE_ROW(fn::other::CG_scalar_deleting_dtor_00b7de00), "auto_camera_and_input", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::camera_and_input::function_B8A1F0), "auto_camera_and_input", "function_B8A1F0", GAME_STDCALL(function_B8A1F0)},
    {EXE_ROW(fn::camera_and_input::CameraPool_CreateCamera), "auto_camera_and_input", "CameraPool_CreateCamera", enter_B8A200},
    {EXE_ROW(fn::camera_and_input::CameraParser_GetTypeName), "auto_camera_and_input", "CameraParser_GetTypeName", GAME_STDCALL(CameraParser_GetTypeName)},
    {EXE_ROW(fn::camera_and_input::ParseNativeCameraItem), "auto_camera_and_input", "ParseNativeCameraItem", GAME_STDCALL(ParseNativeCameraItem)},
    {EXE_ROW(fn::camera_and_input::Platform_ResetMouseFocus_Provisional), "auto_camera_and_input", "Platform_ResetMouseFocus_Provisional", enter_BECA40},
};
extern "C" const x32::Fn k3a_00428800 = GAME_MEMBER(Explosion_NotifyBlastSites); extern "C" void k3_00428800(x32::Cpu& c) { k3a_00428800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7DE00 = GAME_MEMBER(CG_scalar_deleting_dtor); extern "C" void k3_00B7DE00(x32::Cpu& c) { k3a_00B7DE00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
