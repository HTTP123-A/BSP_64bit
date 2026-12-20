// twin.cpp - the list of twin rows (marshal.h): rows whose object lives in a 64-bit owner and that the judge runs as import -> row -> export.
// The game never asks for it; the judge finds a row's marshaller here (extern "C" fs_twin_find, judge/eps/patch_twin.py).
#include "own/native64/marshal.h"

namespace game::native64 {
namespace {
FsTwinRow* first = nullptr;                                          // constant-initialized: rows register from other files' static initializers
constexpr int kMostExporters = 256;                                      // one per type with an owner
void (*exporters[kMostExporters])();
int exporterCount = 0;
TwinExtension* pending = nullptr;
}
void extendTwinRow(TwinExtension* extension) {
    for (auto* row = first; row; row = const_cast<FsTwinRow*>(row->next))
        if (row->va == extension->va) return extension->attach(*row);
    extension->next = pending;
    pending = extension;
}
void addTwinRow(FsTwinRow* row) {
    for (auto* extra = pending; extra; extra = extra->next)
        if (extra->va == row->va) extra->attach(*row);
    row->next = first;
    first = row;
}
void addExporter(void (*exportAll)()) {
    if (exporterCount == kMostExporters) ownerStop("more types with twins than native64/twin.cpp has room for", nullptr);
    exporters[exporterCount++] = exportAll;
}
void exportEverything() {
    for (int i = 0; i < exporterCount; ++i) exporters[i]();
}
}  // namespace game::native64

extern "C" const FsTwinRow* fs_twin_find(std::uint32_t va) {
    for (const FsTwinRow* row = game::native64::first; row; row = row->next)
        if (row->va == va) return row;
    return nullptr;
}
