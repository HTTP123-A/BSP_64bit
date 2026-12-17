// xships6bd7a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6bd7a0e_calls.h"
#include "../auto/plain_support.h"

namespace game::xships6bd7a0e {
namespace {
// 6BD7A0
// to polish: 2 places without a name
bool LandingSlotMessage_IsValid(LandingSlotMessage* self) {
    const s32 value_34 = self->field_34;
    if (u16(value_34) == 0) return true;
    const s32 value = u16(value_34);
    if (value >= g_F89A10) {
        const bool yes = at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12) != 0;
        return yes;
    }
    const bool yes2 = at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12) != 0;
    return yes2;
}

// 6CE260
void MotherShipStepForwarder(MotherShipSite* self, float x1) {
    exe::MotherShip_StepElevatorFrame(self->motherShip_4, x1);
}

// 6CFAF0
// to polish: 20 places without a name
MotherShipSite* MotherShipSite_Construct(MotherShipSite* self, Object_9* mothership) {
    PointEffect pointEffect{};
    pointEffect.field_4.address = addressOf(self);
    exe::AirOpsSite_Construct(self);
    auto* elevatorPlatform = &self->field_44;
    self->field_0 = kTable_MotherShipSite;
    exe::ElevatorPlatform_Construct(elevatorPlatform);
    self->field_A0.field_4 = 0;
    self->field_A0.field_8 = 0;
    self->field_A0.field_C = 0;
    self->field_A0.observer_14.address = 0;
    self->field_A0.field_10 = 1;
    self->field_A0.field_0 = kTable_MotherShipSite_;
    self->field_B8.address = addressOf(mothership);
    self->pointEffect_BC.address = 0;
    auto* child_B8 = self->field_B8.get();
    const s32 value_4A4 = mothership->field_4A4;
    struct { String part; u8 rest[64]; } string_{};
    String& string = string_.part;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 0.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 8) = 1.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    at<float>(&string, 20) = 0.0f;
    at<float>(&string, 24) = 0.0f;
    at<float>(&string, 28) = 1.0f;
    at<float>(&string, 32) = 0.0f;
    at<float>(&string, 36) = 0.0f;
    at<float>(&string, 40) = 0.0f;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 1.0f;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 68) = 1.0f;
    auto* child_538 = child_B8->field_538.get();
    const float x_808 = child_538->field_808;
    Object_10 local{};
    local.field_C = 0;
    at<float>(&string, 56) = x_808;
    const float x_80C = child_538->field_80C;
    local.field_8 = 1;
    at<float>(&string, 60) = x_80C;
    const float x_810 = child_538->field_810;
    auto* child_5382 = mothership->field_538.get();
    local.field_4.address = addressOf(advance(&string, 8));
    local.table = addressOf(mothership);
    at<float>(&string, 64) = x_810;
    pointEffect.table = addressOf(&local);
    local.table = 0u;
    auto* child_104 = child_5382->field_104.get();
    if (child_104) {
        local.table = addressOf(child_104);
        hold(child_104);
    }
    auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local.table, local.field_4, local.field_8, local.field_C, 0);
    auto* withParentMatrix2 = (*withParentMatrix).get();
    auto* pointEffect_BC = self->pointEffect_BC.get();
    if (pointEffect_BC != withParentMatrix2) {
        self->pointEffect_BC.address = addressOf(withParentMatrix2);
        hold(withParentMatrix2);
        if (pointEffect_BC && call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_BC->field_4}) == 0) {
            callVirtual(pointEffect_BC, 0);
        }
    }
    Object_10* table = pointer<Object_10>(pointEffect.table);
    if (table && call<s32>(imported(kImport_InterlockedDecrement), 0, {&table->field_4}) == 0) callVirtual(table, 0);
    string.construct(pointer<char>(kText_Sound));
    auto* pointEffect_BC2 = self->pointEffect_BC.get();
    Ref<PointEffect> local2{};
    local2.address = addressOf(pointEffect_BC2);
    exe::PointEffect_FindOrCreateNamedChild(pointEffect_BC2, &local2, &string);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    auto* singleton2 = exe::GameSettings_GetSingleton(0);
    auto* child_5383 = self->field_B8->field_538.get();
    local.field_C = bitsOf(singleton->field_4DC);
    local.field_8 = bitsOf(singleton2->field_4D8);
    exe::ElevatorPlatform_Setup(elevatorPlatform, &child_5383->field_808, local.field_8, local.field_C, local2);
    string.destroy();
    auto* allocate2 = as<Object_15>(allocate(8u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_MotherShipSite__;
        allocate2->field_4.address = addressOf(mothership);
    }
    exe::OwnedPtrWithDefault_Assign(elevatorPlatform, allocate2);
    self->field_9C = 0.0f;
    return self;
}

