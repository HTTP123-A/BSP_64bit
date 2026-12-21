// stage.cpp - see stage.h
#include "stage.h"
#include <map>

namespace ori { void put_fn(x32::u32 va, x32::Fn f); }
namespace stage {
Stage* now = nullptr;
std::string written;
std::vector<u32> stubsOff;
std::map<u32, x32::Fn> moreStubs;
void ori_put(u32 address, x32::Fn function) { ori::put_fn(address, function); }
std::string number(float v) { return std::fabs(v) < 1e-2f ? "0" : say("%.4g", v); }
std::string vec(u32 p) { const Vec3* v = reinterpret_cast<const Vec3*>(static_cast<uintptr_t>(p)); return "(" + number(v->x) + " " + number(v->y) + " " + number(v->z) + ")"; }
namespace {
constexpr u32 kHeapTop = 0x0D000000, kOwnCode = 0x0FF10000, kUnitSlots = 200, kPathCode = kOwnCode + 0x1000, kTypeCode = kOwnCode + 0x1800, kPlannerCode = kOwnCode + 0x1C00;
std::map<u32, x32::Fn> stubs;                                                // game functions that are replaced during a case
u32 argument(Cpu& c, int i) { return x32::m32(c.esp + 4 * i); }              // 1 = the first one
void leave(Cpu& c, int words, u32 eax = 0) { c.eax = eax; c.esp += 4 + 4 * words; }
void leaveFloat(Cpu& c, int words, double v) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = v; leave(c, words); }
template <class T> T* at(u32 address) { return reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
void note(const std::string& text) { written += text + "\n"; }
std::string who(u32 p) { return now->name(p); }
u32 salt(u32 p) { u32 h = 17; for (char c : who(p)) h = h * 31 + static_cast<u8>(c); return h; }                        // the same for both versions

// ---- our own class of units: the kind stands at +0x1F00, what it answers to the rest at +0x1F04
constexpr u32 kKindAt = 0x1F00, kPathAt = 0x1F08;
void isKindStub(Cpu& c) {
    const u32 asked = argument(c, 1), kind = x32::m32(c.ecx + kKindAt);
    leave(c, 1, kind == asked || (asked == 5 && (kind == 6 || kind == 8 || kind == 0x1C)) || (asked == 6 && kind == 8) || (asked == 0x1B && kind == 0x1C));
}
template <int SLOT> void unitStub(Cpu& c) { written += say("slot %d?", SLOT); leave(c, 0); }
}  // namespace
u32 makeTable(u32 code, std::initializer_list<std::pair<int, x32::Fn>> functions, u32 slots) {
    auto* table = fresh<u32>(static_cast<s32>(slots));
    for (u32 i = 0; i < slots; ++i) table[i] = code + 4 * i;
    for (auto& [slot, function] : functions) ori::put_fn(code + 4 * static_cast<u32>(slot), function);
    return addressOf(table);
}
namespace {
void directorStub(Cpu& c) { leave(c, 0, salt(c.ecx) % 5 ? c.ecx + 0x1E00 : 0); }
void landStub(Cpu& c) { leave(c, 1, salt(c.ecx) % 3 == 0); }
void classNumberStub(Cpu& c) { leave(c, 0, salt(c.ecx - 0x170) % 4 + 1); }
void troopsStub(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 8) & 1); }
void classKindStub(Cpu& c) {
    const u32 asked = argument(c, 1), kind = x32::m32(c.ecx + 4);
    leave(c, 1, asked == kind || (asked == 6 && kind >= 7 && kind <= 14) || (asked == 0xF && kind >= 16 && kind <= 23));
}
void typeNumberStub(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 4)); }

