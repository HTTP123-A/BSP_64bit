// fast_guns.cpp - [fast_guns]: the per-gun chain (85A270 -> 72B2D0 -> 43FF40 -> 859550 -> B6DB10) as one C++ call and the
// scene node setters with SSE. claude3 modern_algos_1312 p3, 13/12/2026. CHUA THU TRONG GAME. Code: modules/guns/fast/gun_chain.h
//   enabled=0 old path | 1 fast | 2 verify: the old path runs, the fast decisions are compared (BSPCHECK fastguns_bad must be 0)
//   skip_valid=1 (only with enabled): also skip a node whose world matrix is valid and whose local matrix is unchanged
//   nodes=0 | 1 SSE set_local / refresh_world / set_world / invalidate | 2 compare refresh_world
// Works only where our ports own the functions it replaces: a VA that is not hooked (ini switch off) -> stays off.
#include "../ultra.h"
#include <windows.h>
#include "../../modules/guns/fast/fast_guns.h"
#include "../../modules/guns/fast/fast_nodes.h"
#include "../../modules/guns/fast/gun_chain_verify.h"

extern "C" { int bsp_fast_guns = 0; int bsp_fast_nodes = 0; }
namespace fg { State g; alignas(64) static Rec g_tab[kRecs + kWays]; }

namespace {
volatile long g_nodeChecked, g_nodeBad, g_logs;
void Bad(const char* what, uint32_t obj) {
    if (InterlockedIncrement(&g_logs) <= 20) ultra::Log("FASTGUNS bad %s obj=%08X", what, obj);
}
void Comp(ultra::CompStats& s) {
    const fg::Stats& t = fg::g.st;
    s.calls = t.guns; s.bad = t.bad + g_nodeBad; s.mode = bsp_fast_guns == 2 ? "verify" : "replace";
    ultra::Log("BSPCHECK fastguns_mode=%d fastguns_calls=%lld fastguns_same_angles=%lld fastguns_nodes=%lld fastguns_skip_dirty=%lld "
               "fastguns_skip_valid=%lld fastguns_animated=%lld fastguns_checked=%lld fastguns_bad=%lld fastnodes_mode=%d fastnodes_checked=%ld fastnodes_bad=%ld",
               bsp_fast_guns, t.guns, t.sameAngles, t.nodes, t.skipDirty, t.skipValid, t.animated, t.checked, t.bad, bsp_fast_nodes, g_nodeChecked, g_nodeBad);
}
bool Hooked(uint32_t va) { return *reinterpret_cast<const uint8_t*>(va) == 0xE9; }
}  // namespace

extern "C" void __cdecl bsp_fast_gun_update(uint32_t gun, float dt, void(__fastcall* old)(uint32_t, uint32_t, float)) {
    if (bsp_fast_guns == 1) { fg::Update(gun, dt); return; }
    fg::Verify v(gun, dt);
    old(gun, 0, dt);
    if (const char* what = v.Check()) Bad(what, gun);
}
extern "C" void __cdecl bsp_fast_gun_recoil(uint32_t gun, float dt) { fg::Recoil(gun, dt); }
extern "C" void __cdecl bsp_fast_gun_angles(uint32_t gun) { fg::Angles(gun); }
extern "C" void __cdecl bsp_fast_nodes_check_world(uint32_t node) {
    InterlockedIncrement(&g_nodeChecked);
    if (!fg::WorldMatches(node, node + 0xF0)) { InterlockedIncrement(&g_nodeBad); Bad("node world", node); }
}

namespace ultra::fastguns {
void Install() {
    const int want = IniInt("fast_guns", "enabled", 0), nodes = IniInt("fast_guns", "nodes", 0);
    if (!want && !nodes) return;
    fg::g.tab = fg::g_tab;
    fg::g.skipValid = IniInt("fast_guns", "skip_valid", 1) != 0;
    const bool nodeHooks = Hooked(::game::exe::fn::cameraInput::setLocalMatrix) && Hooked(::game::exe::fn::node::refreshWorld) && Hooked(::game::exe::fn::scene::forgetWorldPlace) && Hooked(::game::exe::fn::scene::setNodeWorldPlace);
    static const uint8_t kGroup[7] = {0x83, 0xA1, 0x38, 0x01, 0x00, 0x00, 0xC3};   // B6DBC0 / B6DBE0 are inlined: must be the original
    const bool plain = !memcmp(reinterpret_cast<const void*>(fg::X_GROUP_INVALIDATE), kGroup, 7) && !memcmp(reinterpret_cast<const void*>(fg::X_NODE_NOTIFY), kGroup, 6);
    const bool gunHooks = Hooked(::game::exe::fn::weapons::BSP_TurningGun_Update) && Hooked(::game::exe::fn::gun::updateRecoil) && Hooked(::game::exe::fn::gun::syncAnimation) && Hooked(::game::exe::fn::turningGun::turnModel);
    if (nodeHooks && plain) {
        bsp_fast_nodes = nodes;
        if (gunHooks) bsp_fast_guns = want;
    }
    Log("fast_guns: enabled=%d (asked %d, gun hooks %d) nodes=%d (asked %d, node hooks %d, group code %s) skip_valid=%d - CHUA THU", bsp_fast_guns, want,
        gunHooks, bsp_fast_nodes, nodes, nodeHooks, plain ? "original" : "CHANGED", fg::g.skipValid);
    if (bsp_fast_guns || bsp_fast_nodes) CompRegister("fastguns", "replace", &Comp);
}
}  // namespace ultra::fastguns
