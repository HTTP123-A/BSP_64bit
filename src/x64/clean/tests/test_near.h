#pragma once
#include <cmath>

static bool near(float a, float b, float tol) { return std::fabs(a - b) <= tol; }
