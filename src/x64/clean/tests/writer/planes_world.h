// planes_world.h - a made-up world for own/planes: three planes in a squadron, their class, a ship, the game with its lists.
// What the functions call goes to note takers (notes.h); each is one line: address, name, what it is asked, what it answers.
//   asked: s = object in ecx, d = edx, then the stack: p word or pointer, b byte, f float, v Vec3*, n text, t target, m message, o place for a result (not said)
//   answer: - nothing, x any, q yes or no, f number, u a unit, anything else: see answerOf()
#pragma once
#include "notes.h"
#include "../../own/planes/air_base.h"

namespace game::planes::test_world {
using namespace test;
constexpr int kPlanes = 3, kNodes = 8, kCrowd = 24;
struct Thing { u32 table; u32 words[0x4BF]; };                               // large enough for every unit
struct World {
    Thing plane[kPlanes], squadron, ship, other, part[4];
    PlaneClass cls[2];
    Dynamics dynamics[kPlanes];
    u8 actuators[kPlanes][0x80];
    Site site[2];
    u8 airOps[2][0x100], deck[0x100], game[0x7200], map[0x700], tuning[0x700], director[0x200], neighbours[0x40], holder[2][0x80], hud[0x200], skill[0x20], launch[0x40], parent[0x40], body[2][0x80], player[8][0x40];
    ai::UnitNode nodes[kNodes];
    u8 pilot[kPlanes][0x100];
    Ref<void> tasks[kPlanes];
    u32 task[0x10], node[2][0x40];
    ai::Target target;
    u8 loose[0x100], hit[0x40], peer[0x10], sent[0x84];                      // places for arguments
    Vec3 in[2], out;
    float numbers[4];
    Matrix matrix[2];
    u32 zone[4];
    u32 recordList[3];
    Slot slots[4];
    Holder holders[3];
    HolderList holderList;
    u32 reader[4], property[2][4], found[8], plan[8];
    Landing landing;
    QueuedSquadron queued;
    u32 numbered[16][4];
    u32 camera[4], news[16];
    u32 engine[4][0x10], engineList[4], effect[4][4], surface[0x14], wanderer[0x10], loop[2][0x11], trail[6][4], looseEffects[4], model[2][0x60], body3D[4], oldText[8], rack[4][4], rackList[4];
    Vec3 points[12];
    Box box;
    u8 view[0x200];
    u32 path[4];
    Ref<Unit> nearby[3][8];
    u8 neighbourhood[0x100], neighbourOwner[0x40];
    ai::UnitNode planeNodes[kPlanes];
    Vector<Ref<Unit>> list;
    char names[2][16];
    u8 spot[2][0xC0], fieldPath[0x10], runway[0x30];                         // the spots of an airfield and of a carrier
    Ref<Plane> spotUsers[8];
    u32 shipClass[0x240], hangars[3][3];
    Vec3 takenBy;
    u32 lock[0x10];
    ai::UnitNode crowd[kCrowd];
    Ref<Unit> manyNearby[3][kCrowd];
    u32 stockDebt;                                                          // so often less than nothing is left
    u32 loadout[2], loadNode[3][3], load[3][3];                              // what a plane can carry
};
inline World* world = nullptr;
inline bool posesAreOld = false;
struct Tables { u32 unit[160], part[160], mode[20], task[20], deck[20], node[20], skill[20], launch[20], director[20], base[20], reader[20], spot[8], site[20], camera[80], news[8], engine[8], effect[2], slot[2], body3D[20], cls[8], hud[8], path[8], order[8]; };
inline Tables* tables = nullptr;

struct Callee { u32 address; const char* name; const char* asked; char answer; };
inline Plane* planeAt(int i) { return reinterpret_cast<Plane*>(&world->plane[i]); }
inline Squadron* squadron() { return reinterpret_cast<Squadron*>(&world->squadron); }
inline Unit* unitOf(Thing& t) { return reinterpret_cast<Unit*>(&t); }

inline void leaveWith(Cpu& c, char kind, u32 hash, int words) {
    World& w = *world;
    switch (kind) {
    case 'f': leaveStubFloat(c, words, static_cast<float>(static_cast<int>(hash % 2000) - 600) * 0.05f); return;
    case 'h': leaveStubFloat(c, words, static_cast<float>(hash % 1000) * 0.001f); return;                     // a share
    case 'q': leaveStub(c, words, (hash & 0xFFFFFF00) | (hash >> 8 & 1)); return;
    case 'i': leaveStub(c, words, hash >> 8 & 3); return;                                                      // a small number
    case 'u': leaveStub(c, words, hash % 4 == 0 ? 0 : hash % 4 == 1 ? addressOf(&w.ship) : addressOf(&w.other)); return;
    case 'T': leaveStub(c, words, addressOf(&w.target)); return;
    case '=': leaveStub(c, words, c.ecx); return;
    case 'y': leaveStub(c, words, hash % 5 == 0 ? 0 : addressOf(w.points)); return;
    case 'z': leaveStub(c, words, hash % 5 == 0 ? 0 : addressOf(w.path)); return;
    case 'l': leaveStub(c, words, addressOf(&w.path[2])); return;
    case 'o': { static constexpr u32 orders[] = {::game::exe::var::planes::orderCancel, ::game::exe::var::planes::orderCancel, ::game::exe::var::ai::stopOrder, ::game::exe::var::orders, ::game::exe::var::attackMoveOrder, ::game::exe::var::returnToBaseOrder, ::game::exe::var::ship::moveCommand}; leaveStub(c, words, orders[hash % 7]); return; }
    case 'N': leaveStub(c, words, hash % 5 == 0 ? 0 : addressOf(w.node[hash & 1])); return;
    case 'I': leaveStub(c, words, hash % 5 == 0 ? 0 : addressOf(w.fieldPath)); return;
    case 'k': leaveStub(c, words, addressOf(w.fieldPath)); return;
    case 'm': leaveStub(c, words, addressOf(&w.matrix[0])); return;
    case 'U': leaveStub(c, words, hash % 4 == 0 ? 0 : addressOf(&w.part[hash % 3])); return;
    case '9': leaveStub(c, words, hash % 3 == 0 ? 9 : 2); return;
    case 'W': leaveStubFloat(c, words, static_cast<float>(hash % 100)); return;
    case 'G': leaveStub(c, words, addressOf(w.tuning)); return;
    case 'A': leaveStub(c, words, addressOf(w.airOps[0])); return;
    case 'B': leaveStub(c, words, addressOf(w.body[hash & 1])); return;
    case '5': { static constexpr u32 hits[] = {0, 1, 2, 2, 4}; leaveStub(c, words, hits[hash % 5]); return; }
    case '3': leaveStub(c, words, addressOf(w.loadout)); return;
    case 't': leaveStub(c, words, addressOf(w.points)); return;
    case 'C': leaveStub(c, words, addressOf(&w.cls[hash & 1])); return;
    case 'd': leaveStub(c, words, hash & 2 ? addressOf(w.director) : 0); return;
    case 'P': leaveStub(c, words, hash % 8 == 0 ? 0 : addressOf(w.property[hash & 1])); return;
    case 'O': { static constexpr u32 orders[] = {::game::exe::var::ai::returnToMap, ::game::exe::var::attackMoveOrder, ::game::exe::var::ai::followPath, ::game::exe::var::ai::moveOrder, 0}; leaveStub(c, words, orders[hash % 5]); return; }
    default: leaveStub(c, words, hash);
    }
}
inline std::string sayVec(const Vec3& v) { return about(v.x) + about(v.y) + about(v.z); }
inline std::string sayMessage(const u8* m) {
    std::string text = say("kind %X table %X ", m[0x10], x32::m32(addressOf(m)));
    if (m[0x10] == 0xC7) return text + say("%X", *reinterpret_cast<const game::u16*>(m + 0x20));
    if (m[0x10] == 0x57 || m[0x10] == 0x84) return text;
    if (m[0x10] == 0x89) return text + say("%X", m[0x20]);
    if (m[0x10] == 0x82) return text + say("%X %X %X %X", m[0x20], m[0x24], *reinterpret_cast<const game::u16*>(m + 0x28), m[0x2C]);
    if (m[0x10] == 0x88) return text + say("%X %X %X", m[0x20], m[0x21], m[0x24]);
    if (m[0x10] == 0x97) return text + say("%X %X %X", m[0x20], m[0x21], *reinterpret_cast<const u32*>(m + 0x24));
    const int from = m[0x10] == 0xBE ? 0x1C : 0x20, end = m[0x10] == 0x50 || m[0x10] == 0xBE ? from + 4 : m[0x10] == 0xC3 ? 0x24 : m[0x10] == 0xCC ? 0x28 : 0x3C;
    if (m[0x10] == 0xC3) return text + say("%X %X", m[0x20], m[0x21]);
    for (int i = from; i < end; i += 4) text += say("%X ", x32::m32(addressOf(m) + static_cast<u32>(i)));
    return text;
}
inline void noteCallee(Cpu& c, const Callee& f) {
    std::string text = f.name;
    text += "(";
    int words = 0;
    for (const char* a = f.asked; *a; ++a) {
        if (*a == 's') { text += nameOf(c.ecx) + " "; continue; }
        if (*a == 'd') { text += nameOf(c.edx) + " "; continue; }
        if (*a == 'c') { text += say("%X %X ", c.ecx & 0xFF, c.edx & 0xFF); continue; }
        if (*a == 'D') { text += sayVec(*x32::gp<Vec3>(c.edx)); continue; }
        const u32 word = argument(c, ++words);
        switch (*a) {
        case 'b': text += say("%X ", word & 0xFF); break;
        case 'f': text += about(std::bit_cast<float>(word)); break;
        case 'v': text += word ? sayVec(*x32::gp<Vec3>(word)) : "0 "; break;
        case 'n': text += word ? std::string(x32::gp<char>(word)) + " " : "0 "; break;
        case 't': { const auto* t = x32::gp<ai::Target>(word); text += say("target %d %d %d %s ", t->isUnit, t->isPlace, t->unitId, nameOf(t->unit.address).c_str()) + sayVec(t->place); break; }
        case 'M': { const auto* m = x32::gp<Matrix>(word); text += sayVec(m->right.v) + sayVec(m->up.v) + sayVec(m->front.v) + sayVec(m->place.v); break; }
        case '*': text += nameOf(x32::m32(word)) + " "; break;
        case 'L': { const u32 count = x32::m32(word + 0xC0); text += say("lines %d ", count); for (u32 i = 0; i < 2 * count && i < 16; ++i) text += sayVec(x32::gp<Vec3>(word)[i]); break; }
        case 'N': text += std::string(x32::gp<String>(word)->text()) + " "; break;
        case 'm': text += sayMessage(x32::gp<u8>(word)); break;
        case 'o': break;
        default: text += nameOf(word) + " ";
        }
    }
    const size_t asked = text.find('~');                                     // the answer must not hang on the last digit of a number
    if (f.name[0] != '!' && !(f.address == ::game::exe::fn::node::setVisibility && c.ecx == 0)) answer(text + ")");                               // ! = a question that changes nothing: whether it is asked at all does not matter
    u32 steady = seed;
    for (char letter : asked == std::string::npos ? text : text.substr(0, asked)) steady = (steady ^ static_cast<u8>(letter)) * 0x01000193;
    steady ^= steady >> 13; steady *= 0x5bd1e995; steady ^= steady >> 15;
    if (f.answer == 'V') { auto* v = x32::gp<Vec3>(argument(c, 1)); *v = {static_cast<float>(steady % 90) - 45.0f, static_cast<float>(steady >> 8 & 7), static_cast<float>(steady >> 12 & 127) - 40.0f}; leaveStub(c, words, argument(c, 1)); return; }
    if (f.answer == 'M') { const u32 to = c.ecx; for (u32 i = 0; i < 0x3C; i += 4) x32::m32(to + i) = 0; x32::m32(to) = steady & 0xFFFF; x32::m8(to + 0x10) = 0x84; leaveStub(c, words, to); return; }
    if (f.answer == 'S') { const u32 to = argument(c, 1); x32::m32(to) = steady >> 4 & 7; x32::m32(to + 4) = steady >> 8 & 7; if (world->stockDebt) { --world->stockDebt; x32::m32(to) = static_cast<u32>(-2); } leaveStub(c, words, to); return; }
    if (f.answer == 'X') { const float a = static_cast<float>(steady % 628) * 0.01f; Matrix m = Matrix::of({turnFromAngles(0, a, 0), {static_cast<float>(steady >> 8 & 63), 5.0f + static_cast<float>(steady >> 14 & 63), 7.0f}}); std::memcpy(x32::gp<Matrix>(argument(c, 1)), &m, sizeof m); leaveStub(c, words, argument(c, 1)); return; }
    if (f.answer == 'v') { auto* v = x32::gp<Vec3>(argument(c, 2)); *v = {static_cast<float>(steady % 90), static_cast<float>(steady >> 8 & 31) - 5.0f, 3.0f}; leaveStub(c, words, argument(c, 2)); return; }
    if (f.answer == 'w' || f.answer == 'b') { const u32 to = f.answer == 'w' ? c.ecx : argument(c, 1); for (u32 i = 0; i < 0x1C; i += 4) x32::m32(to + i) = 0; x32::m32(to) = steady % 4 == 0 ? 0 : ::game::exe::var::ship::moveCommand; x32::m32(to + 0xC) = 0x42000000; leaveStub(c, words, to); return; }
    if (f.answer == 'Z') { if (argument(c, 1)) x32::gp<float>(argument(c, 1))[0] = static_cast<float>(steady >> 8 & 2047); leaveStub(c, words, steady % 5 == 0 ? 0 : addressOf(&world->holders[steady % 3])); return; }
    if (f.answer == 'H') { if (argument(c, 2)) x32::gp<float>(argument(c, 2))[0] = static_cast<float>(steady >> 8 & 2047); leaveStub(c, words, steady >> 4 & 1); return; }
    if (f.answer == 'J') { auto* v = x32::gp<float>(argument(c, 1)); v[0] = v[1] = v[2] = 1.0f; v[3] = static_cast<float>(steady >> 8 & 3); leaveStub(c, words, argument(c, 1)); return; }
    if (f.answer == 'Q') { auto* t = x32::gp<ai::Target>(c.ecx); *t = world->target; leaveStub(c, words, c.ecx); return; }
    if (f.answer == 'e') { x32::m32(c.ecx) = x32::m32(c.ecx + 4) = 0; leaveStub(c, words, c.ecx); return; }
    if (f.answer == '7') { leaveStub(c, words, addressOf(&world->squadron)); return; }
    if (f.answer == '0') { leaveStub(c, 0, 0); return; }
    if (f.answer == 'j') { auto* v = x32::gp<float>(argument(c, 1)); v[0] = v[1] = v[3] = 1.0f; v[2] = static_cast<float>(steady >> 8 & 3) - 0.5f; leaveStub(c, words, argument(c, 1)); return; }
    if (f.answer == 'K') { const u32 made = steady % 4; x32::m32(c.ecx) = addressOf(world->effect[made]); ++world->effect[made][1]; leaveStub(c, words, c.ecx); return; }
    if (f.answer == '1') { leaveStub(c, words, argument(c, 1)); return; }
    if (f.answer == 'F') { auto* to = x32::gp<u32>(argument(c, 2)); if (steady & 256) { to[0] = steady >> 12 & 0xFFFF; to[1] = to[2] = std::bit_cast<u32>(0.25f); to[3] = steady >> 4 & 0x101; to[4] = 1 + (steady >> 20 & 3); } leaveStub(c, words, steady >> 8 & 1); return; }
    if (f.answer == 'E') { auto* v = x32::gp<Vec3>(argument(c, 1)); *v = {1.0f, static_cast<float>(steady & 63), 3.0f}; x32::m32(argument(c, 1) + 12) = steady >> 8 & 1; leaveStub(c, words, argument(c, 1)); return; }
    if (f.answer == 'R') { auto* t = x32::gp<ai::Target>(argument(c, 1)); *t = world->target; t->isPlace = steady >> 9 & 1; leaveStub(c, words, argument(c, 1)); return; }
    leaveWith(c, f.answer, steady, words);
}
template <const auto& TABLE, size_t I> void noteEntry(Cpu& c) {
    const u32 ecx = c.ecx;
    noteCallee(c, TABLE[I]);
    if (TABLE[I].address == ::game::exe::fn::planes::numberPlanes) c.ecx = ecx;               // the exe counts on it
}
template <const auto& TABLE, class USE, size_t... I> void eachEntry(USE use, std::index_sequence<I...>) { (use(TABLE[I], &noteEntry<TABLE, I>), ...); }
template <const auto& TABLE, class USE> void eachEntry(USE use) { eachEntry<TABLE>(use, std::make_index_sequence<std::size(TABLE)>()); }

// ---- virtual functions: address = number in the table
inline constexpr Callee kUnitSlots[] = {
    {3, "setName", "sNp", '-'}, {34, "setPose", "sM", '-'}, {11, "setParty", "spp", '-'}, {110, "restoreHangar", "s", '-'}, {106, "checkLosses", "s", '-'}, {129, "onOpened", "sp", '-'}, {130, "onClosed", "sp", '-'}, {61, "setInvincible", "sf", '-'},
    {4, "end", "s", '-'}, {111, "addRounds", "sp", '-'}, {119, "stepDamage", "sf", '-'}, {122, "fire", "sb", '-'}, {127, "fireAll", "sb", '-'}, {134, "loadOf", "sp", 'U'}, {15, "setSpeed", "sf", '-'}, {43, "setParent", "sp", '-'}, {54, "afterPlacing", "s", '-'}, {55, "leaderPlaced", "sf", '-'}, {101, "die", "sNp", '-'}, {123, "stepAsUnit", "sf", '-'}, {130, "deathMessage", "sp", '-'}, {10, "description", "s", 'x'}, {11, "place", "sv", '-'}, {13, "velocity", "so", 'V'}, {14, "speed", "s", 'f'}, {16, "shown", "sp", '-'}, {20, "!heading", "s", 'h'},
    {23, "isKind", "sp", 'q'}, {28, "destroy", "sp", '-'}, {47, "class", "s", 'x'}, {50, "headingRaw", "s", 'f'}, {59, "hit", "sp", '-'}, {74, "skill", "sp", '-'}, {75, "bot", "s", 'x'},
    {82, "role", "spp", '-'}, {83, "shareRoles", "sppp", '-'}, {90, "knowsOrder", "sn", 'q'}, {93, "order", "s", 'O'}, {94, "target", "so", 'R'}, {69, "!director", "s", 'd'}, {107, "damage", "sf", '-'}, {132, "holds", "spp", 'q'}};
inline constexpr Callee kPartSlots[] = {{127, "isWorking", "s", 'q'}};      // differs from the other units
inline constexpr Callee kModeSlots[] = {{14, "isFlying", "s", 'q'}};
inline constexpr Callee kTaskSlots[] = {{3, "about", "so", '-'}, {7, "mayStop", "s", 'q'}, {8, "isDone", "s", 'q'}};
inline constexpr Callee kDeckSlots[] = {{9, "lands", "sp", '-'}, {10, "leaves", "sp", '-'}, {16, "spotFor", "sop", 'X'}, {18, "afterLanding", "s", '-'}, {3, "readDeck", "sp", '-'}, {6, "deckIsFree", "s", 'q'}, {17, "endOfDeck", "so", 'V'}};
inline constexpr Callee kClassSlots[] = {{6, "classIs", "sp", 'q'}};
inline constexpr Callee kHudSlots[] = {{4, "openPage", "spp", '-'}};
inline constexpr Callee kPathSlots[] = {{2, "points", "s", 'x'}, {5, "nextPoint", "s", 'i'}, {7, "skipPoint", "s", '-'}};
inline constexpr Callee kOrderSlots[] = {{3, "sortOfOrder", "s", 'i'}};
inline constexpr Callee kDirectorSlots[] = {{13, "mayOrder", "sp", 'q'}, {6, "targetOfOrder", "s", 'u'}};
inline constexpr Callee kBaseSlots[] = {{4, "deckWidth", "s", 'f'}};
inline constexpr Callee kSpotSlots[] = {{2, "stepMotion", "sf", '-'}, {3, "moved", "s", '-'}};
inline constexpr Callee kSiteSlots[] = {{15, "standsOnLift", "sp", 'q'}, {19, "baseOfSite", "s", 'A'}};
inline constexpr Callee kCameraSlots[] = {{69, "eye", "so", 'X'}};
inline constexpr Callee kNewsSlots[] = {{1, "about", "s", 'u'}, {3, "isMessage", "sp", 'q'}};
inline constexpr Callee kEngineSlots[] = {{1, "restart", "sb", '-'}, {2, "reset", "s", '-'}, {3, "stop", "s", '-'}, {4, "step", "sff", '-'}, {5, "turn", "sf", '-'}, {6, "blend", "s", '-'}};
inline constexpr Callee kSlotSlots[] = {{0, "endSlot", "sp", '-'}};
inline constexpr Callee kEffectSlots[] = {{0, "deleted", "s", '-'}};
inline constexpr Callee kBodySlots[] = {{18, "ball", "s", 't'}};
inline constexpr Callee kReaderSlots[] = {{1, "openGroup", "spp", '-'}, {2, "closeGroup", "s", '-'}};
inline constexpr Callee kNodeSlots[] = {{11, "placeNode", "sv", '-'}, {14, "poseNode", "sM", '-'}};
inline constexpr Callee kSkillSlots[] = {{6, "setSkill", "sp", '-'}};
inline constexpr Callee kLaunchSlots[] = {{4, "endTask", "s", '-'}};

template <const auto& TABLE> void fillTable(u32* table) { eachEntry<TABLE>([table](const Callee& f, x32::Fn body) { table[f.address] = addressFor(body); }); }
void replaceCallees();                                                       // in planes_test.cpp: the list of functions by address

inline void makeTables() {
    tables = fresh<Tables>();
    fillTable<kUnitSlots>(tables->unit); fillTable<kUnitSlots>(tables->part); fillTable<kPartSlots>(tables->part); fillTable<kModeSlots>(tables->mode); fillTable<kTaskSlots>(tables->task); fillTable<kDeckSlots>(tables->deck);
    fillTable<kNodeSlots>(tables->node); fillTable<kSkillSlots>(tables->skill); fillTable<kLaunchSlots>(tables->launch);
    fillTable<kDirectorSlots>(tables->director); fillTable<kBaseSlots>(tables->base); fillTable<kReaderSlots>(tables->reader);
    fillTable<kClassSlots>(tables->cls); fillTable<kHudSlots>(tables->hud); fillTable<kPathSlots>(tables->path); fillTable<kOrderSlots>(tables->order);
    fillTable<kSpotSlots>(tables->spot); fillTable<kSiteSlots>(tables->site); fillTable<kEngineSlots>(tables->engine); fillTable<kEffectSlots>(tables->effect); fillTable<kSlotSlots>(tables->slot); fillTable<kBodySlots>(tables->body3D); fillTable<kCameraSlots>(tables->camera); fillTable<kNewsSlots>(tables->news);
    replaceCallees();
}

// ---- the world
inline Vec3 anyVec(Random& r, float size) { return {r.number(-size, size), r.number(-size, size), r.number(-size, size)}; }
inline Matrix anyPose(Random& r) { return Matrix::of({turnFromAngles(r.number(-1.2f, 1.2f), r.number(-3, 3), r.number(-2, 2)), {r.number(-900, 900), r.number(2, 900), r.number(-900, 900)}}); }
inline void makeUnit(Thing& thing, Random& r) {
    for (u32& word : thing.words) word = word * 0 + std::bit_cast<u32>(r.number(-1, 1));
    Unit* u = unitOf(thing);
    thing.table = addressOf(tables->unit);
    u->side = r.below(2);
    u->inWorld = r.chance(75); u->dead = r.chance(20); u->removed = r.chance(10); u->dying = r.chance(10); u->unknown05F = r.chance(20);
    at<u8>(u, 0x61) = r.chance(20);
    const Matrix pose = anyPose(r);
    at<Matrix>(u, 0x74) = at<Matrix>(u, 0xCC) = pose;
    at<Matrix>(u, 0x110) = inverseOf(pose);
    at<u8>(u, 0xC8) = at<u8>(u, 0x10C) = 1;
    at<u32>(u, 0x30) = addressOf(world->map);
    at<u32>(u, 0x3C) = at<u32>(u, 0x44) = at<u32>(u, 0x48) = 0;
    at<float>(u, 0x150) = r.number(-1, 1);
    at<u32>(u, 0x174) = r.next();
    at<s32>(u, 0x1AC) = r.chance(40) ? kNobody : r.below(8);
    at<s32>(u, 0x1B0) = r.chance(40) ? kNobody : r.below(8);
    at<u8>(u, 0x184) = r.chance(10);
    at<u32>(u, 0x310) = addressOf(tables->spot);
}
inline void makeClass(PlaneClass& c, Random& r) {
    auto* words = reinterpret_cast<float*>(&c);
    for (size_t i = 0; i < sizeof c / 4; ++i) words[i] = r.number(0, 1);
    c.number = r.below(100); c.engineCount = 1 + r.below(4);
    c.thrust = r.number(3, 30); c.pitchWeathercock = r.number(0.2f, 2); c.yawWeathercock = r.number(0.2f, 2); c.stallTurn = r.number(0.1f, 2);
    c.stallSpeed = r.number(20, 60); c.topSpeed = r.number(80, 220); c.cruiseSpeed = r.number(60, 120); c.travelSpeed = r.number(60, 120); c.hookOrWheels = r.chance(25) ? 0.0f : 5.0f; c.speedInLevelFlight = r.number(-10, 40);
    c.rollRate = r.number(0.2f, 3); c.pitchRate = r.number(0.2f, 1.5f); c.yawRate = r.number(0.1f, 1); c.rollGain = r.number(0.5f, 4); c.pitchGain = r.number(0.5f, 4); c.yawGain = r.number(0.5f, 4);
    c.pushShare = r.number(0.3f, 1); c.steepestTurn = r.number(0.2f, 1.2f); c.dragPerSpeed = c.thrust / c.topSpeed / c.topSpeed; c.turboThrust = r.number(1, 2);
    at<u8>(&c, 0x160) = r.chance(50);
}
inline void makePlane(int i, Random& r) {
    World& w = *world;
    makeUnit(w.plane[i], r);
    Plane* p = planeAt(i);
    setRef(p->cls, &w.cls[0]);
    p->pose = anyPose(r);
    p->controlMode = addressOf(tables->mode);
    if (r.chance(70)) p->sceneNode.address = addressOf(w.node[0]); else p->sceneNode.address = 0;
    p->unknown6DC.address = r.chance(50) ? addressOf(&w.other) : 0;
    setRef(p->modeClass, w.loose);
    p->cockpitNode.address = r.chance(85) ? addressOf(w.node[0]) : 0;
    p->cockpitParts.address = r.chance(85) ? addressOf(w.node[1]) : 0;
    p->state = r.below(8);
    for (u8* flag : {&p->isLanding, &p->unknown910, &p->isSwept, &p->wasReEquipped, &p->input.brakes, &p->input.turbo, &p->input.fires, &p->commandIsNew, &p->isCockpitShown, &p->kept.brakes, &p->isOnSite, &p->isInHangar,
                     &p->engineIsOn, &p->isCommitted, &p->spinsDown, &p->spinsRight, &p->spinsFlat, &p->hidesHits, &p->gearIsOut, &p->rammed, &p->isDownElsewhere, &at<u8>(p, 0x9C3), &at<u8>(p, 0x9CB)}) *flag = r.chance(50);
    for (u32 flag : {0x911u, 0xC02u, 0xC35u, 0xC40u, 0xC49u}) at<u8>(p, flag) = r.chance(flag == 0xC49u ? 15 : 50);
    p->stateSeconds = r.chance(50) ? r.number(0, 8) : r.number(0, 100);
    p->rackCount = r.below(4);
    for (int k = 0; k < 4; ++k) setRef(p->racks[k], unitOf(w.part[k]));
    at<u32>(p, 0x48) = r.chance(80) ? addressOf(&w.part[0]) : 0;
    p->squadron.address = r.chance(90) ? addressOf(&w.squadron) : 0;
    p->index = i;
    p->skill.address = r.chance(50) ? addressOf(w.skill) : 0;
    p->launchDelay = r.chance(50) ? r.number(0, 5) : -1.0f;
    p->site.address = r.chance(70) ? addressOf(&w.site[r.below(2)]) : 0;
    p->neighbours.address = r.chance(70) ? addressOf(w.neighbours) : 0;
    p->pilot.address = r.chance(75) ? addressOf(w.pilot[i]) : 0;
    setRef(p->actuators, reinterpret_cast<ActuatorSet*>(w.actuators[i]));
    p->rollTrim = r.number(-0.2f, 0.2f);
    p->kept.yawShare = r.chance(50) ? 1.0f : r.number(0, 2);
    p->deadSeconds = r.number(0, 3);
    p->commandTime = r.chance(50) ? 2.0f : 3.0f;
    p->headTurn = r.chance(30) ? 0.0f : r.number(-1, 1);
    p->headTilt = r.chance(30) ? 0.0f : r.number(-0.5f, 0.5f);

    FlightController& f = p->flight;
    setRef(f.plane, p); setRef(f.cls, &w.cls[0]); setRef(f.dynamics, &w.dynamics[i]);
    f.velocity = anyVec(r, 80); f.velocityBefore = anyVec(r, 80); f.localVelocity = {r.number(-5, 5), r.number(-5, 5), r.number(0, 140)}; f.spin = anyVec(r, 1); f.localSpin = anyVec(r, 1);
    f.speed = r.number(0, 90); f.isReset = r.chance(50); f.fallsDown = r.chance(50); f.turbo = r.chance(50); f.brakes = r.chance(50);
    f.mode = static_cast<FlightMode>(r.below(4));
    Dynamics& d = w.dynamics[i];
    for (float* v = &d.brake.x; v < reinterpret_cast<float*>(&d + 1); ++v) *v = r.number(-3, 3);
    d.table = 0;
    d.worldVelocity = f.velocity; d.velocity = {r.number(-5, 5), r.number(-5, 5), r.number(-10, 140)}; d.push = anyVec(r, 20); d.pushInWorld = anyVec(r, 20);
    d.kick = r.chance(70) ? Vec3{0, 0, 0} : anyVec(r, 5);
    d.groundUp = unit(Vec3{r.number(-0.2f, 0.2f), 1, r.number(-0.2f, 0.2f)}); d.touchesGround = r.chance(30); d.slidesAlong = r.chance(30); d.groundSeconds = r.chance(60) ? 0.0f : r.number(0, 1);
    d.heldSeconds = r.chance(60) ? 0.0f : r.number(0, 0.9f); d.catapultSeconds = r.chance(70) ? -1.0f : r.number(0, 2); d.catapultSpeed = r.number(20, 50);

    auto* a = reinterpret_cast<ActuatorSet*>(w.actuators[i]);
    a->isMoving = 0;
    for (Actuator* part : {&a->gear, &a->wings}) { part->exists = r.chance(80); part->isOut = r.chance(50); part->place = r.chance(40) ? 0.0f : r.chance(60) ? 1.0f : 0.5f; part->isMoving = r.chance(20); }
    w.actuators[i][0x60] = r.chance(70); at<float>(w.actuators[i], 0x64) = r.chance(60) ? 1.0f : 0.5f;
    auto* pilot = reinterpret_cast<TaskStack*>(w.pilot[i]);
    setRef(pilot->tasks, &w.tasks[i]);
    pilot->count = r.below(3);
    at<u32>(pilot, 0x98) = addressOf(&w.other); at<u32>(pilot, 0x98 + 0x1C) = r.chance(50) ? addressOf(&w.other) : 0;
    w.tasks[i].address = r.chance(80) ? addressOf(w.task) : 0;
    PoseHistory& h = p->history;
    h.pose = anyPose(r); h.isNew = r.chance(30); h.time = r.chance(20) ? -1.0f : r.number(0, 1); h.plane.address = r.chance(90) ? addressOf(p) : 0;
    for (Follower* one : {&h.yaw, &h.pitch, &h.roll, &h.power}) *one = {r.number(-1, 1), -1.0f, 1.0f, r.number(-2, 2), r.number(0.5f, 3), r.number(1, 9)};
}
inline void makeBase(int i, Random& r) {
    World& w = *world;
    auto* b = reinterpret_cast<AirBase*>(w.airOps[i]);
    at<u32>(b, 0) = addressOf(tables->base);
    setRef(b->deck, w.deck); b->owner.address = r.chance(85) ? addressOf(&w.ship) : 0;
    b->isClosed = r.chance(10); b->isBlocked = r.chance(10); b->takes = r.below(4); b->starting.address = r.chance(40) ? addressOf(&w.squadron) : 0;
    b->mostPlanes = 4 + r.below(20); b->orderA = r.chance(50); b->orderB = r.chance(50); b->orderNumber = r.below(3);
    b->startQueue.construct(); b->stock.construct(); b->returned.construct(); b->refused.construct(); b->ready.construct();
    for (int n = r.below(4); n > 0; --n) b->startQueue.append(r.below(4));
    for (int n = r.below(3); n > 0; --n) b->stock.append({{addressOf(&w.cls[n - 1])}, r.below(20), r.below(6)});
    Unit* groups[] = {squadron(), unitOf(w.other), unitOf(w.ship)};
    const auto anyGroup = [&] { return Ref<Squadron>{addressOf(groups[r.below(3)])}; };
    for (int n = r.below(3); n > 0; --n) b->returned.append(anyGroup());
    for (int n = r.below(3); n > 0; --n) b->refused.append(anyGroup());
    for (int n = r.below(3); n > 0; --n) b->ready.append(anyGroup());
    for (int n = r.below(4); n > 0; --n) b->landingQueue.append({anyGroup(), r.next(), r.below(5), r.number(-0.1f, 0.3f), r.number(0, 1)});
    b->landings.construct();
    for (int n = r.below(5); n > 0; --n) b->landings.append({{addressOf(planeAt(r.below(kPlanes)))}, r.number(0, 2), r.number(-1, 1), static_cast<u8>(r.below(2)), static_cast<u8>(r.below(2)), {}, 1 + r.below(4)});
    if (i != 0) return;
    setRef(b->slots, w.slots); b->slotCount = 4; at<s32>(b, 0x54) = r.chance(50) ? 4 : 5; if (r.chance(30)) b->slotCount = 3; setRef(b->holder, &w.holders[0]);
    for (Slot& s : w.slots) {
        s = {};
        s.unknown00 = addressOf(tables->slot);
        s.cls.address = r.chance(80) ? addressOf(&w.cls[r.below(2)]) : 0; s.planes = r.below(5); s.wantedPlanes = r.below(5); s.ordnance = r.below(6);
        s.squadron.address = r.chance(40) ? addressOf(groups[r.below(3)]) : 0; s.state = 1 + r.below(6); s.seconds = r.number(0, 3); s.startsLate = r.chance(30);
        s.target.address = r.chance(50) ? addressOf(&w.ship) : 0; setRef(s.base, b);
    }
}
inline void makeHolders(Random& r) {
    World& w = *world;
    for (int i = 0; i < 3; ++i) {
        Holder& h = w.holders[i];
        setRef(h.base, reinterpret_cast<AirBase*>(w.airOps[i & 1]));
        h.pose = anyPose(r); h.toLocal = inverseOf(h.pose); h.heading = r.number(0, 6); h.turnRate = r.chance(30) ? 0.0f : r.number(-0.1f, 0.1f); h.offset = anyVec(r, 20);
        h.touchdown = {r.number(0, 8), 0.5f, r.number(-90, 10)}; h.width = r.number(20, 900); h.length = r.number(100, 900);
        if (i > 0) { setRef(h.previous, &w.holders[i - 1]); setRef(w.holders[i - 1].next, &h); }
    }
    setRef(w.holderList.first, &w.holders[0]); setRef(w.holderList.last, &w.holders[2]); w.holderList.count = 3;
    global<HolderList>(::game::exe::var::planes::holders) = w.holderList;
    for (auto& p : w.property) { p[0] = 0; p[1] = r.chance(80) ? 6 : 1; p[2] = 0; p[3] = r.chance(80) ? addressOf(w.loose) : 0; }
    at<u32>(w.reader, 0) = addressOf(tables->reader); at<u32>(w.director, 0) = addressOf(tables->director);
    global<u32>(::game::exe::var::missionEvents) = addressOf(w.hud); global<u32>(::game::exe::var::mission::unitStock) = addressOf(w.map);
    w.landing = {{addressOf(planeAt(r.below(kPlanes)))}, r.number(0, 2), r.number(-1, 1), static_cast<u8>(r.chance(20)), 0, {}, 1 + r.below(4)};
    w.queued = {{addressOf(&w.squadron)}, 5, 1, 0.5f, 0.25f};
    for (u32 i = 0; i < 16; ++i) w.numbered[i][3] = addressOf(&w.plane[i % 3]);
    const u32 low[2] = {1, 8}, high[2] = {8, 16};
    std::memcpy(&global<u32>(::game::exe::var::planes::lowNumbers), low, 8); std::memcpy(&global<u32>(::game::exe::var::planes::highNumbers), high, 8);
    global<u32>(::game::exe::var::planes::lowNumbers + 0x48) = addressOf(w.numbered); global<u32>(::game::exe::var::planes::highNumbers + 0x48) = addressOf(w.numbered);
}
inline std::string sayBase(const AirBase& b) {                               // what lies on the heap
    std::string text = "queue ";
    for (s32 one : b.startQueue) text += say("%d ", one);
    text += say("(%d) stock ", b.startQueue.count);
    for (const StockItem& one : b.stock) text += nameOf(one.cls.address) + say(" %d %d ", one.planes, one.ordnance);
    for (const auto* list : {&b.returned, &b.refused, &b.ready}) { text += say("list %d ", list->count); for (const auto& one : *list) text += nameOf(one.address) + " "; }
    text += "waiting ";
    for (const QueuedSquadron& one : b.landingQueue) text += nameOf(one.squadron.address) + say(" %d ", one.place) + about(one.seconds) + about(one.wait);
    text += "landings ";
    for (const Landing& one : b.landings) text += nameOf(one.plane.address) + say(" %d %d %d ", one.isHeld, one.isRight, one.mode) + about(one.first) + about(one.second);
    return text;
}
// numbers of the flight model that lie in globals: plausible ones instead of the zeros the exe has before it reads its Lua files
inline void makeFlightNumbers(Random& r) {
    for (u32 at = 0xF872FC; at <= 0xF87410; at += 4) global<float>(at) = r.number(0.1f, 1.5f);
    const auto pair = [&](u32 from, u32 to, float low, float high) { global<float>(from) = low + r.number(0, 0.1f); global<float>(to) = high + r.number(0, 0.1f); };
    pair(::game::exe::var::planes::stallFrom, ::game::exe::var::planes::stallTo, 0.7f, 1.2f); pair(::game::exe::var::planes::authorityFrom, ::game::exe::var::planes::authorityTo, 0.3f, 1.2f); pair(::game::exe::var::planes::responseFrom, ::game::exe::var::planes::responseTo, 0.2f, 1.5f);
    pair(::game::exe::var::planes::taxiFrom, ::game::exe::var::planes::taxiTo, 5, 25); pair(::game::exe::var::planes::waterSlow, ::game::exe::var::planes::waterFast, 8, 25); pair(::game::exe::var::planes::diveFrom, ::game::exe::var::planes::diveTo, 0.1f, 1);
    pair(::game::exe::var::planes::waterUpTo, ::game::exe::var::planes::waterUpFrom, 0.3f, 0.9f); pair(::game::exe::var::planes::steepFrom, ::game::exe::var::planes::steepTo, -0.5f, 0.3f);
    global<float>(::game::exe::var::planes::tumbleLeast) = 1; global<float>(::game::exe::var::planes::tumbleMost) = 2;
}
template <class T> void setVector(void* place, T* first, s32 count) { at<u32>(place, 4) = addressOf(first); at<u32>(place, 8) = at<u32>(place, 12) = addressOf(first + count); }
inline void makeBodies(Random& r) {                                          // class data with lists, engines, effects
    World& w = *world;
    for (auto& e : w.effect) { e[0] = addressOf(tables->effect); e[1] = 1 + static_cast<u32>(r.below(2)); }
    const auto anyEffect = [&] { return r.chance(30) ? 0u : addressOf(w.effect[r.below(4)]); };
    for (Vec3& v : w.points) v = anyVec(r, 9);
    w.box = {{-r.number(1, 9), -r.number(1, 3), -r.number(1, 9)}, {r.number(1, 9), r.number(1, 3), r.number(1, 9)}};
    for (PlaneClass& c : w.cls) {
        setVector(&at<u8>(&c, 0x5B8), w.points, r.below(8)); setVector(&at<u8>(&c, 0x148), w.points + 4, 4);
        at<u32>(&c, 0x218) = anyEffect(); at<u32>(&c, 0x220) = anyEffect(); at<u32>(&c, 0x250) = addressOf(w.loop); at<s32>(&c, 0x254) = r.below(3);
        at<u32>(&c, 0x50) = addressOf(&w.box) - 0x28; at<u32>(&c, 0x94) = addressOf(w.rackList); at<s32>(&c, 0x98) = r.below(5); at<s32>(&c, 0x5A0) = r.below(2);
        c.dragPerSpeed *= 2; at<float>(&c, 0xA0) = r.number(5, 20);
        if (r.chance(5)) at<s32>(&c, 0x20C) = 0;
        if (r.chance(5)) at<float>(&c, 0x15C) = 0;
        if (r.chance(5)) at<float>(&c, 0x1F0) = 0;
        for (u32 one : {0x170u, 0x174u, 0x178u, 0x1BCu, 0x1C0u, 0x1C4u}) if (r.chance(30)) at<float>(&c, one) = 0;
        if (r.chance(30)) at<float>(&c, 0x198) = 0;
    }
    for (auto& l : w.loop) { l[0] = anyEffect(); *reinterpret_cast<Matrix*>(&l[1]) = anyPose(r); }
    for (auto& one : w.trail) one[0] = anyEffect();
    for (u32& one : w.looseEffects) one = anyEffect();
    for (int i = 0; i < 4; ++i) { w.rack[i][3] = static_cast<u32>(r.below(2)); w.rackList[i] = addressOf(w.rack[i]); at<s32>(&w.part[i], 0x38C) = r.below(4); }
    w.body3D[0] = addressOf(tables->body3D); w.model[0][0x58] = addressOf(w.model[1]); w.model[1][3] = addressOf(w.body3D);
    for (int i = 0; i < 4; ++i) {
        auto* f = reinterpret_cast<float*>(w.engine[i]);
        for (int k = 0; k < 16; ++k) f[k] = r.number(-1, 1);
        w.engine[i][0] = addressOf(tables->engine); w.engine[i][1] = anyEffect(); w.engine[i][2] = static_cast<u32>(r.below(2) | r.below(2) << 8);
        for (int k = 3; k < 9; ++k) w.engine[i][k] = k % 2 == 0 && r.chance(30) && k != 0 ? 0 : addressOf(w.node[r.below(2)]);
        w.engine[i][3] = w.engine[i][5] = w.engine[i][7] = addressOf(w.node[0]);
        w.engine[i][9] = addressOf(w.node[r.below(2)]); w.engine[i][10] = r.chance(40) ? 0 : addressOf(w.node[1]);
        if (r.chance(50)) w.engine[i][7] = addressOf(w.node[1]);
        f[11] = r.chance(50) ? 1.0f : -1.0f; f[12] = r.number(5, 40); f[13] = r.number(0, 1.2f); f[14] = f[15] = r.number(0, 6);
        w.engineList[i] = addressOf(w.engine[i]);
    }
    for (int i = 0; i < kPlanes; ++i) {
        Plane* p = planeAt(i);
        u8* e = &p->engines;
        at<u32>(e, 4) = addressOf(p); at<u32>(e, 8) = addressOf(w.engineList); at<s32>(e, 12) = r.below(5); at<u32>(e, 0xFC) = r.chance(70) ? 0 : 1;
        at<u32>(p, 0x360) = addressOf(w.model[0]);
        setVector(&at<u8>(p, 0xA3C), w.trail, r.below(4)); setVector(&at<u8>(p, 0xA4C), w.trail + 3, r.below(4));
        at<u32>(p, 0xA5C) = anyEffect(); at<u32>(p, 0xA30) = addressOf(w.looseEffects); at<s32>(p, 0xA34) = r.below(5);
        at<u32>(p, 0xE80) = r.chance(50) ? addressOf(w.loose) : 0; at<u32>(p, 0xC20) = r.below(2); at<u8>(p, 0xC25) = r.chance(30);
        at<float>(p, 0xA20) = 0.05f; at<float>(p, 0xA2C) = 0.07f;
        if (r.chance(60)) p->noContactSeconds = 0; if (r.chance(80)) at<u8>(p, 0x61) = 0;
        at<Matrix>(p, 0x924) = anyPose(r); at<float>(p, 0x924 + 0x34) = r.number(-3, 9);
        if (r.chance(50)) { at<float>(p, 0x100) = r.number(-5, 40); }
    }
    at<float>(w.view, 0x4C) = r.number(0.1f, 1);
    at<u32>(theGame(), 0x19FC) = addressOf(w.view);
    at<u32>(w.node[0], 0xAC) = at<u32>(w.node[1], 0xAC) = std::bit_cast<u32>(r.chance(80) ? 1.0f : 0.0f);
    w.surface[0] = 1; w.surface[1] = addressOf(w.node[0]); *reinterpret_cast<float*>(&w.surface[2]) = 0.5f; *reinterpret_cast<float*>(&w.surface[3]) = r.chance(30) ? 1.0f : r.number(-1, 1); *reinterpret_cast<Matrix*>(&w.surface[4]) = anyPose(r);
    setRef(reinterpret_cast<ai::UnitChain*>(w.map)[21].last, &w.nodes[2]);
}
inline void makeFlock(Random& r) {                                           // names, orders, neighbours
    World& w = *world;
    std::strcpy(w.names[0], "Kate|1"); std::strcpy(w.names[1], "Zero");
    for (int i = 0; i < kPlanes; ++i) {
        String& name = at<String>(planeAt(i), 0x154);
        name.construct();
        if (const int which = r.below(3); which < 2) { name.length = which == 0 ? 6 : 4; setRef(name.characters, w.names[which]); }
        setRef(w.planeNodes[i].unit, unitOf(w.plane[i]));
        if (i > 0) setRef(w.planeNodes[i - 1].previous, &w.planeNodes[i]);
    }
    setRef(reinterpret_cast<ai::UnitChain*>(w.map)[7].last, &w.planeNodes[0]);
    for (u32 order = ::game::exe::var::orders; order <= ::game::exe::var::ship::moveCommand; order += 8) global<u32>(order) = addressOf(tables->order);
    for (int i = 0; i < kPlanes; ++i) at<u32>(planeAt(i), 0x804) = r.chance(50) ? addressOf(w.loose) : 0;
    for (PlaneClass& c : w.cls) c.table = addressOf(tables->cls);
    Squadron* s = squadron();
    for (u32 flag : {0x358u, 0x369u, 0x36Au, 0x38Cu, 0x38Du, 0x38Eu, 0x38Fu}) at<u8>(s, flag) = r.chance(50);
    at<float>(s, 0x3C4) = r.number(0, 0.1f); if (r.chance(50)) at<float>(s, 0x308) = 0;
    at<u8>(w.map, 0x4AC) = r.chance(70); at<u8>(theGame(), 0x218C) = r.chance(30);
    for (Unit* u : {static_cast<Unit*>(s), static_cast<Unit*>(planeAt(0)), static_cast<Unit*>(planeAt(1)), static_cast<Unit*>(planeAt(2))}) at<s32>(u, 0x70) = r.below(6);
    u32* hud = reinterpret_cast<u32*>(w.holder[1]);
    hud[0] = addressOf(tables->hud); hud[1] = static_cast<u32>(r.below(2)); hud[8] = r.chance(15) ? 0x2Bu : static_cast<u32>(r.below(2)); hud[7] = 1; hud[14] = r.chance(70) ? 1u : 2u;
    w.path[0] = addressOf(tables->path);
    at<u32>(w.director, 0x188) = r.chance(20);
    for (u32 i = 0; i < 4; ++i) { static constexpr u32 kinds[] = {::game::exe::var::ai::followPath, ::game::exe::var::ai::moveOrder, ::game::exe::var::ship::moveCommand, ::game::exe::var::ai::followPath}; at<u32>(w.director, 0x54 + 0x1C * i) = kinds[r.below(4)]; }
    u8* n = w.neighbourhood;
    at<u32>(w.neighbourOwner, 0x28) = r.chance(90) ? addressOf(planeAt(r.below(kPlanes))) : 0;
    at<u32>(n, 4) = addressOf(w.neighbourOwner);
    for (u32 i = 0; i < 3; ++i) {
        auto& units = at<Array<Ref<Unit>>>(n, 0x30 + 0x20 * i);
        setRef(units.items, w.nearby[i]); units.capacity = 8; units.count = r.below(4);
        for (s32 k = 0; k < units.count; ++k) setRef(w.nearby[i][k], unitOf(w.plane[(r.below(2) + k) % kPlanes]));
    }
    for (u32 clock : {0x7Cu, 0x80u, 0x84u}) at<float>(n, clock) = r.number(0, 3);
    at<float>(n, 0x88) = r.number(0.5f, 2.5f); at<float>(n, 0x8C) = r.number(0, 1); at<float>(n, 0x90) = r.number(0, 1); at<float>(n, 0x94) = r.number(50, 90000);
    at<u32>(n, 0xB0) = r.chance(50) ? addressOf(&w.plane[1]) : 0; at<float>(n, 0xB8) = r.number(0.3f, 3); at<float>(n, 0xBC) = r.number(500, 2000); at<float>(n, 0xC0) = r.number(0.1f, 1); at<float>(n, 0xC4) = r.number(100, 900); at<u8>(n, 0xC8) = r.chance(50);
    w.list.construct(); w.list.append({addressOf(&w.ship)});
}
inline void makeSpots(Random& r) {                                           // decks, elevators, hangars
    World& w = *world;
    const Vec3 middle = r.chance(70) ? anyVec(r, 300) : Vec3{0, 9, 0};
    for (int i = 0; i < kPlanes; ++i) if (r.chance(80)) {                    // close together, so that they are in each other's way
        Plane* p = planeAt(i);
        const Matrix pose = Matrix::of({turnFromAngles(0, r.number(-0.3f, 0.3f), 0), middle + Vec3{r.number(-12, 12), 0, r.number(-40, 40)}});
        at<Matrix>(p, 0x74) = at<Matrix>(p, 0xCC) = pose;
        at<Matrix>(p, 0x110) = inverseOf(pose);
    }
    for (PlaneClass& c : w.cls) at<float>(&c, 0xA4) = r.number(8, 20);
    for (int i = 0; i < 2; ++i) {
        u8* s = w.spot[i];
        for (u32 at = 0; at < 0xC0; at += 4) *reinterpret_cast<float*>(s + at) = r.number(-1, 1);
        at<u32>(s, 0) = addressOf(tables->site); at<u8>(s, 0x1C) = r.chance(50);
        at<u32>(s, 0x18) = r.chance(50) ? addressOf(planeAt(r.below(kPlanes))) : 0;
        at<u32>(s, 0x34) = addressOf(w.spotUsers); at<s32>(s, 0x38) = r.below(4); at<s32>(s, 0x3C) = 8;
    }
    for (int i = 0, first = r.below(3); i < 8; ++i) w.spotUsers[i].address = addressOf(planeAt((i + first) % kPlanes));
    at<u32>(w.spot[0], 0x44) = addressOf(&w.ship);
    u8* lift = w.spot[1] + 0x44;
    at<Vec3>(lift, 0xC) = middle;
    at<float>(lift, 0x48) = 10; at<float>(lift, 0x1C) = 0.1f; at<float>(lift, 0x18) = r.chance(30) ? -0.1f : r.chance(40) ? 10.1f : r.number(0, 10);
    at<u32>(lift, 0x34) = r.chance(50) ? addressOf(planeAt(r.below(kPlanes))) : 0; at<s32>(lift, 0x50) = r.chance(60) ? 0 : 1 + r.below(2); at<u32>(lift, 0x54) = r.chance(60) ? addressOf(w.node[0]) : 0;
    at<float>(w.spot[1], 0x9C) = r.number(0, 2.5f); at<u32>(w.spot[1], 0xB8) = r.chance(95) ? addressOf(&w.ship) : 0;
    setVector(w.fieldPath, w.points, 2 + r.below(9));
    for (u32& one : w.shipClass) one = std::bit_cast<u32>(r.number(0, 1));
    w.shipClass[0x54 / 4] = addressOf(w.names[0]); *reinterpret_cast<Vec3*>(&w.shipClass[0x808 / 4]) = middle + Vec3{r.number(-3, 3), 0, r.number(-30, 60)};
    at<u32>(&w.ship, 0x538) = addressOf(w.shipClass);
    at<String>(&w.ship, 0x15C) = {0, {0}}; if (r.chance(50)) { at<String>(&w.ship, 0x15C).length = 4; setRef(at<String>(&w.ship, 0x15C).characters, w.names[1]); }
    at<u32>(&w.ship, 0x72C + 0x80) = r.chance(70) ? addressOf(&w.holders[0]) : 0; at<u32>(&w.ship, 0x1188 + 0x80) = addressOf(&w.holders[1]);
    at<u32>(&w.ship, 0x830) = addressOf(w.hangars); at<s32>(&w.ship, 0x834) = r.below(4); at<s32>(&w.ship, 0x838) = 3; at<s32>(&w.ship, 0x884) = r.below(7); at<u32>(&w.ship, 0x71C) = r.below(2);
    for (int i = 0; i < 3; ++i) { w.hangars[i][0] = r.chance(90) || i == 0 ? addressOf(&w.part[i]) : 0; w.hangars[i][1] = addressOf(&w.points[i]); w.hangars[i][2] = addressOf(&w.points[i + 4]); at<float>(&w.part[i], 0x370) = r.chance(50) ? 0.0f : 0.7f; }
}
inline void makeStep(Plane* p, Random& r) {                                  // what only the whole step reads
    World& w = *world;
    for (Thing& part : w.part) { part.table = addressOf(tables->part); at<u32>(unitOf(part), 0x3F4) = addressOf(w.shipClass); }
    w.shipClass[0x6C / 4] = 5;
    at<u32>(p, 0x3C) = 0;                                                    // the exe has copies of the pose's refresh inside; with a parent they would not give the made-up pose
    at<s32>(p, 0x1B0) = kNobody;                                             // else the exe asks whether a computer plays, and then writes a 0 where a 0 is
    if (!p->site) setRef(p->site, &w.site[0]);
    if (!p->site->base->owner) setRef(p->site->base->owner, unitOf(w.ship));
    const auto setHeight = [](Unit* u, float y) { at<float>(u, 0x74 + 0x34) = at<float>(u, 0xCC + 0x34) = y; };
    setHeight(p, r.chance(50) ? r.number(-12, 25) : r.number(0, 300));
    for (Thing& part : w.part) if (r.chance(50)) setHeight(unitOf(part), r.number(-9, 9));
    if (r.chance(30)) { p->state = 6; p->cls->hookOrWheels = 0; }
    at<u8>(p, 0x520) = r.chance(15); at<u8>(p, 0x9E0) = r.chance(20); at<u8>(p, 0xC01) = static_cast<u8>(r.below(3)); at<s32>(p, 0xC54) = r.below(3);
    if (r.chance(50)) p->removed = p->hidesHits = 0;
    at<float>(p, 0x9B4) = r.number(-10, 80); at<float>(p, 0xC28) = r.number(-2, 0.1f); at<u32>(p, 0xC30) = r.chance(30) ? addressOf(w.loose) : 0;
    at<float>(p, 0xE84) = r.number(0, 1); if (r.chance(30)) at<float>(p, 0xE84) = 0.001f;
    if (r.chance(10)) at<u32>(p, 0x360) = 0;
    at<u32>(p, 0x2C4) = r.chance(50) ? addressOf(&w.other) : 0;
    if (r.chance(20)) at<float>(&w.cls[0], 0x5FC) = 0;
    at<u32>(theGame(), 0x19CC) = addressOf(w.map);
    reinterpret_cast<ai::UnitChain*>(w.map)[70].last.address = r.chance(70) ? addressOf(&w.nodes[2]) : 0;
    at<u32>(theGame(), 0x5FC) = addressOf(&w.other); at<s32>(&w.other, 0x908) = r.below(4);
    at<u32>(theGame(), 0x21A0) = addressOf(w.hud);
    at<u32>(squadron(), 0x34C) = addressOf(w.loose);
    global<u8>(::game::exe::var::modifiersOn) = r.chance(70); global<u32>(::game::exe::var::modifiers) = r.chance(80) ? addressOf(w.hud) : 0; at<u32>(w.hud, 0xF4) = r.chance(80);
    w.loadout[1] = r.chance(85) ? addressOf(w.loadNode[0]) : 0;
    for (u32 i = 0; i < 3; ++i) { w.loadNode[i][1] = i < 2 && r.chance(70) ? addressOf(w.loadNode[i + 1]) : 0; w.loadNode[i][2] = addressOf(w.load[i]); w.load[i][1] = 5 + static_cast<u32>(r.below(2)); w.load[i][2] = static_cast<u32>(r.below(4)); }
}
inline void makePosesOld(Random& r) {                                        // some must be worked out again; they come out the same
    posesAreOld = r.chance(35);
    if (!posesAreOld) return;
    auto* things = reinterpret_cast<Thing*>(world);
    for (size_t i = 0; i < offsetof(World, cls) / sizeof(Thing); ++i) {
        Unit* u = unitOf(things[i]);
        if (at<u32>(u, 0x3C) != 0 || std::memcmp(&at<Matrix>(u, 0x74), &at<Matrix>(u, 0xCC), sizeof(Matrix)) != 0) continue;
        u->poseIsFresh = r.chance(40);
        at<u8>(u, 0x10C) = r.chance(50);
    }
}
inline void makeLocks(Random& r) {
    World& w = *world;
    const u32 lock = r.chance(60) ? addressOf(w.lock) : 0;
    for (auto& ops : w.airOps) for (u32 place : {4u, 8u, 0xCu}) at<u32>(ops, place) = lock;
    w.path[3] = lock;
}
inline void makeWorld(Random& r) {
    if (!world) { world = fresh<World>(); worldFirst = addressOf(world); worldEnd = addressOf(world + 1); makeTables(); }
    constexpr u32 kHeapUsed = 0x0D000000;                                    // ora/int.h HEAP: the test heap only grows, this word is its end
    static const u32 heapUsed = x32::m32(kHeapUsed);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    for (auto& c : w.cls) makeClass(c, r);
    for (Thing* t : {&w.squadron, &w.ship, &w.other, &w.part[0], &w.part[1], &w.part[2], &w.part[3]}) makeUnit(*t, r);
    for (int i = 0; i < 3; ++i) at<u32>(&w.part[i], 0x44) = addressOf(&w.part[i + 1]);
    for (int i = 0; i < kPlanes; ++i) makePlane(i, r);
    if (r.chance(50)) at<u32>(&w.plane[0], 0x3C) = addressOf(&w.ship);
    Squadron* s = squadron();
    s->director.address = addressOf(w.director); setRef(s->type, &w.cls[0]);
    for (u8* flag : {&s->isLeaving, &s->leaderDropsToo, &s->travelSpeedIsFixed, &s->hasTravelSpeed, &s->isLanding, &s->unknown3B8, &s->racksHaveChanged, &s->isStowed}) *flag = r.chance(30);
    s->releaseMode = r.below(3); s->armedShare = r.number(0, 1); s->travelSpeedRoom = r.number(-1, 1); s->releaseAllBelow = r.number(0, 1); s->travelSpeed = r.number(50, 90); s->readyWingmen = r.below(3);
    s->planes.count = r.chance(10) ? 0 : 1 + r.below(kPlanes); s->fullCount = s->planes.count + r.below(2);
    for (int i = 0; i < kMostPlanes; ++i) s->planes.items[i].address = i < s->planes.count ? addressOf(planeAt(i)) : 0;
    s->home.address = r.chance(70) ? addressOf(&w.ship) : 0;

    for (int i = 0; i < 2; ++i) {
        makeBase(i, r);
        setRef(w.site[i].base, reinterpret_cast<AirBase*>(w.airOps[i])); w.site[i].toLocal = anyPose(r);
        at<u32>(w.body[i], 0x6C) = addressOf(&w.plane[i]);
    }
    at<u32>(w.deck, 0) = addressOf(tables->deck); w.task[0] = addressOf(tables->task); w.node[0][0] = w.node[1][0] = addressOf(tables->node); at<u32>(w.skill, 0) = addressOf(tables->skill);
    for (size_t i = 0; i < sizeof w.tuning / 4; ++i) at<float>(w.tuning, static_cast<u32>(4 * i)) = r.number(0.5f, 2);
    at<float>(w.tuning, 0x4F0) = r.number(40, 120); at<float>(w.tuning, 0x4E4) = 0.06f;
    at<float>(w.tuning, 0x5B4) = 0.3f; at<float>(w.tuning, 0x5B8) = 1.1f;
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    theGame()->sessionMode = r.below(3); theGame()->localPlayer = 0;
    setRef(theGame()->world, reinterpret_cast<ai::World*>(w.map));
    for (int i = 0; i < 8; ++i) setRef(theGame()->players[i], reinterpret_cast<ai::Player*>(w.player[i]));
    ai::UnitChain* chains = theGame()->world->chains;
    Unit* listed[kNodes] = {s, unitOf(w.other), unitOf(w.ship), s, unitOf(w.other), unitOf(w.ship), unitOf(w.other), unitOf(w.ship)};
    for (int i = 0; i < kNodes; ++i) { setRef(w.nodes[i].unit, listed[i]); if (i % 2 == 0 && r.chance(80)) setRef(w.nodes[i].previous, &w.nodes[i + 1]); }
    static constexpr int kinds[] = {ai::kAllUnits, ai::kSquadrons, 0x45, 0x44};
    for (int i = 0; i < 4; ++i) if (r.chance(90)) setRef(chains[kinds[i]].last, &w.nodes[2 * i]);
    setRef(chains[ai::kMotherShip].last, &w.nodes[4]);
    w.target = {static_cast<u8>(r.chance(50)), static_cast<u8>(r.chance(50)), 7, {}, anyVec(r, 500), 3.0f};
    at<u32>(w.holder[0], 0x0C) = r.chance(85) ? addressOf(w.holder[1]) : 0;
    at<u32>(w.holder[1], 0x68) = addressOf(w.hud);
    global<u32>(::game::exe::var::ship::updateSubmarine) = addressOf(w.holder[0]); global<u32>(::game::exe::var::view) = addressOf(w.holder[1]);
    global<u32>(::game::exe::var::playerObject) = r.chance(60) ? addressOf(s) : 0;
    global<game::u16>(::game::exe::var::pictureParity) = static_cast<game::u16>(r.below(2));
    global<Vec3>(0xF87574) = kNoVector; global<Vec3>(0xF8758C) = {0.0f, 1.0f, 0.0f};
    at<u32>(w.launch, 0) = addressOf(tables->launch); at<u32>(w.launch, 4) = r.chance(90) ? addressOf(w.parent) : 0; at<u32>(w.parent, 0x28) = r.chance(90) ? addressOf(&w.ship) : 0;
    at<float>(w.launch, 0x1C) = r.chance(60) ? 0.01f : 1.0f; at<u32>(w.launch, 0x34) = r.chance(85) ? addressOf(s) : 0;
    for (u32 ops : {0x1188u, 0x72Cu}) if (ops + 0x80 < sizeof(Thing)) { at<u32>(&w.ship, ops + 0x3C) = addressOf(w.deck); at<u32>(&w.ship, ops + 0x7C) = r.chance(90) ? addressOf(&w.ship) : 0; }
    for (Vec3& v : w.in) v = anyVec(r, 2);
    for (float& n : w.numbers) n = r.number(-2, 2);
    for (u8& b : w.loose) b = static_cast<u8>(r.next());
    w.matrix[0] = anyPose(r); w.matrix[0].place.v = kNoVector; w.matrix[1] = inverseOf(w.matrix[0]);
    w.zone[0] = 3; w.zone[1] = r.next();
    at<u32>(w.hit, 4) = r.chance(80) ? addressOf(&w.other) : 0; at<s32>(w.hit, 0x34) = r.chance(50) ? -1 : 2; at<u32>(w.hit, 0x38) = addressOf(w.zone);
    w.camera[0] = addressOf(tables->camera); w.news[0] = addressOf(tables->news);
    at<u32>(theGame(), 0x1ED4) = r.chance(80) ? addressOf(w.camera) : 0; at<s32>(theGame(), 0x5D4) = r.chance(80) ? 13 : 2; at<u32>(theGame(), 0x19EC) = addressOf(&w.other);
    global<game::u16>(::game::exe::var::planes::nextStep) = static_cast<game::u16>(r.below(2));
    makeBodies(r);
    makeFlock(r);
    makeHolders(r);
    makeSpots(r);
    makeFlightNumbers(r);
    makeLocks(r);
    makePosesOld(r);
    at<u32>(w.peer, 0xC) = r.chance(40) ? addressOf(w.sent) : 0;
}

}  // namespace game::planes::test_world
