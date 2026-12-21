// by hand: fix_network, 15.12.2026; the judge: proven
#include "wide_string_substring_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_strings_wide_string_substring {
namespace {
// 770E50
// to polish: 2 places without a name
WideString* WideString_Substring(WideString* self, WideString* wideString, SizedStoragePool* sizedStoragePool, s32 arg3) {
    WideString wideString2{};
    wideString2.length.address = 0;
    wideString2.text = 0;
    SizedStoragePool* length2{};
    if (s32(addressOf(sizedStoragePool)) >= 0) {
        length2 = self->length.get();
        if (sizedStoragePool <= length2) length2 = sizedStoragePool;
    }
    else {
        arg3 = addressOf(advance(sizedStoragePool, arg3));
        length2 = nullptr;
    }
    const s32 text2 = self->text;
    if (text2 != 0) {
        auto* length3 = self->length.get();
        if (length3 && length2 < length3) {
            if (advance(length2, arg3) > length3) arg3 = s32(addressOf(length3) - addressOf(length2));
            const s32 value = text2 + s32(addressOf(length2)) * 2;
            exe::WideString_Resize(&wideString2, arg3, 1);
            const s32 text3 = wideString2.text;
            if (arg3 != 0) exe::wcsncpy(text3, value, arg3);
            exe::WideString_CopyConstruct(wideString, &wideString2);
            if (text3 != 0) {
                auto* length4 = wideString2.length.get();
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(length4), text3, s32(addressOf(length4)) * 2 + 2, 1);
            }
            return wideString;
        }
    }
    exe::WideString_CopyConstruct(wideString, &wideString2);
    return wideString;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_WideString_Substring), "shared_strings_wide_string_substring", "WideString_Substring", GAME_MEMBER(WideString_Substring)},
};
extern "C" const x32::Fn k3a_00770E50 = GAME_MEMBER(WideString_Substring); extern "C" void k3_00770E50(x32::Cpu& c) { k3a_00770E50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
