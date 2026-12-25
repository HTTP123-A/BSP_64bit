// pass_state_test.cpp - the hull decal pass leaves the game's pipeline as it found it (hull_decal_packet.h drawPassRestoring, used by
// renderer/src/host_dx11/bsp_r4host_hulldecal.inl afterDraw). No game, no GPU: a recording device context and the host's binding cache.
// Built and run by run.py: as it is (must pass) and with /DHULL_DECALS_PLANT=6 (the B20 leak: the pass marks its own blend / depth / PS as the
// bound ones and never re-binds the game's; must fail).
//
// The host (bsp_r4host.cpp bindState) re-binds a draw's PS when it differs from the cache g_b, but blend / depth-stencil / raster only when the
// game's render states changed since the last draw (lean memo on g_rsGen), and quickDraw re-binds nothing of that. Modelled here as hostDraw().
// shipproof row 13 (B20, SP_USN13c/d vs e): with [v] hull_decals=1 every ship hit by a shell turned into a white / cyan see-through ghost.
#include "../../../renderer/src/host_dx11/hull_decal_packet.h"
#include <cstdio>
#include <cstring>
#include <vector>

namespace {
int failures = 0, checks = 0;
void expect(bool ok, const char* what) { ++checks; if (!ok) { ++failures; std::printf("FAIL %s\n", what); } }

struct PS { const char* name; }; struct BS { const char* name; }; struct DSS { const char* name; }; struct CB { const char* name; };
struct Device {                                  // what is bound on the (fake) device
    const PS* ps = nullptr; const CB* pcb[16] = {}; const BS* bs = nullptr; float bf[4] = {1, 1, 1, 1}; unsigned mask = ~0u;
    const DSS* dss = nullptr; unsigned sref = 0;
    bool operator==(const Device& o) const {
        return ps == o.ps && !std::memcmp(pcb, o.pcb, sizeof pcb) && bs == o.bs && !std::memcmp(bf, o.bf, sizeof bf) && mask == o.mask && dss == o.dss && sref == o.sref;
    }
};
struct Ctx {                                      // the ID3D11DeviceContext calls the pass makes
    Device now; std::vector<Device> draws;
    void PSSetShader(const PS* p, const void*, unsigned) { now.ps = p; }
    void PSSetConstantBuffers(unsigned first, unsigned n, const CB* const* b) { for (unsigned i = 0; i < n; ++i) now.pcb[first + i] = b[i]; }
    void OMSetBlendState(const BS* b, const float* f, unsigned m) { now.bs = b; for (int i = 0; i < 4; ++i) now.bf[i] = f ? f[i] : 1.f; now.mask = m; }
    void OMSetDepthStencilState(const DSS* d, unsigned r) { now.dss = d; now.sref = r; }
    void DrawIndexed(unsigned, unsigned, int) { draws.push_back(now); }
};
struct Bound { bool valid = false; const PS* ps = nullptr; const BS* bs = nullptr; float bf[4] = {}; const DSS* dss = nullptr; unsigned sref = 0; };

// the game's states of a draw
struct GameState { const PS* ps; const BS* bs; float bf[4]; const DSS* dss; unsigned sref; unsigned rsGen; };
struct Host {
    Ctx c; Bound b; unsigned rsDone = 0;
    void bindState(const GameState& g) {         // bsp_r4host.cpp bindState: PS by cache compare, blend / depth only when the render states changed
        const bool all = !b.valid;
        if (all || b.ps != g.ps) { c.PSSetShader(g.ps, nullptr, 0); b.ps = g.ps; }
        if (all || rsDone != g.rsGen) {
            rsDone = g.rsGen;
            if (all || b.bs != g.bs || std::memcmp(b.bf, g.bf, sizeof b.bf)) { c.OMSetBlendState(g.bs, g.bf, 0xFFFFFFFFu); b.bs = g.bs; std::memcpy(b.bf, g.bf, sizeof b.bf); }
            if (all || b.dss != g.dss || b.sref != g.sref) { c.OMSetDepthStencilState(g.dss, g.sref); b.dss = g.dss; b.sref = g.sref; }
        }
        b.valid = true;
    }
    void draw(const GameState& g, bool quick) { if (!quick) bindState(g); c.DrawIndexed(36, 0, 0); }   // quickDraw: nothing of this re-bound
};

const PS psShip{"ship0T3"}, psGun{"gunindexed0T3"}, psDecal{"PS_HullDecal"}, psParts{"PS_HullDecalParts"};
const BS bsOpaque{"opaque"}, bsAlpha{"alpha"}, bsDecal{"dest x src RGB"};
const DSS dssLess{"less, write, stencil"}, dssDecal{"equal, no write"};
const CB cbDraw{"cbHullDecalDraw"}, cbShip{"cbHullDecalShip"}, cbParts{"cbHullDecalParts"};
const CB* const decalCbs[2] = {&cbDraw, &cbShip};

bool isGame(const Device& d, const GameState& g) {
    return d.ps == g.ps && d.bs == g.bs && !std::memcmp(d.bf, g.bf, sizeof d.bf) && d.mask == 0xFFFFFFFFu && d.dss == g.dss && d.sref == g.sref && !d.pcb[8] && !d.pcb[9] && !d.pcb[10];
}
void decalPass(Host& h) { hulldecal::drawPassRestoring(h.c, h.b, &psDecal, &bsDecal, &dssDecal, decalCbs, 36, 0, 0); }
void partsPass(Host& h) { hulldecal::drawPartsPassRestoring(h.c, h.b, &psParts, &bsDecal, &dssDecal, decalCbs, &cbParts, 36, 0, 0); }
}  // namespace

