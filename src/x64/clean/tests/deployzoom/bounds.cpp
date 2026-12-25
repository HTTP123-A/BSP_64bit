#include "../feature_bounds.h"
#include "../../own/menu/formation_view.h"
using namespace formation_view;

static void cases() {
    check("diameter in metres", [](bool bad) {
        return nearValue(box(View{bad ? 450.f : 900.f}, Frame{1, .5f}).h * .5f, 2000.f);
    });
    check("wheel NaN", [](bool bad) { return zoomFactor(bad ? -1.f : missing) == 1; });
    check("far stop", [](bool bad) { return nearValue(clampZoom({}, bad ? 1.f : -1.f), 55.f / 90); });
    check("small circle near stop", [](bool bad) { return clampZoom(View{10}, bad ? 1.f : 20.f) == 2; });
    check("large circle near stop", [](bool bad) { return clampZoom(View{9000}, bad ? 9.f / 2 : 20.f) == 8; });
    check("pan radial limit", [](bool bad) {
        View v{100, 1.5f, 60, 80};
        if (!bad) clampPan(v);
        return nearValue(v.cx, 30) && nearValue(v.cz, 40);
    });
    check("drag inverse", [](bool bad) {
        View v{900, 2, 30, -20};
        float x, y, a, b;
        toScreen(v, {}, 100, 50, x, y);
        toFormation(bad ? View{} : v, {}, x, y, a, b);
        return nearValue(a, 100) && nearValue(b, 50);
    });
    check("zoom around pointer", [](bool bad) {
        View v;
        float x, z, a, b;
        toFormation(v, {}, .55f, .45f, x, z);
        zoomAt(v, {}, bad ? .5f : .55f, .45f, 1.25f);
        toFormation(v, {}, .55f, .45f, a, b);
        return nearValue(x, a) && nearValue(z, b) && v.zoom == 1.25f;
    });
}