// ---- a path: 0 takes points, 1 is under way, 2 points left
void pathTakes(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 4)); }
void pathMoves(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 8)); }
void pathLeft(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 12)); }
void pathAdd(Cpu& c) {                                                        // a place between others as safe may be another one: the danger there must be the same
    const Vec3 p = *at<Vec3>(argument(c, 1));
    note("add point " + (std::getenv("SHOW_PLACES") ? vec(argument(c, 1)) : "") + say(" danger %.3g %.3g", dangerAt(p, 0), dangerAt(p, 1)));
    leave(c, 1);
}

void add(u32 va, x32::Fn function) { stubs[va] = function; }
template <int TAG> struct Plain;                                              // a function that only notes its call
#define NOTED(VA, NAME, WORDS, RESULT) add(VA, [](Cpu& c) { std::string t = NAME " " + who(c.ecx); for (int i = 1; i <= WORDS; ++i) t += " " + who(argument(c, i)); note(t); const u32 r = RESULT; leave(c, WORDS, r); })
#define PAIRED(VA, NAME) add(VA, [](Cpu& c) { note(NAME " " + who(c.ecx) + " " + who(c.edx)); leave(c, 0); })
#define ANSWER(VA, WORDS, RESULT) add(VA, [](Cpu& c) { const u32 r = RESULT; leave(c, WORDS, r); })
#define ANSWERF(VA, WORDS, RESULT) add(VA, [](Cpu& c) { const double r = RESULT; leaveFloat(c, WORDS, r); })

