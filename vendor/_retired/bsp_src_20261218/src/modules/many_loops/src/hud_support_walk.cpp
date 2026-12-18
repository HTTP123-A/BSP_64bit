// hud_support_walk.cpp - [many_loops] hud_support_walk=1 (default 0). claude2 many_ship_loops_1312 13/12, CHUA THU trong game.
// 0x668770 BSP_HudSupportManagerScreen_RebuildUnitMarkers walks every entity of the world (planes, bombs, wrecks, ships...)
// to find the few that pass IsKindOf 46h/9/45h. The exe body stays; only the iteration is replaced:
//   0x668866 (6 bytes, loop entry)   -> HswEntryThunk: first candidate node -> [esp+18h], continue at 0x668883 (or 0x668A5E)
//   0x668A4B (7 bytes, loop advance) -> HswNextThunk:  next candidate node  -> [esp+18h], continue at 0x668883 (or 0x668A5E)
// Writer hooks of the watched list (counter + incremental cache, see hsw_core.h):
//   0x484540 BSP_UnitList_PushBack (6 bytes), 0x4837D0 BSP_UnitList_EraseNode (6 bytes), 0x4BF8E0 list Clear (6 bytes);
//   all three are generic: they act only when ECX == the cached world list (+24h), otherwise the original runs at once.
// Proofs and scans: MOD\agents\claude2\many_ship_loops_1312\items\hud_support_walk\REPORT_hud_support_walk.md.
#include "ultra.h"
#include "hud_support_walk.h"
#include "hsw_core.h"

