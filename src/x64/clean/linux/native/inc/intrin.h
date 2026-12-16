// intrin.h for gcc/clang on Linux (native port probe): the MSVC intrinsics our own sources use. Only on the Linux include path
// (-Isrc/x64/clean/linux/native/inc); the Windows build never sees this file.
#pragma once
#include <immintrin.h>
#include <x86intrin.h>
#include <cpuid.h>
#include <cstdint>
#include <cstdlib>
#include "../compat_gcc.h"
