// xmenu7001e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu7001e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu7001e0 {
namespace {
// 7001E0
bool Class35_ShowsOnMinimap_False() {
    return false;
}

// 7001F0
bool function_7001F0() {
    return true;
}

// 700200
s32 DummyTargetVehicleClass_ReconCategory13() {
    return 19;
}

// 700210
s32 DummyTargetVehicleClass_VSlot04_Zero() {
    return 0;
}

// 700220
void DummyTargetVehicle_VSlot17C_NoOp(u32) {

}

// 700230
void DummyTargetVehicle_VSlot180_NoOp(u32) {

}

// 700240
void function_700240(u32) {

}

// 700940
ObserverMember* ObserverMember_SetTarget(ObserverMember* self, Observer* target) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != target) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(target);
        if (target) exe::Observer_RegisterPair(target, self);
    }
    return self;
}

// 700BC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_700BC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_Dummy2D_Destruct, game::exe::fn::shared::fn_700BC0 + 0x8);  // Dummy2D_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at700BD8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_700BC0 + 0x15);  // _free_00bf6989
at700BD8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 700BE0
Object_8* DummyTargetBulletClass_CreateProjectile(DummyTargetClass* self, s32 arg1, s32 arg2, Vec3* to, Vec3* to2, u32, u32, u32) {
    auto* new_ = exe::operator_new(1184);
    std::memset(new_, 0, 1184u);
    Object_6* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::DummyTarget_Construct(new_, arg1);
    }
    construct->field_54 = arg2;
    construct->field_310.dummyTargetClass_4.address = addressOf(self);
    Object_4 local{};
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
    callVirtual(construct, 38, {0, g_E188A8->field_19CC, &local});
    auto* matrix = &construct->field_74;
    const float x_50 = construct->field_310.dummyTargetClass_4->field_50;
    const float x = to2->y * x_50;
    const float x2 = x_50 * to2->z;
    construct->field_310.field_8 = to2->x * x_50;
    construct->field_310.field_C = x;
    construct->field_310.field_10 = x2;
    matrix->forward = to2->x;
    matrix->field_24 = to2->y;
    matrix->field_28 = to2->z;
    exe::Matrix_OrthonormalizeBasisRows(matrix);
    auto* object = &construct->field_310;
    construct->field_A4 = to->x;
    construct->field_A8 = to->y;
    construct->field_AC = to->z;
    object->field_60 = to->x;
    object->field_64 = to->y;
    object->field_68 = to->z;
    object->field_6C = to->x;
    object->field_70 = to->y;
    object->field_74 = to->z;
    construct->field_C8 = 0;
    construct->field_10C = 0;
    auto* sceneNode_48 = construct->sceneNode_48.get();
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    return object;
}

// 703620
s32 STL_CopyBackward_MessageTimedKeys(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    const s32 value3 = arg3 - value2 * 28;
    if (arg1 != arg2) {
        const s32 value4 = arg3 - arg2;
        do {
            arg2 -= 28;
            exe::MessageTimedKey_Assign(arg2 + value4, arg2);
        } while (arg2 != arg1);
    }
    return value3;
}

// 709AC0
Vec3* Vector3f_Sub(Vector3f* self, Vec3* to, Vec3* to2) {
    const float x = to->y - to2->y;
    const float x2 = to->z - to2->z;
    self->field_0 = to->x - to2->x;
    self->field_4 = x;
    self->field_8 = x2;
    return to2;
}

// 70C0F0
s32 FlakBullet_WriteState(FlakProjectile* self, Object_14* stream) {
    exe::Bullet_WriteState(self, stream);
    callVirtual(stream, 1, {0, kText_flakBullet});
    callVirtual(stream, 3, {0, kText_minDist2, 2, self->field_284.field_0});
    callVirtual(stream, 3, {0, kText_shouldBlast, 3, part<u8>(self->field_288.field_0, 0)});
    callVirtual(stream, 3, {0, kText_blastDist, 2, self->field_28C.field_0});
    callVirtual(stream, 3, {0, kText_distErr, 2, self->field_290.field_0});
    return callVirtual<s32>(stream, 2);
}

// 70CEA0
void FlakBullet_Activate(FlakProjectile* self) {
    exe::Bullet_Activate(self);
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 3) return;
    OnGameStack<Object_15, 20> local_;
    Object_15& local = *local_.get();
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    struct { LuaReader part; u8 rest[16]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &local);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_flakBullet);
    exe::LuaReader_ReadField(&luaReader, 0, kText_minDist2, 2, &self->field_284);
    exe::LuaReader_ReadField(&luaReader, 0, kText_shouldBlast, 3, &self->field_288);
    exe::LuaReader_ReadField(&luaReader, 0, kText_blastDist, 2, &self->field_28C);
    exe::LuaReader_ReadField(&luaReader, 0, kText_distErr, 2, &self->field_290);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    exe::LuaReader_DestroyStackInstance(&luaReader);
}

