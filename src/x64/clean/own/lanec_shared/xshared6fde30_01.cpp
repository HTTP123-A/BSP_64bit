// xshared6fde30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6fde30_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6fde30 {
namespace {
// 6FDE30
void function_6FDE30(u32) {

}

// 6FDE80
Gun* function_6FDE80(TurningGunBase* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FDE90
Gun* function_6FDE90(TurningGunBase* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FDEA0
Gun* function_6FDEA0(TurningGunBase* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FDF70
Gun* function_6FDF70(SingleTurningGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FDF80
Gun* function_6FDF80(SingleTurningGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FDF90
Gun* function_6FDF90(SingleTurningGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FE020
Gun* function_6FE020(DepthChargeLauncher* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FE030
Gun* function_6FE030(DepthChargeLauncher* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FE040
Gun* function_6FE040(DepthChargeLauncher* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6FE160
Vec3* MSTGun_RingMuzzleOrigin(DepthChargeLauncher* self, Vec3* to, Vec3* to2) {
    Vec3 place{};
    place.x = 0.0f;
    place.y = 0.0f;
    place.z = 0.0f;
    struct { Matrix part; u8 rest[4]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::Matrix_BuildLookAt(&matrix, &place, to2, 0, 1.0f, 0);
    const float x_4 = matrix.field_4;
    auto* child_3F4 = self->field_3F4.get();
    matrix.field_4 = matrix.up;
    matrix.up = x_4;
    const float x_8 = matrix.field_8;
    matrix.field_8 = matrix.forward;
    matrix.forward = x_8;
    const float w0 = matrix.w0;
    matrix.w0 = matrix.place;
    matrix.place = w0;
    const float x_18 = matrix.field_18;
    matrix.field_18 = matrix.field_24;
    matrix.field_24 = x_18;
    const float w1 = matrix.w1;
    matrix.w1 = matrix.field_34;
    matrix.field_34 = w1;
    const float w2 = matrix.w2;
    auto* object = as<Object_7>(advance(child_3F4, 152));
    matrix.w2 = matrix.field_38;
    matrix.field_38 = w2;
    s32 value_4 = object->field_4;
    if (value_4 != 0) {
        const s32 value = (object->field_8 - value_4) / 12;
        value_4 = value;
    }
    const float x = float(self->field_44C) * 6.2831855f / float(value_4);
    const float x2 = float(std::sin(double(x)));
    const float x_D0 = self->field_3F4->field_D0;
    place.x = matrix.up * x2 * x_D0;
    place.y = matrix.field_14 * x2 * x_D0;
    place.z = x_D0 * x2 * matrix.field_18;
    const float x3 = float(std::cos(double(x)));
    const float x_D02 = self->field_3F4->field_D0;
    const float x4 = to2->y + matrix.field_4 * x3 * x_D02;
    const float x5 = to2->z + x_D02 * x3 * matrix.field_8;
    to->x = to2->x + matrix.row * x3 * x_D02 + place.x;
    to->y = x4 + place.y;
    to->z = x5 + place.z;
    return to;
}

// 6FE4D0
s32 DestroyerClass_ReconCategory1() {
    return 1;
}

// 6FE4F0
s32 function_6FE4F0(UnitInstance* self, s32 extra, s32 arg1) {
    return exe::MDestroyer_ScalarDeletingDtor(advance(self, -36), extra, arg1);
}

// 6FE500
s32 function_6FE500(UnitInstance* self, s32 extra, s32 arg1) {
    return exe::MDestroyer_ScalarDeletingDtor(advance(self, -1836), extra, arg1);
}

// 6FE510
s32 function_6FE510(UnitInstance* self, s32 extra, s32 arg1) {
    return exe::MDestroyer_ScalarDeletingDtor(advance(self, -784), extra, arg1);
}

// 6FE520
s32 function_6FE520(UnitInstance* self, s32 extra, s32 arg1) {
    return exe::MDestroyer_ScalarDeletingDtor(advance(self, -16), extra, arg1);
}

// 6FEBE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6FEBE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_Dummy2D_Destruct, game::exe::fn::shared::fn_6FEBE0 + 0x8);  // Dummy2D_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6FEBF8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_6FEBE0 + 0x15);  // _free_00bf6989
at6FEBF8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6FF550
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6FF550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_Dummy2D_Destruct, game::exe::fn::shared::fn_6FF550 + 0x8);  // Dummy2D_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6FF568;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_6FF550 + 0x15);  // _free_00bf6989
at6FF568:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6FF6F0
void function_6FF6F0(u32) {

}

// 6FF700
s32 DummySubmarine_VSlot198_ForwardTo194(DummySubmarine* self, float arg0) {
    return callVirtual<s32>(self, 101, {arg0});
}

// 6FF890
s32 DummySubmarineShot_IsInWater_True() {
    return 1;
}

// 6FFA20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6FFA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_DummySubmarine_DestructBody, game::exe::fn::shared::fn_6FFA20 + 0x8);  // DummySubmarine_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6FFA38;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_6FFA20 + 0x15);  // _free_00bf6989
at6FFA38:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6FFFE0
Object_12* DummySubmarineClass_CreateEntity(DummySubmarineClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(1212);
    std::memset(new_, 0, 1212u);
    Object_12* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::DummySubmarine_Construct(new_, arg1);
    }
    construct->dummySubmarineClass_314.address = addressOf(self);
    return construct;
}

// 700050
void DummySubmarineClass_ReadLuaFields(DummySubmarineClass* self, LuaObject* luaObject) {
    exe::BombClass_ReadLuaFields(self, luaObject);
    OnGameStack<LuaObject, 24> luaObject2_;
    LuaObject& luaObject2 = *luaObject2_.get();
    luaObject2.owned = 1.0f;
    void* p = &self->field_D8;
    exe::LuaObject_CopyConstruct(&luaObject2, luaObject);
    exe::LuaTable_ReadNumberOrDefault_placed(kText_OpenAfterTime, p, &luaObject2);
    LuaObject luaObject3{};
    const s32 orCreate = exe::VehicleClass_GetOrCreate(exe::LuaObject_GetInteger(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_SubmarineClass)), 1, p);
    self->field_DC = orCreate;
    exe::LuaObject_Destruct(&luaObject3, orCreate);
    String* string = pointer<String>(self->field_DC + 56);
    auto* string2 = &self->field_A0;
    string2->assign(*string);
}

// 7001D0
bool function_7001D0() {
    return false;
}

// ---- functions whose arguments come in registers
void enter_6FE4F0(Cpu& c) { enterPrivate(c, 1, [&] { return function_6FE4F0(incoming<UnitInstance*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_6FE500(Cpu& c) { enterPrivate(c, 1, [&] { return function_6FE500(incoming<UnitInstance*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_6FE510(Cpu& c) { enterPrivate(c, 1, [&] { return function_6FE510(incoming<UnitInstance*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_6FE520(Cpu& c) { enterPrivate(c, 1, [&] { return function_6FE520(incoming<UnitInstance*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_6FDE30), "lanec_shared", "function_6FDE30", GAME_STDCALL(function_6FDE30)},
    {EXE_ROW(fn::shared::function_6FDE80), "lanec_shared", "function_6FDE80", GAME_MEMBER(function_6FDE80)},
    {EXE_ROW(fn::shared::function_6FDE90), "lanec_shared", "function_6FDE90", GAME_MEMBER(function_6FDE90)},
    {EXE_ROW(fn::shared::function_6FDEA0), "lanec_shared", "function_6FDEA0", GAME_MEMBER(function_6FDEA0)},
    {EXE_ROW(fn::shared::function_6FDF70), "lanec_shared", "function_6FDF70", GAME_MEMBER(function_6FDF70)},
    {EXE_ROW(fn::shared::function_6FDF80), "lanec_shared", "function_6FDF80", GAME_MEMBER(function_6FDF80)},
    {EXE_ROW(fn::shared::function_6FDF90), "lanec_shared", "function_6FDF90", GAME_MEMBER(function_6FDF90)},
    {EXE_ROW(fn::shared::function_6FE020), "lanec_shared", "function_6FE020", GAME_MEMBER(function_6FE020)},
    {EXE_ROW(fn::shared::function_6FE030), "lanec_shared", "function_6FE030", GAME_MEMBER(function_6FE030)},
    {EXE_ROW(fn::shared::function_6FE040), "lanec_shared", "function_6FE040", GAME_MEMBER(function_6FE040)},
    {EXE_ROW(fn::shared::MSTGun_RingMuzzleOrigin), "lanec_shared", "MSTGun_RingMuzzleOrigin", GAME_MEMBER(MSTGun_RingMuzzleOrigin)},
    {EXE_ROW(fn::shared::DestroyerClass_ReconCategory1), "lanec_shared", "DestroyerClass_ReconCategory1", GAME_STDCALL(DestroyerClass_ReconCategory1)},
    {s32(game::exe::fn::ships::fn_6FE4F0), "lanec_shared", "function_6FE4F0", enter_6FE4F0},
    {s32(game::exe::fn::ships::fn_6FE500), "lanec_shared", "function_6FE500", enter_6FE500},
    {s32(game::exe::fn::ships::fn_6FE510), "lanec_shared", "function_6FE510", enter_6FE510},
    {s32(game::exe::fn::ships::fn_6FE520), "lanec_shared", "function_6FE520", enter_6FE520},
    {s32(game::exe::fn::shared::fn_6FEBE0), "lanec_shared", "sub_6FEBE0", enter_6FEBE0},
    {s32(game::exe::fn::shared::fn_6FF550), "lanec_shared", "sub_6FF550", enter_6FF550},
    {EXE_ROW(fn::shared::function_6FF6F0), "lanec_shared", "function_6FF6F0", GAME_STDCALL(function_6FF6F0)},
    {EXE_ROW(fn::shared::DummySubmarine_VSlot198_ForwardTo194), "lanec_shared", "DummySubmarine_VSlot198_ForwardTo194", GAME_MEMBER(DummySubmarine_VSlot198_ForwardTo194)},
    {EXE_ROW(fn::shared::DummySubmarineShot_IsInWater_True), "lanec_shared", "DummySubmarineShot_IsInWater_True", GAME_STDCALL(DummySubmarineShot_IsInWater_True)},
    {s32(game::exe::fn::shared::fn_6FFA20), "lanec_shared", "sub_6FFA20", enter_6FFA20},
    {EXE_ROW(fn::shared::DummySubmarineClass_CreateEntity), "lanec_shared", "DummySubmarineClass_CreateEntity", GAME_MEMBER(DummySubmarineClass_CreateEntity)},
    {EXE_ROW(fn::shared::DummySubmarineClass_ReadLuaFields), "lanec_shared", "DummySubmarineClass_ReadLuaFields", GAME_MEMBER(DummySubmarineClass_ReadLuaFields)},
    {EXE_ROW(fn::shared::function_7001D0), "lanec_shared", "function_7001D0", GAME_STDCALL(function_7001D0)},
};
const bool installed = install(rows);
}  // namespace
}
