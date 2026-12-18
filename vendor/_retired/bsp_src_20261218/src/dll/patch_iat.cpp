// patch_iat.cpp - PatchIat (ultra.h), on its own so the tests of src\entry_x64 can use the same code.
#include "ultra.h"

namespace ultra {
// moved from features/speed.cpp (L 11/12) so r4null's unhandled-filter hook shares it
// replace the import slot that holds `real` in module `mod` (nullptr = the exe) (IMAGE_IMPORT_DESCRIPTOR walk)
bool PatchIat(const char* dll, void* real, void* hook, HMODULE mod) {
    auto* base = reinterpret_cast<uint8_t*>(mod ? mod : GetModuleHandleA(nullptr));
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    for (auto* d = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress); d->Name; ++d) {
        if (_stricmp(reinterpret_cast<const char*>(base + d->Name), dll)) continue;
        for (auto* t = reinterpret_cast<IMAGE_THUNK_DATA*>(base + d->FirstThunk); t->u1.Function; ++t) {
            if (reinterpret_cast<void*>(t->u1.Function) != real) continue;
            DWORD old;
            if (!VirtualProtect(&t->u1.Function, sizeof(void*), PAGE_READWRITE, &old)) return false;
            t->u1.Function = reinterpret_cast<uintptr_t>(hook);
            VirtualProtect(&t->u1.Function, sizeof(void*), old, &old);
            return true;
        }
    }
    return false;
}
}  // namespace ultra
