// vehicle_camera.cpp - the camera that rides on a vehicle: how far it may turn, and the rows of its settings table.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

constexpr float kPi = 3.14159274f, kHalfPi = 1.57079637f;

struct TurnLimits { float leftmost, rightmost, lowest, highest; };        // radians
static_assert(offsetof(TurnLimits, rightmost) == 0x4 && offsetof(TurnLimits, lowest) == 0x8 && offsetof(TurnLimits, highest) == 0xC);

// 78E230
// a new camera may turn all the way round and from straight down to straight up
TurnLimits* initLimits(TurnLimits* self) {
    *self = {-kPi, kPi, -kHalfPi, kHalfPi};
    return self;
}

struct Text { u32 size; Ref<char> letters; };                             // the game's own text: length, then the letters
struct CameraRow {
    Text name;
    u32 settings[16];
    s32 numbers[4];
    u8 flag;
};
static_assert(offsetof(CameraRow, settings) == 0x8 && offsetof(CameraRow, numbers) == 0x48 && offsetof(CameraRow, flag) == 0x58);

// 5CD070
// copies a row of the vehicle camera table: the name through the game's text (sized, then its letters), the rest as it is
CameraRow* copyRow(CameraRow* self, const CameraRow* from) {
    self->name = {0, {0}};
    if (self != from) {
        call(::game::exe::fn::other::BSP_NativeString_Resize, self, {from->name.size, 1});
        if (from->name.size != 0) call(::game::exe::fn::other::memcpy, 0, {self->name.letters, from->name.letters, self->name.size});
    }
    std::memcpy(self->settings, from->settings, sizeof self->settings);
    for (int i = 0; i < 4; ++i) self->numbers[i] = from->numbers[i];
    self->flag = from->flag;
    return self;
}

x32::Rep rows[] = {
    {0x78E230, "camera_vehicle", "initLimits", GAME_MEMBER(initLimits)},
    {0x5CD070, "camera_vehicle", "copyRow", GAME_MEMBER(copyRow)},
};
extern "C" const x32::Fn k3a_0078E230 = GAME_MEMBER(initLimits); extern "C" void k3_0078E230(x32::Cpu& c) { k3a_0078E230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CD070 = GAME_MEMBER(copyRow); extern "C" void k3_005CD070(x32::Cpu& c) { k3a_005CD070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
