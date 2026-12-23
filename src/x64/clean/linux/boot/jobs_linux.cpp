// jobs_linux.cpp - M1 join (linux_m1): clean/jobs.h on Linux without helper threads (jobs.cpp is Win32: CreateThread, WaitOnAddress, rdtsc spin).
// helpers() = 0 everywhere: each()/run() are the plain loop, open() says "no helpers", which jobs.h allows (same bytes as with helpers, slower).
// A pthread twin of jobs.cpp is later work (M5 speed), not needed to boot.
#include "../../jobs.h"
namespace jobs {
void start(int) {}
int helpers() { return 0; }
void run(int count, int, void (*work)(void*, int, int), void* what) { if (count > 0) work(what, 0, count); }
bool open(int, int, void (*)(void*, int, int), void*) { return false; }
void close() {}
bool close_in_time() { return true; }
}
