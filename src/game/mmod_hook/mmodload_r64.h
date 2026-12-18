// mmodload_r64.h - B11 [mmodload] remote64=1: parse + expectation on the 64-bit worker (logic-64, 09/12/2026).
// Implementation: mmodload_r64.cpp (client), worker op: MOD\migrate\logic64\include\lg_mmod64.h. CHUA THU trong game.
#pragma once
#include <cstddef>
#include <cstdint>
#include "mmodload_core.h"

namespace ultra::mmodload64 {
void Init();                // reads [mmodload] remote64, starts the worker channel (call once in Install)
bool On();                  // remote64=1 and the channel exists
// 1 = expectation built by the worker (e filled), 2 = not an MMOD chunk file, 3 = BuildExpect failed (e.why),
// 4 = exception in the worker; 0 = not answered: build locally as before
int Remote(const uint8_t* b, size_t n, uint16_t cw, const ::mmodload::Consts& c, ::mmodload::Expect& e);
void Counters(long long& remote, long long& local);
void Report();              // one "mmodload remote64: ..." line
}  // namespace ultra::mmodload64
