// library_arrays.cpp - the table of replaced functions for library_arrays.h (rows made by fn_tools/lib/mklib.py)
#include "library_arrays.h"
#include "library_rows.h"

namespace game::library {
namespace {
x32::Rep rows[] = {
#include "library_arrays.inc"
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::library
