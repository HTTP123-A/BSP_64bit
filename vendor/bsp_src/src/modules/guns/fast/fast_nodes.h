// fast_nodes.h - [fast_guns] nodes for math_geom's thunks B6DA30 / B6DB10 / B6DB70 / B6E870 (features/fast_guns.cpp)
#pragma once
#include "gun_chain.h"
extern "C" {
extern int bsp_fast_nodes;                                  // 0 = old (default), 1 = SSE, 2 = old refresh + compare
void __cdecl bsp_fast_nodes_check_world(uint32_t node);
}
