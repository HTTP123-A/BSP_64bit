// string_array.cpp - the game's growing array of strings (Array<String> of containers.h): names of files, weapons, objectives, lines of text.
#include "own/shared/containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace shared_string_array {
namespace {
using namespace ::game;

// New strings are empty; those behind the new end give their text back, the last one first.
// Safe where the exe was not: a count below 0 empties the array; the exe went on to end the strings in front of the first one.
void resize(Array<String>* strings, s32 count) { strings->resize(count); }

x32::Rep rows[] = {
    {EXE_ROW(fn::stringArray::resize), "shared_string_array", "resize", GAME_MEMBER(resize)},
};
extern "C" const x32::Fn k3a_00427110 = GAME_MEMBER(resize); extern "C" void k3_00427110(x32::Cpu& c) { k3a_00427110(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace shared_string_array