int main() {
    const GameState hull{&psShip, &bsOpaque, {0.25f, 0.5f, 0.75f, 1.f}, &dssLess, 3, 7};
    const GameState gun{&psGun, &bsOpaque, {0.25f, 0.5f, 0.75f, 1.f}, &dssLess, 3, 7};      // same render states as the hull: no blend / depth re-bind
    const GameState smoke{&psGun, &bsAlpha, {1, 1, 1, 1}, &dssLess, 0, 8};                   // render states changed
    {   // 1. the hull draw, its decal pass, then the next ship part with the same render states (bindState path)
        Host h; h.draw(hull, false);
        const Device before = h.c.now;
        decalPass(h);
        const Device& dp = h.c.draws.back();
        expect(dp.ps == &psDecal && dp.bs == &bsDecal && dp.dss == &dssDecal && dp.pcb[8] == &cbDraw && dp.pcb[9] == &cbShip, "the decal draw itself runs with its PS, cbuffers b8 / b9, multiply blend and depth EQUAL");
        expect(h.c.now == before, "after the pass the device holds exactly what the game's draw left (PS, b8 / b9, blend + factor + mask, depth + stencil ref)");
        expect(h.b.ps == h.c.now.ps && h.b.bs == h.c.now.bs && h.b.dss == h.c.now.dss && h.b.sref == h.c.now.sref && !std::memcmp(h.b.bf, h.c.now.bf, sizeof h.b.bf), "the binding cache still matches the device");
        h.draw(gun, false);
        expect(isGame(h.c.draws.back(), gun), "the next part (same render states, bindState path) is drawn with the game's blend and depth, not the decal pass's");
    }
    {   // 2. quickDraw after the pass: nothing re-bound at all
        Host h; h.draw(hull, false); decalPass(h); h.draw(hull, true);
        expect(isGame(h.c.draws.back(), hull), "a quickDraw after the pass draws with the game's PS, blend and depth");
    }
    {   // 3. many damaged-ship draws in a row (the flight: ~1.8 M decal draws), then render states change
        Host h; bool allGame = true;
        for (int i = 0; i < 50; ++i) {   // hull, hull (quickDraw: same state), gun, gun (quickDraw), ...
            const GameState& g = (i >> 1) & 1 ? gun : hull; h.draw(g, i & 1); allGame &= isGame(h.c.draws.back(), g); decalPass(h);
        }
        expect(allGame, "50 ship draws, each followed by its decal pass: every game draw has the game's states");
        h.draw(smoke, false);
        expect(isGame(h.c.draws.back(), smoke), "a draw with new render states after the passes gets exactly those");
        h.draw(smoke, false); decalPass(h); h.draw(smoke, true);
        expect(isGame(h.c.draws.back(), smoke), "blend factor and stencil ref of an alpha draw survive the pass");
    }
    {   // 4. a draw with parts that have moved (hull_decal_parts.h): b10 as well
        Host h; h.draw(gun, false); const Device before = h.c.now; partsPass(h); const Device& dp = h.c.draws.back();
        expect(dp.ps == &psParts && dp.pcb[8] == &cbDraw && dp.pcb[9] == &cbShip && dp.pcb[10] == &cbParts && dp.bs == &bsDecal && dp.dss == &dssDecal, "the parts draw runs with its PS, b8 - b10, multiply blend and depth EQUAL");
        expect(h.c.now == before, "after the parts pass the device holds exactly what the game's draw left (also b10)");
        h.draw(gun, true); expect(isGame(h.c.draws.back(), gun), "a quickDraw after the parts pass draws with the game's states"); decalPass(h); expect(!h.c.draws.back().pcb[10], "an unmoved ship drawn next sees nothing of it");
    }
    std::printf("pass_state: %d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
