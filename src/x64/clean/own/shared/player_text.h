// player_text.h - own code's way to src/shared/player_text.h: the player build has it in gen_src (vendor_map.tsv), the tests in the repository.
#pragma once
#if __has_include("gen_src/shared/player_text.h")
#include "gen_src/shared/player_text.h"
#else
#include "../../../../shared/player_text.h"
#endif
