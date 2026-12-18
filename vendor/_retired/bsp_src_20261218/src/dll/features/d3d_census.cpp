// d3d_census.cpp - [r4] d3d_census=1 (DX11 12/12, PLAN_BO_D3D9.md step 1; default 0, read only)
// Counts what the game really calls on the D3D9 side while it plays, per call site:
//   - every IDirect3DDevice9 method (119 vtable slots of the device the game holds at [[0xF8D394]+0x1A10])
//   - the 14 d3dx9_40 imports of the exe (IAT 0xCE23E4..0xCE2418)
// Each patched slot points to a 10-byte stub (push id; jmp common). The common thunk records (id, return address) in a
// lock-free table, puts the original target in place of the id and returns into it, so the method runs with the exact
// stack and registers the game gave it. Nothing else changes. Output: <exe dir>\d3d_census.tsv every 60 s (rewritten),
// rows "id name return_address count"; map return addresses to exe functions with analysis\d3d9_inventory\*.tsv.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "../ultra.h"

namespace ultra::d3dcensus {
namespace {
constexpr int kDev = 119, kDx = 14, kIds = 256;          // ids: 0..118 device slots, 200..213 d3dx IAT slots
const char* const kDevNames[kDev] = {
    "QueryInterface", "AddRef", "Release", "TestCooperativeLevel", "GetAvailableTextureMem", "EvictManagedResources",
    "GetDirect3D", "GetDeviceCaps", "GetDisplayMode", "GetCreationParameters", "SetCursorProperties", "SetCursorPosition",
    "ShowCursor", "CreateAdditionalSwapChain", "GetSwapChain", "GetNumberOfSwapChains", "Reset", "Present", "GetBackBuffer",
    "GetRasterStatus", "SetDialogBoxMode", "SetGammaRamp", "GetGammaRamp", "CreateTexture", "CreateVolumeTexture",
    "CreateCubeTexture", "CreateVertexBuffer", "CreateIndexBuffer", "CreateRenderTarget", "CreateDepthStencilSurface",
    "UpdateSurface", "UpdateTexture", "GetRenderTargetData", "GetFrontBufferData", "StretchRect", "ColorFill",
    "CreateOffscreenPlainSurface", "SetRenderTarget", "GetRenderTarget", "SetDepthStencilSurface", "GetDepthStencilSurface",
    "BeginScene", "EndScene", "Clear", "SetTransform", "GetTransform", "MultiplyTransform", "SetViewport", "GetViewport",
    "SetMaterial", "GetMaterial", "SetLight", "GetLight", "LightEnable", "GetLightEnable", "SetClipPlane", "GetClipPlane",
    "SetRenderState", "GetRenderState", "CreateStateBlock", "BeginStateBlock", "EndStateBlock", "SetClipStatus",
    "GetClipStatus", "GetTexture", "SetTexture", "GetTextureStageState", "SetTextureStageState", "GetSamplerState",
    "SetSamplerState", "ValidateDevice", "SetPaletteEntries", "GetPaletteEntries", "SetCurrentTexturePalette",
    "GetCurrentTexturePalette", "SetScissorRect", "GetScissorRect", "SetSoftwareVertexProcessing",
    "GetSoftwareVertexProcessing", "SetNPatchMode", "GetNPatchMode", "DrawPrimitive", "DrawIndexedPrimitive",
    "DrawPrimitiveUP", "DrawIndexedPrimitiveUP", "ProcessVertices", "CreateVertexDeclaration", "SetVertexDeclaration",
    "GetVertexDeclaration", "SetFVF", "GetFVF", "CreateVertexShader", "SetVertexShader", "GetVertexShader",
    "SetVertexShaderConstantF", "GetVertexShaderConstantF", "SetVertexShaderConstantI", "GetVertexShaderConstantI",
    "SetVertexShaderConstantB", "GetVertexShaderConstantB", "SetStreamSource", "GetStreamSource", "SetStreamSourceFreq",
    "GetStreamSourceFreq", "SetIndices", "GetIndices", "CreatePixelShader", "SetPixelShader", "GetPixelShader",
    "SetPixelShaderConstantF", "GetPixelShaderConstantF", "SetPixelShaderConstantI", "GetPixelShaderConstantI",
    "SetPixelShaderConstantB", "GetPixelShaderConstantB", "DrawRectPatch", "DrawTriPatch", "DeletePatch", "CreateQuery"};
static_assert(sizeof(kDevNames) / sizeof(kDevNames[0]) == kDev, "IDirect3DDevice9 has 119 slots");
constexpr uintptr_t kDxIat0 = 0xCE23E4;                 // 14 consecutive d3dx9_40 slots (MIGRATE_MAP, inventory 12/12)

void* volatile g_orig[kIds];                            // original target per id (read by the common thunk)
char g_name[kIds][48];
volatile LONG g_total[kIds];
struct Cell { volatile LONG key; volatile LONG ret; volatile LONG count; };   // key = id + 1 (0 = empty)
constexpr unsigned kCells = 16384;
Cell g_cell[kCells];
volatile LONG g_full;
uint8_t* g_stubs;
char g_out[MAX_PATH];

extern "C" void __cdecl CensusRecord(uint32_t id, uint32_t ret) {
    if (id >= kIds) return;
    InterlockedIncrement(&g_total[id]);
    uint32_t h = (ret * 2654435761u) ^ (id * 40503u);
    for (unsigned n = 0; n < 64; ++n, ++h) {
        Cell& c = g_cell[h & (kCells - 1)];
        const LONG k = c.key;
        if (k == LONG(id + 1) && c.ret == LONG(ret)) { InterlockedIncrement(&c.count); return; }
        if (k == 0 && InterlockedCompareExchange(&c.key, LONG(id + 1), 0) == 0) {
            InterlockedExchange(&c.ret, LONG(ret));   // a reader may briefly see ret 0 with count 0: harmless
            InterlockedIncrement(&c.count);
            return;
        }
    }
    InterlockedIncrement(&g_full);
}
// [esp] = id (pushed by the stub), [esp+4] = return address of the caller, arguments above. Registers and flags preserved.
__declspec(naked) void CensusCommon() {
    __asm {
        pushfd
        pushad
        mov eax, [esp + 36]          // id
        mov ecx, [esp + 40]          // caller's return address
        push ecx
        push eax
        call CensusRecord
        add esp, 8
        mov eax, [esp + 36]
        mov eax, dword ptr [g_orig + eax * 4]
        mov [esp + 36], eax          // id slot -> original target
        popad
        popfd
        ret                          // into the original with esp as the caller left it
    }
}
void* Stub(uint32_t id) {            // 10 bytes: push imm32 id ; jmp rel32 CensusCommon
    uint8_t* s = g_stubs + id * 16;
    s[0] = 0x68; memcpy(s + 1, &id, 4);
    s[5] = 0xE9; const int32_t rel = int32_t(reinterpret_cast<uintptr_t>(&CensusCommon) - reinterpret_cast<uintptr_t>(s + 10)); memcpy(s + 6, &rel, 4);
    return s;
}
bool PatchSlot(void** slot, uint32_t id, const char* name) {
    void* const cur = *slot;
    if (!cur) return false;
    g_orig[id] = cur;
    strncpy_s(g_name[id], name, _TRUNCATE);
    DWORD old;
    if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &old)) return false;
    InterlockedExchangePointer(slot, Stub(id));
    VirtualProtect(slot, sizeof(void*), old, &old);
    return true;
}
// No CRT stream and no heap: Flush() also runs at process exit (FlushReports), where a dead thread may hold the CRT
// stream / heap lock (L review 12/12). Static buffer + _snprintf_s + CreateFile/WriteFile, like log.cpp's exit path.
// Only one writer at a time (worker every 60 s, or the exit flush): g_dumpBusy.
char g_dbuf[1 << 20];
volatile LONG g_dumpBusy;
void Dump() {
    if (InterlockedExchange(&g_dumpBusy, 1)) return;
    size_t n = 0;
    auto put = [&](const char* fmt, auto... a) {
        if (n + 160 >= sizeof g_dbuf) return;
        const int k = _snprintf_s(g_dbuf + n, sizeof g_dbuf - n, _TRUNCATE, fmt, a...);
        if (k > 0) n += size_t(k);
    };
    put("id\tname\treturn_address\tcount\n");
    for (unsigned i = 0; i < kIds; ++i) if (g_total[i]) put("%u\t%s\t*\t%ld\n", i, g_name[i], g_total[i]);
    for (unsigned i = 0; i < kCells; ++i) {
        const LONG k = g_cell[i].key;
        if (k > 0 && k <= kIds && g_cell[i].count) put("%ld\t%s\t%08lX\t%ld\n", k - 1, g_name[k - 1], static_cast<unsigned long>(g_cell[i].ret), g_cell[i].count);
    }
    if (g_full) put("# table full: %ld calls not attributed\n", g_full);
    char tmp[MAX_PATH + 8]; _snprintf_s(tmp, sizeof tmp, _TRUNCATE, "%s.tmp", g_out);
    const HANDLE h = CreateFileA(tmp, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        DWORD w = 0; WriteFile(h, g_dbuf, static_cast<DWORD>(n), &w, nullptr); CloseHandle(h);
        MoveFileExA(tmp, g_out, MOVEFILE_REPLACE_EXISTING);
    }
    InterlockedExchange(&g_dumpBusy, 0);
}
DWORD WINAPI Worker(void*) {
    // the device appears after the game's renderer init: wait for [[0xF8D394]+0x1A10]
    void** vt = nullptr;
    for (int i = 0; i < 1200 && !vt; ++i) {   // up to 10 min
        __try {
            const uintptr_t r = *reinterpret_cast<const uintptr_t*>(0xF8D394);
            const uintptr_t dev = r ? *reinterpret_cast<const uintptr_t*>(r + 0x1A10) : 0;
            if (dev) vt = *reinterpret_cast<void***>(dev);
        } __except (EXCEPTION_EXECUTE_HANDLER) {}
        if (!vt) Sleep(500);
    }
    if (!vt) { Log("d3d_census: no device after 10 min: device slots not counted"); }
    else {
        int n = 0;
        for (uint32_t s = 0; s < kDev; ++s) n += PatchSlot(&vt[s], s, kDevNames[s]);
        Log("d3d_census: %d of %d IDirect3DDevice9 slots counted (vtable %p)", n, kDev, static_cast<void*>(vt));
    }
    for (volatile DWORD i = 0; i != MAXDWORD; ++i) { Sleep(60000); Dump(); }
    return 0;
}
}  // namespace

