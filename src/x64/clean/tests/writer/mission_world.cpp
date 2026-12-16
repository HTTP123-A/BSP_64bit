#include "mission_world.h"
#include <deque>
#if defined(_WIN32)
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, size_t, unsigned long, unsigned long*);
#else
#include <sys/mman.h>
#endif

namespace test {
void openImports() {
    void* table = reinterpret_cast<void*>(0xCE2000ull);
#if defined(_WIN32)
    unsigned long before;
    VirtualProtect(table, 0x1000, 4, &before);
#else
    mprotect(table, 0x1000, PROT_READ | PROT_WRITE);
#endif
}
World* World::current;
std::string& notes() { static std::string text; return text; }
std::string describe(const String& text) { return "'" + std::string(text.view()) + "'"; }
void standIn(u32 function, x32::Fn body) {
    keepStandIn(function);
    ori::put_fn(function, body);
}
const char* someName(Random& random) {
    static const char* const kNames[] = {"", "primary", "PRIMARY", "Second", "hidden_1", "b", "c", "zulu"};
    return kNames[random.below(8)];
}
String* newText(const char* text) { String* s = fresh<String>(); s->construct(text); return s; }
int World::numberOf(const Unit* unit) const {
    for (int i = 0; i < 6; ++i) if (units[i].get() == unit) return i;
    return -1;
}
// every case starts with the heap and the pool of small blocks as they were after the start of the program
static void freshHeap() {
    constexpr u32 kHeap = 0x0D000000;                                     // the oracle's; its first word = end of the used part
    static const std::vector<u8> start(x32::gp<u8>(kHeap), x32::gp<u8>(x32::m32(kHeap)));
    std::memcpy(x32::gp(kHeap), start.data(), start.size());
}
u32 hostFunction(x32::Fn body) {
    static std::vector<std::pair<x32::Fn, u32>> known;
    for (const auto& [function, address] : known) if (function == body) return address;
    static std::deque<std::string> names;                                 // the table keeps the pointer and knows a function by its name
    names.push_back(say("test_%d", static_cast<int>(known.size())));
    known.push_back({body, x32::host_fn(names.back().c_str(), body)});
    return known.back().second;
}
World::World(Random& random) {
    freshHeap();
    notes().clear();
    current = this;
    game = reinterpret_cast<Game*>(std::memset(allocate(0x2400), 0, 0x2400));
    game->localPlayer = random.chance(10) ? -1 : random.below(3);
    game->sessionMode = random.below(3);
    game->difficulty = random.below(3);
    for (int i = 0; i < 8; ++i) {
        Player* player = fresh<Player>();
        player->side = random.below(3);
        player->peer = random.chance(50) ? 70 + i : 0;
        setRef(game->players[i], player);
    }
    game::global<Ref<Game>>(::game::exe::var::theGame).address = addressOf(game);
    hud = fresh<Hud>();
    setRef(hud->objectives, fresh<HudPanel>());
    setRef(hud->scores, fresh<HudPanel>());
    hud->objectives->objectivesFresh = hud->scores->isFresh = 1;
    game::global<Ref<Hud>>(::game::exe::var::view).address = addressOf(hud);
    for (Ref<Unit>& unit : units) {
        setRef(unit, static_cast<Unit*>(std::memset(allocate(sizeof(Unit)), 0, sizeof(Unit))));
        unit->dead = random.chance(8);
        unit->removed = random.chance(8);
        unit->side = random.below(3);
    }
}
}  // namespace test

// the log of the game side (own/mission/storage.cpp): not kept in the test
namespace ultra { void Log(const char*, ...) {} }
