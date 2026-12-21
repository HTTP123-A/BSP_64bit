// by hand: fix_network, 15.12.2026; the judge: proven
#include "x_live_stat_records_insertion_sort_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_containers_x_live_stat_records_insertion_sort {
namespace {
void assign(XLiveStatRecord& to, const XLiveStatRecord& from) {
    to.key00 = from.key00;
    to.field_4 = from.field_4;
    to.name.assign(from.name);
    to.field_10 = from.field_10;
    std::memcpy(to.numbers, from.numbers, sizeof(to.numbers));
}

// A459D0
// sorts the records from `first` to before `last`, the highest rank first, by putting each one into its place among those before it
void XLiveStatRecords_InsertionSort(XLiveStatRecord* first, XLiveStatRecord* last, u32) {
    if (first == last) return;
    for (XLiveStatRecord* next = first + 1; next != last; ++next) {
        XLiveStatRecord record{};
        exe::XLiveStatRecord_CopyConstruct(&record, next);
        if (record.rank() > first->rank()) {
            exe::XLiveStatRecord_MoveRangeUp(first, next, next + 1);
            exe::XLiveStatRecord_Assign(first, &record);
        }
        else {
            XLiveStatRecord* place = next;
            for (; record.rank() > place[-1].rank(); --place) assign(*place, place[-1]);
            assign(*place, record);
        }
        record.name.destroy();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveStatRecords_InsertionSort), "shared_containers_x_live_stat_records_insertion_sort", "XLiveStatRecords_InsertionSort", GAME_REGISTERS(XLiveStatRecords_InsertionSort)},
};
extern "C" const x32::Fn k3a_00A459D0 = GAME_REGISTERS(XLiveStatRecords_InsertionSort); extern "C" void k3_00A459D0(x32::Cpu& c) { k3a_00A459D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
