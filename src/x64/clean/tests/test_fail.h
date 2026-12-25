#pragma once
#include <cstdio>
#include <string>

static int g_fail = 0;
static void fail(const char* what, const std::string& row = "") { if (g_fail++ < 40) std::printf("FAIL %s %s\n", what, row.c_str()); }
