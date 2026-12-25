// shared_bands_test.cpp - the band of a bullet class (own/weapons/aa/aa_settings.h) asked by several gun jobs at once, for classes that share a place of the table.
// flags: -DBSP_ASAN
#include "guest_test.h"
#include "../../own/weapons/aa/aa_settings.h"
TEST("two bullet classes on one place of the table keep their own band") {
    constexpr uint32_t kFirst = 0x10000000; uint32_t other = kFirst + 16;
    while (aafire::slotOf(other) != aafire::slotOf(kFirst)) other += 16;
    static const void* const classes[2] = {reinterpret_cast<const void*>(uintptr_t(kFirst)), reinterpret_cast<const void*>(uintptr_t(other))};
    static const char* const names[2] = {"12.7 mm Browning", "40 mm Bofors"};
    static std::atomic<int> wrong{0};
    guest_test::together(8, 200000, [](int thread, int) { if (aafire::bandOfClass(classes[thread & 1], names[thread & 1]) != aafire::bulletBand(names[thread & 1])) ++wrong; });
    printf("%d wrong answers\n", wrong.load()); CHECK(wrong == 0);
}
