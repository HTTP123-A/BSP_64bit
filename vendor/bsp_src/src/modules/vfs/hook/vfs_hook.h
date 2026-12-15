// vfs_hook.h (S2/B12 VFSHOOK, 09/12/2026, claude2): BSP_PhysicalStream_Read shadow / replace against the bspvfs library.
// The line for MOD\native\src\ultra\ultra.h is in MERGE.md (same declaration as here; Install/Report unchanged by
// the 09/12 replace mode, so the merged native line stays as it is).
#pragma once
namespace ultra {
namespace vfshook {
void Install();      // [vfshook] enabled=1: swap vtable slots 0xD691D4 (Read) + 0xD691B4 (deleting dtor) [+ 0xD691CC Seek
                     // with replace=1 or trace=1], start the report thread
void Report();       // log the counters now (also every report_s seconds from the report thread); flushes the trace
void TraceClose();   // flush + close the trace file (tests; the game just keeps the last flush)
struct Totals {      // snapshot of the counters (tests, status pages)
    long calls, pc24, pc53, pc64, sampled, compared, diff, diffCount, skip, openFail, posChecked, posBad, dtor, chunked, opens, drops, live;
    bool installed, vfsReady;
    // replace mode (09/12)
    bool replace, seekHooked, off;
    long libReads, exeReads, noCtx, libErr, checked, checkDiff, checkSkip, seeks, seekFail, exeSeeks, resync, resyncFail,
        traced, cacheHits;
};
Totals GetTotals();
}  // namespace vfshook
}  // namespace ultra
