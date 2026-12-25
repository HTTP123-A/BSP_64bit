// cases_threads.cpp - threads.cpp: data per thread, the error numbers, encoded pointers.
#include "common.h"
using namespace crt_twin;
TWIN(start_threads) {
    startLibrary(false); windows.kernel = chance(0.9); if (chance(0.15)) failNext("GetProcAddress", number(5)); if (chance(0.3)) failNext(oneOf<const char*>({"GetProcAddress", "TlsAlloc", "TlsSetValue", "FlsAlloc", "FlsSetValue", "memory", "section"}), number(3)); if (chance(0.1)) failNext("section", number(14));
    compare(kStartThreads, {});
}
TWIN(thread_data) {
    startLibrary();
    for (int i = 0; i < 3; ++i) {
        if (chance(0.6)) { for (u32& s : windows.slots) if (&s != &windows.slots[0]) s = 0; for (u32& s : windows.fiberSlots) s = 0; }      // another thread
        if (chance(0.2)) failNext("memory"); if (chance(0.2)) failNext(windows.fibers ? "FlsSetValue" : "TlsSetValue"); windows.lastError = number(200);
        compare({0xC051B7, "threadDataIfAny"}, {});
    }
    if (chance(0.1)) { for (u32& s : windows.fiberSlots) s = 0; if (windows.slots.size() > 1) windows.slots[1] = 0; failNext("memory"); }
    compare({0xC0522E, "threadData"}, {});
}
TWIN(start_data) { startLibrary(); windows.kernel = chance(0.8); if (chance(0.2)) failNext("GetProcAddress", number(2)); const u32 t = arena(0xD8); std::memcpy(&m8(t), &m8(var::crt::firstLocaleTable), 0xD8); compare({0xC050F8, "startData", Pops::None, Gives::Nothing}, {arena(0x214), chance(0.5) ? t : 0}); }
TWIN(errors) {
    startLibrary(); unstub(0xBFFB9E); unstub(0xBFFBB1); if (chance(0.3)) { for (u32& s : windows.fiberSlots) s = 0; if (windows.slots.size() > 1) windows.slots[1] = 0; failNext("memory"); }
    if (chance(0.5)) compare({0xBFFB9E, "osErrorPlace"}, {}); else compare({0xBFFBB1, "setErrors", Pops::None, Gives::Nothing}, {oneOf<u32>({0, 2, 5, 6, 8, 19, 25, 36, 37, 80, 109, 188, 190, 202, 203, 1816, number(300)})});
}
TWIN(encoded_pointers) {
    startLibrary(); const u32 none = compare({0xC04FD5, "encodedNull"}, {}); compare({0xBFBDFB, "keepEncodedPointers", Pops::None, Gives::Nothing}, {}); const u32 p = chance(0.5) ? none : number(0xFFFFFFFF);
    static constexpr u32 kSetters[] = {0xBF65B1, 0xC05560, 0xC05CFB, 0xC1752B, 0xC17037, 0xC16E8B}; for (u32 va : kSetters) compare({va, "setHandler", Pops::None, Gives::Nothing}, {p});
    compare({0xC07AF8, "setUnhandledFilter", Pops::None, Gives::Nothing}, {});
}
