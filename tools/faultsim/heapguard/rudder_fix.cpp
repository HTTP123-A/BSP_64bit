// rudder_fix.cpp (fault sim): the two RUDDER_LAG caves as the CURRENT lifter translates them (BSP_Source out/gen: push ADDR; ret = a jump).
// autocpp_ora/gen (lifter of 14.12) made both a return (RET(0)) -> the caller lost 8 bytes of stack and the rest of 0x811890 / 0x64AAD0 never ran.
#include "x32lift.h"
namespace x32 {
extern Fn s_0082ECB0, s_008E6430, s_0092D730;
void f_00811890(Cpu& c) {
    REGS_
    goto L_0122F100;
L_0081189A:;
    { u32 r_ = (u32)(ecx); zf = r_ == 0; }
    esp -= 4; m32(esp) = edi;
    edi = m32(esi + 0x538u);
    if (zf) goto L_0081190F;
    { u8 a_ = (u8)(m8(0xe0c978u)), b_ = (u8)(0x0u); zf = a_ == b_; }
    if (zf) goto L_008118C5;
    { u32 a_ = (u32)(m32(ecx + 0xc4u)), b_ = (u32)(0x0u); zf = a_ == b_; }
    if (zf) goto L_008118C5;
    esp -= 4; m32(esp) = esi;
    esp -= 4; m32(esp) = 0x5u;
    CALLF(0x008118BFu, s_008E6430, 0x008E6430u, 0, 0);
    mf(esp + 0x8u) = (float)ST(0); FPOP();
    goto L_008118D3;
L_008118C5:;
    c.x[0].u[0] = m32(0xd7a24cu); c.x[0].u[1] = c.x[0].u[2] = c.x[0].u[3] = 0;
    m32(esp + 0x8u) = c.x[0].u[0];
L_008118D3:;
    FPUSH((double)mf(esi + 0x9dcu));
    esp -= 4; m32(esp) = ecx;
    ecx = m32(esi + 0x1018u);
    mf(esp) = (float)ST(0); FPOP();
    CALLF(0x008118E8u, s_0092D730, 0x0092D730u, 0, 0);
    esp = esp - 0x8u;
    mf(esp + 0x4u) = (float)ST(0); FPOP();
    ecx = edi;
    FPUSH((double)mf(esp + 0x1cu));
    mf(esp) = (float)ST(0); FPOP();
    CALLF(0x008118FDu, s_0082ECB0, 0x0082ECB0u, 0, 0);
    ST(0) = x32::xmul(c.cw, ST(0), (double)mf(esp + 0x8u));
    edi = m32(esp); esp += 4;
    esi = m32(esp); esp += 4;
    mf(esp + 0x8u) = (float)ST(0); FPOP();
    FPUSH((double)mf(esp + 0x8u));
    ecx = m32(esp); esp += 4;
    RET(4);
L_0081190F:;
    FPUSH((double)mf(esi + 0x9dcu));
    esp -= 4; m32(esp) = ecx;
    ecx = m32(esi + 0x1018u);
    mf(esp) = (float)ST(0); FPOP();
    CALLF(0x00811924u, s_0092D730, 0x0092D730u, 0, 0);
    esp = esp - 0x8u;
    mf(esp + 0x4u) = (float)ST(0); FPOP();
    ecx = edi;
    FPUSH((double)mf(esp + 0x1cu));
    mf(esp) = (float)ST(0); FPOP();
    CALLF(0x00811939u, s_0082ECB0, 0x0082ECB0u, 0, 0);
    edi = m32(esp); esp += 4;
    esi = m32(esp); esp += 4;
    ecx = m32(esp); esp += 4;
    RET(4);
L_0122F100:;
    { u8 a_ = (u8)(m8(ecx + 0x61u)), b_ = (u8)(0x0u); zf = a_ == b_; }
    if (!zf) goto L_0122F122;
    eax = m32(esp + 0x4u);
    { u32 a_ = (u32)(eax), b_ = (u32)(m32(ecx + 0x984u)); zf = a_ == b_; }
    if (!zf) goto L_0122F122;
    FPUSH((double)mf(ecx + 0x1088u));
    ST(0) = x32::xmul(c.cw, ST(0), (double)mf(0x122f000u));
    mf(esp + 0x4u) = (float)ST(0); FPOP();
L_0122F122:;
    esp -= 4; m32(esp) = ecx;
    esp -= 4; m32(esp) = esi;
    esi = ecx;
    ecx = m32(0xf88c30u);
    esp -= 4; m32(esp) = 0x81189au;
    esp += 4; goto L_0081189A;
}
void f_0122F203(Cpu& c) {
    REGS_
    goto L_0122F203;
L_0064AAD9:;
    FPUSH((double)mf(eax + 0x984u));
    memset(&c.x[1], 0, 16);
    ST(0) = -ST(0);
    mf(esp) = (float)ST(0); FPOP();
    FPUSH(md(0xd7a270u));
    FPUSH((double)mf(esp));
    { double a_ = ST(0), b_ = ST(1); cf = !(a_ >= b_); zf = !(a_ < b_ || a_ > b_); }
    if (cf | zf) goto L_0064AB1E;
    ST(1) = x32::xsub(c.cw, ST(0), ST(1)); FPOP();
    ST(0) = x32::xdiv(c.cw, ST(0), md(0xcf5c80u));
    mf(esp + 0x4u) = (float)ST(0); FPOP();
    FPUSH(1.0);
    FPUSH((double)mf(esp + 0x4u));
    { double a_ = ST(0), b_ = ST(1); cf = !(a_ >= b_); zf = !(a_ < b_ || a_ > b_); FPOP(); }
    ST(0) = ST(0); FPOP();
    if (cf | zf) goto L_0064AB16;
    c.x[0].u[0] = m32(0xd7a24cu); c.x[0].u[1] = c.x[0].u[2] = c.x[0].u[3] = 0;
    goto L_0064AB55;
L_0064AB16:;
    c.x[0].u[0] = m32(esp + 0x4u); c.x[0].u[1] = c.x[0].u[2] = c.x[0].u[3] = 0;
    goto L_0064AB55;
L_0064AB1E:;
    FPUSH(md(0xcf5c78u));
    { double a_ = ST(0), b_ = ST(1); cf = !(a_ >= b_); zf = !(a_ < b_ || a_ > b_); FPOP(); }
    if (cf | zf) goto L_0064AB4E;
    ST(1) = x32::xadd(c.cw, ST(1), ST(0)); FPOP();
    ST(0) = x32::xdiv(c.cw, ST(0), md(0xcf5c80u));
    mf(esp + 0x4u) = (float)ST(0); FPOP();
    FPUSH((double)mf(esp + 0x4u));
    FPUSH(md(0xd7a250u));
    { double a_ = ST(0), b_ = ST(1); cf = !(a_ >= b_); zf = !(a_ < b_ || a_ > b_); FPOP(); }
    ST(0) = ST(0); FPOP();
    if (cf | zf) goto L_0064AB16;
    c.x[0].u[0] = m32(0xd7a260u); c.x[0].u[1] = c.x[0].u[2] = c.x[0].u[3] = 0;
    goto L_0064AB55;
L_0064AB4E:;
    ST(0) = ST(0); FPOP();
    c.x[0] = c.x[1];
    ST(0) = ST(0); FPOP();
L_0064AB55:;
    { float a_ = c.x[0].f[0], b_ = c.x[1].f[0]; cf = !(a_ >= b_); zf = !(a_ < b_ || a_ > b_); sf = 0; pf = (a_ != a_ || b_ != b_); }
    eax = (eax & 0xffff00ffu) | (((sf ? 0x80u : 0u) | (zf ? 0x40u : 0u) | (pf ? 4u : 0u) | 2u | (cf ? 1u : 0u)) << 8);
    { u8 r_ = (u8)((u8)(eax >> 8) & 0x44u); pf = par8((u8)r_); }
    m32(esp) = c.x[0].u[0];
    m32(esp + 0x4u) = c.x[1].u[0];
    if (!pf) goto L_0064ABA5;
    { float a_ = c.x[0].f[0], b_ = c.x[1].f[0]; cf = !(a_ >= b_); zf = !(a_ < b_ || a_ > b_); }
    if (cf | zf) goto L_0064AB78;
    c.x[0].u[0] = m32(0xcf5c10u); c.x[0].u[1] = c.x[0].u[2] = c.x[0].u[3] = 0;
    goto L_0064AB80;
L_0064AB78:;
    c.x[0].u[0] = m32(0xce6848u); c.x[0].u[1] = c.x[0].u[2] = c.x[0].u[3] = 0;
L_0064AB80:;
    m32(esp + 0x4u) = c.x[0].u[0];
    FPUSH((double)mf(esp + 0x4u));
    ST(0) = x32::xmul(c.cw, ST(0), md(0xce3d28u));
    ST(0) = x32::xdiv(c.cw, ST(0), md(0xce3d20u));
    FPUSH((double)mf(esp));
    ST(0) = x32::xmul(c.cw, ST(0), md(0xcf5c70u));
    ST(1) = x32::xadd(c.cw, ST(1), ST(0)); FPOP();
    mf(esp + 0x4u) = (float)ST(0); FPOP();
L_0064ABA5:;
    FPUSH((double)mf(esp + 0x4u));
    ecx = m32(ecx + 0x50u);
    ST(0) = x32::xsub(c.cw, md(0xce3828u), ST(0));
    edx = m32(ecx);
    eax = m32(edx + 0x44u);
    esp -= 4; m32(esp) = ecx;
    mf(esp + 0x8u) = (float)ST(0); FPOP();
    FPUSH((double)mf(esp + 0x8u));
    mf(esp) = (float)ST(0); FPOP();
    CALLI(0x0064ABC5u, eax, 0, 0);
    FPUSH((double)mf(esp));
    esp = esp + 0x8u;
    RET(0);
L_0122F203:;
    esp = esp - 0x8u;
    eax = m32(ecx + 0x184u);
    esp -= 4; m32(esp) = 0x64aad9u;
    esp += 4; goto L_0064AAD9;
}
}
