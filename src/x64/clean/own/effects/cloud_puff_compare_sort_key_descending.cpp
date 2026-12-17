// by hand: fix_scene, 15.12.2026; the judge: proven
#include "cloud_puff_compare_sort_key_descending_calls.h"

namespace game::effects_cloud_puff_compare_sort_key_descending {
namespace {
// BC2FE0
// for qsort, the farthest first
s32 CloudPuff_CompareSortKeyDescending(const Ref<CloudPuff>* a, const Ref<CloudPuff>* b) {
    const CloudPuff* first = a->get();
    const float keyOfSecond = exe::CloudPuff_GetSortKey(*b);
    return s32(keyOfSecond - exe::CloudPuff_GetSortKey(first));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudPuff_CompareSortKeyDescending), "effects_cloud_puff_compare_sort_key_descending", "CloudPuff_CompareSortKeyDescending", GAME_CDECL(CloudPuff_CompareSortKeyDescending)},
};
const bool installed = install(rows);
}  // namespace
}
