// xships7581f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships7581f0_calls.h"
#include "../auto/plain_support.h"

namespace game::xships7581f0 {
namespace {
// 7581F0
s32 MotherShipClass_ReconCategory0() {
    return 0;
}

// 758610
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_758610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_MotherShip_Destruct, game::exe::fn::shared::fn_758610 + 0x8);  // MotherShip_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at758628;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_758610 + 0x15);  // _free_00bf6989
at758628:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 758CD0
SessionMessage* CG_scalar_deleting_dtor_758CD0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 758FE0
Object_5* MotherShip_DetachFromWorldLists(MotherShip* self) {
    exe::UnitInstance_DetachFromMidWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_88 = child_30->field_88.get();
    auto* unitList = &child_30->field_84;
    while (child_88) {
        if (child_88->motherShip_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_88);
            return eraseNode;
        }
        child_88 = child_88->field_4.get();
    }
    return child_88;
}

// 759CD0
SessionMessage* SessionMessageBase_ScalarDelete(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 759E20
SessionMessage* function_759E20(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 759EA0
SessionMessage75* SessionMessage75_ScalarDelete(SessionMessage75* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 759F20
SessionMessage76* SessionMessage76_ScalarDelete(SessionMessage76* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75A010
SessionMessage77* SessionMessage77_ScalarDelete(SessionMessage77* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75A090
SessionMessage79* SessionMessage79_ScalarDelete(SessionMessage79* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75A100
void SessionMessage80_Destroy(SessionMessage80* self) {
    self->field_0 = kTable_SessionMessageRoot;
}

// 75A1D0
SessionMessage101* SessionMessage101_ScalarDelete(SessionMessage101* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75A270
SessionMessage103* SessionMessage103_ScalarDelete(SessionMessage103* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75A500
void SessionMessageRoot_StoreVtable_75A500(SessionMessageRoot* self) {
    self->slots = kTable_SessionMessageRoot;
}

// 75A530
SessionMessage* function_75A530(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75A5B0
void SessionMessageRoot_StoreVtable_75A5B0(SessionMessageRoot* self) {
    self->slots = kTable_SessionMessageRoot;
}

// 75AA00
SessionMessage* function_75AA00(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75AA20
SessionMessage* function_75AA20(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75AA40
SessionMessage* function_75AA40(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75AA60
SessionMessage* function_75AA60(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75ACC0
SessionMessage* function_75ACC0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75ACE0
SessionMessage* function_75ACE0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75AD00
SessionMessage* function_75AD00(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75ADC0
LeaderPromotionMessage* CG_scalar_deleting_dtor_75ADC0(LeaderPromotionMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75AE80
SessionMessage* function_75AE80(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::MotherShipClass_ReconCategory0), "lanec_ships", "MotherShipClass_ReconCategory0", GAME_STDCALL(MotherShipClass_ReconCategory0)},
    {s32(game::exe::fn::shared::fn_758610), "lanec_ships", "sub_758610", enter_758610},
    {EXE_ROW(fn::ships::CG_scalar_deleting_dtor_758CD0), "lanec_ships", "CG_scalar_deleting_dtor_758CD0", GAME_MEMBER(CG_scalar_deleting_dtor_758CD0)},
    {EXE_ROW(fn::ships::MotherShip_DetachFromWorldLists), "lanec_ships", "MotherShip_DetachFromWorldLists", GAME_MEMBER(MotherShip_DetachFromWorldLists)},
    {EXE_ROW(fn::ships::SessionMessageBase_ScalarDelete), "lanec_ships", "SessionMessageBase_ScalarDelete", GAME_MEMBER(SessionMessageBase_ScalarDelete)},
    {EXE_ROW(fn::ships::function_759E20), "lanec_ships", "function_759E20", GAME_MEMBER(function_759E20)},
    {EXE_ROW(fn::ships::SessionMessage75_ScalarDelete), "lanec_ships", "SessionMessage75_ScalarDelete", GAME_MEMBER(SessionMessage75_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage76_ScalarDelete), "lanec_ships", "SessionMessage76_ScalarDelete", GAME_MEMBER(SessionMessage76_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage77_ScalarDelete), "lanec_ships", "SessionMessage77_ScalarDelete", GAME_MEMBER(SessionMessage77_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage79_ScalarDelete), "lanec_ships", "SessionMessage79_ScalarDelete", GAME_MEMBER(SessionMessage79_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage80_Destroy), "lanec_ships", "SessionMessage80_Destroy", GAME_MEMBER(SessionMessage80_Destroy)},
    {EXE_ROW(fn::ships::SessionMessage101_ScalarDelete), "lanec_ships", "SessionMessage101_ScalarDelete", GAME_MEMBER(SessionMessage101_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessage103_ScalarDelete), "lanec_ships", "SessionMessage103_ScalarDelete", GAME_MEMBER(SessionMessage103_ScalarDelete)},
    {EXE_ROW(fn::ships::SessionMessageRoot_StoreVtable_75A500), "lanec_ships", "SessionMessageRoot_StoreVtable_75A500", GAME_MEMBER(SessionMessageRoot_StoreVtable_75A500)},
    {EXE_ROW(fn::ships::function_75A530), "lanec_ships", "function_75A530", GAME_MEMBER(function_75A530)},
    {EXE_ROW(fn::network::BSP_SessionMessageRoot_StoreVtable_0075a5b0), "lanec_ships", "SessionMessageRoot_StoreVtable_75A5B0", GAME_MEMBER(SessionMessageRoot_StoreVtable_75A5B0)},
    {EXE_ROW(fn::ships::function_75AA00), "lanec_ships", "function_75AA00", GAME_MEMBER(function_75AA00)},
    {EXE_ROW(fn::ships::function_75AA20), "lanec_ships", "function_75AA20", GAME_MEMBER(function_75AA20)},
    {EXE_ROW(fn::ships::function_75AA40), "lanec_ships", "function_75AA40", GAME_MEMBER(function_75AA40)},
    {EXE_ROW(fn::ships::function_75AA60), "lanec_ships", "function_75AA60", GAME_MEMBER(function_75AA60)},
    {EXE_ROW(fn::ships::function_75ACC0), "lanec_ships", "function_75ACC0", GAME_MEMBER(function_75ACC0)},
    {EXE_ROW(fn::ships::function_75ACE0), "lanec_ships", "function_75ACE0", GAME_MEMBER(function_75ACE0)},
    {EXE_ROW(fn::ships::function_75AD00), "lanec_ships", "function_75AD00", GAME_MEMBER(function_75AD00)},
    {EXE_ROW(fn::ships::CG_scalar_deleting_dtor_75ADC0), "lanec_ships", "CG_scalar_deleting_dtor_75ADC0", GAME_MEMBER(CG_scalar_deleting_dtor_75ADC0)},
    {EXE_ROW(fn::ships::function_75AE80), "lanec_ships", "function_75AE80", GAME_MEMBER(function_75AE80)},
};
const bool installed = install(rows);
}  // namespace
}
