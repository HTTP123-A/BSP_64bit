// vfsa_r4_4_sessmsg.h - luot 4 worker 4 (port_vfs_asset_1211, 11/12/2026). CHUA THU trong game.
// 00768530 BSP_SessionMessage_CreateFromBitStream (thiscall, ret 0), fn 115.
// Branch table vfsa_r4_4_sessmsg_tab.h is GENERATED (tools/gen_r4_4_768530.py asserts every branch shape on capstone).
#pragma once
#include "vfsa_r3.h"
#include "vfsa_r4_4_sessmsg_tab.h"

namespace vfsa {
namespace w4 {

constexpr u32 kBitReadU8 = ::game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte;    // BitCursor_ReadUnsignedByte(ECX cursor, u8* out, bits) ret 8
constexpr u32 kBitRewind = ::game::exe::fn::other::BSP_BitCursor_Rewind;    // BitCursor_Rewind(ECX cursor, bits) ret 4

// this = session/bitstream holder, cursor at this+4.
//   ReadUnsignedByte(this+4, &local+3, 8); Rewind(this+4, 8); code = local+3 (byte)
//   switch (code) via kSessMsgOps (ECX of every child = code, as in the exe: movzx ecx before the jump table):
//     NEW / NEW_ARG: p = new(size); msg = p ? ctor(ECX p[, arg]) (EAX of the ctor) : 0
//     NEW_VT:        p = new(size); if (p) { ctor(ECX p); [p] = vt; } msg = p
//     CALL:          msg = fn(ECX code)
//     DEFAULT:       0 and nothing is read; both packet readers stop there. In the exe msg = dword local+4, never written on
//                    this path (stack garbage), and vt[8] of it is called. Codes 0, 54, 70-74, 89, 98, 189, 203, >= EAh.
//   vt[8](ECX msg, this); EAX = msg. msg = 0 (new failed) -> reads [0] like the exe (crash).
// EH: the exe keeps an SEH frame so a ctor that throws frees p (EH states 0..19); the port has no frame (no C++
// exception is expected from these ctors; same rule as the other SEH ports, HOOK_NOTES "Rui ro khi ghep").
template <class E>
u32 session_msg_create_768530(E& e, u32 s) {
    const u32 mark = e.local_mark();
    const u32 loc = e.local(8);
    const u32 cur = s + 4;
    call_v(e, kBitReadU8, cur, {loc + 3, 8});
    call_v(e, kBitRewind, cur, {8});
    const u32 code = e.r8(loc + 3);
    const SessMsgOp& op = kSessMsgOps[code];
    u32 msg;
    switch (op.kind) {
    case 1:
    case 2: {
        const u32 p = call_i(e, kNew, code, {op.size});
        if (!p)
            msg = 0;
        else if (op.kind == 2)
            msg = call_i(e, op.fn, p, {op.arg});
        else
            msg = call_i(e, op.fn, p, {});
        break;
    }
    case 3: {
        const u32 p = call_i(e, kNew, code, {op.size});
        if (p) {
            call_v(e, op.fn, p, {});   // ctor writes no EDX (asserted by the generator): exe keeps p in EDX
            e.w32(p, op.vt);
        }
        msg = p;
        break;
    }
    case 4:
        msg = call_i(e, op.fn, code, {});
        break;
    default:                                                                // memreview: a code no message has (another edition, a damaged packet)
        x32::glog("session: a message with the unknown code %u, the rest of its packet is left out", code);
        e.local_release(mark);
        return 0;
    }
    call_v(e, vfn(e, msg, 8), msg, {s});
    e.local_release(mark);
    return msg;
}

}  // namespace w4
}  // namespace vfsa
