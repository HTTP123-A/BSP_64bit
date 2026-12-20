// xweapons81d0c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons81d0c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons81d0c0e {
namespace {
// 81D0C0
void function_81D0C0(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x1FFFFFFF)) exe::function_81CB10();
    const u32 value_4 = self->field_4;
    const u32 value = value_4 != 0u ? u32(self->field_C - s32(value_4) >> 3) : 0u;
    if (value >= addressOf(bad_alloc_std)) return;
    const u32 result = exe::function_80F110(bad_alloc_std);
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const u32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    exe::STL_UninitializedCopy8(value_42, value_8, result, self, bad_alloc_std, value_42 & 0xFFFFFF00u);
    const u32 value_43 = self->field_4;
    const s32 value2 = value_43 != 0u ? self->field_8 - s32(value_43) >> 3 : 0;
    if (value_43 != 0u) exe::free(value_43);
    self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 8;
    self->field_8 = s32(result) + value2 * 8;
    self->field_4 = result;
}

// 8362A0
void WeaponDirector_DumpProperties(WeaponDirector* self, Object_4* archive) {
    exe::WeaponDirector_VisitProperties(self, archive);
    callVirtual(archive, 3, {0, kText_torpedoAvoidance, 3, self->field_240});
    callVirtual(archive, 3, {0, kText_shipCollisionAvoidance, 3, self->field_241});
    callVirtual(archive, 3, {0, kText_landCollisionAvoidance, 3, self->field_242});
    callVirtual(archive, 3, {0, kText_cruiseIsHeading, 3, self->field_243});
    callVirtual(archive, 3, {0, kText_cruiseSteerOrHeading, 2, self->field_244});
    callVirtual(archive, 3, {0, kText_cruiseThrust, 2, self->field_248});
}

// 8364D0
ShipWeaponDirector* function_8364D0(WeaponDirectorBase* self, u32 arg1) {
    auto* shipWeaponDirector = as<ShipWeaponDirector>(advance(self, -28));
    exe::ShipWeaponDirector_Destruct(shipWeaponDirector);
    if (arg1 & 1) exe::free(shipWeaponDirector);
    return shipWeaponDirector;
}

// 84C6E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_84C6E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0x10);
    eax = memory<u32>(edi + 0x28);
    esi = ecx;
    memory<u32>(esi + 0x4D0) = eax;
    fpu.push(memory<float>(edi + 0x20));
    memory<float>(esp + 8) = float(fpu.pop());
    esp -= 0x10u;
    fpu.push(memory<float>(edi + 0x24));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0xC) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 8) = float(fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 4) = float(fpu.pop());
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::turningGun::setAngles, game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage + 0x41);  // TurningGun_SetAnglesImmediate
    if (memory<u8>(edi + 0x3A) != 0) goto at84C734;
    push(c, 1);
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::gun::selectMode, game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage + 0x52);  // Gun_SelectFireMode
    goto at84C792;
at84C734:
    ecx = memory<u32>(esi + 0x3F4);
    if (memory<u32>(ecx + 0x80) != 6) goto at84C74E;
    push(c, 1);
    push(c, 1);
    ecx = esi;
    enter(c, esp, game::exe::fn::gun::selectMode, game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage + 0x6E);  // Gun_SelectFireMode
at84C74E:
    push(c, ebx);
    push(c, 8);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage + 0x76);  // operator_new_00bf681b
    ebx = eax;
    esp += 4;
    if (ebx == 0) goto at84C791;
    { const u32 bits = memory<u32>(edi + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebx) = game::exe::vtable::FlakOrder;
    memory<u32>(ebx + 4) = x0.u[0];
    ecx = memory<u32>(esi + 0x41C);
    if (ecx == 0) goto at84C78B;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage + 0xA1);
    memory<u32>(esi + 0x41C) = 0;
at84C78B:
    memory<u32>(esi + 0x41C) = ebx;
at84C791:
    ebx = pop(c);
at84C792:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x1D8);
    esp -= 8;
    { const u8 left = memory<u8>(edi + 0x2C), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto at84C7B6;
    fpu.push(memory<float>(edi + 0x34));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x30));
    memory<float>(esp) = float(fpu.pop());
    push(c, 1);
    goto at84C7C1;
at84C7B6:
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu[0]);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
at84C7C1:
    enter(c, esp, eax, game::exe::fn::weapons::RapidTurningGun_ApplyAimAndFireMessage + 0xE3);
    setWord(edx, memory<u16>(edi + 0x38));
    ecx = memory<u32>(esi + 0x3B4);
    edi = pop(c);
    memory<u16>(ecx + 4) = u16(u16(edx));
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}


// 855CC0
TorpedoCreateMessage* TorpedoCreateMessage_Construct(TorpedoCreateMessage* self, s32 arg1, TorpedoProjectile* torpedoProjectile) {
    exe::SessionMessage_BOMB_CREATE_Construct(self, 184, arg1, torpedoProjectile);
    self->heading120 = kTable_SessionMessage;
    self->field_120 = torpedoProjectile->field_46C;
    self->field_124 = torpedoProjectile->field_47C;
    auto* child_4F8 = torpedoProjectile->field_4F8.get();
    if (!child_4F8) {
        self->field_128 = 0;
        return self;
    }
    self->field_128 = child_4F8->field_174;
    return self;
}

// 855F50
void TorpedoProjectile_SendCreateMessage(TorpedoProjectile* self, s32 arg1) {
    TorpedoCreateMessage torpedoCreateMessage{};
    exe::Entity_SendMessageToPeer(self, arg1, exe::TorpedoCreateMessage_Construct(&torpedoCreateMessage, self->field_314->field_C, self));
    torpedoCreateMessage.heading120 = kTable_SessionMessage_;
    exe::NetEntityCreateMessage_Destruct(&torpedoCreateMessage);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_81D0C0), "auto_weapons", "function_81D0C0", GAME_MEMBER(function_81D0C0)},
    {EXE_ROW(fn::weapons::BSP_WeaponDirector_DumpProperties), "auto_weapons", "WeaponDirector_DumpProperties", GAME_MEMBER(WeaponDirector_DumpProperties)},
    {EXE_ROW(fn::weapons::function_8364D0), "auto_weapons", "function_8364D0", GAME_MEMBER(function_8364D0)},
    {EXE_ROW(fn::weapons::RapidTurningGun_ApplyAimAndFireMessage), "auto_weapons", "RapidTurningGun_ApplyAimAndFireMessage", enter_84C6E0},
    {EXE_ROW(fn::weapons::BSP_TorpedoCreateMessage_Construct), "auto_weapons", "TorpedoCreateMessage_Construct", GAME_MEMBER(TorpedoCreateMessage_Construct)},
    {EXE_ROW(fn::weapons::TorpedoProjectile_SendCreateMessage), "auto_weapons", "TorpedoProjectile_SendCreateMessage", GAME_MEMBER(TorpedoProjectile_SendCreateMessage)},
};
extern "C" const x32::Fn k3a_008362A0 = GAME_MEMBER(WeaponDirector_DumpProperties); extern "C" void k3_008362A0(x32::Cpu& c) { k3a_008362A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00855CC0 = GAME_MEMBER(TorpedoCreateMessage_Construct); extern "C" void k3_00855CC0(x32::Cpu& c) { k3a_00855CC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
