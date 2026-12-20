// xweapons72adc0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xweapons72adc0_calls.h"

namespace game::xweapons72adc0 {
namespace {
// 72ADC0
// to polish: 4 places without a name
void Gun_DebugDumpFields(Gun* self, Object_2* object) {
    exe::DeviceEntity_SaveArchive(self, object);
    callVirtual(object, 1, {0, kText_gun});
    callVirtual(object, 1, {0, kText_fireModeAmmo});
    const s32 value = 0;
    for (s32 i = 0; i < self->field_3AC; ++i) callVirtual(object, 3, {1, i, 1, at<u16>(self->field_3A8, i * 20 + 4)});
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_fireMode, 1, self->field_3FC});
    callVirtual(object, 3, {0, kText_destroyed, 3, self->destroyed});
    callVirtual(object, 1, {0, kText_barrelRecoilVec});
    u32 value2 = 0u;
    s32 value3 = 0;
    for (;;) {
        auto* barrelsBegin = self->barrelsBegin.get();
        if (!barrelsBegin) break;
        const u32 value4 = (self->barrelsEnd - s32(addressOf(barrelsBegin))) / 20;
        if (value2 >= value4) break;
        callVirtual(object, 1, {1, value2});
        checked::checkIndex<20>(advance(self, 0x3D0), value2);
        callVirtual(object, 3, {0, kText_dist, 2, at<s32>(self->barrelsBegin, value3 + 4)});
        checked::checkIndex<20>(advance(self, 0x3D0), value2);
        callVirtual(object, 3, {0, kText_speed, 2, at<s32>(self->barrelsBegin, value3 + 8)});
        checked::checkIndex<20>(advance(self, 0x3D0), value2);
        callVirtual(object, 3, {0, kText_DT, 2, at<s32>(self->barrelsBegin, value3 + 12)});
        callVirtual(object, 2);
        ++value2;
        value3 += 20;
    }
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_throwA, 2, self->throwA});
    callVirtual(object, 3, {0, kText_throwB, 2, self->throwB});
    callVirtual(object, 1, {0, kText_loadTime});
    for (s32 j = 0; j < self->barrelCount; ++j) callVirtual(object, 3, {1, j, 2, self->reloadTimers.get()[j]});
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_barrelDelayTime, 2, self->field_450});
    auto* shotOrder = self->shotOrder.get();
    if (shotOrder) {
        callVirtual(object, 1, {0, kText_genParam});
        callVirtual(shotOrder, 2, {object});
        callVirtual(object, 2);
    }
    callVirtual(object, 3, {0, kText_delayGroupSize, 1, self->groupSize});
    callVirtual(object, 3, {0, kText_delayGroupIndex, 1, self->groupPlace});
    callVirtual(object, 3, {0, kText_delayGroupCnt, 1, self->field_444});
    callVirtual(object, 3, {0, kText_contFiring, 3, self->triggerHeld});
    callVirtual(object, 3, {0, kText_nextFireBarrel, 1, self->torpedoRange});
    callVirtual(object, 3, {0, kText_barrelNum, 1, self->barrelCount});
    callVirtual(object, 2);
}

// 72BC90
bool GunBot_DefaultSlot1C_False(u32) {
    return false;
}

// 72BCA0
float GunBot_DefaultSlot20_One() {
    return 1.0f;
}

// 72BCB0
float GunBot_DefaultSlot24_One() {
    return 1.0f;
}

// 72BCC0
void GunBot_DefaultSlot28_Noop(u32, u32) {

}

// 72BCD0
s32 GunBot_DefaultSlot2C_Zero() {
    return 0;
}

// 72BD00
void GunBot_DefaultSlot3C_Noop(u32) {

}

// 72BED0
TickSubnodeOwner* function_72BED0(GunBot* self, u32 arg1) {
    auto* tickSubnodeOwner = as<TickSubnodeOwner>(advance(self, -28));
    exe::TickSubnodeOwner_DestructBase(tickSubnodeOwner);
    if (arg1 & 1) exe::free(tickSubnodeOwner);
    return tickSubnodeOwner;
}

