#include "ship_calls.h"
#include "own/native64/marshal_wake.h"
#include "own/shared/k3_direct.h"

namespace ships {
namespace {
void setTable(WakeShell* shell) { shell->table = exe::var::rdata::rdata_D09480; }

using game::entryOf;
using game::native64::Check;
using game::native64::shellAddress;
using game::native64::WakeMarshal;

game::Owners<Wake>& wakes() {
    static game::Owners<Wake> table;
    return table;
}
bool shipWake(u32 self, Check& check, std::vector<u32>& found) {
    constexpr auto offset = offsetof(Ship, wake);
    if (!self || self > UINT32_MAX - offset - sizeof(WakeShell))
        return check.fail("Wake", self, "invalid ship");
    if (!check.pointer(self + offset, sizeof(WakeShell), "ship wake")) return false;
    found.push_back(self + offset);
    return true;
}
const bool twins = game::native64::registerTwin<WakeShell, Wake, WakeMarshal, wakes>()
    && game::native64::registerThrough<WakeShell, Wake, WakeMarshal, wakes, shipWake>("ship");

Wake& wakeOf(const WakeShell* shell) {
    return *wakes().adopt(shellAddress(shell), [=](Wake& wake) {
        Check check;
        if (!WakeMarshal::importFrom(*shell, wake, check)) game::ownerStop(check.why, shell);
    });
}
void fillWake(WakeShell* shell, const Vec3* p, float angle) {
    wakeOf(shell).fill(p->x, p->y, p->z, angle);
}

WakeShell* constructWake(WakeShell* shell) {
    auto& wake = *wakes().make(shellAddress(shell));
    setTable(shell);
    for (int i = 0; i < 40; ++i) wake.points[i].turn = shell->points[i].turn;
    wake.lock = cdecl_<void*, exe::fn::effects::newLock>();
    thiscall<void, exe::fn::other::BSP_UnitPoseHistoryRing_Fill>(shell, &nowhere(), 0);
    wake.x = nowhere().x; wake.y = nowhere().y; wake.z = nowhere().z;
    return shell;
}
void destructWake(WakeShell* shell) {
    setTable(shell);
    auto lock = shellAddress(wakeOf(shell).lock);
    thiscall<void, exe::fn::effects::endLock>(&lock);
    shell->lock.address = 0;
    endWake(shell);
}
WakePoint* copyPoint(WakePoint* to, const WakePoint* from) {
    to->x = from->x; to->y = from->y; to->z = from->z;
    to->heading = from->heading; to->distance = from->distance; to->turn = from->turn;
    return to;
}
void copyWake(WakeShell* to, const WakeShell* from) {
    auto& target = wakeOf(to);
    const auto& source = wakeOf(from);
    target.current = source.current;
    for (int i = 0; i < 40; ++i) copyPoint(target.points + i, source.points + i);
}
void handoffWake(Ship* to, Ship* from) {
    const auto& source = wakeOf(&from->wake);
    const float x = source.x, z = source.z;
    to->matrix();
    from->matrix();
    const float dx = from->world.place.x - to->world.place.x;
    const float dz = from->world.place.z - to->world.place.z;
    const float movedX = dx + x, movedZ = dz + z;
    thiscall<void, exe::fn::ocean::BSP_UnitWake_CopySamples>(&to->wake, &from->wake);
    auto& target = wakeOf(&to->wake);
    target.x = movedX; target.y = 0; target.z = movedZ;
}
float magnitude(float x, float y, float z) {
    Vec3 delta{x, y, z};
    return thiscall<float, exe::fn::math::length>(&delta);
}
float spanLength(float x, float z) {
    float delta[] = {x, z};
    return thiscall<float, exe::fn::other::BSP_Vector2f_LengthWithCutoff>(delta);
}
void appendWake(WakeShell* shell, const Vec3* p, float heading, float turn) {
    wakeOf(shell).append(*p, heading, turn, nowhere(), magnitude, spanLength,
        [](WakePoint& to, const WakePoint& from) {
            copyPoint(&to, &from);
        });
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitPoseHistoryRing_Fill), "ship_wake_history", "fillWake", entryOf<x32::CC_THISCALL, &fillWake>()},
    {EXE_ROW(fn::ocean::BSP_UnitWake_CopySample24_Provisional), "ship_wake_history", "copyPoint", entryOf<x32::CC_THISCALL, &copyPoint>()},
    {EXE_ROW(fn::unitWake::appendSample), "ship_wake_history", "appendWake", entryOf<x32::CC_THISCALL, &appendWake>()},
    {EXE_ROW(fn::ships::UnitPoseHistoryRing_Construct), "ship_wake_history", "constructWake", entryOf<x32::CC_THISCALL, &constructWake>()},
    {EXE_ROW(fn::ocean::BSP_UnitWake_CopySamples), "ship_wake_history", "copyWake", entryOf<x32::CC_THISCALL, &copyWake>()},
    {EXE_ROW(fn::ocean::BSP_UnitWake_HandoffPoseAndTrail), "ship_wake_history", "handoffWake", entryOf<x32::CC_THISCALL, &handoffWake>()},
    {EXE_ROW(fn::effects::UnitPoseHistoryRing_Destruct), "ship_wake_history", "destructWake", entryOf<x32::CC_THISCALL, &destructWake>()},
};
extern "C" const x32::Fn k3a_00810020 = entryOf<x32::CC_THISCALL, &fillWake>();
extern "C" void k3_00810020(x32::Cpu& c) { k3a_00810020(c); }
extern "C" const x32::Fn k3a_00810160 = entryOf<x32::CC_THISCALL, &copyPoint>();
extern "C" void k3_00810160(x32::Cpu& c) { k3a_00810160(c); }
extern "C" const x32::Fn k3a_00810190 = entryOf<x32::CC_THISCALL, &appendWake>();
extern "C" void k3_00810190(x32::Cpu& c) { k3a_00810190(c); }
extern "C" const x32::Fn k3a_00815680 = entryOf<x32::CC_THISCALL, &copyWake>();
extern "C" void k3_00815680(x32::Cpu& c) { k3a_00815680(c); }
extern "C" const x32::Fn k3a_00815E20 = entryOf<x32::CC_THISCALL, &handoffWake>();
extern "C" void k3_00815E20(x32::Cpu& c) { k3a_00815E20(c); }
const bool installed = game::install(rows);
}  // namespace

Wake& wakeAt(const void* shell) { return wakeOf(static_cast<const WakeShell*>(shell)); }
Wake& vehicleWake(const void* vehicle) { return wakeOf(&static_cast<const Ship*>(vehicle)->wake); }
u32 wakeLock(u32 vehicle) { return shellAddress(vehicleWake(ptr<void>(vehicle)).lock); }
void endWake(void* shell) { wakes().drop(shellAddress(shell)); }
}  // namespace ships
