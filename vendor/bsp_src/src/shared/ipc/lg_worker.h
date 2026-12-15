#pragma once
// lg_worker.h - portable worker side of the LOGIC64 ring (no WinAPI).
// v3 (claude2 opt_one_worker, 09/12/2026, CHUA THU in game):
//  * a request record with LGF_ACK (lg_ipc.h) is answered progressively: the answers written so far are published before
//    its handler runs, then its own answers + one OP_REQ_DONE (tick = the request's tick) right after it. The shared client
//    (adapter32\lg_hub.h) releases each caller as soon as its own OP_REQ_DONE arrives, so a slow request later in the
//    tick does not hold up a fast one before it. Records without LGF_ACK keep v2 behaviour (published at OP_TICK_END).
//  * an LGF_ACK request whose answer did not fit drops only its own answers (no OP_REQ_DONE: the caller computes locally);
//    the tick stays good. ++h->ackFails.
//  * notify(ctx) after every publish that ends a request or a tick (lg_runworker.cpp: SetEvent(evResp) only when the
//    adapter sleeps, h->clientWaiting).
#include "lg_ipc.h"
#include <vector>
#include <utility>
namespace lg {
using OpHandler = void (*)(void *, const LgRec *, RingW &);
struct Worker {
    struct Entry {
        OpHandler fn{};
        void *ctx{};
    } ops[512]{};   // ops 0x201..0x3FF (09/12: 0x2xx full -> claude2 B8 / A1A2 / B15B16 at 0x300..)
    std::vector<std::pair<void (*)(void *), void *>> resets;
    LgHeader *h{};
    RingR in{};
    RingW out{};
    uint32_t tick{};
    int64_t (*timestamp)(){};
    bool active{};
    bool tickFailed{};                 // v3: a non-ACK answer of this tick did not fit (TICK_END gets flags = 1)
    void (*notify)(void *){};          // v3: answers became visible (runworker: wake a sleeping adapter)
    void *notifyCtx{};
    void Attach(void *base) {
        h = static_cast<LgHeader *>(base);
        auto p = reinterpret_cast<uint8_t *>(h + 1);
        in = {p, h->reqBytes, &h->reqWrite, &h->reqRead};
        out = {p + h->reqBytes, h->respBytes, &h->respWrite, &h->respRead};
        Reset();
    }
    void RegisterOp(uint16_t op, OpHandler fn, void *ctx) {
        if (op > OP_RESET && op <= 0x3ff && op != OP_REQ_DONE)
            ops[op - 0x200] = {fn, ctx};
    }
    void OnReset(void (*fn)(void *), void *ctx) { resets.emplace_back(fn, ctx); }
    void Reset() {
        out.Abort();
        out.failed = false;
        active = false;
        tickFailed = false;
        for (auto r : resets)
            r.first(r.second);
    }
    void Notify() {
        if (notify)
            notify(notifyCtx);
    }
    void Finish(bool error) {
        error = error || tickFailed;
        auto end = error ? nullptr : out.Reserve(OP_TICK_END, 0, tick, 0);
        if (!end) {
            out.Abort();
            end = out.Reserve(OP_TICK_END, 0, tick, 0);
            if (end)
                end->flags = 1;
        }
        out.Publish();
        active = false;
        tickFailed = false;
        ++h->workerTicks;
        if (timestamp) {
            auto stamp = uint64_t(timestamp());
            h->doneLo = uint32_t(stamp);
            h->doneHi = uint32_t(stamp >> 32);
        }
        StoreRel(h->tickDone, tick);
        Notify();
    }
    void Fault() {
        bool partial = active;
        StoreRel(h->reqRead, LoadAcq(h->reqWrite));
        Reset();
        if (partial)
            Finish(true);
    }
    // one LGF_ACK request: publish what came before (other requests' answers), run it, publish its answers + REQ_DONE
    void ServeAck(const Entry &e, const LgRec *r) {
        tickFailed = tickFailed || out.failed;
        out.Publish();
        out.failed = false;
        if (!e.fn)   // op not served on this ring (module mapped to another channel): no REQ_DONE, the caller fails at TICK_END
            return;
        e.fn(e.ctx, r, out);
        if (!out.failed && out.Reserve(OP_REQ_DONE, 0, r->tick, 0)) {
            out.Publish();
            Notify();
        } else {   // its answer did not fit: drop only its records (unpublished since the Publish above)
            out.Abort();
            out.failed = false;
            ++h->ackFails;
        }
    }
    uint32_t Serve() {
        uint32_t n = 0;
        while (auto r = in.Next()) {
            if (r->op == OP_RESET)
                Reset();
            else if (r->op == OP_TICK_BEGIN) {
                tick = r->tick;
                active = true;
                tickFailed = false;
                out.Abort();
                out.failed = false;
            } else if (active && r->op == OP_TICK_END)
                Finish(out.failed);
            else if (active && r->op > OP_RESET && r->op <= 0x3ff) {
                auto e = ops[r->op - 0x200];
                if (r->flags & LGF_ACK)
                    ServeAck(e, r);
                else if (e.fn)
                    e.fn(e.ctx, r, out);
            }
            in.Done(r);
            ++n;
        }
        return n;
    }
};
} // namespace lg