void orderStubs() {
    add(0x77D600, [](Cpu& c) {
        const u32 t = argument(c, 2);
        note("order " + who(c.ecx) + say(" %X ", argument(c, 1)) + say("%d%d %d ", x32::m8(t), x32::m8(t + 1), x32::m16(t + 2)) + who(x32::m32(t + 4)) + vec(t + 8) + say(" %X", x32::m32(t + 20)));
        leave(c, 3); });
    NOTED(0x77C8D0, "join", 1, 0);
    NOTED(0x70EFD0, "shape", 1, 0);
    add(0x70D080, [](Cpu& c) { const u32 u = argument(c, 1); leave(c, 1, salt(u) % 6 ? u + 0x1D00 : 0); });
    add(0x77A080, [](Cpu& c) { const u32 m = c.ecx; note("fill " + who(argument(c, 1))); x32::m32(m + 0x28) = addressOf(allocate(8)); x32::m32(m + 0x2C) = addressOf(allocate(8)); leave(c, 1, m); });
    add(0x77C880, [](Cpu& c) { note("formation " + who(c.ecx)); leave(c, 1); });
    NOTED(0x71E0D0, "torpedoes", 1, 0);
    add(0x77C2A0, [](Cpu& c) {
        const u32 m = argument(c, 1);
        note("message " + who(c.ecx) + say(" table %X %X %X %X %X to %X %X", x32::m32(m), x32::m32(m + 4), x32::m32(m + 8), x32::m32(m + 0x18) & 0xFFFFFF, x32::m8(m + 0x1C), argument(c, 2), argument(c, 3)));
        leave(c, 3); });
    add(0xA13B60, [](Cpu& c) {
        note("attack near " + vec(argument(c, 2)) + say(" %g %X %X", x32::mf(c.esp + 4), argument(c, 3), argument(c, 4) & 0xFF));
        leave(c, 4, now->random.state & 1); });
    add(0x7F16D0, [](Cpu& c) { const u32 out = argument(c, 1), s = salt(c.ecx); std::memset(at<u8>(out), 0, 0x1C); x32::m32(out) = s % 3 ? 0xE08F98 : 0; x32::m32(out + 8) = now->units[0] ? addressOf(now->units[0]) : 0; leave(c, 1, out); });
}
void observerStubs() {
    PAIRED(0x694A60, "watch");
    PAIRED(0x6952A0, "unwatch");
    PAIRED(0x6956A0, "unwatch?");
    NOTED(0x695870, "observer ends", 0, 0);
    NOTED(0x696330, "tell", 0, 0);
    NOTED(0x695760, "observed ends", 0, 0);
}
void questionStubs() {
    ANSWER(0xA371A0, 0, addressOf(now->tuning));
    ANSWERF(0xBD2F10, 2, x32::mf(c.esp + 4) + 0.37 * (x32::mf(c.esp + 8) - x32::mf(c.esp + 4)));
    ANSWERF(0xBD2F40, 0, 0.5);
    ANSWER(0x8DDF90, 1, salt(argument(c, 1)) & 1);
    ANSWER(0x779D00, 0, salt(c.ecx) % 3);
    ANSWER(0x5F98F0, 0, salt(c.ecx) % 2);
    ANSWER(0x7EDA90, 0, salt(c.ecx) % 7 == 0);
    ANSWER(0x7EDAD0, 0, salt(c.ecx) / 7 % 2);
    ANSWER(0x82ADA0, 1, c.ecx + 0x700);
    add(0x417B10, [](Cpu& c) { float *out = at<float>(argument(c, 1)), *in = at<float>(argument(c, 2)); out[0] = in[0] + 10.0f; out[1] = in[1] - x32::mf(c.esp + 12); leave(c, 4, argument(c, 1)); });
    ANSWER(0x778860, 0, x32::m32(c.ecx + kPathAt));
    ANSWER(0x71EB60, 0, c.ecx + 0x20);
    ANSWER(0x71BE40, 0, 0xE08F68 + salt(c.ecx - 0x1E00) % 5);
    ANSWERF(0xA03510, 0, 1.0 + salt(c.ecx) % 10);
    ANSWERF(0x923BE0, 0, salt(c.ecx) % 3 ? 0.25 * (salt(c.ecx) % 4) : 1.0);
    ANSWER(0x8E35F0, 0, salt(c.ecx) % 3 != 0);
    ANSWER(0x828EC0, 0, salt(c.ecx) & 1);
    ANSWER(0x4BCA50, 0, now->game->unknown0000[0]);
    ANSWER(0xA2C9F0, 1, salt(c.ecx) & 1);
    ANSWER(0x9FFE50, 0, c.ecx % 3 != 0);
    ANSWER(0x4C1C50, 0, addressOf(now->game) + 0x100);
    add(0x625900, [](Cpu& c) { const u32 key = x32::m32(argument(c, 1)); leave(c, 1, c.ecx + 4 * (key & 15)); });
}
// ---- values: a fight is a sum over both lists, so that every field of every entry counts
double worthOf(const UnitValues* list) {
    double sum = 0;
    for (const UnitValue& v : *list) sum += v.weight * v.whim * (1 + salt(v.type.address) % 7) + (v.hasPlace ? 0.001 * v.place.x + 0.002 * v.place.y : 0.5) + (v.isNeutral ? 1 : 0) + (v.ordnance ? salt(v.ordnance.address) % 3 : 0);
    return sum;
}
void valueStubs() {
    ANSWERF(0xA08460, 2, 1 + salt(c.ecx) % 5 + (c.edx ? salt(c.edx) % 3 : 0) + salt(argument(c, 1)) % 4 + (argument(c, 2) ? 7 : 0));
    add(0xA0C650, [](Cpu& c) {
        const double v = 1.5 * worthOf(at<UnitValues>(c.ecx)) - 0.4 * worthOf(at<UnitValues>(c.edx)) + x32::mf(c.esp + 8) * 0.01 * x32::mf(c.esp + 20);
        note(say("value %d %d %g %d %g: %.4g", at<UnitValues>(c.ecx)->size(), at<UnitValues>(c.edx)->size(), x32::mf(c.esp + 8), argument(c, 4), x32::mf(c.esp + 20), v));
        leaveFloat(c, 5, v); });
    ANSWER(0x7B9140, 1, (salt(c.ecx) + argument(c, 1)) % 3 != 0);
    ANSWER(0x964790, 0, addressOf(now->types[c.ecx % now->types.size()]));
    add(0x84D560, [](Cpu& c) {
        auto* ids = at<List<s32>>(argument(c, 1));
        ids->construct();
        for (u32 i = 0, n = salt(c.ecx) % 5; i < n; ++i) ids->append(static_cast<s32>(salt(c.ecx) / 5 + i));
        leave(c, 3); });
    ANSWER(0x4C1570, 0, addressOf(fresh<u32>(2)));
    NOTED(0x927B40, "table of", 1, argument(c, 1));
    add(0xB67800, [](Cpu& c) { note(std::string("field ") + at<char>(argument(c, 2))); leave(c, 2, argument(c, 1)); });
    ANSWERF(0xB66330, 1, 0.75 + x32::mf(c.esp + 4));
    ANSWER(0xB67700, 0, 0);
    add(0x8EA0C0, [](Cpu& c) {
        note(say("ready of %d", argument(c, 1)));
        for (Ref<Powerup> p : now->powerups) at<Vector<Ref<Powerup>>>(argument(c, 2))->append(p);
        leave(c, 2); });
    NOTED(0x8EADA0, "use", 3, 0);
}
void plannerStubs() {
    NOTED(0xA2CBD0, "attack group", 2, 0);
    add(0xA1CB80, [](Cpu& c) { note("choose target " + who(c.ecx) + " " + who(argument(c, 1)) + say(" %g %d", x32::mf(c.esp + 8), argument(c, 3) & 0xFF)); leave(c, 3); });
    NOTED(0xA181A0, "think", 0, 0);
    add(0x946970, [](Cpu& c) { leaveFloat(c, 1, argument(c, 1) % 3 == 0 ? 0.0 : 5.0); });
    add(0xA08420, [](Cpu& c) {
        note(say("candidates %d %d %d %X %d", c.ecx, c.edx & 0xFF, argument(c, 1) & 0xFF, argument(c, 3), argument(c, 4)));
        const u32 out = argument(c, 2), p = addressOf(allocate(64)); x32::m32(out + 4) = p; x32::m32(out + 8) = p + (now->random.state & 2 ? 64 : 0); x32::m32(out + 12) = p + 64; leave(c, 4); });
    add(0x66E590, [](Cpu& c) {
        note(say("sites %d party %d", c.ecx, argument(c, 1)));
        auto* sites = at<SpawnSites>(c.edx);
        const s32 count = static_cast<s32>(now->random.state % 3);
        size_t next = 0;
        for (s32 i = 0; i < count; ++i) { SpawnSite s{}; s.units.construct(); for (s32 k = 0; k < 3 && next < now->units.size(); ++k) s.units.append(Ref<Unit>{addressOf(now->units[next++])}); sites->append(s); }
        leave(c, 1); });
    add(0xA23980, [](Cpu& c) {
        std::string t = "spawn " + who(c.ecx) + (argument(c, 1) ? vec(argument(c, 1)) : " nowhere") + say(" %g %d", x32::mf(c.esp + 12), argument(c, 6));
        for (Ref<Unit> u : *at<Vector<Ref<Unit>>>(argument(c, 2))) t += " " + who(u.address);
        note(t); leave(c, 6, 1); });
}
}  // namespace

