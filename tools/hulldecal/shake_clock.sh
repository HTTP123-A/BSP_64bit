#!/bin/bash
# shake_clock.sh RUN_DIR PICTURES - uneven frame times WITH a row of pictures (shake_fly.sh KIND slow), on the machine that flies, called by the flight's job.env.
# A 3840x2160 PNG takes about a second; the game cuts a frame at 0.05 s (0x4C6E30), so in a burst every frame would be exactly one fixed step and marks
# that hang on the fixed steps would seem to stand still (flight SK_BEFORE_REAL 25.12: 37 px before and after the burst, 0.02 px in it). Here the program's clock
# (clock_gettime CLOCK_MONOTONIC, all its clocks read it) runs 40 times slower from the first picture until PICTURES are there (or none came for 20 s): 0.8 .. 1.6 s
# of drawing and writing become 20 .. 40 ms of game time, as uneven as the machine is. The program itself is not changed.
O=${1:?run folder}; N=${2:-130}; rm -f $O/slow
cat > $O/clock.c <<'C'
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
static int (*real)(clockid_t, struct timespec*); static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; static long long at, shown; static int slow; static const char* flag;
static long long ns(const struct timespec* t) { return t->tv_sec * 1000000000LL + t->tv_nsec; }
int clock_gettime(clockid_t id, struct timespec* t) {
    if (!real) { flag = getenv("SHAKE_SLOW"); real = (int (*)(clockid_t, struct timespec*))dlsym(RTLD_NEXT, "clock_gettime"); }
    const int r = real(id, t); if (r || id != CLOCK_MONOTONIC || !flag) return r;
    static long long looked; const long long now = ns(t);
    pthread_mutex_lock(&m);
    if (!at) { at = now; shown = now; }
    if (now > at) { shown += slow ? (now - at) / 40 : now - at; at = now; }   // one running clock, never back, no jump when the rate changes
    if (now - looked > 20000000LL) { looked = now; slow = access(flag, F_OK) == 0; }
    const long long s = shown; pthread_mutex_unlock(&m);
    t->tv_sec = s / 1000000000LL; t->tv_nsec = s % 1000000000LL; return 0;
}
C
gcc -O2 -shared -fPIC -o $O/clock.so $O/clock.c -ldl -lpthread || { echo "shake_clock: no clock.so"; exit 1; }
( for i in $(seq 3000); do sleep 0.2; [ -f $O/done ] && exit; [ -n "$(ls $O/shots 2>/dev/null | head -1)" ] && break; done; touch $O/slow; w=0; s=0; for i in $(seq 1200); do sleep 0.5; [ -f $O/done ] && exit; c=$(ls $O/shots | wc -l); [ $c = $w ] && s=$((s+1)) || s=0; w=$c; [ $c -ge $N -o $s -ge 40 ] && break; done; rm -f $O/slow ) > /dev/null 2>&1 < /dev/null &