// 6D07B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_6D07B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0xC);
    push(c, edi);
    esi = ecx;
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSite_ReadState, game::exe::fn::ships::MotherShipSite_ReadState + 0xE);  // AirOpsSite_ReadState
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(esp + 0x14) = esp;
    ecx = esi + 0x9C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::loadDelay;  // "loadDelay"
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    ecx = edi;
    memory<u32>(esp + 0x1C) = esp;
    enter(c, esp, eax, game::exe::fn::ships::MotherShipSite_ReadState + 0x45);
    esp -= 8;
    eax = esp;
    edx = esi + 0xA0;
    ecx = edi;
    memory<u32>(esp + 0x14) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::justLiftedUpID;  // "justLiftedUpID"
    enter(c, esp, game::exe::fn::other::BSP_SaveReader_ReadObserverRef, game::exe::fn::ships::MotherShipSite_ReadState + 0x68);  // SaveReader_ReadObserverRef
    esp -= 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, ecx);
    ecx = edi;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::elevator;  // "elevator"
    enter(c, esp, game::exe::fn::files::BSP_ArchiveReaderRef_Open, game::exe::fn::ships::MotherShipSite_ReadState + 0x8F);  // ArchiveReaderRef_Open
    ecx = esi + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_ElevatorPlatform_ReadState, game::exe::fn::ships::MotherShipSite_ReadState + 0x97);  // ElevatorPlatform_ReadState
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 8; return;
}


// 6D0850
void MotherShipSite_WriteState(MotherShipSite* self, SaveWriter* saveWriter) {
    exe::AirOpsSite_WriteState(self, saveWriter);
    FollowObserverMember followObserverMember{};
    followObserverMember.field_14 = bitsOf(self->field_9C);
    callVirtual(saveWriter, 3, {0, kText_loadDelay, 2, followObserverMember.field_14});
    exe::FollowObserverMember_CopyConstruct(&followObserverMember, &self->field_A0);
    exe::SaveWriter_WriteObserverRef(saveWriter, 0, kText_justLiftedUpID, kTable_MotherShipSite_, followObserverMember.field_4, followObserverMember.field_8, followObserverMember.field_C, followObserverMember.field_10, followObserverMember.field_14);
    exe::ArchiveWriterRef_Open(saveWriter, &followObserverMember.field_C, 0, kText_elevator);
    exe::ElevatorPlatform_WriteState(&self->field_44, followObserverMember.field_C, followObserverMember.field_10, followObserverMember.field_14);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LandingSlotMessage_IsValid), "auto_ships", "LandingSlotMessage_IsValid", GAME_MEMBER(LandingSlotMessage_IsValid)},
    {EXE_ROW(fn::ships::MotherShipStepForwarder), "auto_ships", "MotherShipStepForwarder", GAME_MEMBER(MotherShipStepForwarder)},
    {EXE_ROW(fn::deck::construct), "auto_ships", "MotherShipSite_Construct", GAME_MEMBER(MotherShipSite_Construct)},
    {EXE_ROW(fn::ships::MotherShipSite_ReadState), "auto_ships", "MotherShipSite_ReadState", enter_6D07B0},
    {EXE_ROW(fn::ships::MotherShipSite_WriteState), "auto_ships", "MotherShipSite_WriteState", GAME_MEMBER(MotherShipSite_WriteState)},
};
const bool installed = install(rows);
}  // namespace
}
