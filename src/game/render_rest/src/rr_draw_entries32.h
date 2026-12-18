#pragma once
#if defined(_MSC_VER) && defined(_M_IX86)
#include "rr_draw_entries.h"
namespace render_entries {
using TransformPoint = void(__thiscall*)(Word,float*,Word);
struct GameServices {
    TransformPoint transformPoint = reinterpret_cast<TransformPoint>(0x4142e0);
    void reserve(EntryList& list, Word capacity) {
        using Reserve=void(__thiscall*)(EntryList*,Word);
        reinterpret_cast<Reserve>(0xb51b50)(&list,capacity);
    }
    void store(Word slot, Word entry) { *reinterpret_cast<Word*>(slot)=entry; }
    float computeDepth(const EntryArgs& args) {
        using Getter=Word(__thiscall*)(Word);
        Word matrix=reinterpret_cast<Getter>(0xb6fcb0)(args.transformSource);
        Word vtable=*reinterpret_cast<Word*>(args.positionSource);
        auto position=*reinterpret_cast<Getter*>(vtable+0x48);
        float output[3];
        transformPoint(position(args.positionSource),output,matrix);
        float* bias=reinterpret_cast<float*>(args.object+0x34);
        float depth;
        __asm {
            mov eax,bias
            fld dword ptr [eax]
            fadd dword ptr [output+8]
            fstp depth
        }
        return depth;
    }
};
inline Word __fastcall append32(char* owner, Word, Word entry) {
    GameServices services;
    return append(*reinterpret_cast<EntryList*>(owner+12),entry,services);
}
inline void __fastcall initialize32(DrawEntry* entry, Word, EntryArgs args) {
    GameServices services;
    initialize(*entry,args,services);
}
}
#endif