// 715B50
Object_19* STL_UninitCopy8(Object_18* self, Object_18* object, Object_19* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 716BB0
void STL_UninitFillN8(Object_20* self, s32 i, Object_21* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 717900
// to polish: 4 places without a name
void STL_CopyBackward8(Object_22* object, Object_22* object2, s32 arg3) {
    if (object != object2) {
        Object_23* object3 = pointer<Object_23>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 71BC40
bool DirectorPathBase_VSlot04_False() {
    return false;
}

// 71BC50
s32 DirectorPathBase_VSlot08_Zero() {
    return 0;
}

// 71BC60
bool DirectorPathBase_VSlot0C_False() {
    return false;
}

// 71BC80
s32 DirectorPathBase_VSlot14_MinusOne() {
    return -1;
}

// 71BC90
void DirectorPathBase_VSlot18_NoOp(u32) {

}

// 71BCA0
void DirectorPathBase_VSlot1C_NoOp() {

}

// 71BDD0
void function_71BDD0(u32) {

}

// 71C280
void WeaponDirector_VSlot3C_Noop(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Class35_ShowsOnMinimap_False), "lanec_menu", "Class35_ShowsOnMinimap_False", GAME_STDCALL(Class35_ShowsOnMinimap_False)},
    {EXE_ROW(fn::menu::function_7001F0), "lanec_menu", "function_7001F0", GAME_STDCALL(function_7001F0)},
    {EXE_ROW(fn::menu::DummyTargetVehicleClass_ReconCategory13), "lanec_menu", "DummyTargetVehicleClass_ReconCategory13", GAME_STDCALL(DummyTargetVehicleClass_ReconCategory13)},
    {EXE_ROW(fn::menu::DummyTargetVehicleClass_VSlot04_Zero), "lanec_menu", "DummyTargetVehicleClass_VSlot04_Zero", GAME_STDCALL(DummyTargetVehicleClass_VSlot04_Zero)},
    {EXE_ROW(fn::menu::DummyTargetVehicle_VSlot17C_NoOp), "lanec_menu", "DummyTargetVehicle_VSlot17C_NoOp", GAME_STDCALL(DummyTargetVehicle_VSlot17C_NoOp)},
    {EXE_ROW(fn::menu::DummyTargetVehicle_VSlot180_NoOp), "lanec_menu", "DummyTargetVehicle_VSlot180_NoOp", GAME_STDCALL(DummyTargetVehicle_VSlot180_NoOp)},
    {EXE_ROW(fn::menu::function_700240), "lanec_menu", "function_700240", GAME_STDCALL(function_700240)},
    {EXE_ROW(fn::ai::BSP_ObserverMember_SetTarget_00700940), "lanec_menu", "ObserverMember_SetTarget", GAME_MEMBER(ObserverMember_SetTarget)},
    {s32(game::exe::fn::shared::fn_700BC0), "lanec_menu", "sub_700BC0", enter_700BC0},
    {EXE_ROW(fn::menu::DummyTargetBulletClass_CreateProjectile), "lanec_menu", "DummyTargetBulletClass_CreateProjectile", GAME_MEMBER(DummyTargetBulletClass_CreateProjectile)},
    {EXE_ROW(fn::menu::STL_CopyBackward_MessageTimedKeys), "lanec_menu", "STL_CopyBackward_MessageTimedKeys", GAME_CDECL(STL_CopyBackward_MessageTimedKeys)},
    {EXE_ROW(fn::menu::Vector3f_Sub), "lanec_menu", "Vector3f_Sub", GAME_REGISTERS(Vector3f_Sub)},
    {EXE_ROW(fn::menu::FlakBullet_WriteState), "lanec_menu", "FlakBullet_WriteState", GAME_MEMBER(FlakBullet_WriteState)},
    {EXE_ROW(fn::menu::FlakBullet_Activate), "lanec_menu", "FlakBullet_Activate", GAME_MEMBER(FlakBullet_Activate)},
    {EXE_ROW(fn::menu::STL_UninitCopy8_715B50), "lanec_menu", "STL_UninitCopy8", GAME_REGISTERS(STL_UninitCopy8)},
    {EXE_ROW(fn::menu::STL_UninitFillN8), "lanec_menu", "STL_UninitFillN8", GAME_REGISTERS(STL_UninitFillN8)},
    {EXE_ROW(fn::menu::STL_CopyBackward8_717900), "lanec_menu", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::menu::DirectorPathBase_VSlot04_False), "lanec_menu", "DirectorPathBase_VSlot04_False", GAME_STDCALL(DirectorPathBase_VSlot04_False)},
    {EXE_ROW(fn::menu::DirectorPathBase_VSlot08_Zero), "lanec_menu", "DirectorPathBase_VSlot08_Zero", GAME_STDCALL(DirectorPathBase_VSlot08_Zero)},
    {EXE_ROW(fn::menu::DirectorPathBase_VSlot0C_False), "lanec_menu", "DirectorPathBase_VSlot0C_False", GAME_STDCALL(DirectorPathBase_VSlot0C_False)},
    {EXE_ROW(fn::menu::DirectorPathBase_VSlot14_MinusOne), "lanec_menu", "DirectorPathBase_VSlot14_MinusOne", GAME_STDCALL(DirectorPathBase_VSlot14_MinusOne)},
    {EXE_ROW(fn::menu::DirectorPathBase_VSlot18_NoOp), "lanec_menu", "DirectorPathBase_VSlot18_NoOp", GAME_STDCALL(DirectorPathBase_VSlot18_NoOp)},
    {EXE_ROW(fn::menu::DirectorPathBase_VSlot1C_NoOp), "lanec_menu", "DirectorPathBase_VSlot1C_NoOp", GAME_STDCALL(DirectorPathBase_VSlot1C_NoOp)},
    {EXE_ROW(fn::save::fn_71BDD0), "lanec_menu", "function_71BDD0", GAME_STDCALL(function_71BDD0)},
    {EXE_ROW(fn::menu::WeaponDirector_VSlot3C_Noop), "lanec_menu", "WeaponDirector_VSlot3C_Noop", GAME_STDCALL(WeaponDirector_VSlot3C_Noop)},
};
extern "C" const x32::Fn k3a_00700940 = GAME_MEMBER(ObserverMember_SetTarget); extern "C" void k3_00700940(x32::Cpu& c) { k3a_00700940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071BDD0 = GAME_STDCALL(function_71BDD0); extern "C" void k3_0071BDD0(x32::Cpu& c) { k3a_0071BDD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
