// by hand: fix_network, 15.12.2026; the judge: proven
#include "ha459d0_calls.h"

namespace game::ha459d0 {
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
    {0xA459D0, "auto_network", "XLiveStatRecords_InsertionSort", GAME_REGISTERS(XLiveStatRecords_InsertionSort)},
};
const bool installed = install(rows);
}  // namespace
}
