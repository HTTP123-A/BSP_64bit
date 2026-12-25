// chip.h - the chip's own sine and cosine (runtime/x87.asm) for a twin test that is built without them. Both sides call these, so they stand for the same number.
// For one cases_GROUP.cpp whose lifted functions or modules use them.
#pragma once
#include "../../../runtime/x32lift.h"
#include <cmath>
#if defined(_WIN32)
extern "C" void x32::x87_sin(double* v) { *v = std::sin(*v); }           // cl has no inline assembler for x64: nearly the same number, and the same on both sides
extern "C" void x32::x87_cos(double* v) { *v = std::cos(*v); }
#else
extern "C" void x32::x87_sin(double* v) { long double r = *v; asm("fsin" : "+t"(r)); *v = static_cast<double>(r); }
extern "C" void x32::x87_cos(double* v) { long double r = *v; asm("fcos" : "+t"(r)); *v = static_cast<double>(r); }
#endif
