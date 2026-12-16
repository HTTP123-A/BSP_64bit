// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h5caaf0_calls.h"

namespace game::h5caaf0 {
namespace {
// 5CAAF0
constexpr s32 kSlotEnterKey = 1, kSlotLeaveKey = 2;

// the order on the stack
struct Frame {
    String text;
    u32 unused;
    LuaReader reader;
    MissionPlace place;
    MissionGroup group;
    LuaReader temporary;
    LuaObject missionTree;
    LuaObject globals;
    LuaStateOwner lua;
    MissionRecord record;
};

void openMissionTree(Frame& frame) {
    exe::LuaStateOwner_Construct(&frame.lua);
    exe::LuaStateOwner_Open(&frame.lua, 4);
    frame.text.construct(pointer<char>(kText_Scripts_datatables_MissionTree_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&frame.lua, &frame.text, 0);
    frame.text.destroy();
    exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&frame.lua, &frame.globals), &frame.missionTree, kText_MissionTree);
    exe::LuaObject_Destruct(&frame.globals);

    OnGameStack<LuaObject, sizeof(LuaObject)> copy;                       // handed over by value
    exe::LuaObject_CopyConstruct(copy.get(), &frame.missionTree);
    auto* made = exe::LuaReader_Construct_placed(&frame.temporary, copy.get());
    frame.reader.table = kTable_LuaReader;
    exe::STL_inst(&frame.reader.objects, &made->objects);
    frame.temporary.table = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&frame.temporary.objects);
    frame.temporary.table = kTable_LuaReaderBase;
}

void closeMissionTree(Frame& frame) {
    auto& objects = frame.reader.objects;
    frame.reader.table = kTable_LuaReader;
    if (objects.first) {
        for (auto* object = objects.first.get(); object != objects.last.get(); ++object) exe::LuaObject_Destruct(object);
        exe::free(objects.first);
    }
    objects.first.address = objects.last.address = objects.end.address = 0;
    frame.reader.table = kTable_LuaReaderBase;
    exe::LuaObject_Destruct(&frame.missionTree);
    exe::LuaStateOwner_Close(&frame.lua);
}

void readGroups(MissionTreeScreen* self, Frame& frame) {
    exe::LuaReader_EnterKey(&frame.reader, 0, kText_missionGroups);
    for (s32 i = 1; exe::LuaReader_HasKey(&frame.reader, 1, i); ++i) {
        for (u32& word : frame.group.field_0) word = 0;
        for (u32& word : frame.group.field_28) word = 0;
        exe::MissionTree_PushBackGroup(&self->groups, &frame.group);
        exe::MissionTree_DestroyGroup(&frame.group);
        const u32 added = self->groups.last - sizeof(MissionGroup);
        callVirtual(&frame.reader, kSlotEnterKey, {1, i});
        exe::MissionTree_ReadGroupFromLua(added, &frame.reader);
        callVirtual(&frame.reader, kSlotLeaveKey);
        exe::LoadingScreen_ReportProgress(float(i * 0.02 + 0.45));
    }
    exe::LuaReader_LeaveKeyThunk(&frame.reader);
}

void readMultiMissions(MissionTreeScreen* self, Frame& frame) {
    exe::LuaReader_EnterKey(&frame.reader, 0, kText_multiMissionInfos);
    for (s32 i = 1; exe::LuaReader_HasKey(&frame.reader, 1, i); ++i) {
        exe::MissionTree_PushBackMission(&self->multiMissions, exe::MissionRecord_Construct_Provisional(&frame.record));
        exe::MissionRecord_Destroy_Provisional(&frame.record);
        const u32 added = self->multiMissions.last - sizeof(MissionRecord);
        callVirtual(&frame.reader, kSlotEnterKey, {1, i});
        exe::MissionTree_ReadMissionFromLua(added, &frame.reader);
        callVirtual(&frame.reader, kSlotLeaveKey);
    }
    exe::LuaReader_LeaveKeyThunk(&frame.reader);
}

// 5CAAF0
void MissionTreeScreen_LoadTables(MissionTreeScreen* self) {
    Frame frame{};
    exe::FrontEndScreen_Register(self);
    openMissionTree(frame);
    readGroups(self, frame);
    readMultiMissions(self, frame);

    // the mission that the player chose last time
    String missionId{};
    const auto* place = exe::MissionTreeScreen_FindMissionByName(self, &frame.place, exe::PlayerProfile_CopyMissionId68(g_E188A8 + 0x650, &missionId));
    self->selectedMission = place->mission;
    self->kind = place->kind;
    missionId.destroy();
    if (self->selectedMission < 0) {
        self->selectedMission = 0;
        self->kind = 0;
    }
    closeMissionTree(frame);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MissionTreeScreen_LoadTables), "auto_menu", "MissionTreeScreen_LoadTables", GAME_MEMBER(MissionTreeScreen_LoadTables)},
};
const bool installed = install(rows);
}  // namespace
}
