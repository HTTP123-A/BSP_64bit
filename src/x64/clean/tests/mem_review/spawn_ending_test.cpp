// spawn_ending_test.cpp - a SpawnNew that finds no place comes to an end (mr_spawn_ending.h): the queue (94C490), the search (94A140), the group (949300) and the
// rule of a free place (941D30) are the product's own; map, units and the making of the members are stubs. The searches of the real missions IJN28, IJN14.
#include "guest_env.h"
#include "../../../../game/mission/mission_rules/src/mr_rules.h"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using Env = GuestEnv<mr::CallRet>;
static float edge = 50000.0f, edgeZ = 0; static map::Edge theEdge;                 // edgeZ: 0 = a square map
namespace map { Edge& edgeOf(std::uint32_t) { const float z = edgeZ ? edgeZ : edge; theEdge = {-edge, 0, z, edge, 0, -z}; return theEdge; } }
static u32 game_, world_, manager, request, node, classOfUnits; static int requeued, made, places, mostPlaces; static float madeX, madeZ, closest; static bool land = false;
static float& real(u32 at) { return *x32::gp<float>(at); }
static void multiply(Cpu& c) { float o[16]; const float *a = x32::gp<float>(c.ecx), *b = x32::gp<float>(arg(c, 1)); for (int r = 0; r < 4; ++r) for (int k = 0; k < 4; ++k) { o[4 * r + k] = 0; for (int i = 0; i < 4; ++i) o[4 * r + k] += a[4 * r + i] * b[4 * i + k]; } const u32 to = arg(c, 0); std::memcpy(chars(to), o, 64); answer(c, to); }
static void unitAt(float x, float y, float z, u32 side) {                    // one more unit that needs room
    const u32 n = block(12), o = block(0x140); word(n + 4) = word(world_ + 0x58); word(n + 8) = o; word(world_ + 0x58) = n; word(o + 0x54) = side; chars(o)[0xC8] = 1; real(o + 0xFC) = x; real(o + 0x100) = y; real(o + 0x104) = z;
}
// refPos x z, the look turned to the middle of the map, a full circle or an arc, 200..2500 m, `count` squadrons in a row
static void ask(float x, float z, float low, float high, int count, const char* callback, float enemy = 2000.0f) {
    guest_test::lenient = true; guest_test::logged = 0; requeued = made = 0; closest = 1e9f; mr::spawn_ending::waiting().clear(); real(mr::G_TIME) = 100;
    game_ = block(0x3000); world_ = block(0x200); word(mr::G_GAME) = game_; word(game_ + 0x19CC) = world_; const u32 settings = block(0x400); real(settings + 0x2DC) = 0.5f; stub(fn::score::settings, [=](Cpu& c) { answer(c, settings); });
    manager = block(16); const u32 head = block(12); node = block(12); request = block(0xDC); word(manager + 4) = head; word(manager + 8) = 1; word(head) = word(head + 4) = node; word(node) = word(node + 4) = head; word(node + 8) = request;
    const u32 members = block(16 * count), offsets = block(12 * count), table = block(0x100); classOfUnits = block(0x100); word(classOfUnits) = table; word(table + 0x18) = 0x200; stub(0x200, [](Cpu& c) { answer(c, arg(c, 0) == (land ? 6u : 15u)); }); real(classOfUnits + 0xA0) = 100;
    for (int i = 0; i < count; ++i) { word(members + 16 * i) = classOfUnits; real(offsets + 12 * i) = 205.0f * (i % 3); real(offsets + 12 * i + 8) = -205.0f * (i / 3); }
    const u32 r = request; word(r + 4) = members; word(r + 8) = word(r + 12) = members + 16 * count; word(r + 0x90) = offsets; word(r + 0x94) = word(r + 0x98) = offsets + 12 * count;
    const u32 frame = block(64); const float n = std::hypot(x, z), fx = -x / n, fz = -z / n; const float m[16] = {fz, 0, -fx, 0, 0, 1, 0, 0, fx, 0, fz, 0, x, 500, z, 1}; std::memcpy(chars(frame), m, 64); stub(fn::spawnRefFrame::getMatrix, [=](Cpu& c) { answer(c, frame); });
    real(r + 0x68) = low; real(r + 0x6C) = high; real(r + 0x70) = 200; real(r + 0x74) = 2500; word(r + 0x78) = 0; word(r + 0x7C) = 7; word(r + 0x80) = 0xFFFFFFFF; word(r + 0x84) = u32(strlen(callback)); word(r + 0x88) = text(callback);
    const float spacing[7] = {100, enemy, 100, 500, 100, 10000, enemy * enemy}; std::memcpy(chars(r + 0x9C), spacing, 28);
    stub(fn::nativeString::equalsCStringInsensitive, [](Cpu& c) { answer(c, !strcasecmp(chars(word(c.ecx + 4)), arg(c, 0) == u32(v::text::supportmanager) ? "supportmanager" : "")); });
    stub(fn::ship::multiplied, multiply); stub(fn::matrix::buildRotationY, [](Cpu& c) { const float a = real(c.edx), m[16] = {std::cos(a), 0, -std::sin(a), 0, 0, 1, 0, 0, std::sin(a), 0, std::cos(a), 0, 0, 0, 0, 1}; std::memcpy(chars(c.ecx), m, 64); answer(c, c.ecx); });
    stub(fn::other::BSP_Vector3f_Length, [](Cpu& c) { answerFloat(c, std::sqrt(double(real(c.ecx)) * real(c.ecx) + double(real(c.ecx + 4)) * real(c.ecx + 4) + double(real(c.ecx + 8)) * real(c.ecx + 8))); });
    stub(fn::other::fn_941350, [](Cpu& c) { Env e; answer(c, mr::spawn_member_count_941350(e, c.ecx)); }); stub(fn::other::BSP_SpawnRequest_SolvePlacement, [](Cpu& c) { Env e; places = 0; const u32 at = guest_test::used; mr::spawn_solve_94a140(e, c.ecx); guest_test::used = at; mostPlaces = std::max(mostPlaces, places); });
    stub(fn::app::BSP_SpawnRequest_TryFrame, [](Cpu& c) { Env e; ++places; const u32 at = guest_test::used; mr::spawn_try_frame_949300(e, c.ecx, arg(c, 0), arg(c, 1)); guest_test::used = at; });
    stub(fn::spawnRequest::memberPlacementLegal, [](Cpu& c) { Env e; const u32 at = guest_test::used; answer(c, mr::spawn_placement_legal_941d30(e, c.ecx, c.edx, arg(c, 0), arg(c, 1), arg(c, 3))); guest_test::used = at; });
    stub(fn::planes::isOutsideMap, [](Cpu& c) { const u32 p = arg(c, 0); answer(c, std::fabs(real(p)) > edge || std::fabs(real(p + 8)) > (edgeZ ? edgeZ : edge)); }); stub(fn::ship::createBody, [](Cpu& c) { answer(c, 0x300); }); stub(fn::ai::AvoidZoneGroup_DistanceWithinSlack, [](Cpu& c) { answerFloat(c, 1e4); });
    stub(fn::mission::SpawnRequest_CreateMembers, [](Cpu& c) { ++made; madeX = real(arg(c, 0) + 0x30); madeZ = real(arg(c, 0) + 0x38); chars(c.ecx)[0xC0] = 1; });
    stub(fn::mission::SpawnManager_RequeueRequest, [](Cpu&) { ++requeued; }); const u32 one = block(16); word(one) = classOfUnits; stub(fn::menu::fn_644290, [=](Cpu& c) { answer(c, one); }); stub(fn::mission::function_941370, [=](Cpu& c) { answer(c, one); });
}
static float steps(float seconds) {                                          // the queue once every 0.6 s until the units are there; the seconds that took
    const float begin = real(mr::G_TIME); word(manager + 12) = 0;
    while (!made && real(mr::G_TIME) - begin < seconds) { real(mr::G_TIME) += 0.6f; const u32 at = guest_test::used; Env e; mr::spawn_drain_94c490_t<double>(e, manager); guest_test::used = at; }
    return real(mr::G_TIME) - begin;
}
static float off(float x, float z) { return std::hypot(madeX - x, madeZ - z); }
constexpr float kPi = 3.14159274f;
TEST("a place on the map comes at once, as in the game") { ask(20000, 1000, 0, 2 * kPi, 9, "luaWave"); CHECK(steps(10) < 1); CHECK(made == 1); CHECK(requeued == 0); CHECK(guest_test::logged == 0); CHECK(mr::spawn_ending::waiting().empty()); }
TEST("IJN28: 12.5 km outside the map") {
    ask(62493, 1000, 0, 0, 9, "luaAirStrikeSpawned"); steps(59); CHECK(made == 0); CHECK(guest_test::logged == 0); CHECK(requeued > 90);
    const float t = steps(60); CHECK(made == 1); CHECK(t < 15); CHECK(guest_test::logged == 2); CHECK(guest_test::lastLog.find("luaAirStrikeSpawned") != std::string::npos); CHECK(std::fabs(madeX) <= edge && std::fabs(madeZ) <= edge); CHECK(off(62493, 1000) < 12493 + 1100); CHECK(mr::spawn_ending::waiting().empty());
    CHECK(real(request + 0x70) == 200); CHECK(real(request + 0x74) == 2500); CHECK(real(request + 0xA0) == 2000);   // what the script asked for is as it was
}
TEST("the place is on the map and an enemy stands there") { ask(20000, 1000, 0, 0, 3, "luaWave", 4000); unitAt(20000, 500, 1000, 1); steps(59); CHECK(made == 0); steps(20); CHECK(made == 1); CHECK(off(20000, 1000) > 3900); CHECK(off(20000, 1000) < 4800); }
TEST("the enemy leaves before the time is up: the place the script wanted") { ask(20000, 1000, 0, 0, 3, "luaWave", 4000); unitAt(20000, 500, 1000, 1); steps(30); CHECK(made == 0); word(world_ + 0x58) = 0; CHECK(steps(10) < 1); CHECK(off(20000, 1000) < 300); CHECK(guest_test::logged == 0); }
TEST("IJN16: the map is longer than it is wide, the nearest place is 10 km away") { edge = 43500; edgeZ = 50000; ask(-12075, 60000, 0, 0, 2, "luaWave"); steps(90); CHECK(made == 1); CHECK(off(-12075, 60000) < 11000); }
TEST("no free place on the whole map") {
    edge = 5000; ask(1000, 1000, 0, 0, 1, "luaWave", 30000); unitAt(0, 500, 0, 1); steps(900); CHECK(made == 1); CHECK(guest_test::logged >= 3); CHECK(off(0, 0) > 1800);
}
TEST("a player's own order waits for its place") { ask(62493, 1000, 0, 0, 1, "supportmanager"); steps(300); CHECK(made == 0); CHECK(guest_test::logged == 0); }
TEST("another mission begins: its request has its own time") { ask(62493, 1000, 0, 0, 1, "luaWave"); steps(50); CHECK(mr::spawn_ending::waiting().size() == 1); real(mr::G_TIME) = 5; steps(55); CHECK(made == 0); steps(30); CHECK(made == 1); }
TEST("a new request at the address of one that the script took back") { ask(62493, 1000, 0, 0, 1, "luaWave"); steps(50); word(request + 0x7C) = 9; steps(55); CHECK(made == 0); CHECK(mr::spawn_ending::waiting().size() == 1); steps(30); CHECK(made == 1); }
TEST("one step of the queue looks at a bounded number of places") { edge = 150000; ask(290000, 280000, 0, 0, 9, "luaWave"); mostPlaces = 0; steps(600); CHECK(made == 1); printf("most places in one step: %d\n", mostPlaces); CHECK(mostPlaces < 9000); }