// ---- building
struct HintEntry { u32 unit; float factor; };
Stage::Stage(Random& r) : random(r) {
    static u32 top = x32::m32(kHeapTop);
    x32::m32(kHeapTop) = top;
    now = this;
    written.clear();
    tuning = fresh<CommanderTuning>();
    for (auto* w = reinterpret_cast<float*>(tuning); w < reinterpret_cast<float*>(tuning + 1); ++w) *w = random.number(1, 30);
    tuning->valueRandomLeast = 0.8f; tuning->valueRandomMost = 1.2f;
    tuning->presenceNear = random.number(500, 2000); tuning->presenceFar = random.number(3000, 6000); tuning->captureArriveTime = random.number(1, 120);
    tuning->closeAttackCollect = random.number(1500, 4000); tuning->closeAttackNear = 3000; tuning->closeAttackFar = 6000; tuning->existingTargetMul = 1.8f; tuning->targetGroupMul = 10;
    tuning->mergeDistance = random.number(1000, 5000); tuning->leaveDistance = random.number(1500, 6000); tuning->formationDistance = 500;
    tuning->shipDistance = {random.number(0, 3000), 60, 300, 0.1f, 1.0f}; tuning->planeDistance = {random.number(0, 1500), 0, 60, random.number(0.1f, 1), 1.0f};
    tuning->defendCollect = random.number(1000, 6000); tuning->defendLeastCost = random.number(0, 900); tuning->groupCostModifier = random.number(-0.2f, 1.2f);
    tuning->attackerMul = random.number(0.5f, 2); tuning->targetMul = random.number(0, 1);
    global<float>(0xE0E35C) = 1.5f;
    for (s32 i = -1; i < 8; ++i) {
        auto& hints = global<Tree<HintEntry>>(i < 0 ? 0xF8A740 : 0xF8A750 + 12 * i);
        auto* end = fresh<Tree<HintEntry>::Node>();
        setRef(end->left, end); setRef(end->right, end); setRef(end->parent, end);
        end->black = end->isEnd = 1;
        setRef(hints.head, end);
        hints.count = 0;
    }
    game = fresh<Game>();
    global<Ref<Game>>(0xE188A8).address = addressOf(game);
    for (s32 i = 0; i < 8; ++i) { auto* p = fresh<Player>(); p->side = i / 4; p->difficulty = random.below(8); setRef(game->players[i], p); }
    setRef(game->world, fresh<World>());
    game->unknown0000[0] = static_cast<u8>(random.below(9));
    game->sessionMode = random.chance(20) ? 1 : 0;
    global<float>(0xF876A4) = random.number(10, 1000);
    for (s32 i = 0; i < 8; ++i) { groupsOfParty(i).construct(); brainOf(i).address = 0; nextThought(i) = gameTime() + random.number(-3, 3); moodOf(i) = {}; moodOf(i).boldness = random.number(0, 1); moodOf(i).isLed = random.chance(60); moodOf(i).hasSpawnPlace = random.chance(50); moodOf(i).spawnPlace = *place(); }
    for (s32 i = 0; i < 3; ++i) groupsOfSide(i).construct();
    allGroups().construct();
    emptiedGroups().construct();
    owners::shownGroup<Ref<Group>>().address = 0;
    thinkingParty() = random.below(8);
    stubs.clear();
    orderStubs(); observerStubs(); questionStubs(); plannerStubs(); valueStubs();
    for (auto& [va, function] : moreStubs) stubs[va] = function;
    for (u32 va : stubsOff) stubs.erase(va);
    test::hasStandIn = [](u32 va) { return stubs.count(va) != 0; };           // for both sides, although some of them have a replacement of ours
    for (auto& [va, function] : stubs) ori::put_fn(va, function);
}
Stage::~Stage() {
    for (auto& [va, function] : stubs) ori::put_fn(va, x32::core_fn(va));
    now = nullptr;
}
Vec3* Stage::place(float spread) { auto* p = fresh<Vec3>(); *p = {random.number(-spread, spread), random.number(0, 50), random.number(-spread, spread)}; return p; }

