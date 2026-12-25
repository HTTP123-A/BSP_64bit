// landing_jobs_test.cpp - several landing craft come to rest at once, each in a job thread of its own (step_jobs.cpp moveWave): ships/settlements.h.
// flags: -fno-sanitize=address,undefined -fsanitize=thread
#include "../../own/ships/settlements.h"
#include <cstdio>
#include <cstring>
#include <thread>
#include <vector>
struct Craft { int number; };
struct Value { float since; int craft; };
int main(int count, char** words) {
    const char* const name = "eight craft land at once";
    if (count < 2) { puts(name); return 0; }
    static ships::Settlements<Craft, Value> settling; static Craft craft[8][200]; static bool wrong[8];
    std::vector<std::thread> jobs;
    for (int j = 0; j < 8; ++j) jobs.emplace_back([j] {
        for (int round = 0; round < 3; ++round) for (int i = 0; i < 200; ++i) {
            const Craft* const c = &craft[j][i]; Value* v = settling.find(c);
            if (v) settling.forget(c);
            v = settling.remember(c, {float(round), j * 200 + i});
            for (int k = 0; k <= i; ++k) if (const Value* mine = settling.find(&craft[j][k]); !mine || mine->craft != j * 200 + k) wrong[j] = true;
            v->since += 1.0f;
        }
    });
    for (auto& t : jobs) t.join();
    for (const bool w : wrong) if (w) { puts("FAIL a craft lost its settlement"); return 1; }
    printf("ok: %s\n", name); return 0;
}
