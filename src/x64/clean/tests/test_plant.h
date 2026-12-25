#pragma once
#include <cstring>

static const char* g_plant = "";
static bool planted(const char* name) { return std::strcmp(g_plant, name) == 0; }
