// library_objects.cpp - the table of replaced functions for library_objects.h (rows made by fn_tools/lib/mklib.py)
#include "library_objects.h"
#include "library_rows.h"

namespace game::library {
namespace {
x32::Rep rows[] = {
#include "library_objects.inc"
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::library
