#pragma once
#include <intrin.h>
#ifndef RL3_TICKS
#define RL3_TICKS(site) __rdtsc()
#endif
