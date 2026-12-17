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
