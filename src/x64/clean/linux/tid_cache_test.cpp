// tid_cache_test.cpp - GetCurrentThreadId() of the Linux shims (kept per thread, cleared in a fork child) against the kernel's gettid.
// Built once for each shim by tid_cache_test.sh (the shim's header is SHIM_H). Threads, threads that reuse the stack of an ended one, fork from
// the main thread and from a worker, fork of a fork, threads made in the child, fork while other threads run, first use in the child. Exit 0 = ok.
#include SHIM_H
#include <atomic>
#include <cstdio>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
#include <vector>
static std::atomic<long long> bad{0}, asked{0};
static void ask(const char* where) {
    const DWORD want = static_cast<DWORD>(syscall(SYS_gettid));
    for (int i = 0; i < 3; ++i) { ++asked; const DWORD got = GetCurrentThreadId(); if (got != want) { if (bad++ < 5) printf("  WRONG %s: %u, the kernel says %u\n", where, got, want); fflush(stdout); return; } }
}
static void threads(const char* where, int n, int rounds) { for (int r = 0; r < rounds; ++r) { std::vector<std::thread> t; for (int i = 0; i < n; ++i) t.emplace_back(ask, where); for (auto& x : t) x.join(); } }
template <class F> static void child(const char* where, F f) {   // f in a fork child; its faults come back as the exit code
    fflush(stdout); const pid_t p = fork();
    if (p == 0) { const long long before = bad; ask(where); f(); fflush(stdout); _exit(bad != before ? 1 : 0); }
    int s = 0; if (p < 0 || waitpid(p, &s, 0) != p || !WIFEXITED(s) || WEXITSTATUS(s)) { ++bad; printf("  child failed: %s (status %x)\n", where, s); }
    ask("parent after fork");
}
int main() {
    child("fork before the first use", [] {});
    ask("main"); threads("threads", 32, 1); threads("reused stacks", 4, 200);
    child("fork from main", [] { threads("threads of the child", 16, 2); child("fork of a fork", [] { threads("threads of the second child", 8, 1); }); });
    std::thread([] { ask("worker"); child("fork from a worker", [] { threads("threads of the worker's child", 8, 1); }); }).join();
    std::atomic<bool> stop{false}; std::vector<std::thread> busy; for (int i = 0; i < 4; ++i) busy.emplace_back([&] { while (!stop) ask("busy thread"); });
    for (int i = 0; i < 200; ++i) child("fork beside busy threads", [] {});
    stop = true; for (auto& x : busy) x.join();
    printf("tid cache: %lld answers, %lld wrong\n", asked.load(), bad.load()); return bad ? 1 : 0;
}
