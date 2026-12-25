// files.h - what the units of own/files share: how a struct of the game is laid out, and the short names of the shared parts.
#pragma once
#include "../shared/owners.h"
#include "../shared/containers.h"

// unknown bytes between two offsets of a struct: GAP(08, 14)
#ifndef GAP
#define GAP(FROM, TO) u8 gap##FROM[0x##TO - 0x##FROM]
#define AT_OFFSET(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)
#endif

namespace files { namespace exe = ::game::exe; using namespace game; }    // exe = names of src/game/exe/exe.tsv
