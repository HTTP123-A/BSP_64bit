// b8_fixed.cpp (big8 13/12, class 5): functions whose older C++ had a proven fault, written again. CHUA THU in game.
#include "b8.h"
#include <cmath>
using namespace b8;
namespace {
B8_FN(f941C20);
// LuaSpawn_ClearMaskInSphere(ECX = sphere centre, EDX = ray direction; ray length, ray origin, radius, 256-byte mask): clears the mask where the ray is inside
// the sphere. The old version lost EDX, which goes on to RaySphere unchanged.
void __fastcall f941C20(u32 centre, u32 dir, float len, u32 origin, float radius, u32 mask) {
    B8_IN(f941C20);
    F(origin + 4) = F(centre + 4);               // same height: a flat test
    float t0 = 0, t1 = 0;
    if (!Fast<u8>(::game::exe::fn::script::LuaSpawn_RaySphere, centre, dir, origin, radius, A(&t0), A(&t1))) return;
    const auto clamp = [len](float t) { if (0.0f > t) t = 0.0f; return t > len ? len : t; };
    const auto cell = [len](float t) { return static_cast<i32>(static_cast<i64>(std::floor(static_cast<float>(t / len * 255.0)))); };
    const i32 lo = cell(clamp(t0)), hi = cell(clamp(t1));
    memset(reinterpret_cast<void*>(mask + lo), 0, static_cast<u32>(hi - lo + 1));
}
const Row kRows[] = {
    {::game::exe::fn::models::BSP_LuaSpawn_ClearMaskInSphere, 7, {0x8B, 0x44, 0x24, 0x08, 0xD9, 0x41, 0x04}, B8_ENTRY(f941C20), &n_f941C20, "LuaSpawn_ClearMaskInSphere"},
};
}
const Table b8::kFixedRows = {kRows, sizeof kRows / sizeof *kRows};
