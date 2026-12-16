// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h94e990_calls.h"

namespace game::h94e990 {
namespace {
// 94E990
// to polish: 3 places without a name
void function_94E990(ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self) {
    void* p = as<void>(advance(self, -4));
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet iIterator_V__TOrderedMapElement_PBDVZString_iostdnet{};
    exe::function_94DF30(&iIterator_V__TOrderedMapElement_PBDVZString_iostdnet, p);
    const s32 result = exe::function_94E510(self->field_4, 0, iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_0, iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_4, iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_8, iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_C, iIterator_V__TOrderedMapElement_PBDVZString_iostdnet.field_10);
    const s32 value_4 = self->field_4;
    struct { IIterator_V__TOrderedMapElement_PBDVZString_iostdnet part; u8 rest[20]; } iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2_{};
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet& iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2 = iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2_.part;
    IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* iIterator_V__TOrderedMapElement_PBDVZString_iostdnet3{};
    if (result == 0) {
        exe::function_94DFE0(p, exe::function_94E780(advance(&iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2, 20), value_4));
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet3 = advance(&iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2, 20);
    }
    else {
        const s32 result2 = exe::function_94DE50(value_4, result);
        const s32 value_42 = self->field_4;
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2.field_0 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2.field_4 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_;
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2.field_8 = value_42;
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2.field_C = result;
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2.field_10 = result2;
        exe::function_94DFE0(p, &iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2);
        iIterator_V__TOrderedMapElement_PBDVZString_iostdnet3 = &iIterator_V__TOrderedMapElement_PBDVZString_iostdnet2;
    }
    exe::function_94D050(iIterator_V__TOrderedMapElement_PBDVZString_iostdnet3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_94E990), "auto_mixed", "function_94E990", GAME_MEMBER(function_94E990)},
};
const bool installed = install(rows);
}  // namespace
}
