// dt64_client.h - DATA64 adapter side (claude2 b10_b13_bit64, 09/12/2026). CHUA THU trong game.
// One shared LOGIC64 client for [vdclass] and [missionload] remote64 / shadow64 (load-time only, a few hundred calls per
// mission): one request record per "tick", synchronous wait <= budget, answer matched by op + seq.
// Thread safe (SRW lock: 0x443090 runs on the device thread and on the game's worker threads).
// The client and the worker process are created lazily on the first call (never in DllMain).
// ini [dt64]: worker= (default <exe dir>\bsp_logic64.exe), ring_kb=1024 (request), resp_kb=8192 (answer), spin_us=200.
#pragma once
#include <cstdint>
#include <vector>

namespace ultra::dt64 {

struct Part { const void* p; uint32_t n; };
// Post op (count 1) whose payload is the parts concatenated; wait <= budgetUs for an answer record of respOp whose first
// dword (seq) == seq. true: *resp = the answer payload. false: no worker / busy / ring full / timeout / worker fault.
bool Call(uint16_t op, const Part* parts, int nparts, uint16_t respOp, uint32_t seq, double budgetUs, std::vector<uint8_t>* resp);
uint32_t NextSeq();
// counters for the log
struct Counters { long calls, answered, noWorker, busy, ringFull, timeouts, launches; double maxWaitUs; };
Counters Get();

}  // namespace ultra::dt64
