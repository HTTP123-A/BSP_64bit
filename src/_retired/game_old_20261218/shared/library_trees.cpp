// library_trees.cpp - the table of replaced functions for library_trees.h (rows made by fn_tools/lib/mklib.py)
#include "library_trees.h"
#include "library_rows.h"

namespace game::library {
namespace {
x32::Rep rows[] = {
#include "library_trees.inc"
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::library
