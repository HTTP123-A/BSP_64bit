// vls_lid_script.h - the script's way to a ship's lid (script/devices.cpp GunForceFireWithAngle(gun, x, z, "vls_lid")): a submarine's
// script opens the hatch nearest a world point before it spawns the missile there. The lid code (vls_lid_nodes.h, weapon_cpp.cpp unit)
// puts its function here when it first steps a gun (showFor / openFor); script/devices.cpp (another module, its Gun is a type of its own)
// calls through it. No definition outside a header, nothing that two units could both define: an inline accessor of one shared pointer.
// gun: any gun of the ship. false: no lid (the model has none, or no gun stepped yet): the script keeps its old way.
#pragma once
#include <atomic>

namespace weapon_cpp::vls_lids {
using OpenNearFn = bool (*)(void* gun, float x, float z, float* middleX, float* middleZ, float* openSeconds);
inline std::atomic<OpenNearFn>& openNearHook() { static std::atomic<OpenNearFn> fn{nullptr}; return fn; }
inline bool openNearForScript(void* gun, float x, float z, float* middleX, float* middleZ, float* openSeconds) {
    const OpenNearFn fn = openNearHook().load(std::memory_order_acquire);
    return fn != nullptr && gun != nullptr && fn(gun, x, z, middleX, middleZ, openSeconds);
}
}  // namespace weapon_cpp::vls_lids
