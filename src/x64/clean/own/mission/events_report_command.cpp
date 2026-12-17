// by hand: fix_ai, 15.12.2026; the judge: proven
#include "events_report_command_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::mission_events_report_command {
namespace {
// calls the Lua functions with (entity, target, kind of the command, text)
void callListeners(const NameVector& functions, Entity* entity, Entity* target, String* kind, String* text) {
    auto* arguments = as<LuaVariantVector>(allocate(12u));
    if (arguments) *arguments = {};
    LuaVariant value{};
    for (Entity* one : {entity, target}) {
        exe::variant_construct_entity(&value, one);
        exe::LuaVariantVector_PushBack(arguments, &value);
        exe::variant_destruct(&value);
    }
    for (String* one : {kind, text}) {
        exe::variant_construct_string(&value, one);
        exe::LuaVariantVector_PushBack(arguments, &value);
        exe::variant_destruct(&value);
    }
    for (u32 i = 0; functions.first && i < u32(functions.last.get() - functions.first.get()); ++i)
        exe::MissionLuaHost_CallNamedThreadSafe(g_game->missionLuaHost_1A08, 0, functions.first.get() + i, arguments, 0, -1);
    if (!arguments) return;
    exe::LuaVariantVector_Resize(arguments, 0);
    exe::free(arguments->data);
    exe::free_BF65AC(arguments);
}

// three kinds of records: the party of the entity, the party of the target, a text
void addEntity(EventRecords& records, Entity* entity) {
    auto* record = as<EventRecord>(allocate(8u));
    if (record) {
        record->table = game::exe::var::rdata::rdata_D1AF24;
        record->party = entity ? entity->party : 0;
    }
    exe::EventRecords_PushBack(&records, &record);
}

void addTarget(EventRecords& records, Entity* target) {
    auto* record = as<EventRecord>(allocate(8u));
    PartyObserver observer{};
    if (record) {
        exe::ObserverMember9348_Construct(&observer, target);
        observer.table = game::exe::vtable::TargetWatcher;
        observer.party = target ? target->party : 0;
        record->table = game::exe::var::rdata::rdata_D1AF24;
        record->party = observer.party;
    }
    exe::EventRecords_PushBack(&records, &record);
    if (record) exe::ObserverMember9348_Destruct(&observer);
}

void addText(EventRecords& records, String* text) {
    auto* record = as<EventRecord>(allocate(12u));
    if (record) {
        String copy{};                                                    // by value: the record destroys it
        exe::NativeString_CopyConstruct(&copy, text);
        record = exe::WarningEventRecord_Construct(record, copy.length, copy.characters);
    }
    exe::EventRecords_PushBack(&records, &record);
}

void report(MissionEvents* self, Entity* entity, CommandTarget* place, Command* command, String* text) {
    Entity* target = exe::CommandTarget_ResolveObject(place);
    OwnedString kind;
    exe::NativeString_Assign(&kind, callVirtual<u32>(command, 1));
    self->field_104 = 0;
    self->somethingCalled = 0;
    const Channel* channel{};
    {
        OwnedString name;
        exe::NativeString_Assign(&name, game::exe::var::text::command);
        channel = exe::WarningManager_ChannelIndex(&self->channels, &name);
    }
    if (channel->listeners == 0) return;

    EventRecords records{};                                               // what the listeners' conditions are compared with
    addEntity(records, entity);
    addTarget(records, target);
    addText(records, &kind);
    addText(records, text);

    NameVector functions{};
    exe::WarningChannel_Evaluate(self, channel, &records, &functions);
    for (u32 i = 0; records.first && i < u32(records.last.get() - records.first.get()); ++i) {
        Ref<EventRecord>& one = records.first.get()[i];
        if (!one) continue;
        callVirtual(one.get(), 0, {1});
        one.address = 0;
    }
    if (functions.first && functions.last.get() != functions.first.get()) {
        callListeners(functions, entity, target, &kind, text);
        self->somethingCalled = 1;
    }
    if (functions.first) {
        for (String* name = functions.first.get(); name != functions.last.get(); ++name) name->destroy();
        exe::free_BF65AC(functions.first);
    }
    if (records.first) exe::free_BF65AC(records.first);
}

// 984300
void MissionEvents_ReportCommand(MissionEvents* self, Entity* entity, CommandTarget* target, Command* command, String* text) {
    DataLock* lock = self->lock.get();
    if (lock) {
        call(imported(game::exe::var::imports::enterCriticalSection), 0, {lock});
        ++lock->held;
    }
    report(self, entity, target, command, text);
    if (lock) {
        --lock->held;
        call(imported(game::exe::var::imports::leaveCriticalSection), 0, {lock});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::missionScript::reportOrder), "mission_events_report_command", "MissionEvents_ReportCommand", GAME_MEMBER(MissionEvents_ReportCommand)},
};
extern "C" const x32::Fn k3a_00984300 = GAME_MEMBER(MissionEvents_ReportCommand); extern "C" void k3_00984300(x32::Cpu& c) { k3a_00984300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
