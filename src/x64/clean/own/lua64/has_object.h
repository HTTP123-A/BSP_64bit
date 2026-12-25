// has_object.h - own/lua64/dead_units.h asks whether there is an object behind the word of a light userdata; own/script/lua_values.cpp, which knows the handles, answers.
#pragma once
namespace script { inline bool (*hasObject)(unsigned word) = nullptr; }         // null in a test without the handles: every word but 0 has one
