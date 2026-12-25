// gcov_dump.cpp - linked only into the coverage program of linux_gcov.sh: the game ends with _exit, so nobody would write the .gcda files.
// quit_add runs the newest function first: this one, added before main, comes last; quit_linux.cpp gives all of them 20 s.
namespace x32 { void quit_add(const char* name, void (*fn)(), unsigned ms); }
extern "C" void __gcov_dump();
static const bool added = (x32::quit_add("gcov data", [] { __gcov_dump(); }, 18000), true);
