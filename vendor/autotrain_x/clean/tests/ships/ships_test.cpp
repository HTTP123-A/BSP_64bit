// ships_test.cpp - every function of own/ships against the exe on made-up objects. The cases are not written by hand: make_cases.py reads the types and the tables of own/ships
// and writes down which fields an object has and what each function is given. Here the fields get random values, both versions run, and every changed word and every call is compared.
// Calls of the tested function go to note takers (notes.h); only small helpers (matrix, text, lists, memory) are the real ones.
#include "../writer/notes.h"
#include <algorithm>
#include <cmath>
namespace ships_test {
using namespace test;
template <const Stub* STUB> void noteAll(Cpu& c);
template <const Stub* STUB> void noteSelf(Cpu& c);
template <const Stub* STUB> void noteSilent(Cpu& c);
template <const Stub* STUB, int TYPE> void noteObject(Cpu& c);
#include "cases_gen.h"

// ---- the objects: a few of each type
constexpr u32 kHeapUsed = 0x0D000000;                                     // ora/int.h HEAP
constexpr int kObjects = 3, kTypeCount = static_cast<int>(std::size(kTypes));
struct Place { u32 first, size; };
Place places[kTypeCount];
u32 unitTable, partTable, thingTable, classTable, readerTable, countedTable, sensedTable;
std::vector<u8> before;
u32 objectOf(int type, s32 i) { return places[type].first + static_cast<u32>(i) * places[type].size; }
bool isType(int type, std::initializer_list<const char*> names) { return std::any_of(names.begin(), names.end(), [&](const char* n) { return !std::strcmp(kTypes[type].name, n); }); }
bool isUnit(int type) { return isType(type, {"Unit", "Living", "Ship", "Submarine", "Carrier", "LandingShip", "Fort", "Shipyard", "Prop", "SeenUnit", "LandingPlace"}); }

// ---- notes: numbers may differ a little, stack and heap have no fixed place
std::string value(u32 v) {
    if (v >= worldFirst && v < worldEnd) {
        for (int t = 0; t < kTypeCount; ++t)
            if (v >= places[t].first && v < objectOf(t, kObjects)) return say("%s%d+%X ", kTypes[t].name, (v - places[t].first) / places[t].size, (v - places[t].first) % places[t].size);
        return say("w+%X ", v - worldFirst);
    }
    const u32 size = v & 0x7FFFFFFF;
    if (size >= 0x34000000 && size < 0x4F000000) return about(std::bit_cast<float>(v));
    if (size > 0x7F800000) return "nan ";
    if (v < 0x08000000 || v >= 0xFFFF0000) return say("%X ", v);
    if (std::getenv("RAW")) return say("?%08X ", v);
    return "? ";
}
u32 hashed(const std::string& text) { return answer(text); }
std::string rounded(u32 v) {                                              // for the hash: what may differ a little must not change the answer
    const std::string s = value(v);
    return s[0] == '~' ? std::string("# ") : s;
}
bool isSilent = false;
int steps;
std::string lastShown;
std::string shown;                                                        // the notes with all their numbers
u32 take(const Stub& stub, Cpu& c) {
    std::string a = say("%s(", stub.name), b = a;
    if (!(stub.bytes & 1)) { a += rounded(c.ecx); b += value(c.ecx); }    // bit 0: ecx means nothing
    for (int i = 1; i <= stub.words; ++i) {
        const u32 v = argument(c, i), table = c.ecx >= worldFirst && c.ecx < worldEnd ? x32::m32(c.ecx) : 0;
        a += rounded(v);
        if (table == readerTable && i == 2 && argument(c, 1) == 0) b += std::string("'") + reinterpret_cast<const char*>(static_cast<uintptr_t>(v)) + "' ";
        else if (table == readerTable && i == 4 && argument(c, 3) == 3) b += say("%d ", v & 0xFF);
        else b += value(v);
    }
    const u32 hash = hashed(a);
    if (!isSilent && b != lastShown) shown += b + ") ";                   // twice the same is no difference
    if (!isSilent) lastShown = b;
    return hash;
}
float numberFrom(u32 hash) { return hash % 7 == 0 ? 0.0f : static_cast<float>(static_cast<s32>(hash % 4001) - 1500) * 0.013f; }
template <const Stub* STUB> void noteAll(Cpu& c) {
    const u32 hash = take(*STUB, c);
    if (STUB->result == kNumber) leaveStubFloat(c, STUB->words, numberFrom(hash));
    else leaveStub(c, STUB->words, STUB->result == kYesNo ? (hash & 0xFFFFFF00) | (hash >> 8 & 1) : hash % 3);
}
template <const Stub* STUB> void noteSelf(Cpu& c) {                         // a constructor
    take(*STUB, c);
    if (c.ecx < worldFirst || c.ecx >= worldEnd) std::memset(x32::gp(c.ecx), 0, 0x30);         // a message on the stack
    leaveStub(c, STUB->words, c.ecx);
}
template <const Stub* STUB> void noteSilent(Cpu& c) { isSilent = true; noteAll<STUB>(c); isSilent = false; }                  // the order does not matter
void noteIsLast(Cpu& c) { leaveStub(c, 2, ++steps > static_cast<int>(seed % 6)); }                                              // of a walk through a group of guns
template <const Stub* STUB, int TYPE> void noteObject(Cpu& c) {
    const u32 hash = take(*STUB, c);
    leaveStub(c, STUB->words, hash % 4 == 3 ? 0 : objectOf(TYPE, static_cast<s32>(hash % 4)));
}
void noteVec(Cpu& c) {                                                    // writes a vector to its first argument
    const u32 hash = answer("vector " + value(c.ecx));
    *x32::gp<Vec3>(argument(c, 1)) = {numberFrom(hash), numberFrom(hash >> 7), numberFrom(hash >> 13)};
    leaveStub(c, 1, argument(c, 1));
}
void notePointAlong(Cpu& c) {
    const auto* p = x32::gp<Vec3>(argument(c, 2));
    shown += "along " + value(c.ecx) + about(*p) + " ";
    *x32::gp<Vec3>(argument(c, 1)) = {p->y, p->z, p->x * 0.5f};
    leaveStub(c, 2, argument(c, 1));
}
std::string messageText(u32 at) {                                         // without the bytes nobody sets
    struct Size { u32 table; int bytes; };
    static constexpr Size kPayload[] = {{0xD03414, 24}, {0xD03428, 4}, {0xD0343C, 4}, {0xD03450, 4}, {0xD03464, 4}, {0xCF8B40, 4}, {0xCF8B54, 4}, {0xCF8B68, 4}, {0xCF8B7C, 4},
        {0xD03478, 24}, {0xD02C90, -1}, {0xD02E70, 4}, {0xD0348C, 4}};
    const u32 table = x32::m32(at);
    std::string text = say("<%X ", x32::m8(at + 0x10)) + value(table);
    for (const Size& s : kPayload) {
        if (s.table != table) continue;
        if (s.bytes < 0) { text += say("%X %X %X %X %X", x32::m8(at + 0x20), x32::m32(at + 0x24), x32::m32(at + 0x28), x32::m32(at + 0x2C), x32::m8(at + 0x30)); continue; }
        for (int i = 0; i < s.bytes; i += 4) text += value(x32::m32(at + 0x20 + static_cast<u32>(i)));
    }
    return text + "> ";
}
void noteSend(Cpu& c) { shown += "send " + value(c.ecx) + messageText(argument(c, 1)) + value(argument(c, 2)) + value(argument(c, 3)); leaveStub(c, 3, 0); }
void noteSendToOthers(Cpu& c) { shown += "toOthers " + value(c.ecx) + messageText(argument(c, 1)) + value(argument(c, 2)); leaveStub(c, 2, 0); }
void noteLandingPlace(Cpu& c) {
    const u32 hash = answer("landing place " + value(c.ecx) + value(c.edx) + value(argument(c, 1)));
    x32::m32(argument(c, 2)) = hash >> 4 & 3;
    leaveStub(c, 2, hash % 4 == 3 ? 0 : objectOf(kTypeUnit, static_cast<s32>(hash % 4)));
}
void noteWake(Cpu& c) {
    const u32 hash = answer("wake " + value(c.ecx));
    *x32::gp<Vec3>(argument(c, 2)) = {numberFrom(hash), numberFrom(hash >> 7), numberFrom(hash >> 13)};
    *x32::gp<Vec3>(argument(c, 3)) = {numberFrom(hash >> 3), 0.0f, numberFrom(hash >> 5)};
    x32::m32(argument(c, 4)) = std::bit_cast<u32>(numberFrom(hash >> 9));
    leaveStub(c, 4, 0);
}
template <int WORDS> void noteStart(Cpu& c) {                             // an effect begins: its holder is written to ecx
    const u32 out = c.ecx, description = argument(c, 1);
    shown += "start " + value(description);
    CountedObject* d = x32::gp<CountedObject>(description);
    if (description) --d->users;
    const u32 effect = objectOf(kTypeCountedObject, static_cast<s32>(steps++ % kObjects));
    ++x32::gp<CountedObject>(effect)->users;
    x32::m32(out) = effect;
    leaveStub(c, WORDS, out);
}
void noteSettings(Cpu& c) { leaveStub(c, 0, objectOf(kTypeSettings, 0)); }

// ---- tables of functions
STUB(v00, 0, kAny, 0, 0); STUB(v04, 0, kAny, 0, 0); STUB(deleteIt, 1, kAny, 0, 0); STUB(v0, 0, kAny, 0, 0); STUB(yes0, 0, kYesNo, 0, 0); STUB(yes1, 1, kYesNo, 0, 0); STUB(yes2, 2, kYesNo, 0, 0);
STUB(yes3, 3, kYesNo, 0, 0); STUB(yes4, 4, kYesNo, 0, 0);
STUB(v1, 1, kAny, 0, 0); STUB(v2, 2, kAny, 0, 0); STUB(v3, 3, kAny, 0, 0); STUB(v4, 4, kAny, 0, 0); STUB(number0, 0, kNumber, 0, 0);
bool isNumberOfTable(u32 slot, std::initializer_list<u32> slots) { return std::find(slots.begin(), slots.end(), slot) != slots.end(); }
u32 tested;                                                               // the function that is tested now
template <int WORDS, int SLOT> void noteSlot(Cpu& c) {                    // a virtual function: the slot is in the note
    static const std::string name = say("slot%X", SLOT * 4);
    static const Stub stub{name.c_str(), WORDS & 15, WORDS & 16 ? kYesNo : WORDS & 32 ? kNumber : kAny, 0, 0};
    isSilent = SLOT == 0x5C / 4 || (tested == 0x826F10 && (SLOT == 0x58 / 4 || SLOT == 0x108 / 4)) || SLOT == 0x14 / 4 || (SLOT == 3 && WORDS == (1 | 16) && argument(c, 1) < 0x100);                                        // "is it a .." may be asked more than once
    const u32 hash = take(stub, c);
    isSilent = false;
    if (SLOT == 3 && WORDS == (1 | 16) && argument(c, 1) < 0x100) {       // the kind of a message: only one is true
        static constexpr u8 kMessages[] = {0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x72, 0x73, 0x74, 0x75, 0x87, 0x10};
        return leaveStub(c, 1, 0xAB00 | (kMessages[seed % std::size(kMessages)] == argument(c, 1)));
    }
    if constexpr (SLOT == 0x108 / 4 || SLOT == 0x174 / 4) return leaveStub(c, stub.words, hash % 4 ? objectOf(kTypevoid, static_cast<s32>(hash % 3)) : 0);
    if (stub.result == kNumber) leaveStubFloat(c, stub.words, numberFrom(hash));
    else leaveStub(c, stub.words, stub.result == kYesNo ? (hash & 0xFFFFFF00) | (hash >> 8 & 1) : hash % 3);
}
constexpr int kSlots = 152, kYes = 16, kReal = 32;
struct SlotWords { u32 slot; int words; };
constexpr int wordsOf(u32 slot, const SlotWords* list, size_t count) { for (size_t i = 0; i < count; ++i) if (list[i].slot == slot) return list[i].words; return 0; }
constexpr SlotWords kUnitSlots[] = {{0x0, 1}, {0xC, 2}, {0x2C, 3}, {0x38, kReal}, {0x40, 1}, {0x5C, 1 | kYes}, {0x70, 1}, {0x88, 1}, {0x98, 3}, {0x118, 1}, {0x11C, 1}, {0x120, 1}, {0x128, 1}, {0x138, 2},
    {0x148, 2}, {0x164, 1 | kYes}, {0x168, 1 | kYes}, {0x16C, 2 | kYes}, {0x178, 1}, {0x194, 2 | kYes}, {0x198, 3 | kYes}, {0x19C, 2 | kYes}, {0x1A0, 3}, {0x1AC, 1}, {0x1B4, 1}, {0x1D8, 1}, {0x1F0, 1}, {0x208, 2},
    {0x20C, 2}, {0x210, 2 | kYes}, {0x220, 1}, {0x224, 1}, {0xF4, 1}};
constexpr SlotWords kPartSlots[] = {{0x0, 1}, {0x4, 1}, {0x8, 1}};
constexpr SlotWords kThingSlots[] = {{0x34, 1}, {0x2C, 1}, {0x30, 1}, {0x0, 1}, {0x8, kYes}, {0xC, 1 | kYes}, {0x38, 1}, {0x50, 2}};
constexpr SlotWords kCountedSlots[] = {{0xC, 1}};
constexpr SlotWords kSensedSlots[] = {{0x0, 1 | kYes}, {0x4, 0}};
constexpr SlotWords kReaderSlots[] = {{0x4, 2}, {0xC, 4}, {0x10, 4}};
constexpr SlotWords kClassSlots[] = {{0x0, 1}, {0x18, 1 | kYes}};
template <const SlotWords* LIST, size_t COUNT, size_t... I> u32 makeTable(std::index_sequence<I...>) {
    u32* const table = fresh<u32>(kSlots);
    ((table[I] = addressFor(noteSlot<wordsOf(static_cast<u32>(I) * 4, LIST, COUNT), static_cast<int>(I)>)), ...);
    return addressOf(table);
}
template <const auto& LIST> u32 makeTableOf() { return makeTable<&LIST[0], std::size(LIST)>(std::make_index_sequence<kSlots>()); }

void start() {
    static bool done = false;
    if (done) return;
    done = true;
    unitTable = makeTableOf<kUnitSlots>(); partTable = makeTableOf<kPartSlots>(); thingTable = makeTableOf<kThingSlots>(); classTable = makeTableOf<kClassSlots>(); readerTable = makeTableOf<kReaderSlots>(); countedTable = makeTableOf<kCountedSlots>(); sensedTable = makeTableOf<kSensedSlots>();
    x32::gp<u32>(unitTable)[0x34 / 4] = addressFor(noteVec);
    x32::gp<u32>(unitTable)[0xC4 / 4] = addressFor(noteVec);
    for (const StubRow& s : kStubs) x32::set_fn(s.address, s.note, "note");
    x32::set_fn(0x77C2A0, noteSend, "note"); x32::set_fn(0x77C7B0, noteSendToOthers, "note"); x32::set_fn(0x424C40, noteSettings, "note");
    x32::set_fn(0x952140, noteIsLast, "note");
    x32::set_fn(0x6F2C30, noteLandingPlace, "note");
    x32::set_fn(0x868420, noteStart<4>, "note"); x32::set_fn(0x8687C0, noteStart<5>, "note");
    x32::set_fn(0x810630, noteWake, "note");
    x32::set_fn(0x92D6A0, noteVec, "note"); x32::set_fn(0x6BEFF0, notePointAlong, "note");
    const u32 zeros = 0x40;
    u32 total = 0;
    for (int t = 0; t < kTypeCount; ++t) { places[t].size = (kTypes[t].size * 4 < 0x100 ? 0x100 : (kTypes[t].size + zeros + 15) & ~15u);
        if (isUnit(t) || isType(t, {"u8"})) places[t].size = std::max(places[t].size, 0x1300u);
        total += places[t].size * kObjects; }
    worldFirst = addressOf(fresh<u8>(static_cast<s32>(total)));
    worldEnd = worldFirst + total;
    u32 at = worldFirst;
    for (int t = 0; t < kTypeCount; ++t) { places[t].first = at; at += places[t].size * kObjects; }
    before.resize(total);
}

// ---- random values that make sense for the kind of field
u32 anyFloat(Random& r) {
    const int way = r.below(10);
    const float v = way < 2 ? 0.0f : way < 5 ? r.number(0, 1) : way < 7 ? r.number(-2, 2) : way < 9 ? r.number(0, 300) : r.number(-40, 0);
    return std::bit_cast<u32>(v);
}
u32 anyWhole(Random& r) { return static_cast<u32>(r.chance(85) ? r.below(4) : r.chance(50) ? r.below(14) : -r.below(3)); }
u32 wordText(Random& r) {                                                 // lies behind the objects, in the heap
    const char* text = kWords[r.below(static_cast<s32>(std::size(kWords)))];
    char* copy = fresh<char>(32);
    std::snprintf(copy, 32, "%s", text);
    return addressOf(copy);
}
void fill(u32 object, int type, s32 number, Random& r) {
    u32 previous = 0;
    for (int i = kTypes[type].first; i < kTypes[type].last; ++i) {
        const FieldRow& f = kFields[i];
        const u32 at = object + f.offset;
        switch (f.kind) {
        case 'f': x32::m32(at) = f.more == 'P' ? anyFloat(r) & 0x7FFFFFFF : anyFloat(r); break;
        case 'i': x32::m32(at) = f.more == 'C' ? static_cast<u32>(r.below(4)) : f.more == 'R' ? static_cast<u32>(r.below(10)) : f.more == 'S' ? static_cast<u32>(r.below(13)) : anyWhole(r); break;
        case 'h': x32::m16(at) = static_cast<u16>(r.below(6)); break;
        case 'b': x32::m8(at) = static_cast<u8>(r.chance(40)); break;
        case 's': { const u32 text = wordText(r); x32::m32(at + 4) = text; x32::m32(at) = static_cast<u32>(std::strlen(x32::gp<char>(text))); break; }
        case 'v':                                                         // a list: two or three elements
            x32::m32(at) = objectOf(f.target, number);
            x32::m32(at + 4) = x32::m32(at) + static_cast<u32>(r.below(3)) * f.elementSize;
            x32::m32(at + 8) = x32::m32(at) + 3 * f.elementSize;
            break;
        case 'p':
            if (f.more == 'F') x32::m32(at) = previous ? previous + 20 * f.elementSize : 0;
            else if (f.more == 'E') x32::m32(at) = previous ? previous + static_cast<u32>(r.below(4)) * f.elementSize : 0;
            else if (f.more == 'N') x32::m32(at) = number + 1 < kObjects && r.chance(70) ? objectOf(f.target, number + 1) : 0;
            else x32::m32(at) = f.more == 'A' || r.chance(80) ? objectOf(f.target, r.below(kObjects)) : 0;
            previous = x32::m32(at);
            break;
        default: break;
        }
    }
    if (!std::strncmp(kTypes[type].name, "Ref<", 4) || !std::strncmp(kTypes[type].name, "Counted<", 8)) {                   // an array of pointers
        const FieldRow& f = kFields[kTypes[type].first];
        for (u32 i = 0; i < 20; ++i) x32::m32(object + 4 * i) = r.chance(80) ? objectOf(f.target, r.below(kObjects)) : 0;
    }
    if (isUnit(type)) {
        static constexpr u32 kKinds[] = {6, 7, 8, 9, 0xB, 0xC, 0xF, 0x18, 0x1B, 0x1C, 0x29};
        x32::m32(object) = unitTable;
        x32::m32(object + 0x310) = partTable;
        x32::m32(object + 0x1E4) = sensedTable;
        x32::m32(object + 0xC4) = kKinds[r.below(static_cast<s32>(std::size(kKinds)))];
        x32::m32(object + 0x30) = objectOf(kTypeWorld, 0);
        for (u32 i = 0; i < 9; ++i) { x32::m32(object + 0x188 + 4 * i) = static_cast<u32>(r.below(10)); x32::m32(object + 0x1AC + 4 * i) = static_cast<u32>(r.below(10)); }
        for (u32 m : {0x74u, 0xCCu, 0x110u}) {                            // matrices that turn
            const float a = r.number(-3, 3);
            const float values[16] = {std::cos(a), 0, -std::sin(a), 0, 0, 1, 0, 0, std::sin(a), 0, std::cos(a), 0, r.number(-500, 500), r.number(-60, 20), r.number(-500, 500), 1};
            std::memcpy(x32::gp(object + m), values, sizeof values);
        }
    } else if (isType(type, {"BuildingClass", "ShipClass", "CarrierClass"})) x32::m32(object) = classTable;
    else if (isType(type, {"Reader", "Writer"})) x32::m32(object) = readerTable;
    else if (isType(type, {"void", "CountedObject", "Ship*", "PlaneNote", "u8", "Runway", "DeckTraffic", "FailureNote", "Message", "ExplosionNote", "FireNote", "YardNote", "DepthNote"})) x32::m32(object) = thingTable;
    if (isType(type, {"CountedObject"})) x32::m32(object) = countedTable;
    if (isType(type, {"CountedObject"})) x32::m32(object + 4) = 1 + static_cast<u32>(r.below(3));
    if (isType(type, {"void"})) for (u32 i = 4; i < 0x80; i += 4) x32::m32(object + i) = r.chance(50) ? static_cast<u32>(r.below(3)) : anyFloat(r);
}
void makeList(u32 list, s32 blob, u32 part, Random& r) {                  // of reports: count, first, last; the nodes lie in a ReportNode object
    const s32 count = r.below(4);
    const auto node = [&](s32 i) { return i < 0 || i >= count ? 0 : objectOf(kTypeReportNode, blob) + part * 0x30 + static_cast<u32>(i) * 0x10; };
    x32::m32(list) = static_cast<u32>(count); x32::m32(list + 4) = node(0); x32::m32(list + 8) = node(count - 1);
    for (s32 i = 0; i < count; ++i) { x32::m32(node(i)) = node(i - 1); x32::m32(node(i) + 4) = node(i + 1); x32::m32(node(i) + 8) = objectOf(kTypeReport, r.below(kObjects)); }
}
void makeWorld(Random& r) {
    if (x32::m32(kHeapUsed) < worldEnd) x32::m32(kHeapUsed) = worldEnd;
    std::memset(x32::gp(worldFirst), 0, worldEnd - worldFirst);
    for (int t = 0; t < kTypeCount; ++t)
        for (s32 i = 0; i < kObjects; ++i) fill(objectOf(t, i), t, i, r);
    const u32 game = objectOf(kTypeGame, 0);
    x32::m32(0xE188A8) = game;
    x32::m32(game + 0x1FE4) = static_cast<u32>(r.below(3));
    x32::m32(game + 0x18EC) = static_cast<u32>(r.below(9) - 1);
    for (u32 i = 0; i < 8; ++i) x32::m32(game + 0x18CC + 4 * i) = objectOf(kTypePlayer, static_cast<s32>(i % kObjects));
    x32::m32(game + 0x18) = objectOf(0, 0);
    x32::m32(game + 0x21D0) = r.chance(80) ? objectOf(0, 1) : 0;
    x32::m32(game + 0x5D4) = static_cast<u32>(11 + r.below(4));
    x32::m32(0xF8A0C4) = objectOf(0, 2);
    x32::m32(0xF88C30) = objectOf(0, 1);
    for (u32 i : {0x94u, 0xACu, 0xB8u}) x32::m32(objectOf(0, 1) + i) = static_cast<u32>(r.below(2));                          // modifiers
    x32::m8(0xE0C978) = r.chance(80);
    for (s32 i = 0; i < kObjects; ++i) { x32::m32(objectOf(kTypeUnit, i) + 0x764) = objectOf(0, i) + 0xB0; x32::m32(objectOf(kTypeu8, i) + 0xAB0) = objectOf(kTypeSubmarine, i); x32::m32(objectOf(kTypeu8, i) + 0xAB4) = objectOf(kTypeSubmarine, i); }
    for (s32 i = 0; i < kObjects; ++i) {
        makeList(objectOf(kTypeReportList, i), i, 0, r);
        std::memset(x32::gp(objectOf(kTypeSightTable, i) + 0x34), 0, 0x126C);
        x32::m32(objectOf(kTypeSightTable, i) + 0x28) = static_cast<u32>(r.below(3));
        for (u32 k = 0; k < 4; ++k) makeList(objectOf(kTypeSightTable, i) + 0xE14 + 12 * k, i, 1 + k, r);
        for (u32 k = 0; k < 4; ++k) x32::m32(objectOf(kTypeReportFilter, i) + 12 + 16 * k) = sensedTable;
        x32::m32(objectOf(kTypeSeenUnit, i) + 0x54) = static_cast<u32>(r.below(3));
    }
    x32::m32(objectOf(kTypeWorld, 0) + 0x34C) = objectOf(kTypeUnitNode, r.below(kObjects));
    if (tested == 0x87BCC0 || tested == 0x955420)
        for (s32 i = 0; i < kObjects; ++i) for (int t = 0; t < kTypeCount; ++t) if (isUnit(t)) { x32::m32(objectOf(t, i) + 0x3C) = 0; for (u32 o : {0x348u, 0x34Cu, 0x350u}) x32::m32(objectOf(t, i) + o) = 0; }
    if (tested == 0x955420) for (s32 i = 0; i < kObjects; ++i) { x32::m32(objectOf(kTypeHullLooks, i) + 0x160) = objectOf(0, i); x32::m32(objectOf(0, i) + 0xC) = objectOf(0, 0); for (int t = 0; t < kTypeCount; ++t) if (isUnit(t)) x32::m32(objectOf(t, i) + 0x360) = objectOf(kTypeHullLooks, i); }
    x32::m32(0xF876A4) = std::bit_cast<u32>(r.number(0, 200));
    x32::m32(0xF876B0) = static_cast<u32>(r.below(400));
    x32::m32(0xE188DC) = objectOf(kTypeSubmarine, r.below(kObjects));
    for (u32 i = 0; i < 3; ++i) x32::m32(0xF874BC + 4 * i) = r.chance(80) ? objectOf(0, static_cast<s32>(i)) : 0;
    x32::m32(0xF874F0) = objectOf(0, 0) + 0x40; x32::m32(0xF874F4) = static_cast<u32>(r.below(4));                         // zones
    for (u32 i = 0; i < 4; ++i) x32::m32(objectOf(0, 0) + 0x40 + 4 * i) = objectOf(0, static_cast<s32>(i % 3));
    std::memcpy(before.data(), x32::gp(worldFirst), before.size());
}
std::string changes(bool withoutTables) {
    std::string text;
    int shownWords = 0;
    for (u32 i = 0; i + 4 <= before.size(); i += 4) {
        u32 old;
        std::memcpy(&old, before.data() + i, 4);
        const u32 now = x32::m32(worldFirst + i);
        if (withoutTables && now >= 0xCE0000 && now < 0xD40000) continue;         // a destructor of the exe writes the tables of each class
        if (now == old || ++shownWords > 60) continue;
        text += "[" + value(worldFirst + i) + "= " + (value(now) == "? " ? say("%X", now) : value(now)) + "] ";
    }
    return text;
}

// ---- one function
bool isNew(const CaseRow& row) { return !std::strncmp(row.name, "construct", 9); }
std::string runCase(const CaseRow& row, Run& run, Random& r) {
    start();                                                              // here, because the heap of the game is open only during a case
    tested = row.address;
    makeWorld(r);
    std::vector<Word> arguments;
    const int count = static_cast<int>(std::strlen(row.kinds));
    for (int i = 0; i < count; ++i) {
        const int type = row.types[i];
        switch (row.kinds[i]) {
        case 'p': {
            const s32 number = i == 0 ? 0 : r.below(kObjects);
            const bool isNull = i != 0 && r.chance(10);
            const u32 object = objectOf(type, number);
            if (i == 0 && isNew(row)) { std::memset(x32::gp(object), 0, places[type].size); std::memset(before.data() + (object - worldFirst), 0, places[type].size); }
            arguments.emplace_back(isNull ? 0u : object);
            break;
        }
        case 'V': arguments.emplace_back(objectOf(type, 0) + static_cast<u32>(row.part)); break;
        case 'f': arguments.emplace_back(std::bit_cast<float>(anyFloat(r))); break;
        case 'g': arguments.emplace_back(std::fabs(std::bit_cast<float>(anyFloat(r)))); break;                        // seconds
        case 'b': arguments.emplace_back(static_cast<u32>(r.below(2))); break;
        case 'k': arguments.emplace_back(static_cast<u32>(r.below(4))); break;                       // a category
        case 'c': arguments.emplace_back(wordText(r)); break;
        case 's': { u32* s = fresh<u32>(2); s[1] = wordText(r); s[0] = static_cast<u32>(std::strlen(x32::gp<char>(s[1]))); arguments.emplace_back(addressOf(s)); break; }
        default: arguments.emplace_back(anyWhole(r)); break;
        }
    }
    if (row.address == 0x82A920) arguments[3] = Word(objectOf(row.types[1], 0) + 12u * static_cast<u32>(1 + r.below(4))), arguments[1] = Word(objectOf(row.types[1], 0));      // a list that is not empty
    if (row.address == 0x74E860) x32::m32(objectOf(row.types[0], 0) + 0x14) = 3, std::memcpy(before.data(), x32::gp(worldFirst), before.size()), arguments[1] = Word(static_cast<u32>(r.below(4)));
    if (row.address == 0x804150 || row.address == 0x8040E0) arguments[1] = Word(objectOf(row.types[1], 1));
    if (row.address == 0x8040E0) arguments[2] = Word(objectOf(kTypeReportNode, 1)), x32::m32(objectOf(row.types[1], 1)) == 0 ? void(makeList(objectOf(row.types[1], 1), 1, 0, r)) : void();
    const Word self = count > 0 ? arguments[0] : Word(0u), second = row.convention == 1 && count > 1 ? arguments[1] : Word(0u);
    const size_t skip = std::min<size_t>(arguments.size(), row.convention == 1 ? 2 : row.convention == 2 ? 0 : 1);
    Word rest[10] = {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    const size_t n = std::min<size_t>(arguments.size() - skip, 10);
    for (size_t i = 0; i < n; ++i) rest[i] = arguments[skip + i];
    startNotes(r.next());
    shown.clear();
    steps = 0;
    lastShown.clear();
    switch (static_cast<int>(n) > row.words ? n : static_cast<size_t>(row.words)) {
    case 0: run(row.address, self, {}, second); break;
    case 1: run(row.address, self, {rest[0]}, second); break;
    case 2: run(row.address, self, {rest[0], rest[1]}, second); break;
    case 3: run(row.address, self, {rest[0], rest[1], rest[2]}, second); break;
    case 4: run(row.address, self, {rest[0], rest[1], rest[2], rest[3]}, second); break;
    case 6: run(row.address, self, {rest[0], rest[1], rest[2], rest[3], rest[4], rest[5]}, second); break;
    case 7: run(row.address, self, {rest[0], rest[1], rest[2], rest[3], rest[4], rest[5], rest[6]}, second); break;
    case 10: run(row.address, self, {rest[0], rest[1], rest[2], rest[3], rest[4], rest[5], rest[6], rest[7], rest[8], rest[9]}, second); break;
    default: run(row.address, self, {rest[0], rest[1], rest[2], rest[3], rest[4]}, second); break;
    }
    std::string text = "-> ";
    if (row.result == 'f') text += about(static_cast<float>(run.number));
    else if (row.result == 'b') text += say("%d ", run.result & 0xFF);
    else if (row.result != 'v') text += value(run.result);
    return text + shown + changes(!std::strncmp(row.name, "destruct", 8));
}
void runAll() {
    quickReset = resetGlobals = true;
    closeness = 2e-3f;
    static const CaseRow* current;
    quiet = true;
    compare("start", 0, 1, [](Run&, Random& r) { start(); makeWorld(r); return std::string("ready"); });
    quiet = false;
    const char* module = std::getenv("MODULE");                           // MODULE=ship_helm or ONLY=80DA00: one of them
    const char* only = std::getenv("ONLY");
    const u32 address = only ? static_cast<u32>(std::strtoul(only, nullptr, 16)) : 0;
    for (const CaseRow& row : kCases) {
        if (module && std::strcmp(module, row.module)) continue;
        if (address && address != row.address) continue;
        current = &row;
        compare(row.name, row.address, row.address == 0x827A40 ? 12 : std::strstr("ship_hits ship_updates ship_motion ship_setup", row.module) ? 400 : 60, [](Run& run, Random& r) { return runCase(*current, run, r); });
    }
}
Group group("ships", runAll);
}  // namespace ships_test
