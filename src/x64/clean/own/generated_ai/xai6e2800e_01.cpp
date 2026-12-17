// xai6e2800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai6e2800e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai6e2800e {
namespace {
// 6E2800
u8* BombProjectile_VSlot1A4_SetBothTrue(u8* to, u8* to2) {
    *to = 1;
    *to2 = 1;
    return to;
}

// 6E3260
bool TargetState_FieldE0NotPositive(TargetState* self) {
    if (!(0.0f >= self->field_E0)) return false;
    return true;
}

// 6E3D90
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_6E3D90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x1C4);
    { leaveTo(c, entry, eax); return; }
}

// 6EA6B0
DummyTargetClass* DummyTargetClass_Construct(DummyTargetClass* self) {
    exe::BulletClass_Construct(self);
    self->field_D4 = 0;
    self->field_0 = kTable_DummyTargetClass;
    self->field_8 = 12;
    return self;
}

// 6F2BD0
// to polish: 2 places without a name
void command_building_apply_fire_target_order(CommandBuilding* self, s32 arg1) {
    const s32 value = 0;
    for (s32 i = 0; i < self->field_77C; ++i) {
        auto* child_778 = self->field_778.get();
        auto* p = as<Ref<Object_5>>(advance(child_778, i * 100 + 20));
        if (at<s32>(child_778, i * 100 + 20) != 0) callVirtual((*p).get(), 88, {arg1});
    }
    exe::EntityOrder_ApplyFireTargetOrderAlt(self, arg1);
}

// 6F7DD0
Vec3* TargetDescriptor_ResolvePosition(TargetDescriptor* self, s32 extra, Vec3* to) {
    if (self->kind == 0) {
        if (self->hasEntity == 0) {
            to->x = g_F87574;
            to->y = g_F87578;
            to->z = g_F8757C;
            return to;
        }
        to->x = self->point.field_0;
        to->y = self->field_C;
        to->z = self->field_10;
        return to;
    }
    if (self->hasEntity == 0) {
        auto* entity = self->entity.get();
        if (entity->worldValid == 0) exe::EntityPose_RefreshWorld(entity, extra);
        to->x = entity->field_FC;
        to->y = entity->field_100;
        to->z = entity->field_104;
        return to;
    }
    auto* entity2 = self->entity.get();
    if (entity2->worldValid == 0) exe::EntityPose_RefreshWorld(entity2, extra);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&self->point, &place, &entity2->world);
    to->x = place.x;
    to->y = place.y;
    to->z = place.z;
    return to;
}

// 6FF570
void Dummy2D_Activate(Dummy2D* self) {
    exe::BombProjectile_Activate(self);
    auto* object = &self->field_488;
    self->field_480 = -1.0f;
    auto* observer_14 = object->observer_14.get();
    if (observer_14) {
        exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = 0;
    }
    String string{};
    string.construct(pointer<char>(kText_dummyid));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    auto* luaSelfObject = exe::MissionEntity_LuaSelfObject(self, &luaObject);
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetNativeStringInteger(luaSelfObject, &string, self->field_484));
    string.destroy();
}

// 700260
s32 DummyTargetVehicle_Activate(DummyTargetVehicle* self) {
    exe::UnitInstance_InitializeSceneBindings(self);
    return callVirtual<s32>(self->field_4A4.get(), 9, {0, 0, 1});
}

// 7004F0
Vec3* DummyTarget_CopyVector734(DummyTargetVehicle* self, Vec3* to) {
    to->x = self->field_734;
    to->y = self->field_738;
    to->z = self->field_73C;
    return to;
}

// 700520
BSP* DummyTarget_Activate(DummyTarget* self) {
    exe::Dummy2D_Activate(self);
    exe::BombProjectile_SetVisible(self, 0);
    auto* entityAncestor = exe::EntityAncestor(self, 1);
    if (!entityAncestor) return entityAncestor;
    auto* entityAncestor2 = exe::EntityAncestor(self, 1);
    if (exe::EntityAncestor(entityAncestor2, 1)) {
        while (!callVirtual<bool>(entityAncestor2, 23, {5})) {
            entityAncestor2 = exe::EntityAncestor(entityAncestor2, 1);
            if (!exe::EntityAncestor(entityAncestor2, 1)) break;
        }
    }
    auto* bsp_54 = entityAncestor2->bsp_54.get();
    self->bsp_54.address = addressOf(bsp_54);
    return bsp_54;
}

// 700590
DummyTargetVehicle* DummyTargetVehicle_Construct(DummyTargetVehicle* self, s32 arg1) {
    exe::UnitGameObject_Construct(self, arg1, 0);
    self->hpA8 = kTable_DummyTargetVehicle;
    self->field_10 = kTable_DummyTargetVehicle_;
    self->field_24 = kTable_DummyTargetVehicle__;
    self->field_170 = kTable_DummyTargetVehicle___;
    self->field_1E4 = kTable_DummyTargetVehicle____;
    self->field_310 = kTable_DummyTargetVehicle_____;
    self->field_38C = kTable_DummyTargetVehicle______;
    self->field_C4 = 53;
    self->field_730 = 0.0f;
    return self;
}