static void link(UnitChain& chain, Unit* unit) {
    auto* node = fresh<UnitNode>();
    setRef(node->unit, unit);
    node->previous = chain.last;
    if (chain.last) setRef(chain.last->next, node); else setRef(chain.first, node);
    setRef(chain.last, node);
    ++chain.count;
}
Unit* Stage::unit(s32 kind, s32 side, float spread) {
    static u32 table = 0;
    table = makeTable(kOwnCode, {{13, [](Cpu& c) { *at<Vec3>(argument(c, 1)) = *at<Vec3>(c.ecx + 0x1F20); leave(c, 1, argument(c, 1)); }}, {20, [](Cpu& c) { leaveFloat(c, 0, x32::mf(c.ecx + 0x1F10)); }}, {23, isKindStub}, {69, directorStub}, {80, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F30)); }}, {93, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F34)); }}, {141, landStub}}, kUnitSlots);
    auto* memory = fresh<u8>(0x2000);
    auto* u = reinterpret_cast<Unit*>(memory);
    u->table = table;
    x32::m32(addressOf(u) + kKindAt) = static_cast<u32>(kind);
    x32::mf(addressOf(u) + 0x1F10) = random.number(-9, 9);
    *at<Vec3>(addressOf(u) + 0x1F20) = {random.number(-15, 15), random.number(-1, 1), random.number(-15, 15)};                // its velocity
    u->side = side;
    u->inWorld = 1;
    u->party = side < 2 ? 4 * side + random.below(2) : 8;
    if (random.chance(5)) u->party = 9;
    static const s32 planes[] = {kFighter, kDiveBomber, kTorpedoBomber, kLevelBomber}, ships[] = {kDestroyer, kCruiser, kMotherShip, kCargo, kLandingShip, kBattleShip};
    u->classId = kind == 6 ? ships[random.below(6)] : kind == 0x18 || kind == 0xF ? planes[random.below(4)] : kind;
    u->poseIsFresh = 1;
    u->place = *place(spread);
    const float a = random.number(-3, 3);
    u->nose = {std::sin(a), 0, std::cos(a)};
    x32::mf(addressOf(u) + 0x304) = random.number(0, 500);                   // cost and sell time: shell words, the owner (units::RoleState) takes them at the first ask
    x32::mf(addressOf(u) + 0x308) = random.chance(50) ? 0.0f : 1.0f;
    u->typeTable = makeTable(kTypeCode, {{0, classNumberStub}, {6, classKindStub}, {7, typeNumberStub}, {11, troopsStub}}, 12);
    if (random.chance(70)) { auto* f = fresh<Formation>(); setRef(f->leader, u); test::setGroup(u, f); }
    auto* type = fresh<ShipClass>(2);
    type->table = u->typeTable;
    x32::m32(addressOf(type) + 4) = static_cast<u32>(u->classId);
    auto* general = reinterpret_cast<VehicleClass*>(type);
    general->cost = random.below(400); general->ordnance.address = addressOf(type) + 0x40; general->planeSpeed = random.number(50, 150); x32::m32(addressOf(type) + 8) = random.next();
    type->topSpeed = random.chance(10) ? 0.0f : random.number(5, 40);
    type->repairGoods = random.number(-1, 1);
    general->isHeavyCruiser = random.chance(50);
    memory[0x340] = random.chance(75);
    types.push_back(general);
    type->length = random.number(50, 250);
    if (kind == 6 || kind == 8 || kind == 0x1C) { setRef(static_cast<Ship*>(u)->type, type); static_cast<Ship*>(u)->weaponSwitches.address = addressOf(type) + 16; }
    if (kind == 0x1C) static_cast<Headquarters*>(u)->captureRadius = 200 + random.below(1500);
    if (kind == 0x18) {
        auto* s = static_cast<Squadron*>(u);
        s->planeCount = 1 + random.below(5);
        auto* p = fresh<Plane>(); p->classId = u->classId; p->ordnance.address = addressOf(type) + 0x50; names.push_back({addressOf(p), "plane of " + say("u%d", static_cast<int>(units.size()))}); names.push_back({p->ordnance.address, say("load%d", static_cast<int>(units.size()))}); s->planes[0].address = addressOf(p);
        s->type.address = addressOf(type);
        s->isLeaving = random.chance(20); s->isLanding = random.chance(20);
    }
    auto* path = fresh<u32>(4);
    path[0] = makeTable(kPathCode, {{1, pathTakes}, {3, pathMoves}, {4, pathLeft}, {6, pathAdd}}, 8);
    path[1] = random.chance(80); path[2] = random.chance(40); path[3] = static_cast<u32>(random.below(3));
    x32::m32(addressOf(u) + kPathAt) = addressOf(path);
    names.push_back({addressOf(u), say("u%d", static_cast<int>(units.size()))});
    names.push_back({addressOf(type), say("type%d", static_cast<int>(units.size()))});
    if (const u32 group = x32::m32(addressOf(u) + 0x284)) names.push_back({group, say("f%d", static_cast<int>(units.size()))});
    units.push_back(u);
    link(game->world->chains[kAllUnits], u);
    if (kind == 6 || kind == 0x1C) link(game->world->chains[kCombatants], u);
    if (kind == 0x1C) link(game->world->chains[kAllHeadquarters], u);
    if (kind == 0x18) link(game->world->chains[kSquadrons], u);
    return u;
}
void Stage::spread() { for (s32 i = 0, n = 2 + random.below(8); i < n; ++i) anyUnit(random.below(3)); }
Group* Stage::group(s32 side, s32 members, s32 kind) {
    auto* g = fresh<Group>();
    g->table = 0xD23084;
    g->observer.table = 0xD2306C;
    g->party = side < 2 ? 4 * side : -1;
    g->side = side;
    g->members.construct();
    g->mayMerge = random.chance(85);
    g->number = static_cast<s32>(groups.size()) + 1;
    names.push_back({addressOf(g), say("g%d", g->number)});
    names.push_back({addressOf(g) + 0x10, say("g%d+10", g->number)});
    for (s32 i = 0; i < members; ++i) {
        Unit* u = kind ? unit(kind, side) : anyUnit(side);
        if (side < 2 && random.chance(92)) u->party = g->party;
        setRef(u->group, g);
        g->members.append(Ref<Unit>{addressOf(u)});
    }
    allGroups().append(Ref<Group>{addressOf(g)});
    groupsOfSide(side).append(Ref<Group>{addressOf(g)});
    if (g->party >= 0) groupsOfParty(g->party).append(Ref<Group>{addressOf(g)});
    groups.push_back(g);
    command(g, kIdle);
    return g;
}
void Stage::command(Group* g, s32 kind, Group* target) {
    static const u32 tables[] = {0xD22990, 0xD229E0, 0xD22A94, 0xD22ABC, 0xD22AEC, 0xD22B14, 0xD22B7C, 0xD22BBC, 0xD22C04, 0xD22C44, 0xD22A38, 0xD22A38, 0xD22B3C, 0xD22A60, 0xD229B8};
    auto* c = reinterpret_cast<CautiousAttackCommand*>(fresh<u8>(0x40));
    c->table = tables[kind];
    setRef(c->group, g);
    if (kind >= kAttack && kind <= kCloseAttack) {
        c->observer.table = 0xD22B64;
        setRef(c->target, target);
        c->route = {0xD22BE4, static_cast<u8>(random.chance(30)), {}, random.below(5)};
    } else if (kind >= kMove && kind <= kRegroupingMove || kind == kPatrolTo) {
        auto* m = reinterpret_cast<CautiousMoveCommand*>(c);
        m->place = *place();
        if (kind == kCautiousMove) m->route = {0xD22AE4, static_cast<u8>(random.chance(30)), {}, random.below(5)};
    }
    setRef(g->command, static_cast<Command*>(c));
}

