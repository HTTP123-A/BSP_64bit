#include "argcheck.h"
static int lines;
int main() {
    argcheck::line = [](const char* s) { ++lines; fputs(s, stdout); };
    for (int i = 0; i < 3; ++i) {
        argcheck::test(0x8162B0, 1, 2);                                   // right
        argcheck::test(0xF08162B0, 1, 2);                                 // right, core_va
        argcheck::test(0x4254B0, 0, 5);                                   // cdecl
        argcheck::test(0x123456, 1, 5);                                   // not in the table
        argcheck::test(0x8162B0, 1, 1);                                   // WRONG, one line
        argcheck::test(0x7C1DB0, 1, 1);                                   // DOUBTFUL, one line
    }
    uint32_t last = 0;
    for (const auto& e : argcheck::kTable) { if (e.address <= last) return puts("table not sorted"), 1; last = e.address; }
    printf("%d lines, %zu entries\n", lines, std::size(argcheck::kTable));
    return lines == 2 ? 0 : 1;
}
