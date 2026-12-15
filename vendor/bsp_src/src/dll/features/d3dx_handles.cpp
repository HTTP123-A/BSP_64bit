// GAP_CORE #14 (L 12/12): D3DX constant handles are negated pointers; without D3DXCONSTTABLE_LARGEADDRESSAWARE d3dx9 takes a handle whose sign bit
// is clear (= table above 2 GB) for a constant NAME and reads address -p. The exe is large address aware and reaches VA > 2 GB, but calls the plain
// D3DXGetShaderConstantTable (only call site 0xB3AECF, import slot 0xCE23F8). The exe uses handles from GetConstant(NULL, index) only, never names, so
// the Ex call with the flag is exactly what it needs.   [d3dx_handles] laa=1 (default 0)
#include "../ultra.h"
#include <windows.h>

namespace ultra::d3dxhandles {
namespace {
using GetTable = HRESULT(WINAPI*)(const DWORD* code, void** table);
using GetTableEx = HRESULT(WINAPI*)(const DWORD* code, DWORD flags, void** table);
constexpr DWORD kLargeAddressAware = 1u << 17;   // d3dx9shader.h D3DXCONSTTABLE_LARGEADDRESSAWARE
GetTableEx g_getTableEx;
volatile LONG g_calls, g_high;

HRESULT WINAPI GetShaderConstantTable(const DWORD* code, void** table) {
    const HRESULT hr = g_getTableEx(code, kLargeAddressAware, table);
    InterlockedIncrement(&g_calls);
    if (SUCCEEDED(hr) && table && reinterpret_cast<uintptr_t>(*table) > 0x7FFFFFFFu && InterlockedIncrement(&g_high) == 1)
        Log("d3dx_handles: first shader constant table above 2 GB (%p): the plain call would have crashed or read wrong memory here", *table);
    return hr;
}
}  // namespace

void Install() {
    if (!IniInt("d3dx_handles", "laa", 0)) return;
    const HMODULE d3dx = GetModuleHandleA("d3dx9_40.dll");
    const auto plain = d3dx ? reinterpret_cast<GetTable>(GetProcAddress(d3dx, "D3DXGetShaderConstantTable")) : nullptr;
    g_getTableEx = d3dx ? reinterpret_cast<GetTableEx>(GetProcAddress(d3dx, "D3DXGetShaderConstantTableEx")) : nullptr;
    const bool ok = plain && g_getTableEx && PatchIat("d3dx9_40.dll", reinterpret_cast<void*>(plain), reinterpret_cast<void*>(&GetShaderConstantTable));
    Log("d3dx_handles: shader constant tables with large-address handles: %s", ok ? "ON" : "FAILED, import not patched");
}
}  // namespace ultra::d3dxhandles
