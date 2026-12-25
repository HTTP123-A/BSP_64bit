// camera_test.cpp - what scripts, scene files and engine movies ask of the camera and have not got: a reference without a unit, a camera the class has not, an action number of no action, a path with
// gaps, a movie without its two entities, a group of a scene file without its keys.
// the 64-bit part of the camera lies at 4 GB, where AddressSanitizer has its own memory
// flags: -fno-sanitize=address -D_GLIBCXX_ASSERTIONS -I../game/camera/camera_input/include -Iclean/tests/mem_review/port_paths/tree/camera/here
#include "guest_test.h"
#include "../../own/native64/twin.cpp"
#include "../../own/shared/strings.cpp"
#include "../../own/camera_input/mov_cam_enter_mode.cpp"
#include "../../own/generated_camera_and_input/h551440_01.cpp"
#include "../../own/generated_camera_and_input/xcamera_and_input432750e_01.cpp"
#include "../../own/generated_camera_and_input/xcamera_and_input7a6b90e_01.cpp"
#include "../../own/generated_camera_and_input/xcamera_and_input7af150e_01.cpp"
#include "../../../../game/camera/camera_input/src/ci_round3.h"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static float& number(u32 at) { return *x32::gp<float>(at); }
static u32 table(std::initializer_list<std::pair<int, u32>> slots) { const u32 t = block(0x100); for (const auto& [n, f] : slots) word(t + 4 * n) = f; return t; }
static u32 camera(s32 mode) {                                               // a MovCam with the game around it
    guest_test::lenient = true; const u32 cam = block(0x500), game = block(0x2300), node = block(0x130), hud = block(0x100); word(owners::gamePlace()) = game; word(game + 0x19FC) = node; stub(fn::camera::BSP_WeatherConfig_ApplyCameraShake, [](Cpu& c) { answer(c, 0); }); chars(node)[0x5C] = 2;
    stub(0x00F10000, [](Cpu& c) { answer(c, 0); }); word(cam + 0x170) = table({{3, 0x00F10000}}); word(cam + 0x384) = u32(mode); word(cam + 0x4D0) = hud; return cam;
}
static u32 unit(s32 cameras) {
    const u32 u = block(0x540), cls = block(0x100); word(u) = table({{13, 0x00F10004}}); word(u + 0x538) = cls; chars(u)[0xC8] = 1; stub(0x00F10004, [](Cpu& c) { answer(c, arg(c, 0)); });
    if (cameras >= 0) { const u32 list = block(8); word(cls + 0xBC) = list; word(list + 4) = u32(cameras); } return u;
}
static void enter(u32 cam, u32 seed) { ::game::call<u32>(0x7A5110, cam, {seed}); }
TEST("a camera at a place, without a unit") {
    static const u32 place = block(12); number(place) = 1; number(place + 4) = 2; number(place + 8) = 3; stub(fn::camera::BSP_CameraRef_Resolve, [](Cpu& c) { answer(c, place); }); static int applied; stub(fn::other::BSP_MovCam_ApplyPositionAndAngles, [](Cpu&) { ++applied; });
    for (const s32 mode : {3, 4}) { word(owners::viewPlace()) = block(0x100); word(word(owners::viewPlace()) + 0x98) = block(0x60); const u32 cam = camera(mode); applied = 0; enter(cam, 1); CHECK(number(cam + 0x394) == 1 && number(cam + 0x39C) == 3); CHECK(applied == 1); }
}
TEST("a camera the unit's class has not") {
    static const u32 room = block(0x100); static s32 asked; const auto fresh = [](Cpu& c) { answer(c, block(0x100)); }; for (const u32 f : {u32(fn::camera_and_input::fn_7A0AC0), u32(fn::camera_and_input::fn_7A4E10), u32(fn::camera::BSP_VehicleCameraArray_At)}) stub(f, fresh);
    stub(fn::camera_and_input::fn_418170, [](Cpu& c) { asked = s32(arg(c, 0)); answer(c, room); });
    const struct { s32 cameras, index, used; } kCases[] = {{2, -1, 0}, {2, 1, 1}, {2, 98, 0}, {0, 0, 0}, {-1, 5, 0}, {-1, 0, 0}};
    for (const auto& k : kCases) { const u32 cam = camera(2); word(cam + 0x38C) = unit(k.cameras); word(cam + 0x388) = u32(k.index); guest_test::logged = 0; asked = -9; enter(cam, 0); CHECK(asked == k.used); CHECK(s32(word(cam + 0x388)) == k.used); CHECK(guest_test::logged == (k.used != k.index)); }
}
struct Engine {                                                              // what the templates of camera_input ask of the program
    u32 mark() { return 0; } void release(u32) {} u32 local(u32 n) { return block(n); } u32 r32(u32 a) { return word(a); } u8 r8(u32 a) { return *x32::gp<u8>(a); } float rf(u32 a) { return number(a); } void w32(u32 a, u32 x) { word(a) = x; } void w8(u32 a, u8 x) { *x32::gp<u8>(a) = x; } void wf(u32 a, float x) { number(a) = x; }
    template <class... A> u32 call(u32 f, u32 self, std::initializer_list<u32> a = {}) { Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 4 + 4 * u32(a.size()); u32 at = c.esp + 4; for (const u32 x : a) word(at) = x, at += 4; c.ecx = self; x32::call(c, f); c.esp = esp; return c.eax; }
};
TEST("a script listens to an action that is none") {
    guest_test::lenient = true; static const u32 manager = block(0x24), channel = block(12), actions = block(2 * 0x30); word(manager + 4) = actions; word(manager + 8) = 2; chars(actions)[0x30 + 0x28] = 1;
    const u32 names = block(8), first = block(0x18), listener = block(0x20), numbers = block(8); word(channel + 4) = names; word(channel + 8) = 1; word(names) = first; word(first) = names; word(first + 0x14) = listener; word(listener + 0x14) = numbers;
    u32 last = numbers; for (const u32 n : {3000000u, 1u, 0xF0000000u, 5000000u}) { const u32 node = block(0x10); word(last) = node; word(node) = numbers; word(node + 0xC) = n; last = node; }
    static int heard; heard = 0; stub(ci::kChannelIndex, [](Cpu& c) { answer(c, channel); }); stub(ci::kInputMgrGet, [](Cpu& c) { answer(c, manager); }); stub(ci::kDwordVecAppend, [](Cpu& c) { heard += word(arg(c, 0)) == 1 ? 1 : 100; });
    for (const u32 f : {u32(ci::kSetIterNext), u32(ci::kMapIterNext)}) stub(f, [](Cpu& c) { word(c.ecx + 4) = word(word(c.ecx + 4)); }); Engine e; ci::WarningPumpInputChannel_982540(e, block(0x200)); CHECK(heard == 1);
}
TEST("an engine movie in a scene without its camera places") {
    guest_test::lenient = true; word(v::theGame) = block(0x2300); const u32 track = block(0x220); word(track + 0x1D4) = 1; ::game::call(fn::camera::BSP_CameraTrack_UpdateShakes, track); ::game::call(fn::camera::BSP_CameraTrack_UpdateShakes, track); CHECK(guest_test::logged == 1);
}
static std::vector<s32> keys; static size_t at; static u32 walked; static s32 blend;
static void pathOf(std::vector<s32> given, u32 cam) {
    guest_test::lenient = true; keys = std::move(given); at = 0; walked = 0xFFFFFFFF; for (u32 o = 0x478; o < 0x488; o += 4) word(cam + o) = 0;
    stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, at >= keys.size()); }); stub(fn::mission::nextPair, [](Cpu&) { ++at; }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(keys[at])); }); stub(fn::scriptArgs::toNumber, [](Cpu& c) { answerFloat(c, 0); });
    stub(fn::crt::newMemory, [](Cpu& c) { answer(c, block(arg(c, 0))); });
    stub(fn::other::fn_79EB10, [](Cpu& c) { const u32 n = arg(c, 0), old = word(c.ecx + 4), had = old ? (word(c.ecx + 8) - old) / 4 : 0, room = block(4 * n); for (u32 i = 0; i < had; ++i) word(room + 4 * i) = word(old + 4 * i); word(c.ecx + 4) = room; word(c.ecx + 8) = room + 4 * n; });
    stub(fn::other::BSP_MovCam_BeginPathWalk, [=](Cpu&) { walked = (word(cam + 0x480) - word(cam + 0x47C)) / 4; for (u32 i = blend ? 0 : 2; i < walked; ++i) CHECK(word(word(cam + 0x47C) + 4 * i) != 0); });
    Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 0x40; for (int i = 0; i < 12; ++i) word(c.esp + 4 + 4 * i) = 0; word(c.esp + 4 + 24) = u32(blend); word(c.esp + 4 + 20) = u32(blend); c.ecx = cam; x32::call(c, fn::movCam::setPathWalkPointProperty); c.esp = esp;
}
TEST("a camera path with gaps in its table") {
    const u32 cam = block(0x500);
    for (const s32 b : {0, 1}) { blend = b; const u32 own = b ? 0 : 2; pathOf({1, 2, 3}, cam); CHECK(walked == own + 3); CHECK(guest_test::logged == 0); pathOf({1, 3, 7}, cam); CHECK(walked == own + 3); CHECK(guest_test::logged == 1); pathOf({0, -5, 1, 1000000000}, cam); CHECK(walked == own + 1); CHECK(guest_test::logged == 4); word(cam + 0x384) = 5; pathOf({}, cam); CHECK(walked == 0xFFFFFFFF); CHECK(word(cam + 0x384) == 0); guest_test::logged = 0; }
}
TEST("path points of a scene without their keys") {
    guest_test::lenient = true; word(v::theGame) = block(0x2300); const u32 path = block(0x40), list = block(4), point = block(0x4C), entity = block(0xC); word(path + 8) = list; word(path + 0xC) = list + 4; word(list) = point; word(point + 0x44) = 7; word(point + 0x20) = 7;
    stub(fn::script::pathPointCountCall, [](Cpu& c) { answer(c, 1); }); ::game::call(fn::camera::BSP_CameraPath_LoadPathPoints, path, {entity}); CHECK(word(point + 0x44) == 0 && word(point + 0x20) == 0); CHECK(guest_test::logged >= 9);
}
TEST("camera shots of a scene without their keys") { guest_test::lenient = true; const u32 found = block(0x10); word(found + 4) = 6; word(found + 0xC) = block(8); ::game::call(fn::camera::BSP_IdleCamera_LoadShotPairs, found); CHECK(guest_test::logged >= 8); }