namespace ultra { namespace many_loops {
namespace {

hsw::State g_hsw;
volatile long g_installed = 0;

void Report();
uint32_t __cdecl HswBeginC(uint32_t* slot) {
    if ((g_hsw.st.calls & 63) == 0) Report();            // periodic line from the game thread, every [ultra] report period
    const uint32_t g = At<uint32_t>(0xE188A8);
    const uint32_t world = Field<uint32_t>(reinterpret_cast<const void*>(g), 0x19CC);   // as 0x668866/0x66886C
    return hsw::Begin(g_hsw, world, slot);
}
uint32_t __cdecl HswNextC(uint32_t* slot) { return hsw::Next(g_hsw, slot); }
void __cdecl HswOnPushC(uint32_t node) { hsw::OnPush(g_hsw, node); }
void __cdecl HswOnEraseC(uint32_t node) { hsw::OnErase(g_hsw, node); }
void __cdecl HswOnClearC() { hsw::OnClear(g_hsw); }

// ---- walk: entered by jmp from inside 0x668770 (its frame: [esp+18h] = current node). Registers live at 0x668883 and
// 0x668A5E: none besides ESP (0x668883 reloads ECX, 0x668889 EDX, 0x66888D EBP; 0x668A5E.. reload ESI/ECX/EDI/EAX/EBX).
// EBX/ESI/EDI/EBP are preserved anyway (cdecl callee-saved). EAX = 0 on the exit path, as the exe.
__declspec(naked) void HswEntryThunk() {
    __asm {
        lea eax, [esp + 18h]
        push eax
        call HswBeginC
        add esp, 4
        test eax, eax
        je l_done
        push 0x668883
        ret
    l_done:
        push 0x668A5E
        ret
    }
}
__declspec(naked) void HswNextThunk() {
    __asm {
        lea eax, [esp + 18h]
        push eax
        call HswNextC
        add esp, 4
        test eax, eax
        je l_done
        push 0x668883
        ret
    l_done:
        push 0x668A5E
        ret
    }
}

// ---- 0x484540 PushBack(this=list, entity) ret 4. Watched list: run the original via a trampoline, then record the new node
// (ECX = node after the original on both paths 0x48457E / 0x48458F); EAX, ECX, EDX (= 0) kept as the original leaves them.
__declspec(naked) void HswPushTramp() {
    __asm {
        push esi
        push edi
        push 0Ch
        mov esi, ecx
        push 0x484546
        ret
    }
}
__declspec(naked) void HswPushThunk() {
    __asm {
        cmp ecx, dword ptr [g_hsw.watch]
        jne l_orig
        push dword ptr [esp + 4]
        call HswPushTramp
        push eax
        push ecx
        push edx
        push ecx
        call HswOnPushC
        add esp, 4
        pop edx
        pop ecx
        pop eax
        ret 4
    l_orig:
        push esi
        push edi
        push 0Ch
        mov esi, ecx
        push 0x484546
        ret
    }
}
// ---- 0x4837D0 EraseNode(this=list, node) ret 4: record before the original frees the node.
__declspec(naked) void HswEraseThunk() {
    __asm {
        cmp ecx, dword ptr [g_hsw.watch]
        jne l_orig
        push ecx
        push dword ptr [esp + 8]
        call HswOnEraseC
        add esp, 4
        pop ecx
    l_orig:
        mov eax, dword ptr [esp + 4]
        mov edx, dword ptr [eax]
        push 0x4837D6
        ret
    }
}
// ---- 0x4BF8E0 Clear(this=list): drop the cache. The replayed cmp sets the flags read by the je at 0x4BF8E6 (push/ret keep them).
__declspec(naked) void HswClearThunk() {
    __asm {
        cmp ecx, dword ptr [g_hsw.watch]
        jne l_orig
        push ecx
        call HswOnClearC
        pop ecx
    l_orig:
        push esi
        mov esi, ecx
        cmp dword ptr [esi], 0
        push 0x4BF8E6
        ret
    }
}

void Comp(CompStats& s) {
    s.calls = g_hsw.st.calls;
    s.fallback = g_hsw.st.rebuilds + g_hsw.st.exe_mode;
    s.bad = 0;
}
void Report() {
    static DWORD last = GetTickCount();
    const DWORD now = GetTickCount();
    if (!Flushing() && (ReportMs() == 0 || now - last < ReportMs())) return;
    last = now;
    const hsw::Stats& t = g_hsw.st;
    Log("many_loops hud_support_walk: calls=%lld hits=%lld rebuilds=%lld guard=%lld exe_mode=%lld cand_avg=%.1f nodes_rebuilt=%lld "
        "push=%lld erase=%lld clear=%lld", t.calls, t.hits, t.rebuilds, t.guards, t.exe_mode,
        t.calls ? double(t.cand_sum) / double(t.calls) : 0.0, t.nodes_rebuilt, t.pushes, t.erases, t.clears);
}

}  // namespace

void InstallHudSupportWalk() {
    if (!IniInt("many_loops", "hud_support_walk", 0)) return;
    if (InterlockedExchange(&g_installed, 1)) return;
    // 0x668770 must still be the exe body (not replaced by a lift such as [rest_lift] l_668770): else our walk patch never runs.
    static const uint8_t kFn[] = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x83, 0xEC, 0x68};
    if (memcmp(reinterpret_cast<const void*>(0x668770), kFn, sizeof kFn) != 0) {
        Log("many_loops hud_support_walk: 0x668770 is hooked by another module (lift?) - NOT installed");
        return;
    }
    // writer hooks first: a walk patch without them would serve a stale cache
    static const uint8_t kPush[]  = {0x56, 0x57, 0x6A, 0x0C, 0x8B, 0xF1};               // push esi; push edi; push 0Ch; mov esi,ecx
    static const uint8_t kErase[] = {0x8B, 0x44, 0x24, 0x04, 0x8B, 0x10};               // mov eax,[esp+4]; mov edx,[eax]
    static const uint8_t kClear[] = {0x56, 0x8B, 0xF1, 0x83, 0x3E, 0x00};               // push esi; mov esi,ecx; cmp dword [esi],0
    static const uint8_t kEntry[] = {0x8B, 0x0D, 0xA8, 0x88, 0xE1, 0x00};               // mov ecx,[0E188A8h]
    static const uint8_t kNext[]  = {0x8B, 0x44, 0x24, 0x18, 0x8B, 0x40, 0x04};         // mov eax,[esp+18h]; mov eax,[eax+4]
    if (memcmp(reinterpret_cast<const void*>(0x484540), kPush, 6) || memcmp(reinterpret_cast<const void*>(0x4837D0), kErase, 6) ||
        memcmp(reinterpret_cast<const void*>(0x4BF8E0), kClear, 6) || memcmp(reinterpret_cast<const void*>(0x668866), kEntry, 6) ||
        memcmp(reinterpret_cast<const void*>(0x668A4B), kNext, 7)) {
        Log("many_loops hud_support_walk: a site is not the original bytes (other hook / asm patch) - NOT installed");
        return;
    }
    if (!HookJmp("hsw_push_484540", 0x484540, kPush, 6, reinterpret_cast<const void*>(&HswPushThunk))) return;
    if (!HookJmp("hsw_erase_4837d0", 0x4837D0, kErase, 6, reinterpret_cast<const void*>(&HswEraseThunk))) return;   // push hook stays: harmless (watch = 0)
    if (!HookJmp("hsw_clear_4bf8e0", 0x4BF8E0, kClear, 6, reinterpret_cast<const void*>(&HswClearThunk))) return;
    if (!HookJmp("hsw_entry_668866", 0x668866, kEntry, 6, reinterpret_cast<const void*>(&HswEntryThunk))) return;
    if (!HookJmp("hsw_next_668a4b", 0x668A4B, kNext, 7, reinterpret_cast<const void*>(&HswNextThunk))) {
        Log("many_loops hud_support_walk: next site refused after the entry patch - entry restored");
        DWORD old; auto* p = reinterpret_cast<uint8_t*>(0x668866);
        if (VirtualProtect(p, 6, PAGE_EXECUTE_READWRITE, &old)) { memcpy(p, kEntry, 6); VirtualProtect(p, 6, old, &old); FlushInstructionCache(GetCurrentProcess(), p, 6); }
        return;
    }
    Log("many_loops hud_support_walk: installed (0x668866/0x668A4B walk, writers 0x484540/0x4837D0/0x4BF8E0 on the world +24h list)");
    CompRegister("many_loops.hud_support_walk", "replace", &Comp);
    AddFlush(&Report);
}

}}  // namespace ultra::many_loops
