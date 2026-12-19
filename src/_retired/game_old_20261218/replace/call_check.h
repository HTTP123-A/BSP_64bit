// call_check.h - argcheck=1 in replace.ini: every call of our C++ into the game is held against the argument bytes of the exe's function (tests/argcount/argcheck.h, set in replace.cpp). Off: one look at a null pointer.
#pragma once
namespace x32 { inline void (*call_check)(unsigned target, unsigned ecx, int words) = nullptr; }
