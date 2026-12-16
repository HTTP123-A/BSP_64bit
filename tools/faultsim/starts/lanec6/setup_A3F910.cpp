#include "setup.h"
// std::vector<u32>::erase(first, last): valid buffer in self+4/+8/+C (A3F934), matching non-null container ptrs arg2==arg4 (A3F911..A3F921), ordered range arg3<=arg5<=last for memmove_s (A3F928..A3F957), 8-byte out iterator at arg1 (A3F95B..A3F964)
SETUP(0xA3F910) {
    const u32 cap = 8, n = random(cap + 1), buf = object(cap * 4);
    set(self + 4, buf); set(self + 8, buf + 4 * n); set(self + 0xC, buf + 4 * cap);
    u32 i = random(n + 1), j = random(n + 1);
    if (i > j) { const u32 k = i; i = j; j = k; }
    arg(1) = empty(8);
    arg(2) = self; arg(3) = buf + 4 * i;
    arg(4) = self; arg(5) = buf + 4 * j;
}
