// media_rt.h - plan L6: a small guest runtime for the unit tests of the sound and film imports (imp_fmod_test, imp_film_test), the same source on Windows
// (media_win.py, cl) and Linux (media.mk, g++). It is not the game's runtime (runtime/, eh/: job L1): no translated code runs, only the shims of
// imports/imp_fmod.cpp and imports/imp_films.cpp, called the way the exe calls them (stdcall words on a guest stack below 4 GB).
#pragma once
#include "../../../runtime/guest.h"
#include <initializer_list>
#include <string>
namespace mrt {
using x32::u32;
void init(const std::string& home);                        // guest memory below 4 GB, the main thread's Cpu, the folder x32::home() answers
void set_live(const char* key, int value);                 // what x32::live(key) answers (boot\live.ini of the real runtime)
// one import by its dll ("fmodex", "fmod_event", "binkw32") and its exported name, args = the stack words. eax back.
// Every call also checks the stack: the shim must pop exactly its own words (stdcall `ret 4n`); a wrong pop is counted and printed.
u32 call(const char* dll, const char* name, std::initializer_list<u32> args);
u32 call_prefix(const char* dll, const char* start, std::initializer_list<u32> args);   // the first export whose name starts so (decorated C++ names)
u32 vcall(u32 obj, int slot, std::initializer_list<u32> args);                          // method `slot` of the vtable at [obj], obj passed first (stdcall this)
bool has(const char* dll, const char* name);
int bad_pops();                                            // calls whose shim popped another number of words than it takes
u32 mem(u32 n);                                            // zeroed guest memory
u32 str(const char* s);
u32 callback(void (*fn)(x32::Cpu&));                       // guest pointer of a host function (FMOD's file callbacks): fn reads A(i) and sets c.eax; gcall puts esp back
}
