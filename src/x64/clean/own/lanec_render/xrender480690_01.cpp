// xrender480690_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrender480690_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender480690 {
namespace {
// 480690
void ScenePropertyBag_IteratorBegin(ScenePropertyBag* self) {
    auto* child_0 = self->field_0.get();
    if (child_0->field_4 == 0) {
        self->field_4 = 0;
        return;
    }
    self->field_8 = 0u;
    if (child_0->items_8[0] == 0) {
        u32 value{};
        do {
            const u32 value_8 = self->field_8;
            if (value_8 >= 64u) break;
            value = value_8 + 1;
            self->field_8 = value;
        } while (child_0->items_8[s32(value)] == 0);
    }
    self->field_4 = child_0->items_8[s32(self->field_8)];
}

// 7C6E10
s32 Plane_StallWarningLevel(Plane* self) {
    if (call<bool>(u32(self->wheels->field_38), &self->wheels)) {
        auto* child_538 = self->field_538.get();
        const float result = callVirtualFloat(self, 14);
        const float x = result / child_538->field_184;
        auto* singleton = exe::GameTuning_GetSingleton(0);
        if (singleton->field_22C > x) return 2;
        auto* singleton2 = exe::GameTuning_GetSingleton(0);
        if (singleton2->field_230 > x) return 1;
    }
    return 0;
}

// B0DAA0
// to polish: 3 places without a name
bool RenderRecord_NameLess(RenderRecord* self, RenderStats* b) {
    if (self->field_124 == 0) return (at<s32>(&b->sortKey, 0) != 0 ? -1 : 0) < 0;
    if (at<s32>(&b->sortKey, 0) != 0) return exe::stricmp(self->field_128.field_0, at<s32>(&b->sortKey, 4)) < 0;
    return false;
}

// B13310
RendererRecord* MaterialRecords_AssignBackward(RendererRecord* rendererRecord, RendererRecord* rendererRecord2, RendererRecord* rendererRecord3) {
    if (rendererRecord != rendererRecord2) {
        do {
            --rendererRecord2;
            --rendererRecord3;
            exe::RendererRecord_Assign(rendererRecord3, rendererRecord2);
        } while (rendererRecord2 != rendererRecord);
    }
    return rendererRecord3;
}

// B13350
void MaterialRecord_Swap(MaterialRecord* self, RendererRecord* rendererRecord) {
    MaterialRecord materialRecord{};
    exe::MaterialRecord_CopyConstruct(&materialRecord, self);
    exe::RendererRecord_Assign(self, rendererRecord);
    exe::RendererRecord_Assign(rendererRecord, &materialRecord);
    exe::RendererRecord_Destroy(&materialRecord);
}

// B133D0
void RenderStats_PushHeap(RenderStats* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31, s32 arg32, s32 arg33, s32 arg34, s32 arg35, s32 arg36, s32 arg37, s32 arg38, s32 arg39, s32 arg40, s32 arg41, s32 arg42, s32 arg43, s32 arg44, s32 arg45, s32 arg46, s32 arg47, s32 arg48, s32 arg49, s32 arg50, s32 arg51, s32 arg52, s32 arg53, s32 arg54, s32 arg55, s32 arg56, s32 arg57, s32 arg58, s32 arg59, s32 arg60, s32 arg61, s32 arg62, s32 arg63, s32 arg64, s32 arg65, s32 arg66, s32 arg67, s32 arg68, s32 arg69, s32 arg70, s32 arg71, s32 arg72, s32 arg73, s32 arg74, s32 arg75, s32 arg76) {
    RendererRecord& rendererRecord = argumentObject<RendererRecord>(2);
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    if (arg1 < extra) {
        for (;;) {
            const s32 value3 = value2 * 300;
            auto* rendererRecord2 = as<RendererRecord>(&self->effect[value3]);
            s32 stricmp{};
            if (at<s32>(&self->sortKey, value3) == 0) {
                stricmp = rendererRecord.field_124 != 0 ? -1 : 0;
            }
            else {
                if (rendererRecord.field_124 == 0) break;
                stricmp = exe::stricmp(rendererRecord2->field_128, rendererRecord.field_128);
            }
            if (stricmp >= 0) break;
            exe::RendererRecord_Assign(self + extra, rendererRecord2);
            const s32 value4 = value2 - 1;
            const s32 value5 = value4 - (value4 >> 31) >> 1;
            if (arg1 >= value2) {
                exe::RendererRecord_Assign(self + value2, &rendererRecord);
                exe::RendererRecord_Destroy(&rendererRecord);
                return;
            }
            extra = value2;
            value2 = value5;
        }
    }
    value2 = extra;
    exe::RendererRecord_Assign(self + value2, &rendererRecord);
    exe::RendererRecord_Destroy(&rendererRecord);
}

// B13790
void RenderStats_Med3(RenderStats* self, RenderRecord* renderRecord, RenderRecord* renderRecord2) {
    if (exe::RenderRecord_NameLess(renderRecord, self)) exe::MaterialRecord_Swap(renderRecord, self);
    if (exe::RenderRecord_NameLess(renderRecord2, renderRecord)) exe::MaterialRecord_Swap(renderRecord2, renderRecord);
    if (exe::RenderRecord_NameLess(renderRecord, self)) exe::MaterialRecord_Swap(renderRecord, self);
}

// B137E0
// to polish: 4 places without a name, block left with break
void RenderStats_AdjustHeap(RenderStats* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31, s32 arg32, s32 arg33, s32 arg34, s32 arg35, s32 arg36, s32 arg37, s32 arg38, s32 arg39, s32 arg40, s32 arg41, s32 arg42, s32 arg43, s32 arg44, s32 arg45, s32 arg46, s32 arg47, s32 arg48, s32 arg49, s32 arg50, s32 arg51, s32 arg52, s32 arg53, s32 arg54, s32 arg55, s32 arg56, s32 arg57, s32 arg58, s32 arg59, s32 arg60, s32 arg61, s32 arg62, s32 arg63, s32 arg64, s32 arg65, s32 arg66, s32 arg67, s32 arg68, s32 arg69, s32 arg70, s32 arg71, s32 arg72, s32 arg73, s32 arg74, s32 arg75, s32 arg76) {
    MaterialRecord& materialRecord2 = argumentObject<MaterialRecord>(2);
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        RendererRecord* rendererRecord{};
        s32 stricmp{};
        for (;;) {
            do {
                rendererRecord = as<RendererRecord>(self + value);
                if (rendererRecord->field_124 == 0) {
                    stricmp = at<s32>(rendererRecord, -8) != 0 ? -1 : 0;
                }
                else {
                    if (at<s32>(rendererRecord, -8) == 0) {
                        value2 = value;
                        break;
                    }
                    stricmp = exe::stricmp(rendererRecord->field_128, at<s32>(rendererRecord, -4));
                }
                value2 = stricmp >= 0 ? value : value - 1;
            } while (false);
            exe::RendererRecord_Assign(self + value3, self + value2);
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        exe::RendererRecord_Assign(self + value2, advance(self, arg1 * 300 + -300));
        value2 = arg1 - 1;
    }
    OnGameStack<MaterialRecord, 300> materialRecord_;
    MaterialRecord& materialRecord = *materialRecord_.get();
    exe::MaterialRecord_CopyConstruct(&materialRecord, &materialRecord2);
    exe::RenderStats_PushHeap_placed(self, value2, extra, &materialRecord);
    exe::RendererRecord_Destroy(&materialRecord2);
}

// B139C0
void RenderStats_PopHeap(RenderStats* self, MaterialRecord* materialRecord, RendererRecord* rendererRecord, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31, s32 arg32, s32 arg33, s32 arg34, s32 arg35, s32 arg36, s32 arg37, s32 arg38, s32 arg39, s32 arg40, s32 arg41, s32 arg42, s32 arg43, s32 arg44, s32 arg45, s32 arg46, s32 arg47, s32 arg48, s32 arg49, s32 arg50, s32 arg51, s32 arg52, s32 arg53, s32 arg54, s32 arg55, s32 arg56, s32 arg57, s32 arg58, s32 arg59, s32 arg60, s32 arg61, s32 arg62, s32 arg63, s32 arg64, s32 arg65, s32 arg66, s32 arg67, s32 arg68, s32 arg69, s32 arg70, s32 arg71, s32 arg72, s32 arg73, s32 arg74, s32 arg75, s32 arg76, s32 arg77) {
    MaterialRecord& materialRecord3 = argumentObject<MaterialRecord>(2);
    exe::RendererRecord_Assign(rendererRecord, self);
    OnGameStack<MaterialRecord, 300> materialRecord2_;
    MaterialRecord& materialRecord2 = *materialRecord2_.get();
    exe::MaterialRecord_CopyConstruct(&materialRecord2, &materialRecord3);
    const s32 value = s32(addressOf(materialRecord) - addressOf(self)) / 300;
    const s32 value2 = value;
    exe::RenderStats_AdjustHeap_placed(self, 0, value2, &materialRecord2);
    exe::RendererRecord_Destroy(&materialRecord3);
}

// B13BF0
void RenderStats_Median(RenderStats* self, RenderRecord* renderRecord, RenderRecord* renderRecord2) {
    const s32 value = s32(addressOf(renderRecord2) - addressOf(self)) / 300;
    const s32 value2 = value;
    if (value2 <= 40) {
        exe::RenderStats_Med3(self, renderRecord, renderRecord2);
        return;
    }
    const s32 value3 = value2 + 1;
    const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
    const s32 value5 = value4 * 600;
    const s32 value6 = value4 * 300;
    auto* rendererRecord = as<RendererRecord>(&self->effect[value6]);
    exe::RenderStats_Med3(self, rendererRecord, &self->effect[value5]);
    exe::RenderStats_Med3(s32(addressOf(renderRecord)) - value6, renderRecord, advance(renderRecord, value6));
    RenderRecord* renderRecord3 = pointer<RenderRecord>(s32(addressOf(renderRecord2)) - value6);
    exe::RenderStats_Med3(s32(addressOf(renderRecord2)) - value5, renderRecord3, renderRecord2);
    exe::RenderStats_Med3(rendererRecord, renderRecord, renderRecord3);
}

// B13C90
void RenderStats_MakeHeap(RenderStats* self, MaterialRecord* materialRecord, u32, u32) {
    const s32 value = s32(addressOf(materialRecord) - addressOf(self)) / 300;
    const s32 value2 = value;
    s32 value3 = value2 - (value2 >> 31) >> 1;
    auto* rendererRecord = as<RendererRecord>(self + value3);
    OnGameStack<MaterialRecord, 300> materialRecord2_;
    MaterialRecord& materialRecord2 = *materialRecord2_.get();
    while (value3 > 0) {
        --rendererRecord;
        --value3;
        exe::MaterialRecord_CopyConstruct(&materialRecord2, rendererRecord);
        exe::RenderStats_AdjustHeap_placed(self, value3, value2, &materialRecord2);
    }
}

// B13D00
// to polish: 9 places without a name, block left with break
void RenderStats_InsertionSort(RenderStats* self, RenderStats* renderStats, u32) {
    if (self != renderStats) {
        MaterialRecord materialRecord{};
        s32 stricmp{};
        s32 stricmp2{};
        RendererRecord* rendererRecord{};
        for (auto* renderStats2 = advance(self, 300); renderStats2 != renderStats; ++renderStats2) {
            bool leave = false;
            do {
                exe::MaterialRecord_CopyConstruct(&materialRecord, renderStats2);
                if (materialRecord.field_124 == 0) {
                    stricmp = at<s32>(&self->sortKey, 0) != 0 ? -1 : 0;
                }
                else {
                    if (at<s32>(&self->sortKey, 0) == 0) break;
                    stricmp = exe::stricmp(materialRecord.field_128, at<s32>(&self->sortKey, 4));
                }
                if (stricmp < 0) {
                    exe::MaterialRecords_AssignBackward(self, renderStats2, advance(renderStats2, 300));
                    exe::RendererRecord_Assign(self, &materialRecord);
                    leave = true;
                    break;
                }
            } while (false);
            if (!leave) {
                auto* object = &renderStats2->sortKey;
                auto* renderStats3 = renderStats2;
                for (;;) {
                    object += -75;
                    if (materialRecord.field_124 == 0) {
                        stricmp2 = at<s32>(object, 0) != 0 ? -1 : 0;
                    }
                    else {
                        if (at<s32>(object, 0) == 0) break;
                        stricmp2 = exe::stricmp(materialRecord.field_128, at<s32>(object, 4));
                    }
                    if (stricmp2 >= 0) break;
                    rendererRecord = as<RendererRecord>(advance(object, -292));
                    exe::RendererRecord_Assign(renderStats3, rendererRecord);
                    renderStats3 = as<RenderStats>(rendererRecord);
                }
                exe::RendererRecord_Assign(renderStats3, &materialRecord);
            }
            exe::RendererRecord_Destroy(&materialRecord);
        }
    }
}

// B13F80
// to polish: 17 places without a name, block left with break, long
void RenderStats_UnguardedPartition(RenderStats* self, RenderStats* renderStats, MaterialRecord* materialRecord) {
    const s32 value = s32(addressOf(materialRecord) - addressOf(renderStats)) / 300;
    const s32 value2 = value;
    auto* renderRecord = as<RenderRecord>(renderStats + (value2 - (value2 >> 31) >> 1));
    exe::RenderStats_Median(renderStats, renderRecord, advance(materialRecord, -300));
    auto* materialRecord2 = &renderRecord->field_12C;
    auto* object = &renderRecord->field_128;
    s32 stricmp{};
    s32 stricmp2{};
    for (; addressOf(renderStats) < addressOf(renderRecord); renderRecord = advance(renderRecord, -300)) {
        bool leave = false;
        bool leave2 = false;
        do {
            if (at<s32>(object, -304) == 0) {
                stricmp2 = at<s32>(object, -4) != 0 ? -1 : 0;
            }
            else {
                if (at<s32>(object, -4) == 0) {
                    stricmp = at<s32>(object, -304) != 0 ? -1 : 0;
                    break;
                }
                stricmp2 = exe::stricmp(at<s32>(object, -300), object->field_0);
            }
            if (stricmp2 < 0) {
                leave = true;
                break;
            }
            if (at<s32>(object, -4) == 0) {
                stricmp = at<s32>(object, -304) != 0 ? -1 : 0;
            }
            else {
                if (at<s32>(object, -304) == 0) {
                    leave2 = true;
                    break;
                }
                stricmp = exe::stricmp(object->field_0, at<s32>(object, -300));
            }
        } while (false);
        if (!leave && !leave2 && stricmp < 0) leave = true;
        if (leave) break;
        object += -75;
    }
    s32 stricmp3{};
    s32 stricmp4{};
    for (; materialRecord2 < materialRecord; materialRecord2 = advance(materialRecord2, 300)) {
        bool leave3 = false;
        bool leave4 = false;
        do {
            if (materialRecord2->field_124 == 0) {
                stricmp4 = renderRecord->field_124 != 0 ? -1 : 0;
            }
            else {
                if (renderRecord->field_124 == 0) {
                    stricmp3 = materialRecord2->field_124 != 0 ? -1 : 0;
                    break;
                }
                stricmp4 = exe::stricmp(materialRecord2->field_128, renderRecord->field_128.field_0);
            }
            if (stricmp4 < 0) {
                leave3 = true;
                break;
            }
            if (renderRecord->field_124 == 0) {
                stricmp3 = materialRecord2->field_124 != 0 ? -1 : 0;
            }
            else {
                if (materialRecord2->field_124 == 0) {
                    leave4 = true;
                    break;
                }
                stricmp3 = exe::stricmp(renderRecord->field_128.field_0, materialRecord2->field_128);
            }
        } while (false);
        if (!leave3 && !leave4 && stricmp3 < 0) leave3 = true;
        if (leave3) break;
    }
    auto* renderRecord2 = renderRecord;
    auto* materialRecord3 = materialRecord2;
    bool leave5{};
    s32 stricmp5{};
    bool leave6{};
    s32 stricmp6{};
    MaterialRecord* materialRecord4{};
    bool leave7{};
    bool leave8{};
    s32 stricmp7{};
    bool leave9{};
    s32 stricmp8{};
    bool leave10{};
    for (;;) {
        for (; materialRecord2 < materialRecord; materialRecord2 = advance(materialRecord2, 300)) {
            leave10 = false;
            leave5 = false;
            leave9 = false;
            do {
                if (renderRecord->field_124 == 0) {
                    stricmp8 = materialRecord2->field_124 != 0 ? -1 : 0;
                }
                else {
                    if (materialRecord2->field_124 == 0) {
                        stricmp7 = renderRecord->field_124 != 0 ? -1 : 0;
                        break;
                    }
                    stricmp8 = exe::stricmp(renderRecord->field_128.field_0, materialRecord2->field_128);
                }
                if (stricmp8 < 0) {
                    leave5 = true;
                    break;
                }
                if (materialRecord2->field_124 == 0) {
                    stricmp7 = renderRecord->field_124 != 0 ? -1 : 0;
                }
                else {
                    if (renderRecord->field_124 == 0) {
                        leave9 = true;
                        break;
                    }
                    stricmp7 = exe::stricmp(materialRecord2->field_128, renderRecord->field_128.field_0);
                }
            } while (false);
            if (!leave5 && !leave9 && stricmp7 < 0) leave10 = true;
            if (!leave5 && !leave10) {
                materialRecord4 = as<MaterialRecord>(&materialRecord3->field_12C);
                exe::MaterialRecord_Swap(materialRecord3, materialRecord2);
                materialRecord3 = materialRecord4;
            }
            if (leave10) break;
        }
        bool yes = addressOf(renderRecord2) != addressOf(renderStats);
        if (addressOf(renderRecord2) > addressOf(renderStats)) {
            do {
                leave6 = false;
                leave8 = false;
                leave7 = false;
                do {
                    if (at<s32>(renderRecord2, -8) == 0) {
                        stricmp6 = renderRecord->field_124 != 0 ? -1 : 0;
                    }
                    else {
                        if (renderRecord->field_124 == 0) {
                            stricmp5 = at<s32>(renderRecord2, -8) != 0 ? -1 : 0;
                            break;
                        }
                        stricmp6 = exe::stricmp(at<s32>(renderRecord2, -4), renderRecord->field_128.field_0);
                    }
                    if (stricmp6 < 0) {
                        leave8 = true;
                        break;
                    }
                    if (renderRecord->field_124 == 0) {
                        stricmp5 = at<s32>(renderRecord2, -8) != 0 ? -1 : 0;
                    }
                    else {
                        if (at<s32>(renderRecord2, -8) == 0) {
                            leave7 = true;
                            break;
                        }
                        stricmp5 = exe::stricmp(renderRecord->field_128.field_0, at<s32>(renderRecord2, -4));
                    }
                } while (false);
                if (!leave8 && !leave7 && stricmp5 < 0) leave6 = true;
                if (!leave8 && !leave6) {
                    renderRecord = advance(renderRecord, -300);
                    exe::MaterialRecord_Swap(renderRecord, advance(renderRecord2, -300));
                }
                if (leave6) break;
                renderRecord2 = advance(renderRecord2, -300);
            } while (addressOf(renderStats) < addressOf(renderRecord2));
            yes = addressOf(renderRecord2) != addressOf(renderStats);
        }
        if (yes) {
            renderRecord2 = advance(renderRecord2, -300);
            if (materialRecord2 == materialRecord) {
                renderRecord = advance(renderRecord, -300);
                if (renderRecord2 != renderRecord) exe::MaterialRecord_Swap(renderRecord2, renderRecord);
                materialRecord3 = advance(materialRecord3, -300);
                exe::MaterialRecord_Swap(renderRecord, materialRecord3);
            }
            else {
                exe::MaterialRecord_Swap(materialRecord2, renderRecord2);
                materialRecord2 = advance(materialRecord2, 300);
            }
        }
        else {
            if (materialRecord2 == materialRecord) {
                part<s32>(self->effect, 0) = addressOf(renderRecord);
                self->drawCalls.materialRecord_0.address = addressOf(materialRecord3);
                return;
            }
            if (materialRecord3 != materialRecord2) exe::MaterialRecord_Swap(renderRecord, materialRecord3);
            materialRecord3 = advance(materialRecord3, 300);
            auto* materialRecord5 = &renderRecord->field_12C;
            auto* materialRecord6 = as<MaterialRecord>(&materialRecord2->field_12C);
            exe::MaterialRecord_Swap(renderRecord, materialRecord2);
            materialRecord2 = materialRecord6;
            renderRecord = as<RenderRecord>(materialRecord5);
        }
    }
}

// B14400
// to polish: 2 places without a name
void RenderStats_SortHeap(RenderStats* self, MaterialRecord* materialRecord) {
    const s32 value = s32(addressOf(materialRecord) - addressOf(self)) / 300;
    if (value > 1) {
        auto* materialRecord3 = advance(materialRecord, -300);
        const s32 value2 = 300 - s32(addressOf(self));
        OnGameStack<MaterialRecord, 304> materialRecord2_;
        MaterialRecord& materialRecord2 = *materialRecord2_.get();
        s32 value3{};
        do {
            materialRecord2.field_12C = 0;
            exe::MaterialRecord_CopyConstruct(&materialRecord2, materialRecord3);
            exe::RenderStats_PopHeap_placed(self, materialRecord3, materialRecord3, &materialRecord2);
            materialRecord3 = advance(materialRecord3, -300);
            value3 = s32(addressOf(advance(materialRecord3, value2))) / 300;
        } while (value3 > 1);
    }
}

// B148E0
void RenderStats_SortRecords(RenderStats* self, MaterialRecord* materialRecord, s32 arg1) {
    const s32 value = s32(addressOf(materialRecord) - addressOf(self)) / 300;
    s32 value2 = value;
    RenderStats renderStats{};
    if (value2 <= 32) {
        if (value2 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::RenderStats_UnguardedPartition(&renderStats, self, materialRecord);
            auto* materialRecord_0 = renderStats.drawCalls.materialRecord_0.get();
            const s32 value3 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value3 + (value3 - (value3 >> 31) >> 1);
            const s32 value4 = s32(addressOf(materialRecord) - addressOf(materialRecord_0)) / 300;
            const s32 value5 = (part<s32>(renderStats.effect, 0) - s32(addressOf(self))) / 300;
            if (value5 >= value4) {
                exe::RenderStats_SortRecords(materialRecord_0, materialRecord, arg1);
                materialRecord = pointer<MaterialRecord>(part<s32>(renderStats.effect, 0));
            }
            else {
                exe::RenderStats_SortRecords(self, part<s32>(renderStats.effect, 0), arg1);
                self = as<RenderStats>(materialRecord_0);
            }
            const s32 value6 = s32(addressOf(materialRecord) - addressOf(self)) / 300;
            value2 = value6;
        } while (value2 > 32);
        if (!leave) {
            if (value2 <= 1) return;
        }
        else {
            if (value2 > 32) {
                const s32 value7 = s32(addressOf(materialRecord) - addressOf(self)) / 300;
                if (value7 > 1) exe::RenderStats_MakeHeap(self, materialRecord, 0, 0);
                exe::RenderStats_SortHeap(self, materialRecord);
                return;
            }
            if (value2 <= 1) return;
        }
    }
    exe::RenderStats_InsertionSort(self, materialRecord, 0);
}

// B151E0
void SceneRenderer_DrawStatsOverlay(SceneRenderer* self) {
    if (self->field_681 == 0) return;
    auto* renderStats_8 = as<MaterialRecord>(self->field_68C.renderStats_8.get());
    auto* object = &self->field_68C;
    checked::checkIteratorRange(at<u32>(object, 4), addressOf(renderStats_8));
    auto* renderStats_4 = object->renderStats_4.get();
    checked::checkIteratorRange(addressOf(renderStats_4), at<u32>(object, 8));
    checked::checkIterator(addressOf(object) == addressOf(object));
    const s32 value = s32(addressOf(renderStats_8) - addressOf(renderStats_4)) / 300;
    exe::RenderStats_SortRecords(renderStats_4, renderStats_8, value);
    auto* renderStats_42 = object->renderStats_4.get();
    checked::checkIteratorRange(addressOf(renderStats_42), at<u32>(object, 8));
    u32 value2 = 20u;
    DiagnosticSink* diagnosticSink = nullptr;
    s32 value3 = 0;
    String string{};
    String string2{};
    u32 local[2]{};
    s32 reverseFindAnyByte{};
    String* name{};
    String* substring{};
    for (;;) {
        auto* renderStats_82 = object->renderStats_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(renderStats_82));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (renderStats_42 == renderStats_82) {
            exe::DiagnosticSink_GetOrCreate(diagnosticSink);
            exe::function_4B47E0();
            return;
        }
        const s32 value_6A4 = self->field_6A4;
        const u32 filter = addressOf(self) + 0x69Cu;
        checked::checkIteratorRange(at<u32>(filter, 4), u32(value_6A4));
        checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
        auto* statsFilterName = exe::SceneRenderer_FindStatsFilterName(self, local, advance(renderStats_42, 0x11C));
        checked::checkIteratorOwner(at<u32>(statsFilterName, 0), filter);
        if (statsFilterName->field_4 != value_6A4) {
            s32 value4 = value3 * 500;
            auto* object2 = pointer<decltype(renderStats_42->drawCalls)>(addressOf(renderStats_42) + 4u);
            u32 value5 = 0u;
            do {
                checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                name = exe::Effect_GetName(part<s32>(renderStats_42->effect, 0));
                string.length = 0;
                string.characters.address = 0;
                string.assign(*name);
                reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
                if (reverseFindAnyByte != -1) {
                    substring = exe::NativeString_Substring(&string, &string2, reverseFindAnyByte + 1, 1000);
                    string.assign(*substring);
                    string2.destroy();
                }
                checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                if (object2->materialRecord_0) {
                    if (addressOf(renderStats_42) >= at<u32>(object, 8)) {
                        checked::checkIterator(false);
                        if (addressOf(renderStats_42) >= at<u32>(object, 8)) {
                            checked::checkIterator(false);
                            if (addressOf(renderStats_42) >= at<u32>(object, 8)) {
                                checked::checkIterator(false);
                                checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                            }
                        }
                    }
                    checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                    exe::DiagnosticSink_GetOrCreate(0);
                    exe::function_4B47E0();
                    value2 += 18;
                    checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                    checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                    diagnosticSink = advance(diagnosticSink, object2->field_38);
                    if (addressOf(renderStats_42) >= at<u32>(object, 8)) {
                        checked::checkIterator(false);
                        checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                    }
                    checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
                }
                if (value2 >= 600u) {
                    ++value3;
                    value4 += 500;
                    value2 = 20u;
                }
                string.destroy();
                ++value5;
                object2 = advance(object2, 4);
            } while (value5 < 14u);
        }
        checked::checkIterator(addressOf(renderStats_42) < at<u32>(object, 8));
        renderStats_42 = advance(renderStats_42, 300);
    }
}

