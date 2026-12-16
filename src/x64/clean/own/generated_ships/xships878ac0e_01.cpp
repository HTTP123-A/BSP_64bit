// xships878ac0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships878ac0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships878ac0e {
namespace {
// 878AC0
void DamageableSection_DestroyRange(Object_1* first, Object_1* end) {
    for (; first != end; first += 12) callVirtual(first, 0, {0});
}

// 878B40
// to polish: 5 places without a name
DamageableSection* DamageableSection_CopyConstruct(DamageableSection* self, DamageableSection* src) {
    part<s32>(self->vptr, 0) = kTable_DamageableSection;
    part<s32>(self->vptr, 4) = part<s32>(src->vptr, 4);
    part<s32>(self->vptr, 8) = part<s32>(src->vptr, 8);
    part<float>(self->vptr, 12) = part<float>(src->vptr, 12);
    part<float>(self->vptr, 16) = part<float>(src->vptr, 16);
    part<float>(self->vptr, 20) = part<float>(src->vptr, 20);
    part<float>(self->vptr, 24) = part<float>(src->vptr, 24);
    part<float>(self->vptr, 28) = part<float>(src->vptr, 28);
    part<float>(self->vptr, 32) = part<float>(src->vptr, 32);
    part<s32>(self->vptr, 36) = 0;
    Object_3* object = pointer<Object_3>(part<s32>(src->vptr, 36));
    if (object) {
        part<s32>(self->vptr, 36) = addressOf(object);
        hold(object);
    }
    part<float>(self->vptr, 40) = part<float>(src->vptr, 40);
    part<float>(self->vptr, 44) = part<float>(src->vptr, 44);
    return self;
}

// 879390
void DamageableSection_AssignFill(DamageableSection* damageableSection, DamageableSection* damageableSection2, s32 arg3) {
    for (; damageableSection != damageableSection2; damageableSection = advance(damageableSection, 48)) {
        exe::DamageableSection_Assign(damageableSection, arg3);
    }
}

// 8794F0
DamageableSection* DamageableSection_UninitializedCopy(DamageableSection* self, DamageableSection* damageableSection, DamageableSection* damageableSection2, u32, u32, u32) {
    for (;;) {
        if (self == damageableSection) return damageableSection2;
        if (damageableSection2) exe::DamageableSection_CopyConstruct(damageableSection2, self);
        damageableSection2 = advance(damageableSection2, 48);
        self = advance(self, 48);
    }
}

// 8798F0
void DamageableSection_UninitializedFill(DamageableSection* self, s32 extra, DamageableSection* damageableSection, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) exe::DamageableSection_CopyConstruct(self, damageableSection);
        --extra;
        self = advance(self, 48);
    }
}

// 87AD20
void* DamageableSection_UninitializedFillWrapper(DamageableSection* self, DamageableSection* damageableSection, s32 arg2, DamageableSection* damageableSection2) {
    exe::DamageableSection_UninitializedFill(damageableSection, arg2, damageableSection2, self, damageableSection2, addressOf(self) & 0xFFFFFF00u);
    return as<void>(advance(damageableSection, arg2 * 48));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::DamageableSection_DestroyRange), "auto_ships", "DamageableSection_DestroyRange", GAME_STDCALL(DamageableSection_DestroyRange)},
    {EXE_ROW(fn::other::BSP_DamageableSection_CopyConstruct), "auto_ships", "DamageableSection_CopyConstruct", GAME_MEMBER(DamageableSection_CopyConstruct)},
    {EXE_ROW(fn::ships::DamageableSection_AssignFill), "auto_ships", "DamageableSection_AssignFill", GAME_CDECL(DamageableSection_AssignFill)},
    {EXE_ROW(fn::ships::DamageableSection_UninitializedCopy), "auto_ships", "DamageableSection_UninitializedCopy", GAME_REGISTERS(DamageableSection_UninitializedCopy)},
    {EXE_ROW(fn::app::BSP_DamageableSection_UninitializedFill), "auto_ships", "DamageableSection_UninitializedFill", GAME_REGISTERS(DamageableSection_UninitializedFill)},
    {EXE_ROW(fn::ships::DamageableSection_UninitializedFillWrapper), "auto_ships", "DamageableSection_UninitializedFillWrapper", GAME_MEMBER(DamageableSection_UninitializedFillWrapper)},
};
extern "C" const x32::Fn k3a_00878B40 = GAME_MEMBER(DamageableSection_CopyConstruct); extern "C" void k3_00878B40(x32::Cpu& c) { k3a_00878B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008798F0 = GAME_REGISTERS(DamageableSection_UninitializedFill); extern "C" void k3_008798F0(x32::Cpu& c) { k3a_008798F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
