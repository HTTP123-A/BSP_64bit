# patch_timecut.py SRC_DIR (after patch_gamestates.py), 20.12: a run the clock cuts is not a behaviour.
# The run with old memory (0x5A) and the run with zeros are compared by how they end. On a loaded machine the clock (1.5 s of processor time, rt.cpp on_alarm) cut one of them: 006E16D0 was once
# "C++ status 0 with old memory, 2 with zeros" in the gate of B10.104 and equal in eight runs of the same build. These runs get ten times the limit now. One that is cut even then is reported by
# what happened ("cut by time"), and stays a difference: a loop that ends only with some old memory is a fault, and leaving it out would hide it.
import sys
d = sys.argv[1]
def rep(path, pairs):
    t = open(path).read()
    for a, b in pairs: assert t.count(a) == 1, '%s: %d x %r' % (path, t.count(a), a[:70]); t = t.replace(a, b)
    open(path, 'w').write(t)
rep(d + '/rt.cpp', [
    ('static void alarm_in(int ms) {', 'int g_alarm_times = 1;   /* patch_timecut */\nstatic void alarm_in(int ms) { ms *= g_alarm_times;'),
])
rep(d + '/cmp.cpp', [
    ('static std::string poison_check(Fn body, const End& A, int s2) {', 'extern int g_alarm_times;   /* patch_timecut, rt.cpp */\nstatic std::string poison_check(Fn body, const End& A, int s2) {\n    struct Longer { Longer() { g_alarm_times = 10; } ~Longer() { g_alarm_times = 1; } } longer;'),
    ('    if (s3 != s2) why = fmt(', '    if (s3 == TIMEOUT && s3 != s2) why = "cut by time (ten times the limit) with old memory 0x5A in fresh blocks / on its stack: the normal run ends";\n    else if (s3 != s2) why = fmt('),
    ('const int s4 = run(body, z, BUDGET * 4); g_ref = nullptr;', 'const int s4 = run(body, z, BUDGET * 4); g_ref = nullptr; if (s4 == TIMEOUT && s3 != TIMEOUT) why = "cut by time (ten times the limit) with zeros in fresh blocks / on its stack: the normal run ends"; else'),
])
print('patched timecut', d)
