#include "../feature_bounds.h"
#include "../../own/menu/order_of_battle_rules.h"
using namespace oob;

static void cases() {
    const float rows[] = {.15f, .19f, .28f, .32f};
    check("empty list", [&](bool bad) {
        float out[4]{};
        return fitRows(bad ? rows : nullptr, bad ? 4 : 0, 0, 1, bad ? out : nullptr).pitch == 0;
    });
    check("designated to upgradeable gap", [&](bool bad) {
        return startsSection(rows, bad ? 1 : 2, .04f);
    });
    check("NaN row hidden", [](bool bad) { return !rowShown(bad ? .5f : missing, 0, 1); });
    for (int i : {-1, 4}) {
        check(i < 0 ? "before first row" : "past last row", [&](bool bad) {
            auto scroll = [&](int index) { return window(rows, 4, index, .04f, .1f, .26f, .2f, 0); };
            return scroll(bad ? (i < 0 ? 3 : 0) : i) == scroll(i < 0 ? 0 : 3);
        });
    }
}