// 700660
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_700660(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    fpu.push(part<float>(arg1, 0));
    word8 = esi;
    wordC = ecx;
    part<float>(wordC, 0) = float(fpu.pop());
    esi = ecx;
    enter(c, entry - 0xC, game::exe::fn::ship::stepShip, game::exe::fn::ai::DummyTargetVehicle_TickAdvance + 0x11);  // UnitGameObject_TickAdvance
    fpu.push(part<float>(arg1, 0));
    { const u32 bits = memory<u32>(esi + 0x420); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word4 = x0.u[0];
    if (carry || zero) goto at7006C2;
    eax = memory<u32>(esi + 0x228);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x138));
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<float>(esi + 0x420) = float(fpu[0]);
    fpu.push(1.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at7006C2;
    memory<u32>(esi + 0x420) = x1.u[0];
at7006C2:
    fpu.push(memory<float>(esi + 0x428));
    ecx = memory<u32>(esi + 0x228);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF9058));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x428) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x420));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x13C));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at700700;
    arg1 = x1.u[0];
    goto at70070C;
at700700:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    arg1 = x0.u[0];
at70070C:
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    x0 = {};
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x424));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x424) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x428));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esi + 0x428) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x42C));
    memory<float>(esi + 0x42C) = float(fpu.pop());
    if (!(x0.f[0] > memory<float>(esi - 0x268))) goto at70075D;
    wordC = 2;
    ecx = esi - 0x310;
    enter(c, entry - 0xC, game::exe::fn::entity::remove, game::exe::fn::ai::DummyTargetVehicle_TickAdvance + 0xFD);  // MissionEntity_Kill
at70075D:
    esi = word8;
    ecx = word4;
    c.esp = entry + 8; return;
}


// ---- functions whose arguments come in registers
void enter_6F7DD0(Cpu& c) { enterPrivate(c, 1, [&] { return TargetDescriptor_ResolvePosition(incoming<TargetDescriptor*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BombProjectile_VSlot1A4_SetBothTrue), "auto_ai", "BombProjectile_VSlot1A4_SetBothTrue", GAME_STDCALL(BombProjectile_VSlot1A4_SetBothTrue)},
    {EXE_ROW(fn::ai::BSP_TargetState_FieldE0NotPositive), "auto_ai", "TargetState_FieldE0NotPositive", GAME_MEMBER(TargetState_FieldE0NotPositive)},
    {s32(game::exe::fn::ai::BSP_rack_set_bot_skill_forward_006e3d90), "auto_ai", "rack_set_bot_skill_forward", enter_6E3D90},
    {EXE_ROW(fn::shotClass::makeDummyTarget), "auto_ai", "DummyTargetClass_Construct", GAME_MEMBER(DummyTargetClass_Construct)},
    {EXE_ROW(fn::ai::command_building_apply_fire_target_order), "auto_ai", "command_building_apply_fire_target_order", GAME_MEMBER(command_building_apply_fire_target_order)},
    {s32(game::exe::fn::orderTarget::position), "auto_ai", "TargetDescriptor_ResolvePosition", enter_6F7DD0},
    {EXE_ROW(fn::other::BSP_Dummy2D_Activate), "auto_ai", "Dummy2D_Activate", GAME_MEMBER(Dummy2D_Activate)},
    {EXE_ROW(fn::ai::DummyTargetVehicle_Activate), "auto_ai", "DummyTargetVehicle_Activate", GAME_MEMBER(DummyTargetVehicle_Activate)},
    {EXE_ROW(fn::ai::DummyTarget_CopyVector734), "auto_ai", "DummyTarget_CopyVector734", GAME_MEMBER(DummyTarget_CopyVector734)},
    {EXE_ROW(fn::ai::DummyTarget_Activate), "auto_ai", "DummyTarget_Activate", GAME_MEMBER(DummyTarget_Activate)},
    {EXE_ROW(fn::ai::BSP_DummyTargetVehicle_Construct), "auto_ai", "DummyTargetVehicle_Construct", GAME_MEMBER(DummyTargetVehicle_Construct)},
    {EXE_ROW(fn::ai::DummyTargetVehicle_TickAdvance), "auto_ai", "DummyTargetVehicle_TickAdvance", enter_700660},
};
extern "C" const x32::Fn k3a_006FF570 = GAME_MEMBER(Dummy2D_Activate); extern "C" void k3_006FF570(x32::Cpu& c) { k3a_006FF570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00700590 = GAME_MEMBER(DummyTargetVehicle_Construct); extern "C" void k3_00700590(x32::Cpu& c) { k3a_00700590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E3260 = GAME_MEMBER(TargetState_FieldE0NotPositive); extern "C" void k3_006E3260(x32::Cpu& c) { k3a_006E3260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006F7DD0 = &::game::xai6e2800e::enter_6F7DD0; extern "C" void k3_006F7DD0(x32::Cpu& c) { k3a_006F7DD0(c); }   // K3 direct target (batch 6: adapter of this module)
