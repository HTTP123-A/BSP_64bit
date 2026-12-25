// frame_job_pool_test.cpp - FrameJobPool_Enqueue (BE3020, src/game/core/app_core/src/appc_jobs.h) with more jobs than the pool's 10,000 places
// (24.12.2026: IJN06 ended there). The pool is a block of its exact size: any access behind it is a fault. Every job runs once, with its own argument.
#include "src/game/core/app_core/src/appc_jobs.h"
#include <cstdio>
#include <vector>

namespace {
using namespace appc;
constexpr u32 kPool = 0x10000004, kPoolBytes = 0x138A8 - 4, kTarget = 0x20000000, kTable = 0x20000010, kRun = 0x30000000;
int bad = 0;
void expect(bool ok, const char* what, int n) { if (!ok) { ++bad; printf("FAIL %s (%d jobs)\n", what, n); } }
struct Seen { std::vector<int> runs; };
u32 onCall(void* user, u32 target, u32 ecx, const u32* args, int n, int, double*) {
    auto& runs = static_cast<Seen*>(user)->runs;
    if (target == kRun && ecx == kTarget && n == 1 && args[0] < runs.size()) ++runs[args[0]];
    return 0;
}
void test(int jobs) {
    std::vector<u8> pool(kPoolBytes), object(0x20);
    Seen seen{std::vector<int>(jobs)};
    AppcHarnessCtx c{};
    c.reg[0] = {kPool, kPoolBytes, pool.data()}; c.reg[1] = {kTarget, 0x20, object.data()}; c.nreg = 2; c.hook = onCall; c.user = &seen;
    HarnessEnv e{&c};
    e.w32(kTarget, kTable); e.w32(kTable, kRun);
    for (int i = 0; i < jobs; ++i) jobpool_enqueue_be3020(e, kPool, kTarget, static_cast<u32>(i));
    const u32 waiting = e.r32(kPool + 0x20);
    expect(waiting == static_cast<u32>(jobs < 10000 ? jobs : 10000), "the count stays within the pool", jobs);
    for (u32 i = 0; i < waiting && i < 10000; ++i) onCall(&seen, kRun, e.r32(kPool + 0x24 + i * 8), std::vector<u32>{e.r32(kPool + 0x28 + i * 8)}.data(), 1, 0, nullptr);   // as BE3150 does
    int wrong = 0; for (const int n : seen.runs) wrong += n != 1;
    expect(wrong == 0, "every job runs once", jobs);
    expect(c.fault == 0, "nothing is written behind the pool", jobs);
}
}  // namespace

int main() {
    for (const int jobs : {1, 9999, 10000, 10001, 10218, 25000}) test(jobs);
    printf(bad ? "frame_job_pool: %d FAILED\n" : "frame_job_pool: all hold\n", bad);
    return bad != 0;
}
