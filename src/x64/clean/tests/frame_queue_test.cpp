#include "own/shared/frame_queue.h"
#include <thread>
#include <vector>
#include <cstdio>
#include <random>
#include <cstdlib>
#include <cstring>

using frame::Queue;
void check(bool ok) { if (!ok) std::abort(); }
long long frequency;
bool g_chain;                                                                // chained waking ([perf] threads=1) for the queues made from now on
void burn(int us) {
    auto end = Queue::now() + us * frequency / 1000000;
    while (Queue::now() < end) _mm_pause();
}
struct Test {
    Queue queue;
    HANDLE start[16], done[16];
    std::vector<std::thread> threads;
    std::atomic<bool> ending{};
    std::atomic<int> pending{};
    int delay{}, n;
    bool old;
    std::atomic<int> hits[10000]{};
    std::atomic<unsigned> sum{};
    int serial{};
    double handoff{};
    void job(int i) {
        if (delay) { burn(delay); return; }
        check(i >= 0 && i < 10000 && hits[i].fetch_add(1) == 0);
        if (serial) check(i == --serial);
        sum.fetch_add(i + 1);
    }
    void drain() {
        for (int i; (i = --pending) >= 0;) job(i);
        ++pending;
    }
    Test(int workers, bool events) : n(workers), old(events) {
        queue.chain = g_chain;
        for (int i = 0; i < n; ++i) {
            start[i] = CreateEvent(nullptr, TRUE, FALSE, nullptr);
            done[i] = CreateEvent(nullptr, TRUE, TRUE, nullptr);
            threads.emplace_back([this,i] {
                if (!old) return queue.work([this](int j) { job(j); });
                for (;;) {
                    check(WaitForSingleObject(start[i], INFINITE) == WAIT_OBJECT_0);
                    ResetEvent(start[i]);
                    if (ending.load()) return;
                    drain();
                    SetEvent(done[i]);
                }
            });
        }
    }
    void run(int count, bool parallel = true) {
        if (!old) return queue.run(count, parallel ? n : 0, [this](int j) { job(j); });
        auto from = Queue::now();
        pending = count;
        for (int i = 0; i < n; ++i) {
            if (parallel) { ResetEvent(done[i]); SetEvent(start[i]); }
            else SetEvent(done[i]);
        }
        if (parallel) for (auto& t : threads) ResumeThread(t.native_handle());
        handoff += (Queue::now()-from)*1e6/frequency;
        drain();
        for (int i = 0; i < n; ++i) check(WaitForSingleObject(done[i], INFINITE) == WAIT_OBJECT_0);
    }
    ~Test() {
        ending = true;
        queue.stop();
        for (int i = 0; i < n; ++i) {
            SetEvent(start[i]);
            threads[i].join();
            CloseHandle(start[i]);
            CloseHandle(done[i]);
        }
    }
};
void stress(bool old, int rounds) {
    Test t(4, old);
    std::mt19937 rng(42);
    for (int r = 0; r < rounds; ++r) {
        int count = r % 10000 ? rng() % 33 : 10000;
        bool parallel = rng() % 5 != 0;
        t.serial = parallel ? 0 : count;
        t.run(count, parallel);
        check(t.serial == 0 && t.sum.exchange(0) == unsigned(count*(count+1)/2));
        for (int i = 0; i < count; ++i) check(t.hits[i].exchange(0) == 1);
    }
    printf("stress old=%d chain=%d rounds=%d pass\n",old,g_chain,rounds);
    fflush(stdout);
}
double cpu() {
    FILETIME a,b,c,d;
    GetProcessTimes(GetCurrentProcess(),&a,&b,&c,&d);
    auto ticks = [](FILETIME f) { return (uint64_t(f.dwHighDateTime)<<32) | f.dwLowDateTime; };
    return (ticks(c)+ticks(d))*0.1;
}
void bench(int n, bool old, bool limited, int load) {
    Test t(n,old);
    int sizes[] = {2,2,8,4,1,12,2,6,16,2,3,4,8,2,2};
    int delays[] = {5,30,10,50,5,20,300,15,5,50,25,100,20,5,10};
    double total=0;
    constexpr int frames=120;
    double before=0;
    for (int f=-5; f<frames; ++f) {
        if (!f) { before=cpu(); t.handoff=0; }
        auto frame=Queue::now();
        for (int i=0;i<15;++i) {
            t.delay=delays[i];
            auto a=Queue::now();
            t.run(sizes[i]);
            auto b=Queue::now();
            if (f>=0) total+=(b-a)*1e6/frequency;
            burn(i%3==0 ? 60 : 5);
        }
        if (limited) std::this_thread::sleep_until(std::chrono::steady_clock::now() +
            std::chrono::microseconds(16667-(Queue::now()-frame)*1000000/frequency));
    }
    printf("%s%d %d %d %d %.2f %.2f %.2f %.2f\n",g_chain ? "chain " : "",n,load,limited,old,total/frames/15,total/frames,(cpu()-before)/frames,t.handoff/frames/15);
    fflush(stdout);
}
// Enumerate the two sides of the sleep handshake in sequentially consistent order.
// The same handshake protects both publication and the last completion.
void model() {
    int order[] = {0,0,0,1,1,1};
    do {
        bool registered=false, changed=false, sleeping=false, wake=false, checked=false;
        int reader=0, writer=0;
        for (int side : order) {
            if (!side) {
                switch (reader++) {
                case 0: registered=true; break;
                case 1: checked=!changed; break;
                case 2: sleeping=checked && !changed; break;
                }
            } else {
                switch (writer++) {
                case 0: changed=true; break;
                case 1: wake=registered; break;
                case 2: if (wake) sleeping=false; break;
                }
            }
        }
        check(!sleeping);
    } while (std::next_permutation(order,order+6));
}
void stopDuringRound() {
    Queue q;
    std::atomic<int> seen[128]{};
    std::atomic<bool> inside{}, stopped{};
    auto job = [&](int i) {
        check(seen[i].fetch_add(1)==0);
        if (i==127) {
            inside=true;
            while (!stopped.load()) _mm_pause();
        }
    };
    std::thread worker([&] { q.work(job); });
    std::thread closer([&] {
        while (!inside.load()) _mm_pause();
        q.stop();
        stopped=true;
    });
    q.run(128,1,job);
    worker.join();
    closer.join();
    for (auto& hit : seen) check(hit.load()==1);
}
int main(int argc, char** argv) {                                          // frame_queue_test [chain]: only the part with chained waking
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SetPriorityClass(GetCurrentProcess(),IDLE_PRIORITY_CLASS);
    model();
    for (int i=0;i<100;++i) stopDuringRound();
    puts("model and shutdown pass");
    LARGE_INTEGER rate;
    QueryPerformanceFrequency(&rate);
    frequency=rate.QuadPart;
    printf("workers load limited old round_us frame_us cpu_us old_handoff_us\n");
    const bool onlyChain = argc > 1 && !strcmp(argv[1], "chain");
    if (!onlyChain) {
    for (int repeat=0;repeat<3;++repeat) for (int load : {0,2}) {
        std::atomic<bool> quit{};
        std::vector<std::thread> others;
        for(int i=0;i<load;++i) others.emplace_back([&]{while(!quit.load()) burn(100);});
        for (int n : {4,8,16}) for (bool old : {true,false}) bench(n,old,false,load);
        quit=true;
        for(auto& t:others)t.join();
    }
    for(bool old : {true,false}) bench(8,old,true,0);
    stress(false,1000000);
    stress(true,1000000);
    }
    for (int n : {4,8,16}) bench(n,false,false,0);                           // without, beside the same with chained waking
    bench(8,false,true,0);
    g_chain = true;                                                          // the same with chained waking
    for (int n : {4,8,16}) bench(n,false,false,0);
    bench(8,false,true,0);
    stress(false,1000000);
}