Planner* Stage::planner(PartyBrain* brain) {
    auto* p = fresh<CapturePlanner>();
    p->table = makeTable(kPlannerCode, {{0, [](Cpu& c) { stage::note("delete " + who(c.ecx)); leave(c, 1); }}, {12, [](Cpu& c) { stage::note("asked " + who(c.ecx)); leave(c, 0, salt(c.ecx) % 4 == 0); }}}, 16);
    p->groups.construct();
    setRef(p->brain, brain);
    names.push_back({addressOf(p), say("planner%d", static_cast<int>(names.size()))});
    return p;
}
void Stage::note(u32 function) {
    stubs[function] = [](Cpu& c) { const auto* text = [](u32 a) { return a ? at<char>(a) : "0"; }(argument(c, 1)); stage::note(who(c.ecx) + " " + text + " " + at<char>(argument(c, 2))); leave(c, 2); };
    ori::put_fn(function, stubs[function]);
}

// ---- the report
std::string Stage::name(u32 address) const {
    for (auto& [a, n] : names) if (a == address) return n;
    for (Unit* u : units) if (address > addressOf(u) && address < addressOf(u) + 0x2000) return name(addressOf(u)) + say("+%X", address - addressOf(u));
    if (address >= 0x0D000000 && address < 0x10000000) return "new";
    if ((address >= 0x08000000 && address < 0x08100000) || (address >= 0x7C000000 && address < 0x7E000000)) return "local";
    return say("%X", address);
}
std::string Stage::describe(const UnitValue& v) const {
    return name(v.type.address) + " (" + number(v.place.x) + " " + number(v.place.y) + ")" + say("%d ", v.hasPlace) + name(v.ordnance.address) + say(" %.5g %.5g %d\n", v.weight, v.whim, v.isNeutral);
}
std::string Stage::describe(const UnitValues& list) const {
    std::string t = say("%d values\n", list.size());
    for (const UnitValue& v : list) t += describe(v);
    return t;
}
static std::string describeCommand(const Command* c, const Stage& s) {
    if (!c) return "-";
    std::string t = say("%X ", c->table) + s.name(c->group.address);
    if (c->table >= ::game::exe::vtable::AiAttack) {
        const auto* a = static_cast<const AttackCommand*>(c);
        t += say(" %X %d ", a->observer.table, a->observer.unknown10) + s.name(a->target.address);
        if (c->table == ::game::exe::vtable::CautiousAttack) { const Route& r = static_cast<const CautiousAttackCommand*>(a)->route; t += say(" route %X %d %d", r.table, r.isRunning, r.attemptsLeft); }
    } else if (c->table >= 0xD22A94) {
        t += vec(addressOf(&static_cast<const MoveCommand*>(c)->place));
        if (c->table == ::game::exe::vtable::CautiousMove) { const Route& r = static_cast<const CautiousMoveCommand*>(c)->route; t += say(" route %X %d %d", r.table, r.isRunning, r.attemptsLeft); }
    }
    return t;
}
std::string Stage::describe(const Group* g) const {
    std::string t = name(addressOf(g)) + say(" %d:", g->members.count);
    if (g->members.head) for (Ref<Unit> u : g->members) t += " " + name(u.address) + (u->group.get() == g ? "" : "!");
    return t + " [" + describeCommand(g->command.get(), *this) + "] " + number(g->nextTick) + " " + name(g->planner.address);
}
std::string Stage::log() const {
    std::string t = written;
    for (const Group* g : groups) t += describe(g) + "\n";
    const auto list = [&](const char* title, const Groups& l) { if (l.isEmpty()) return; t += std::string(title) + say(" %d:", l.count); for (Ref<Group> g : l) t += " " + name(g.address); t += "\n"; };
    list("all", allGroups());
    list("emptied", emptiedGroups());
    for (s32 i = 0; i < 3; ++i) list("side", groupsOfSide(i));
    for (s32 i = 0; i < 8; ++i) list("party", groupsOfParty(i));
    for (const Unit* u : units) { const auto* p = at<FormationPlace>(addressOf(u) + 0x1D00); t += name(addressOf(u)) + " stands " + number(p->right) + " " + number(p->ahead) + "\n"; }
    return t;
}
}  // namespace stage