// 72DBF0
Gun* function_72DBF0(Gun* self, u32 arg1) {
    auto* gun = advance(self, -36);
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 72DC00
Gun* function_72DC00(Gun* self, u32 arg1) {
    auto* gun = advance(self, -784);
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 72DC10
Gun* function_72DC10(Gun* self, u32 arg1) {
    auto* gun = advance(self, -16);
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730C30
Gun* function_730C30(RapidFixedSlaveGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730C40
Gun* function_730C40(RapidFixedSlaveGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730C50
Gun* function_730C50(RapidFixedSlaveGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730C90
GunShotCommand* function_730C90(GunShotCommand* self, u32 arg1) {
    self->horz058 = kTable_ShotCommandBase;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 730F20
Gun* function_730F20(RapidTurningGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730F30
Gun* function_730F30(RapidTurningGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730F40
Gun* function_730F40(RapidTurningGun* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free_BF6989(gun);
    return gun;
}

// 730FB0
s32 GunAimError_Write(GunShotCommand* self, Object_11* object) {
    callVirtual(object, 3, {0, kText_type, 0, kText_flak});
    return callVirtual<s32>(object, 3, {0, kText_distErr, 2, self->vert05c});
}

// 7325A0
void GunClass_LoadFireNodeMuzzleOffsets(GunDescriptor* self) {
    exe::DamageableClass_BindModelPoints(self);
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_fire, 4);
    Ref<Object_15> local[2]{};
    (*local).address = addressOf(exe::GameResource_LookupNamedPointGroup(self->gameResource_50, &characterString, 0));
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    CharacterString characterString2{};
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString2, kText_fire, 4);
    auto* namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->gameResource_50, &characterString2, 1);
    if (characterString2.field_18 >= 16u) exe::free(at<s32>(&characterString2, 4));
    auto* local2 = (*local).get();
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    if (local2) {
        const u32 value_8 = local2->field_44.field_8;
        auto* msvc = &self->field_98;
        auto* object = &local2->field_44;
        checked::checkIteratorRange(object->field_4.address, value_8);
        auto* child_4 = object->field_4.get();
        const u32 value_82 = object->field_8;
        (*local).address = addressOf(child_4);
        checked::checkIteratorRange(addressOf(child_4), value_82);
        exe::GunClass_CopyMuzzleOffsets(local, object, child_4, object, value_8, 0, msvc);
        return;
    }
    s32 value = 1;
    CharacterString characterString3{};
    while (namedPointGroup) {
        auto* child_42 = namedPointGroup->field_44.field_4.get();
        const u32 value_83 = namedPointGroup->field_44.field_8;
        (*local).address = addressOf(child_42);
        checked::checkIteratorRange(addressOf(child_42), value_83);
        checked::checkIterator(addressOf(child_42) < namedPointGroup->field_44.field_8);
        exe::MSVC_Vector12_PushBack(&self->field_98, child_42);
        ++value;
        characterString3.field_18 = 15u;
        characterString3.field_14 = 0;
        characterString3.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString3, kText_fire, 4);
        namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->gameResource_50, &characterString3, value);
        if (characterString3.field_18 >= 16u) exe::free(at<s32>(&characterString3, 4));
        characterString3.field_18 = 15u;
        characterString3.field_14 = 0;
        characterString3.field_4 = 0;
    }
}

// 734460
s32 MissionNarrative_Read(MissionNarrative* self, Object_19* object) {
    Ref<Object_19> local2{};
    local2.address = addressOf(object);
    auto* local22 = local2.get();
    if (callVirtual<bool>(local22, 5, {0, kText_title})) {
        Object_19 local{};
        at<s32>(&local, 0) = 0;
        part<s32>(local.items_1, 3) = kText_title;
        local2.address = addressOf(&local);
        callVirtual(local22, 1, {at<s32>(&local, 0), part<s32>(local.items_1, 3)});
        self->field_14 = 1;
        callVirtual(local22, 4, {0, kText_state, 1, &local2});
        self->field_18.address = local2.address;
        callVirtual(local22, 4, {0, kText_fadeIn, 2, &self->field_1C});
        callVirtual(local22, 4, {0, kText_delay, 2, &self->field_20});
        callVirtual(local22, 4, {0, kText_fadeOut, 2, &self->field_24});
        callVirtual(local22, 4, {0, kText_level, 2, &self->field_28});
        callVirtual(local22, 4, {0, kText_callback, 0, &self->field_2C});
        callVirtual(local22, 2);
    }
    if (callVirtual<bool>(local22, 5, {0, kText_status})) {
        callVirtual(local22, 1, {0, kText_status});
        self->field_3C = 1;
        callVirtual(local22, 4, {0, kText_level, 2, &self->field_40});
        callVirtual(local22, 4, {0, kText_time, 2, &self->field_44});
        callVirtual(local22, 4, {0, kText_initTime, 2, &self->field_48});
        callVirtual(local22, 4, {0, kText_callback, 0, &self->field_4C});
        callVirtual(local22, 2);
    }
    callVirtual(local22, 1, {0, kText_titleList});
    local2.address = 0;
    NarrativeEntry narrativeEntry{};
    for (;;) {
        if (!callVirtual<bool>(local22, 5, {1, local2})) return callVirtual<s32>(local22, 2);
        narrativeEntry.field_0 = kTable_NarrativeList;
        narrativeEntry.field_4 = 0;
        narrativeEntry.field_8 = 0;
        narrativeEntry.field_C = 0;
        narrativeEntry.field_10 = 0;
        narrativeEntry.field_14 = 0;
        auto* object2 = &self->field_4;
        auto* child_4 = object2->field_4.get();
        auto* buyNode = exe::NarrativeList_BuyNode(child_4, child_4->field_4, &narrativeEntry);
        exe::STL_NarrativeList_Incsize(object2, 1);
        child_4->field_4.address = addressOf(buyNode);
        (*buyNode->field_4.get()).address = addressOf(buyNode);
        exe::NarrativeEntry_Destruct(&narrativeEntry);
        auto* child_42 = object2->field_4.get();
        auto* child_43 = child_42->field_4.get();
        checked::checkIterator(addressOf(child_43) != addressOf(child_42));
        checked::checkIterator(addressOf(child_43) != object2->field_4.address);
        auto* local23 = local2.get();
        callVirtual(local22, 1, {1, local23});
        callVirtual(local22, 4, {0, kText_text, 0, &child_43->field_C});
        callVirtual(local22, 4, {0, kText_callback, 0, &child_43->field_14});
        callVirtual(local22, 2);
        local2.address = addressOf(as<Object_20>(local23->items_1));
    }
}

// 735B30
void Application_IgnoreVfsCallback() {

}

// 737850
void FrameHook_Slot04NoOp() {

}

// 737860
void frame_hook_slot08_noop(u32) {

}

// 737880
void function_737880() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_Gun_DebugDumpFields), "lanec_weapons", "Gun_DebugDumpFields", GAME_MEMBER(Gun_DebugDumpFields)},
    {EXE_ROW(fn::weapons::GunBot_DefaultSlot1C_False), "lanec_weapons", "GunBot_DefaultSlot1C_False", GAME_STDCALL(GunBot_DefaultSlot1C_False)},
    {EXE_ROW(fn::weapons::GunBot_DefaultSlot20_One), "lanec_weapons", "GunBot_DefaultSlot20_One", GAME_STDCALL(GunBot_DefaultSlot20_One)},
    {EXE_ROW(fn::weapons::GunBot_DefaultSlot24_One), "lanec_weapons", "GunBot_DefaultSlot24_One", GAME_STDCALL(GunBot_DefaultSlot24_One)},
    {EXE_ROW(fn::weapons::GunBot_DefaultSlot28_Noop), "lanec_weapons", "GunBot_DefaultSlot28_Noop", GAME_STDCALL(GunBot_DefaultSlot28_Noop)},
    {EXE_ROW(fn::weapons::GunBot_DefaultSlot2C_Zero), "lanec_weapons", "GunBot_DefaultSlot2C_Zero", GAME_STDCALL(GunBot_DefaultSlot2C_Zero)},
    {EXE_ROW(fn::weapons::GunBot_DefaultSlot3C_Noop), "lanec_weapons", "GunBot_DefaultSlot3C_Noop", GAME_STDCALL(GunBot_DefaultSlot3C_Noop)},
    {EXE_ROW(fn::weapons::function_72BED0), "lanec_weapons", "function_72BED0", GAME_MEMBER(function_72BED0)},
    {EXE_ROW(fn::weapons::function_72DBF0), "lanec_weapons", "function_72DBF0", GAME_MEMBER(function_72DBF0)},
    {EXE_ROW(fn::weapons::function_72DC00), "lanec_weapons", "function_72DC00", GAME_MEMBER(function_72DC00)},
    {EXE_ROW(fn::weapons::function_72DC10), "lanec_weapons", "function_72DC10", GAME_MEMBER(function_72DC10)},
    {EXE_ROW(fn::weapons::function_730C30), "lanec_weapons", "function_730C30", GAME_MEMBER(function_730C30)},
    {EXE_ROW(fn::weapons::function_730C40), "lanec_weapons", "function_730C40", GAME_MEMBER(function_730C40)},
    {EXE_ROW(fn::weapons::function_730C50), "lanec_weapons", "function_730C50", GAME_MEMBER(function_730C50)},
    {EXE_ROW(fn::weapons::function_730C90), "lanec_weapons", "function_730C90", GAME_MEMBER(function_730C90)},
    {EXE_ROW(fn::weapons::function_730F20), "lanec_weapons", "function_730F20", GAME_MEMBER(function_730F20)},
    {EXE_ROW(fn::weapons::function_730F30), "lanec_weapons", "function_730F30", GAME_MEMBER(function_730F30)},
    {EXE_ROW(fn::weapons::function_730F40), "lanec_weapons", "function_730F40", GAME_MEMBER(function_730F40)},
    {EXE_ROW(fn::weapons::GunAimError_Write), "lanec_weapons", "GunAimError_Write", GAME_MEMBER(GunAimError_Write)},
    {EXE_ROW(fn::weapons::GunClass_LoadFireNodeMuzzleOffsets), "lanec_weapons", "GunClass_LoadFireNodeMuzzleOffsets", GAME_MEMBER(GunClass_LoadFireNodeMuzzleOffsets)},
    {EXE_ROW(fn::weapons::MissionNarrative_Read), "lanec_weapons", "MissionNarrative_Read", GAME_MEMBER(MissionNarrative_Read)},
    {EXE_ROW(fn::files::BSP_Application_IgnoreVfsCallback), "lanec_weapons", "Application_IgnoreVfsCallback", GAME_STDCALL(Application_IgnoreVfsCallback)},
    {EXE_ROW(fn::weapons::FrameHook_Slot04NoOp), "lanec_weapons", "FrameHook_Slot04NoOp", GAME_STDCALL(FrameHook_Slot04NoOp)},
    {EXE_ROW(fn::weapons::frame_hook_slot08_noop), "lanec_weapons", "frame_hook_slot08_noop", GAME_STDCALL(frame_hook_slot08_noop)},
    {EXE_ROW(fn::weapons::function_737880), "lanec_weapons", "function_737880", GAME_STDCALL(function_737880)},
};
const bool installed = install(rows);
}  // namespace
}
