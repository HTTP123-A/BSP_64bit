#include "../feature_bounds.h"
#include "../../own/planes/airgroup.h"
using namespace airgroup;

static void cases() {
    check("preset below first", [](bool bad) {
        return !std::strcmp(defaultPreset(-1, bad ? 2 : 0).name, "Balanced");
    });
    check("preset past last", [](bool bad) {
        return defaultPreset(-1, bad ? 2 : kPresets + 1).squad[kTorpedo] == 4;
    });
    check("CAP mission ceiling", [](bool bad) {
        return squadFor(defaultPreset(-1, 2), kFighter, 7, bad ? 7 : 2) == 2;
    });
    const StockIn stock[] = {{135, kFighter, 99}, {102, kFighter, 1}};
    const int left[] = {99, 1};
    check("land fighter takes deck slot", [&](bool bad) {
        return pickSlotClass(stock, left, 2, kFighter, !bad) == 1;
    });
    check("land fighter at airfield", [&](bool bad) {
        return pickSlotClass(stock, left, 1, kFighter, bad) == 0;
    });
    check("empty stock", [&](bool bad) {
        return pickSlotClass(bad ? stock : nullptr, bad ? left : nullptr, bad ? 2 : 0, kFighter, true) == -1;
    });
    for (int role : {-1, int(kRoles)}) {
        check(role < 0 ? "negative role" : "role past end", [&](bool bad) {
            return pickSlotClass(stock, left, 2, bad ? 0 : role, true) == -1;
        });
    }
    check("setup seconds exclusive", [](bool bad) { return !isSetup(false, bad ? 59.f : 60.f, 60); });
    check("NaN mission clock", [](bool bad) { return !isSetup(false, bad ? 0.f : missing, 60); });
    check("distinct balanced presets", [](bool bad) {
        return defaultPreset(1, 1).share[0] == 41 && defaultPreset(bad ? 1 : 2, 1).share[0] == 34;
    });
    check("last stock entry and guard", [](bool bad) {
        StockIn in[64]{};
        int out[65]{};
        for (auto& item : in) item = {102, kFighter, 1};
        out[64] = -1;
        const auto p = defaultPreset(1, 2);
        compose(in, bad ? 63 : 64, p.share, p.squad, out);
        return out[63] == 1 && out[64] == -1;
    });
    check("depleted deck stock", [&](bool bad) {
        const int counts[] = {99, bad ? 1 : 0};
        return pickSlotClass(stock, counts, 2, kFighter, true) == -1;
    });
}
