// by hand: fix_scene, 15.12.2026; the judge: proven
#include "record_assign_provisional_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::mission_record_assign_provisional {
namespace {
// 5C7B80
// to polish: 78 places without a name
MissionRecord* MissionRecord_Assign_Provisional(MissionRecord* self, String* string) {
    as<String>(self)->assign(*string);
    auto* string2 = advance(string, 8);
    auto* string3 = &self->ranking;
    string3->assign(*string2);
    auto* string4 = advance(string, 16);
    auto* string5 = &self->difficulty;
    string5->assign(*string4);
    auto* string6 = advance(string, 24);
    auto* string7 = &self->field_18;
    string7->assign(*string6);
    auto* string8 = advance(string, 32);
    auto* string9 = &self->scene;
    string9->assign(*string8);
    auto* string10 = advance(string, 40);
    auto* string11 = &self->field_28;
    string11->assign(*string10);
    auto* string12 = advance(string, 48);
    auto* string13 = &self->mission;
    string13->assign(*string12);
    auto* string14 = advance(string, 56);
    auto* string15 = &self->ship;
    string15->assign(*string14);
    auto* string16 = advance(string, 64);
    auto* string17 = &self->command;
    string17->assign(*string16);
    auto* string18 = advance(string, 72);
    auto* string19 = &self->total;
    string19->assign(*string18);
    auto* string20 = advance(string, 80);
    auto* string21 = &self->field_50;
    string21->assign(*string20);
    auto* string22 = advance(string, 88);
    auto* string23 = &self->actionPoints;
    string23->assign(*string22);
    self->briefingWord0 = at<s32>(string, 96);
    self->planePoints = at<s32>(string, 100);
    self->briefingWord2 = at<s32>(string, 104);
    self->field_6C = at<float>(string, 108);
    self->shipPoints = at<float>(string, 112);
    self->field_74 = at<float>(string, 116);
    exe::StringVector_Assign(&self->unlockRequirements, advance(string, 120));
    exe::function_4F60E0(&self->actionMedals, advance(string, 136));
    auto* string24 = advance(string, 152);
    auto* string25 = &self->field_98;
    string25->assign(*string24);
    Object_6* object = pointer<Object_6>(at<s32>(string, 160));
    auto* child_A0 = self->field_A0.get();
    if (child_A0 != object) {
        self->field_A0.address = addressOf(object);
        hold(object);
        if (child_A0 && call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&child_A0->field_4}) == 0) callVirtual(child_A0, 0);
    }
    self->field_A4 = at<s32>(string, 164);
    self->field_A8 = at<s32>(string, 168);
    self->field_AC = at<s32>(string, 172);
    self->field_B0 = at<s32>(string, 176);
    self->field_B4 = at<s32>(string, 180);
    auto* missionRecordHeader = &self->sides;
    const s32 value = s32(addressOf(string) - addressOf(self));
    s32 value2 = 2;
    for (;;) {
        exe::MissionRecordHeader_Assign(missionRecordHeader, &missionRecordHeader->items_0[value]);
        missionRecordHeader = advance(missionRecordHeader, 340);
        const s32 value3 = value2 - 1;
        if (value2 == 1) break;
        value2 = value3;
    }
    self->field_360 = at<u8>(string, 864);
    self->field_364 = at<float>(string, 868);
    self->field_368 = at<float>(string, 872);
    self->field_36C = at<float>(string, 876);
    self->field_370 = at<float>(string, 880);
    self->field_374 = at<float>(string, 884);
    self->field_378 = at<float>(string, 888);
    self->field_37C = at<float>(string, 892);
    self->field_380 = at<float>(string, 896);
    self->field_384 = at<float>(string, 900);
    self->field_388 = at<float>(string, 904);
    self->field_38C = at<float>(string, 908);
    self->field_390 = at<float>(string, 912);
    self->field_394 = at<float>(string, 916);
    self->field_398 = at<float>(string, 920);
    self->field_39C = at<float>(string, 924);
    self->field_3A0 = at<float>(string, 928);
    self->field_3A4 = at<float>(string, 932);
    self->field_3A8 = at<float>(string, 936);
    self->field_3AC = at<float>(string, 940);
    self->field_3B0 = at<float>(string, 944);
    self->field_3B4 = at<float>(string, 948);
    self->field_3B8 = at<float>(string, 952);
    self->field_3BC = at<float>(string, 956);
    self->field_3C0 = at<float>(string, 960);
    self->field_3C4 = at<float>(string, 964);
    self->field_3C8 = at<float>(string, 968);
    self->field_3CC = at<float>(string, 972);
    self->field_3D0 = at<float>(string, 976);
    self->field_3D4 = at<float>(string, 980);
    self->field_3D8 = at<float>(string, 984);
    self->field_3DC = at<float>(string, 988);
    self->field_3E0 = at<float>(string, 992);
    self->field_3E4 = at<float>(string, 996);
    self->field_3E8 = at<float>(string, 1000);
    self->field_3EC = at<float>(string, 1004);
    self->field_3F0 = at<float>(string, 1008);
    self->field_3F4 = at<float>(string, 1012);
    self->field_3F8 = at<float>(string, 1016);
    self->field_3FC = at<float>(string, 1020);
    self->field_400 = at<float>(string, 1024);
    auto* object2 = as<Object_5>(advance(string, 1064));
    self->field_404 = at<float>(string, 1028);
    self->field_408 = at<float>(string, 1032);
    self->field_40C = at<float>(string, 1036);
    self->field_410 = at<float>(string, 1040);
    self->field_414 = at<float>(string, 1044);
    self->field_418 = at<float>(string, 1048);
    self->field_41C = at<float>(string, 1052);
    self->field_420 = at<float>(string, 1056);
    auto* object3 = &self->field_428;
    self->field_424 = at<u8>(string, 1060);
    if (object3 != object2) {
        auto* child_4 = object3->field_4.get();
        u32 local[2]{};
        exe::function_576740(object3, local, object3, *child_4, object3, child_4);
        exe::function_5C6790(object3, object2);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionRecord_Assign_Provisional), "mission_record_assign_provisional", "MissionRecord_Assign_Provisional", GAME_MEMBER(MissionRecord_Assign_Provisional)},
};
extern "C" const x32::Fn k3a_005C7B80 = GAME_MEMBER(MissionRecord_Assign_Provisional); extern "C" void k3_005C7B80(x32::Cpu& c) { k3a_005C7B80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