// B1D910
void RenderCommand_SetDiagnosticName(RenderCommand* self, String* string) {
    auto* string2 = &self->context;
    string2->assign(*string);
}

// B1F700
void FrameTargets_SetSrgbWriteByte(FrameTargets* self, s32 arg1) {
    self->field_3C = u8(arg1);
}

// B54CD0
s32 BloomOwner_GetOutputHolder(BloomOwner* self) {
    return self->field_20;
}

// B84C70
void SystemFogOwner_SetUnderwaterColor18(SystemFogOwner* self, Object_8* rgba) {
    self->field_18 = rgba->field_0;
    self->field_1C = rgba->field_4;
    self->field_20 = rgba->field_8;
    self->field_24 = rgba->field_C;
}

// B890B0
Object_3* STL_ResourceInstanceTypeTree_BuyNode(s32 arg1, s32 arg2, s32 arg3, Object_2* object, s32 arg5) {
    auto* allocate2 = as<Object_3>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::STL_PairVector_CopyConstruct(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// B9A500
u8 TaggedLeaf_ReadByte0010(TaggedLeaf* self) {
    return self->field_10;
}

// B9A8A0
bool Plane_IntersectSegmentCrossingHeight(Plane* self, Object_24* a, Object_25* b, Vec3* out) {
    const float distance = self->distance;
    const float x_4 = a->field_4;
    u32 local[3]{};
    Vec3* intersectSegment{};
    if (x_4 > distance) {
        const float x_42 = b->field_4;
        if (distance > x_42) {
            float x = x_4 - x_42;
            if (!(x > 0.0f)) x = -0.0f - x;
            if (x > 1.1f) {
                intersectSegment = exe::Plane_IntersectSegment(self, local, a, b);
                out->x = intersectSegment->x;
                out->y = intersectSegment->y;
                out->z = intersectSegment->z;
                return true;
            }
        }
    }
    if (distance > x_4) {
        const float x_43 = b->field_4;
        if (x_43 > distance) {
            float x2 = x_4 - x_43;
            if (!(x2 > 0.0f)) x2 = -0.0f - x2;
            if (x2 > 1.1f) {
                intersectSegment = exe::Plane_IntersectSegment(self, local, a, b);
                out->x = intersectSegment->x;
                out->y = intersectSegment->y;
                out->z = intersectSegment->z;
                return true;
            }
        }
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ScenePropertyBag_IteratorBegin), "lanec_render", "ScenePropertyBag_IteratorBegin", GAME_MEMBER(ScenePropertyBag_IteratorBegin)},
    {EXE_ROW(fn::render::Plane_StallWarningLevel), "lanec_render", "Plane_StallWarningLevel", GAME_MEMBER(Plane_StallWarningLevel)},
    {EXE_ROW(fn::render::BSP_RenderRecord_NameLess), "lanec_render", "RenderRecord_NameLess", GAME_MEMBER(RenderRecord_NameLess)},
    {EXE_ROW(fn::render::BSP_MaterialRecords_AssignBackward), "lanec_render", "MaterialRecords_AssignBackward", GAME_CDECL(MaterialRecords_AssignBackward)},
    {EXE_ROW(fn::render::BSP_MaterialRecord_Swap), "lanec_render", "MaterialRecord_Swap", GAME_REGISTERS(MaterialRecord_Swap)},
    {EXE_ROW(fn::render::BSP_RenderStats_PushHeap), "lanec_render", "RenderStats_PushHeap", GAME_REGISTERS(RenderStats_PushHeap)},
    {EXE_ROW(fn::render::BSP_RenderStats_Med3), "lanec_render", "RenderStats_Med3", GAME_REGISTERS(RenderStats_Med3)},
    {EXE_ROW(fn::render::BSP_RenderStats_AdjustHeap), "lanec_render", "RenderStats_AdjustHeap", GAME_REGISTERS(RenderStats_AdjustHeap)},
    {EXE_ROW(fn::render::BSP_RenderStats_PopHeap), "lanec_render", "RenderStats_PopHeap", GAME_REGISTERS(RenderStats_PopHeap)},
    {EXE_ROW(fn::render::BSP_RenderStats_Median), "lanec_render", "RenderStats_Median", GAME_REGISTERS(RenderStats_Median)},
    {EXE_ROW(fn::render::BSP_RenderStats_MakeHeap), "lanec_render", "RenderStats_MakeHeap", GAME_REGISTERS(RenderStats_MakeHeap)},
    {EXE_ROW(fn::render::BSP_RenderStats_InsertionSort), "lanec_render", "RenderStats_InsertionSort", GAME_REGISTERS(RenderStats_InsertionSort)},
    {EXE_ROW(fn::render::BSP_RenderStats_UnguardedPartition), "lanec_render", "RenderStats_UnguardedPartition", GAME_REGISTERS(RenderStats_UnguardedPartition)},
    {EXE_ROW(fn::render::BSP_RenderStats_SortHeap), "lanec_render", "RenderStats_SortHeap", GAME_REGISTERS(RenderStats_SortHeap)},
    {EXE_ROW(fn::render::BSP_RenderStats_SortRecords), "lanec_render", "RenderStats_SortRecords", GAME_REGISTERS(RenderStats_SortRecords)},
    {EXE_ROW(fn::render::drawNumbers), "lanec_render", "SceneRenderer_DrawStatsOverlay", GAME_MEMBER(SceneRenderer_DrawStatsOverlay)},
    {EXE_ROW(fn::render::BSP_RenderCommand_SetDiagnosticName), "lanec_render", "RenderCommand_SetDiagnosticName", GAME_MEMBER(RenderCommand_SetDiagnosticName)},
    {EXE_ROW(fn::render::writesGamma), "lanec_render", "FrameTargets_SetSrgbWriteByte", GAME_MEMBER(FrameTargets_SetSrgbWriteByte)},
    {EXE_ROW(fn::other::BSP_BloomOwner_GetOutputHolder), "lanec_render", "BloomOwner_GetOutputHolder", GAME_MEMBER(BloomOwner_GetOutputHolder)},
    {EXE_ROW(fn::render::SystemFogOwner_SetUnderwaterColor18), "lanec_render", "SystemFogOwner_SetUnderwaterColor18", GAME_MEMBER(SystemFogOwner_SetUnderwaterColor18)},
    {EXE_ROW(fn::render::STL_ResourceInstanceTypeTree_BuyNode), "lanec_render", "STL_ResourceInstanceTypeTree_BuyNode", GAME_STDCALL(STL_ResourceInstanceTypeTree_BuyNode)},
    {EXE_ROW(fn::other::BSP_TaggedLeaf_ReadByte0010_00b9a500), "lanec_render", "TaggedLeaf_ReadByte0010", GAME_MEMBER(TaggedLeaf_ReadByte0010)},
    {EXE_ROW(fn::planes::BSP_Plane_IntersectSegmentCrossingHeight), "lanec_render", "Plane_IntersectSegmentCrossingHeight", GAME_MEMBER(Plane_IntersectSegmentCrossingHeight)},
};
extern "C" const x32::Fn k3a_00B13F80 = GAME_REGISTERS(RenderStats_UnguardedPartition); extern "C" void k3_00B13F80(x32::Cpu& c) { k3a_00B13F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13D00 = GAME_REGISTERS(RenderStats_InsertionSort); extern "C" void k3_00B13D00(x32::Cpu& c) { k3a_00B13D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B151E0 = GAME_MEMBER(SceneRenderer_DrawStatsOverlay); extern "C" void k3_00B151E0(x32::Cpu& c) { k3a_00B151E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1D910 = GAME_MEMBER(RenderCommand_SetDiagnosticName); extern "C" void k3_00B1D910(x32::Cpu& c) { k3a_00B1D910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B9A500 = GAME_MEMBER(TaggedLeaf_ReadByte0010); extern "C" void k3_00B9A500(x32::Cpu& c) { k3a_00B9A500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00480690 = GAME_MEMBER(ScenePropertyBag_IteratorBegin); extern "C" void k3_00480690(x32::Cpu& c) { k3a_00480690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0DAA0 = GAME_MEMBER(RenderRecord_NameLess); extern "C" void k3_00B0DAA0(x32::Cpu& c) { k3a_00B0DAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13310 = GAME_CDECL(MaterialRecords_AssignBackward); extern "C" void k3_00B13310(x32::Cpu& c) { k3a_00B13310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13350 = GAME_REGISTERS(MaterialRecord_Swap); extern "C" void k3_00B13350(x32::Cpu& c) { k3a_00B13350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13790 = GAME_REGISTERS(RenderStats_Med3); extern "C" void k3_00B13790(x32::Cpu& c) { k3a_00B13790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13BF0 = GAME_REGISTERS(RenderStats_Median); extern "C" void k3_00B13BF0(x32::Cpu& c) { k3a_00B13BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B13C90 = GAME_REGISTERS(RenderStats_MakeHeap); extern "C" void k3_00B13C90(x32::Cpu& c) { k3a_00B13C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B14400 = GAME_REGISTERS(RenderStats_SortHeap); extern "C" void k3_00B14400(x32::Cpu& c) { k3a_00B14400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B148E0 = GAME_REGISTERS(RenderStats_SortRecords); extern "C" void k3_00B148E0(x32::Cpu& c) { k3a_00B148E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1F700 = GAME_MEMBER(FrameTargets_SetSrgbWriteByte); extern "C" void k3_00B1F700(x32::Cpu& c) { k3a_00B1F700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B54CD0 = GAME_MEMBER(BloomOwner_GetOutputHolder); extern "C" void k3_00B54CD0(x32::Cpu& c) { k3a_00B54CD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
