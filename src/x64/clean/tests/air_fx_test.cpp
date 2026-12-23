#define NOMINMAX
#include <windows.h>
#include "air_fx.h"

int main() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    using namespace air_fx;
    Settings s{true, true, 2};
    if (choose(s, 7499, 0, 1, true) || choose(s, 7500, 0, 1, false)) return 1;
    if (choose(s, 500, 0, 4, true) || choose(s, 500, 0, 3, false)) return 2;
    for (int q = 1; q <= 2; ++q) {
        Pool pool;
        int cap = q == 1 ? 24 : 64;
        for (int i = 0; i < cap; ++i) if (!pool.take(q)) return 10;
        if (pool.take(q)) return 3;
        pool.returnSlot();
        if (!pool.take(q) || pool.take(q)) return 11;
    }
    if (choose(s, 7501, 3000, 1, false) != Dry || choose(s, 8000, 3001, 1, true) != FarWet ||
        choose(s, 8000, 15001, 1, true) || choose(s, 8000, 15000, 1, false) != FarDry) return 12;
    if (choose(s, 1500, 0, load(5, .1f), true) != Tip || choose(s, 1500, 0, 5, false) ||
        choose(s, 500, 3001, 5, true) || choose(s, 500, 0, load(5, 0), true)) return 13;
    if (choose({false,true,2}, 8000, 0, 1, true) || choose({true,false,2}, 500, 0, 6, true) ||
        choose({true,true,0}, 8000, 0, 1, true)) return 14;
    return 0;
}
