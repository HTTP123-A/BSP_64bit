// test_msl_groups.cpp - unit test of src\game\features\msl_groups.h (compile and run on the build PC, no game).
#include "../../src/game/features/msl_groups.h"
#include <cstdio>
#include <cstring>

static int fails = 0, checks = 0;
static void Eq(bool ok, const char* what) {
    ++checks;
    if (!ok) { ++fails; std::printf("FAIL %s\n", what); }
}

int main() {
    using namespace msl_groups;
    Eq(!KeepParkedGroup(0), "stock: group 0 steps away as in the exe");
    Eq(SelectorText(0) == nullptr, "stock: no override");
    SetMode(5);
    SetLine("ANTI-SHIP  HARPOON  2/2");
    Eq(KeepParkedGroup(0), "missile mode keeps the parked group");
    Eq(!KeepParkedGroup(3), "a stock group the player took is not touched");
    Eq(SelectorText(0) && std::strcmp(SelectorText(0), "ANTI-SHIP  HARPOON  2/2") == 0, "weapon line");
    Eq(SelectorText(3) == nullptr, "stock group: stock text");
    SetMode(7);
    Eq(State().group == 0 && !KeepParkedGroup(0), "unknown group = off");
    Eq(SelectorText(0) == nullptr, "off clears the line");
    SetMode(6);
    char longText[300];
    std::memset(longText, 'X', sizeof longText - 1);
    longText[sizeof longText - 1] = 0;
    SetLine(longText);
    Eq(std::strlen(SelectorText(0)) == sizeof(State().line) - 1, "long text cut, ends with 0");
    SetLine(nullptr);
    Eq(SelectorText(0) == nullptr, "empty line = stock text");
    std::printf("msl_groups.h: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
