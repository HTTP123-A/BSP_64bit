// awards.cpp - the table of what a player can win: a record per name with its texts, and the counters of the profile that decide about it.
#include "own/text/string_lists.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace settings {
using namespace ::game;
namespace exe = ::game::exe;

struct NameList { String name; List<u32> entries; };                      // ? entries: numbers of other awards
struct AwardRecord {
    String name;
    u32 unknown08;
    String texts[3];
    u8 unknown24, gap25[3];
    NameList group;
    u32 unknown3C, unknown40;
    Vector<u32> numbers;
};
struct NamedRecord { String name; AwardRecord record; };
static_assert(offsetof(AwardRecord, group) == 0x28 && offsetof(AwardRecord, numbers) == 0x44 && sizeof(AwardRecord) == 0x54);
struct NamedCounter { String name; s32 value; };

namespace {
constexpr char kModule[] = "settings_awards";

void complain() { call(exe::fn::crt::invalidParameter, 0); }

NameList* constructNameList(NameList* n) {
    n->name.construct();
    n->entries.construct();
    return n;
}
NameList* copyNameList(NameList* n, const NameList* from) {
    n->name.construct(from->name);
    n->entries.construct();
    for (const u32& entry : from->entries) n->entries.append(entry);
    return n;
}
AwardRecord* constructRecord(AwardRecord* a) {                            // the plain fields stay as the memory was
    a->name.construct();
    for (String& text : a->texts) text.construct();
    constructNameList(&a->group);
    a->numbers.first.address = a->numbers.last.address = a->numbers.limit.address = 0;
    return a;
}
AwardRecord* copyRecord(AwardRecord* a, const AwardRecord* from) {
    a->name.construct(from->name);
    a->unknown08 = from->unknown08;
    for (s32 i = 0; i < 3; ++i) a->texts[i].construct(from->texts[i]);
    a->unknown24 = from->unknown24;
    copyNameList(&a->group, &from->group);
    a->unknown3C = from->unknown3C;
    a->unknown40 = from->unknown40;
    call(exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, &a->numbers, {&from->numbers});
    return a;
}
NamedRecord* constructNamedRecord(NamedRecord* n, const String* name, const AwardRecord* record) {
    n->name.construct(*name);
    copyRecord(&n->record, record);
    return n;
}
NamedRecord* copyNamedRecord(NamedRecord* n, const NamedRecord* from) { return constructNamedRecord(n, &from->name, &from->record); }
void destroyRecord(AwardRecord* a) { call(exe::fn::awards::destroyRecord, a); }
void destroyNamedRecord(NamedRecord* n) {
    destroyRecord(&n->record);
    n->name.destroy();
}

AwardRecord* findAward(Tree<NamedRecord>* awards, const String* name) {   // a name that is not there gets an empty record
    auto* node = awards->lowerBound(*name, [](const NamedRecord& a, const String& b) { return NameOrder()(a.name, b); });
    if (node == awards->endNode() || NameOrder()(*name, node->value.name)) {
        AwardRecord empty{};                                              // the game left its plain fields as the stack was
        NamedRecord entry{};
        TreePlace<NamedRecord> place{};
        constructNamedRecord(&entry, name, constructRecord(&empty));
        call(exe::fn::awards::insertRecord, awards, {&place, awards, node, &entry});
        node = place.node.get();
        destroyNamedRecord(&entry);
        destroyRecord(&empty);
        if (node == awards->endNode()) complain();
    }
    return &node->value.record;
}

struct Profile { u8 unknown00[0xA0]; Tree<NamedCounter> counters; };
s32 namedCounter(Profile* p, const String* name) {                        // 0 = never counted
    TreePlace<NamedCounter> place{};
    call(exe::fn::awards::findCounter, &p->counters, {&place, name});
    if (place.tree.get() != &p->counters) complain();
    if (place.node.address == p->counters.head.address) return 0;
    return *call<s32*>(exe::fn::awards::counterFor, &p->counters, {name});
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::awards::constructNameList, constructNameList),
    MENU_ROW(exe::fn::awards::copyNameList, copyNameList),
    MENU_ROW(exe::fn::awards::constructRecord, constructRecord),
    MENU_ROW(exe::fn::awards::copyRecord, copyRecord),
    MENU_ROW(exe::fn::awards::constructNamedRecord, constructNamedRecord),
    MENU_ROW(exe::fn::awards::copyNamedRecord, copyNamedRecord),
    MENU_ROW(exe::fn::awards::destroyNamedRecord, destroyNamedRecord),
    MENU_ROW(exe::fn::mission::findAward, findAward),
    MENU_ROW(exe::fn::awards::namedCounter, namedCounter),
};
const bool installed = install(rows);
}  // namespace
}  // namespace settings
extern "C" const x32::Fn k3a_00502110 = game::entryOf<x32::CC_THISCALL, &::settings::constructNameList>(); extern "C" void k3_00502110(x32::Cpu& c) { k3a_00502110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00509830 = game::entryOf<x32::CC_THISCALL, &::settings::copyNameList>(); extern "C" void k3_00509830(x32::Cpu& c) { k3a_00509830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00506270 = game::entryOf<x32::CC_THISCALL, &::settings::constructRecord>(); extern "C" void k3_00506270(x32::Cpu& c) { k3a_00506270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050A210 = game::entryOf<x32::CC_THISCALL, &::settings::copyRecord>(); extern "C" void k3_0050A210(x32::Cpu& c) { k3a_0050A210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050AE60 = game::entryOf<x32::CC_THISCALL, &::settings::constructNamedRecord>(); extern "C" void k3_0050AE60(x32::Cpu& c) { k3a_0050AE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005020A0 = game::entryOf<x32::CC_THISCALL, &::settings::destroyNamedRecord>(); extern "C" void k3_005020A0(x32::Cpu& c) { k3a_005020A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050FC30 = game::entryOf<x32::CC_THISCALL, &::settings::findAward>(); extern "C" void k3_0050FC30(x32::Cpu& c) { k3a_0050FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005097D0 = game::entryOf<x32::CC_THISCALL, &::settings::namedCounter>(); extern "C" void k3_005097D0(x32::Cpu& c) { k3a_005097D0(c); }   // K3 direct target
