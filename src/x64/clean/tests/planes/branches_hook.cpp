// branches_hook.cpp - joins the counting copies of branches.py to the test program (harness.cpp: countingCopy, branchesReached).
#include "x32lift.h"
#include <string>
namespace x32 {
struct Cov { u32 va; Fn fn; int first, n; };
extern const Cov cov_table[];
extern unsigned char cov_now[];
}
namespace test {
extern x32::Fn (*countingCopy)(x32::u32);
extern std::string (*branchesReached)(x32::u32);
extern const int neverTaken[];
static bool isPossible(int side) {
    for (const int* k = neverTaken; *k >= 0; ++k) if (*k == side) return false;
    return true;
}
static const x32::Cov* find(x32::u32 va) {
    for (const x32::Cov* c = x32::cov_table; c->va; ++c) if (c->va == va) return c;
    return nullptr;
}
static x32::Fn copyOf(x32::u32 va) { const auto* c = find(va); return c ? c->fn : nullptr; }
static std::string reached(x32::u32 va) {
    const auto* c = find(va);
    if (!c) return " |branches ?";
    int n = 0, all = 0;
    std::string open;
    for (int i = 0; i < 2 * c->n; ++i) {
        if (!isPossible(2 * c->first + i)) continue;
        ++all;
        if (x32::cov_now[2 * c->first + i]) ++n;
        else if (open.size() < 90) open += " " + std::to_string(i / 2) + (i & 1 ? "y" : "n");
    }
    return " |branches " + std::to_string(n) + "/" + std::to_string(all) + (10 * n < 8 * all ? " WEAK" : "") + " not:" + open;
}
static const bool isSet = [] { countingCopy = copyOf; branchesReached = reached; return true; }();
}
