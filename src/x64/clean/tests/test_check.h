#pragma once
#include <cstdio>
#include <string>

static int g_fail = 0, g_checks = 0;
static void check(bool ok, const char* what, const std::string& detail = "") {
    ++g_checks;
    if (!ok && g_fail++ < 30) std::printf("FAIL %s %s\n", what, detail.c_str());
}
