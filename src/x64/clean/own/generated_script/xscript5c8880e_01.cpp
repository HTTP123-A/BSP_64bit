// xscript5c8880e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript5c8880e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript5c8880e {
namespace {
// 5C8880
MissionRecord* function_5C8880(MissionRecord* missionRecord, MissionRecord* missionRecord2, MissionRecord* missionRecord3) {
    exe::function_5C8170(missionRecord, missionRecord2, missionRecord3);
    const s32 value = s32(addressOf(missionRecord2) - addressOf(missionRecord)) / 1076;
    return advance(missionRecord3, value * 1076);
}

// 5C92F0
Object_3* function_5C92F0(MissionTree* self, Object_3* object, MissionTree* missionTree, MissionRecord* missionRecord, MissionTree* missionTree2, MissionRecord* missionRecord2) {
    if (missionRecord != missionRecord2) {
        auto* result = exe::function_5C8880(missionRecord2, self->field_8, missionRecord);
        auto* child_8 = self->field_8.get();
        for (auto* missionRecord3 = result; missionRecord3 != child_8; missionRecord3 += 269) {
            exe::MissionRecord_Destroy_Provisional(missionRecord3);
        }
        self->field_8.address = addressOf(result);
    }
    object->missionTree_0.address = addressOf(missionTree);
    object->missionRecord_4.address = addressOf(missionRecord);
    return object;
}

// 5C9F70
void MissionTree_ReadGroupFromLua(MissionTree* self, Object_4* object) {
    callVirtual(object, 4, {0, kText_groupName, 0, self});
    callVirtual(object, 4, {0, kText_helpLine, 0, &self->field_8});
    callVirtual(object, 4, {0, kText_gratMsg, 0, &self->field_10});
    MissionTree missionTree{};
    missionTree.field_8.address = addressOf(pointer<MissionRecord>(0x5));
    Vec3 place{};
    missionTree.field_C.address = addressOf(&place);
    missionTree.field_0 = 0;
    missionTree.missionRecord_4.address = addressOf(pointer<MissionRecord>(kText_gratDate));
    Object_3 local{};
    local.missionTree_0.address = addressOf(&missionTree);
    callVirtual(object, 4, {missionTree.field_0, missionTree.missionRecord_4, missionTree.field_8, missionTree.field_C});
    const s32 value = s32(place.y);
    const s32 value2 = s32(place.z);
    self->groups = s32(place.x);
    self->field_1C = value;
    self->field_20 = value2;
    auto* missionRecord_2C = self->missionRecord_2C.get();
    auto* missionTree2 = advance(self, 36);
    auto* missionRecord_4 = missionTree2->missionRecord_4.get();
    exe::function_5C92F0(missionTree2, &local, missionTree2, missionRecord_4, missionTree2, missionRecord_2C);
    callVirtual(object, 1, {0, kText_missions});
    s32 value3 = 1;
    struct { MissionRecord part; u8 rest[1072]; } missionRecord_{};
    MissionRecord& missionRecord = missionRecord_.part;
    for (;;) {
        if (!callVirtual<bool>(object, 5, {1, value3})) {
            callVirtual(object, 2);
            return;
        }
        exe::MissionTree_PushBackMission(missionTree2, exe::MissionRecord_Construct_Provisional(&missionRecord));
        exe::MissionRecord_Destroy_Provisional(&missionRecord);
        auto* child_8 = missionTree2->field_8.get();
        local.missionRecord_4.address = addressOf(child_8);
        auto* missionTree3 = as<MissionTree>(advance(child_8, -1076));
        callVirtual(object, 1, {1, value3});
        exe::MissionTree_ReadMissionFromLua(missionTree3, object);
        callVirtual(object, 2);
        ++value3;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_5C8880), "auto_script", "function_5C8880", GAME_CDECL(function_5C8880)},
    {EXE_ROW(fn::script::fn_5C92F0), "auto_script", "function_5C92F0", GAME_MEMBER(function_5C92F0)},
    {EXE_ROW(fn::script::BSP_MissionTree_ReadGroupFromLua), "auto_script", "MissionTree_ReadGroupFromLua", GAME_MEMBER(MissionTree_ReadGroupFromLua)},
};
extern "C" const x32::Fn k3a_005C8880 = GAME_CDECL(function_5C8880); extern "C" void k3_005C8880(x32::Cpu& c) { k3a_005C8880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C92F0 = GAME_MEMBER(function_5C92F0); extern "C" void k3_005C92F0(x32::Cpu& c) { k3a_005C92F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
