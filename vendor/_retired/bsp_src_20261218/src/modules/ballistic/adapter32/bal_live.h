// bal_live.h - the host of the [ballistic] replace ports: their calls go to the running game. Included by bal_replace.cpp and by the test
// entry_x64/tests/world/weapon_ports32.cpp, inside of their namespace, after bal_core.h and shadow_rec.h (CallGuest, X87Sin ..).
#pragma once
// ------------------------------------------------------------------ live host (replace)
inline u32 Vfn(u32 obj, u32 slot) { return *reinterpret_cast<const u32*>(static_cast<uintptr_t>(*reinterpret_cast<const u32*>(static_cast<uintptr_t>(obj)) + slot)); }
uint32_t LiveU(void*, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n, const void*, uint32_t, void* out,
               uint32_t no) {
    const u32 target = (id & bal::V) ? Vfn(ecx, id & 0x7FFFFFFFu) : id;
    const u32 r = CallGuest(target, ecx, edx, args, n);
    if (out && no) {   // the callee wrote through a pointer to a local of the port; the port wants it in `out`
        const u32 src = id == ::game::exe::fn::hit::meetSeaFloor ? ecx : id == ::game::exe::fn::sea::meetWave ? args[0] : id == ::game::exe::fn::hit::meetsObject ? args[2] : 0;
        if (src) memmove(out, reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), 4 * size_t(no));
    }
    return r;
}
float LiveF(void*, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n) {
    switch (id) {
    case bal::FSIN: return X87Sin(BF(args[0]));
    case bal::FCOS: return X87Cos(BF(args[0]));
    case bal::ATAN2: return CrtAtan2(BF(args[0]), BF(args[1]));
    case bal::ASIN: return ExeAsin(BF(args[0]));
    default: break;
    }
    const u32 target = (id & bal::V) ? Vfn(ecx, id & 0x7FFFFFFFu) : id;
    if (id == ::game::exe::fn::sea::modifierProduct) ecx = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(::game::exe::var::modifiers));   // the port core leaves ecx 0; the exe passes the list of the mission's power-ups (0x8570A6) and 0x8E6430 reads through it
    return CallGuestF(target, ecx, edx, args, n);
}
const BalHost kLiveHost{nullptr, &LiveU, &LiveF};