void Install() {   // UltraInit, after InstallCrashLog; [r4] d3d_census=1 only
    if (!IniInt("r4", "d3d_census", 0)) return;
    g_stubs = static_cast<uint8_t*>(VirtualAlloc(nullptr, kIds * 16, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE));
    if (!g_stubs) { Log("d3d_census: no stub memory"); return; }
    GetModuleFileNameA(nullptr, g_out, MAX_PATH);
    if (char* sl = strrchr(g_out, '\\')) strcpy_s(sl + 1, MAX_PATH - (sl + 1 - g_out), "d3d_census.tsv");
    int n = 0;
    HMODULE dx = GetModuleHandleA("d3dx9_40.dll");
    for (uint32_t k = 0; k < kDx; ++k) {
        void** slot = reinterpret_cast<void**>(kDxIat0 + 4 * k);
        char name[48] = "d3dx?";
        if (dx) {   // name from the export that the slot points at (the exe's import names are in the inventory too)
            const auto* b = reinterpret_cast<const uint8_t*>(dx);
            const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(b + reinterpret_cast<const IMAGE_DOS_HEADER*>(b)->e_lfanew);
            const auto& d = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
            const auto* e = reinterpret_cast<const IMAGE_EXPORT_DIRECTORY*>(b + d.VirtualAddress);
            const auto* fn = reinterpret_cast<const DWORD*>(b + e->AddressOfFunctions);
            const auto* nm = reinterpret_cast<const DWORD*>(b + e->AddressOfNames);
            const auto* od = reinterpret_cast<const WORD*>(b + e->AddressOfNameOrdinals);
            for (DWORD i = 0; i < e->NumberOfNames; ++i)
                if (b + fn[od[i]] == *slot) { strncpy_s(name, reinterpret_cast<const char*>(b + nm[i]), _TRUNCATE); break; }
        }
        n += PatchSlot(slot, 200 + k, name);
    }
    Log("d3d_census: %d of %d d3dx9_40 import slots counted; device slots once the device exists; -> %s every 60 s", n, kDx, g_out);
    if (HANDLE t = CreateThread(nullptr, 0, &Worker, nullptr, 0, nullptr)) CloseHandle(t);
}
void Flush() { if (g_stubs) Dump(); }   // optional: call from the exit path
}  // namespace ultra::d3dcensus
