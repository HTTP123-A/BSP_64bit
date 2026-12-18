// mmodload.h - B11 [mmodload]: .mmod load shadow + REPLACE for bsp_ultra.dll (claude2 b11_mmod_hook 09/12/2026,
// b11_mmod_replace 09/12/2026: VFS source, root-level REPLACE). CHUA THU trong game (REPLACE); SHADOW passed in game
// (B11, 13:18). See HOOK_NOTES.md.
#pragma once
#include <cstdint>
#include "mmodload_core.h"
#include "mmodload_src.h"

namespace ultra::mmodload {

void Install();   // reads [mmodload]; installs nothing when shadow=0 and replace=0

// ---- seams for the native selftest (test\mmodload_test.cpp); the DLL uses Install()
struct Targets {
    uintptr_t load = 0xB80720;        // BSP_ResourceManager_LoadAndCache: ECX manager, [esp+4] name header, [esp+8] factory, RET 8
    uintptr_t root = 0xB7F430;        // BSP_StructuredResource_DispatchRoot: ECX manager, [esp+4] root cell, RET 4 (REPLACE hook)
    // exe functions the REPLACE loop calls (same order and arguments as B7F430)
    uint32_t hier = 0xB7F100;         // ParseHierarchy: ECX manager, push &cell, RET 4 (a node REPLACE does not take)
    uint32_t resParse = 0xB7E970;     // ParseResourceList: ECX manager, push &cell, RET 4 (always the exe: D3D/physics objects)
    uint32_t boxRead = 0xB93310;      // ReadBox: ECX &cell, EDX float[6], RET (a root BoundingBox REPLACE does not take)
    uint32_t readHead = 0xBE9A40;     // ECX cell: reads the container's head word (version) into [owner+64h], RET
    uint32_t hasRem = 0x715BF0;       // ECX cell: AL = node has unread bytes, RET
    uint32_t child = 0xBEA680;        // ECX parent cell, push &child cell: next child node, RET 4
    uint32_t skip = 0xBE9C40;         // BSP_StructuredNode_SkipAndDetach: ECX &cell, RET
    uint32_t release = 0xBE9ED0;      // ECX &cell: release the node, cell = 0, RET
    uint32_t loadCtl = 0xF8D394;      // global object: vtable +50h before / +54h after the root loop (B7F44C / B7F58C)
    uint32_t poolAlloc = 0xB87A90;    // hierarchy slot (pool 0x109022C -> B185A0), no stack args, EAX slot
    uint32_t strResize = 0x41DD40;    // BSP_NativeString_Resize: ECX header, len, preserve; RET 8
    uint32_t reserve = 0xB7D640;      // BSP_HierarchyReferenceArray_ReserveDwords: ECX header, capacity; RET 4
    uint32_t append = 0xB87AE0;       // BSP_Resource_AppendHierarchyItem: ECX resource, record; RET 4
    ::mmodload::Layout layout;
};
struct Config {
    int shadow = 1, replace = 0, checkEvery = 1, maxMb = 48, logDiffs = 20, logNames = 8, reportS = 30;
    int replaceOffOnDiff = 1;         // a shadow difference in a replaced load turns REPLACE off for the session
    ::mmodload::SrcConfig src;        // empty root = folder of the exe
};
bool InstallWith(const Targets& t, const Config& c);
void ReportNow();                     // writes the summary line now
bool SourceReady(uint32_t waitMs);    // tests: wait for the mount thread
void ResetOffForTest();               // tests: undo the session switch of replace_off_on_diff

struct Totals {
    long calls, mmodCalls, fresh, hits, checked, diffFiles, diffs, skipped, noFile, big, notMmod, parseErr, sampledOut;
    long pc24, pc53, otherCw, vtConflicts, lost;
    long notReady, viaPrefix, fromPack, readFail;
    // REPLACE
    long rootCalls, replacedLoads, replHierContainers, replItems, replBoxes, exeResource, exeHier, exeBox, exeOther;
    long fbOutside, fbOff, fbSource, fbRoot, fbMidway, fbAlloc, fbRepeat, replOff;
    long cat[::mmodload::CAT_N];
    double exeMs, libMs;
};
Totals GetTotals();

}  // namespace ultra::mmodload
